#include <errno.h>
#include <unistd.h>
#include "../sys/syscall.h"

int dup(int fd)
{
	if (BAD_FD(fd))
		return __err(EBADF);

	/* A negative newfd asks the kernel for the first free one */
	return __ret(__sys_dup2(fd, -1));
}
