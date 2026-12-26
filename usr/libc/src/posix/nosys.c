/* POSIX functions that need a feature the kernel does not have, and for which
 * no system call has been designed yet. */
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../sys/syscall.h"

int pause(void)
{
	return __err(ENOSYS);
}

int sigsuspend(const sigset_t *sigmask)
{
	(void)sigmask;
	return __err(ENOSYS);
}

pid_t getpgrp(void)
{
	return __err(ENOSYS);
}

pid_t setsid(void)
{
	return __err(ENOSYS);
}

int chown(const char *path, uid_t owner, gid_t group)
{
	(void)path;
	(void)owner;
	(void)group;
	return __err(ENOSYS);
}

int mkfifo(const char *path, mode_t mode)
{
	(void)path;
	(void)mode;
	return __err(ENOSYS);
}
