#include <errno.h>
#include <sys/wait.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

pid_t waitpid(pid_t pid, int *stat_loc, int options)
{
	int status;
	int ret;

	/* There are no process groups: 0 and < -1 cannot be told from -1 */
	if (pid <= 0)
		pid = -1;

	ret = __sys_waitpid(pid, &status, options & WNOHANG);

	/* The kernel reports "nothing to collect yet" as an error */
	if (ret == -EAGAIN && (options & WNOHANG))
		return 0;

	if (ret < 0)
		return __ret(ret);

	if (stat_loc != NULL) {
		if ((status & 0xFF80) == 0x100)
			*stat_loc = status & 0x7F;		/* see _exit.c */
		else
			*stat_loc = (status & 0xFF) << 8;
	}

	return ret;
}

pid_t wait(int *stat_loc)
{
	return waitpid(-1, stat_loc, 0);
}
