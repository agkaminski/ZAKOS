/* With the calls of the present kernel only */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/times.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <utime.h>
#include "check.h"
static char big[1300], back[1300], longname[300];
int main(int argc, char *argv[])
{
	int fd, fd2, st, i; DIR *d; struct dirent *e; pid_t pid; struct stat sb; struct utsname un; int p[2]; time_t t; struct tms tm;
	static char *av[] = { "child", "arg one", "", "3", NULL };
	NUM(argc, 3); STR(argv[1], "first"); STR(argv[2], "second arg"); OK(argv[3] == NULL);
	/* files */
	for (i = 0; i < 1300; i++) big[i] = i * 7;
	fd = open("/T", O_WRONLY | O_CREAT | O_TRUNC, 0644); NUM(fd, 3); NUM(write(fd, big, 1300), 1300); NUM(write(fd, big, 0), 0); NUM(close(fd), 0);
	fd = open("/T", O_RDONLY); NUM(read(fd, back, 1300), 1300); NUM(memcmp(big, back, 1300), 0); NUM(read(fd, back, 10), 0);
	fd2 = dup(fd); NUM(fd2, 4); NUM(dup2(fd, 9), 9); NUM(close(9), 0); NUM(close(fd2), 0); NUM(close(fd), 0); FAILS(close(fd), EBADF);
	FAILS(read(300, back, 1), EBADF); FAILS(write(-1, back, 1), EBADF); FAILS(dup2(0, 300), EBADF);
	FAILS(open("/NO/X", O_RDONLY), ENOENT); NUM(open("", O_RDONLY), -1); FAILS(open("/T", O_RDONLY | O_EXCL), EINVAL);
	memset(longname, 'a', 299); longname[0] = '/';
#if STACK_ARGS	/* otherwise the kernel checks the size */
	FAILS(open(longname, O_RDONLY), ENAMETOOLONG);
#endif
	NUM(truncate("/T", 100L), 0); fd = open("/T", O_RDWR); NUM(read(fd, back, 200), 100); NUM(ftruncate(fd, 5L), 0); close(fd);
	fd = creat("/U", 0600); NUM(fd, 3); FAILS(unlink("/U"), EBUSY); close(fd); NUM(unlink("/U"), 0); NUM(access("/T", R_OK), 0); FAILS(access("/U", F_OK), ENOENT);
	/* directories */
	OK((d = opendir("/DIR")) != NULL);
	if (d) { char all[60]; all[0] = 0; while ((e = readdir(d)) != NULL) { strcat(all, e->d_name); strcat(all, " "); }
		OK(strstr(all, "ONE ")); OK(strstr(all, "TWO ")); OK(strstr(all, "SUB ")); NUM(strlen(all), 17);	/* with . and .. */
		rewinddir(d); e = readdir(d); STR(e->d_name, "."); NUM(closedir(d), 0); }
	OK(opendir("/T") == NULL); NUM(errno, ENOTDIR); OK(opendir("/NO") == NULL); NUM(errno, ENOENT);
	/* processes */
	errno = 0; NUM(wait(&st), -1); NUM(errno, ECHILD);
	pid = fork(); if (pid == 0) { big[0] = 99; _exit(300); }
	OK(pid > 0); NUM(big[0], 0); NUM(waitpid(pid, &st, 0), pid); OK(WIFEXITED(st)); NUM(WEXITSTATUS(st), 300 & 255);
	pid = fork(); if (pid == 0) { execv("/BIN/CHILD.ZEX", av); _exit(127); }
	NUM(wait(&st), pid); OK(WIFEXITED(st)); NUM(WEXITSTATUS(st), 42);
	pid = fork(); if (pid == 0) { putenv("PATH=/BIN"); execlp("CHILD.ZEX", "child", "arg one", "", "3", (char *)0); _exit(127); }
	while ((i = waitpid(pid, &st, WNOHANG)) == 0) msleep(10L); NUM(i, pid); NUM(WEXITSTATUS(st), 42);
	pid = fork(); if (pid == 0) abort();
	wait(&st); OK(WIFSIGNALED(st)); NUM(WTERMSIG(st), SIGABRT);
	putenv("E=1"); FAILS(execl("/NO", "x", (char *)0), ENOENT);
#if STACK_ARGS
	{ static char *many[600]; for (i = 0; i < 599; i++) many[i] = "a"; FAILS(execv("/BIN/CHILD.ZEX", many), E2BIG); }
#endif
	NUM(sleep(2), 0); NUM(msleep(5L), 0);
	/* not in the kernel yet */
	FAILS(lseek(0, 0L, SEEK_CUR), ENOSYS); FAILS(stat("/T", &sb), ENOSYS); FAILS(mkdir("/M", 0777), ENOSYS); FAILS(rename("/T", "/V"), ENOSYS);
	FAILS(pipe(p), ENOSYS); FAILS(chdir("/"), ENOSYS); OK(getcwd(back, 100) == NULL); FAILS(kill(5, SIGTERM), ENOSYS); 
	FAILS(time(&t), ENOSYS); FAILS(times(&tm), ENOSYS); NUM(isatty(0), 0);
	NUM(uname(&un) < 0, 0); STR(un.sysname, "ZAKOS"); NUM(sysconf(_SC_OPEN_MAX), 16);
	/* getopt */
	{ static char *a[] = { "x", "-ab", "val", "-c", "rest", NULL }; char o[10]; int n = 0, c; while ((c = getopt(5, a, "ab:c")) != -1) { o[n++] = c; if (c == 'b') STR(optarg, "val"); } o[n] = 0; STR(o, "abc"); STR(a[optind], "rest"); }
	DONE();
}
