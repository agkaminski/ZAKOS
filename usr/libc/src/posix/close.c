#include <errno.h>
#include <unistd.h>
#include "../sys/syscall.h"

int close(int fd)
{
	if (BAD_FD(fd))
		return __err(EBADF);

	return __ret(__sys_close(fd));
}
