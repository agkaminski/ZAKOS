/* With the proposed calls */
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/times.h>
#include <sys/wait.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <utime.h>
#include "check.h"
static struct stat sb; static struct termios tio; static struct tms tm; static char b[300]; static int p[2]; static time_t t; static struct utimbuf ut;
int main(void)
{
	int fd, st; pid_t pid; FILE *f; static char *av[] = { "sh", "env", NULL }, *ev[] = { "A=1", "B=2", NULL };
	fd = open("/T", O_RDWR | O_CREAT | O_TRUNC, 0644); write(fd, "0123456789", 10);
	NUM(lseek(fd, 3L, SEEK_SET), 3); read(fd, b, 2); NUM(b[0], '3'); NUM(lseek(fd, 0L, SEEK_CUR), 5); NUM(lseek(fd, -1L, SEEK_END), 9);
	FAILS(lseek(fd, -5L, SEEK_SET), EINVAL); FAILS(lseek(0, 0L, SEEK_SET), ESPIPE);
	NUM(fstat(fd, &sb), 0); OK(S_ISREG(sb.st_mode)); NUM(sb.st_size, 10); OK(sb.st_mtime == 5000000000LL); close(fd);
	NUM(stat("/DIR", &sb), 0); OK(S_ISDIR(sb.st_mode)); NUM(chmod("/T", 0444), 0); stat("/T", &sb); NUM(sb.st_mode & 0777, 0444);
	NUM(fstat(0, &sb), 0); OK(S_ISCHR(sb.st_mode));
	NUM(mkdir("/M", 0777), 0); FAILS(mkdir("/M", 0777), EEXIST); NUM(rename("/T", "/M/V"), 0); FAILS(rmdir("/M"), ENOTEMPTY);
	NUM(chdir("/M"), 0); STR(getcwd(b, 100), "/M"); OK(getcwd(b, 2) == NULL); NUM(errno, ERANGE); NUM(access("V", F_OK), 0);
	ut.actime = 1; ut.modtime = 2; NUM(utime("V", &ut), 0); stat("V", &sb); NUM(sb.st_mtime, 2); unlink("V"); chdir("/"); NUM(rmdir("/M"), 0);
	OK(isatty(0)); OK(!isatty(open("/DIR/ONE", O_RDONLY))); NUM(tcgetattr(0, &tio), 0); tio.c_lflag = 0x1234; NUM(tcsetattr(0, TCSANOW, &tio), 0); tio.c_lflag = 0; tcgetattr(0, &tio); NUM(tio.c_lflag, 0x1234);
	OK((fd = fcntl(1, F_DUPFD, 7)) == 7); close(fd); 
	NUM(getpid(), 1); NUM(getppid(), 0); NUM(kill(33, SIGTERM), 0); NUM(alarm(5), 7);
	OK(time(&t) == 5000000000LL); OK(t == 5000000000LL); STR(ctime(&t), "Fri Jun 11 08:53:20 2128\n");
	NUM(times(&tm), 123456L); NUM(tm.tms_utime, 1500); NUM(clock(), 1520);
	NUM(pipe(p), 0); NUM(write(p[1], "pip", 3), 3); NUM(read(p[0], b, 10), 3); close(p[0]); close(p[1]);
	pid = fork(); if (pid == 0) { execve("/BIN/ZESH.ZEX", av, ev); _exit(127); } wait(&st); NUM(WEXITSTATUS(st), 12);
	OK((f = popen("some command", "r")) != NULL);
	if (f) { OK(fgets(b, 100, f) != NULL); STR(b, "ran <some command>\n"); NUM(WEXITSTATUS(pclose(f)), 5); }
	NUM(system(NULL), 0);
	DONE();
}
