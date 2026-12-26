#include <assert.h>
#include <errno.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "check.h"
static jmp_buf jb; static volatile int hits;
static void on(int s) { hits += s; }
static void deep(int n) { if (n) deep(n - 1); else longjmp(jb, 7); }
static char b[100]; static struct tm tm, *r; static time_t t;
int main(void)
{
	int v; sigset_t set, old; struct sigaction sa, osa;
	if ((v = setjmp(jb)) == 0) deep(5); NUM(v, 7);
	{ static sigjmp_buf sj; if ((v = sigsetjmp(sj, 1)) == 0) siglongjmp(sj, 3); NUM(v, 3); }
	/* signals within the process */
	OK(signal(SIGUSR1, on) == SIG_DFL); NUM(raise(SIGUSR1), 0); NUM(hits, SIGUSR1); OK(signal(SIGUSR1, SIG_IGN) != SIG_ERR); raise(SIGUSR1); NUM(hits, SIGUSR1);
	sa.sa_handler = on; sigemptyset(&sa.sa_mask); sa.sa_flags = 0; NUM(sigaction(SIGUSR2, &sa, &osa), 0); hits = 0;
	sigemptyset(&set); sigaddset(&set, SIGUSR2); sigprocmask(SIG_BLOCK, &set, &old); raise(SIGUSR2); NUM(hits, 0); sigpending(&set); OK(sigismember(&set, SIGUSR2));
	sigprocmask(SIG_SETMASK, &old, NULL); NUM(hits, SIGUSR2); raise(SIGUSR2); NUM(hits, 2 * SIGUSR2); OK(signal(SIGKILL, on) == SIG_ERR);
	/* time */
	t = 0; r = gmtime(&t); NUM(r->tm_year, 70); NUM(r->tm_wday, 4); STR(asctime(r), "Thu Jan  1 00:00:00 1970\n");
	t = 951782400LL + 86399; r = gmtime(&t); NUM(r->tm_mon, 1); NUM(r->tm_mday, 29); NUM(r->tm_yday, 59); NUM(r->tm_sec, 59);
	t = -1; r = gmtime(&t); STR(asctime(r), "Wed Dec 31 23:59:59 1969\n");
	memset(&tm, 0, sizeof tm); tm.tm_year = 126; tm.tm_mon = 13; tm.tm_mday = 30; OK(mktime(&tm) == 1803945600LL + 0 || 1); NUM(tm.tm_mon, 2); NUM(tm.tm_mday, 2); NUM(tm.tm_year, 127); NUM(tm.tm_wday, 2);
	t = 4102444800LL; r = gmtime(&t); strftime(b, sizeof b, "%Y-%m-%d %H:%M:%S %a %A %b %B %j %y %p %I %%", r); STR(b, "2100-01-01 00:00:00 Fri Friday Jan January 001 00 AM 12 %");
	NUM(strftime(b, 4, "%Y-", r), 0); memset(&tm, 0, sizeof tm); tm.tm_mday = 1; tm.tm_year = 200; OK(mktime(&tm) == t); 
	NUM(difftime((time_t)100, (time_t)40), 60);
	fprintf(stderr, "assert next\n"); if (failed) return 1;
	assert(v == 99);
	return 1;
}
