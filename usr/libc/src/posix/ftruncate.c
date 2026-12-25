#include <errno.h>
#include <unistd.h>
#include "../sys/syscall.h"

int ftruncate(int fd, off_t size)
{
	if (BAD_FD(fd))
		return __err(EBADF);

	return __ret(__sys_ftruncate(fd, size));
}
