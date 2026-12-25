#include <errno.h>
#include <unistd.h>
#include "../sys/syscall.h"

int dup2(int fd, int fd2)
{
	if (BAD_FD(fd) || BAD_FD(fd2))
		return __err(EBADF);

	return __ret(__sys_dup2(fd, fd2));
}
