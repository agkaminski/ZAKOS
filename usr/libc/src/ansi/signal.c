/* signal, sigaction, sigprocmask, sigpending, raise
 *
 * The kernel has no signals, so these work inside of the process: raise()
 * calls the handler.  When the kernel gets signals, sigaction(), sigprocmask()
 * and sigpending() become system calls and raise() becomes kill(getpid(), sig).
 */

#include <errno.h>
#include <signal.h>
#include "../sys/syscall.h"

#define BIT(sig)	((sigset_t) 1 << (sig))

static struct sigaction actions[_NSIG + 1];	/* SIG_DFL is 0 */
static sigset_t blocked, pending;

static void
deliver(int sig)
{
	struct sigaction *sa = &actions[sig];
	__sighandler_t handler = sa->sa_handler;
	sigset_t old = blocked;

	pending &= ~BIT(sig);

	if (handler == SIG_IGN) return;

	if (handler == SIG_DFL) {
		if (sig == SIGCHLD) return;	/* ignored by default */
		__sigexit(sig);
	}

	blocked |= sa->sa_mask;
	if (!(sa->sa_flags & SA_NODEFER)) blocked |= BIT(sig);
	if (sa->sa_flags & SA_RESETHAND) sa->sa_handler = SIG_DFL;

	(*handler)(sig);

	(void) sigprocmask(SIG_SETMASK, &old, (sigset_t *) 0);
}

int
raise(int sig)
{
	if (sig <= 0 || sig > _NSIG) return __err(EINVAL);

	if (blocked & BIT(sig)) pending |= BIT(sig);
	else deliver(sig);
	return 0;
}

int
sigprocmask(int how, const sigset_t *set, sigset_t *oset)
{
	sigset_t new;
	int sig;

	if (oset) *oset = blocked;
	if (!set) return 0;

	new = *set;
	if (how == SIG_BLOCK) new |= blocked;
	else if (how == SIG_UNBLOCK) new = blocked & ~new;
	else if (how != SIG_SETMASK) return __err(EINVAL);

	blocked = new & ~BIT(SIGKILL);

	if (pending & ~blocked)
		for (sig = 1; sig <= _NSIG; sig++)
			if (pending & ~blocked & BIT(sig)) deliver(sig);
	return 0;
}

int
sigpending(sigset_t *set)
{
	*set = pending;
	return 0;
}

int
sigaction(int sig, const struct sigaction *act, struct sigaction *oact)
{
	struct sigaction old;

	if (sig <= 0 || sig > _NSIG || (act && sig == SIGKILL))
		return __err(EINVAL);

	old = actions[sig];
	if (act) actions[sig] = *act;
	if (oact) *oact = old;
	return 0;
}

__sighandler_t
signal(int sig, __sighandler_t disp)
{
	struct sigaction sa, osa;

	sa.sa_handler = disp;
	sa.sa_mask = 0;
	sa.sa_flags = 0;
	if (sigaction(sig, &sa, &osa) < 0) return SIG_ERR;
	return osa.sa_handler;
}
