#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include "../sys/syscall.h"

int fcntl(int fd, int cmd, ...)
{
	va_list ap;
	int arg;

	if (BAD_FD(fd))
		return __err(EBADF);

	/* Record locks take a pointer, nobody needs them yet */
	if (cmd >= F_GETLK)
		return __err(EINVAL);

	va_start(ap, cmd);
	arg = va_arg(ap, int);
	va_end(ap);

	return __ret(__sys_fcntl(fd, cmd, arg));
}
