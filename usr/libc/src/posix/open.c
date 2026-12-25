#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <sys/stat.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

int open(const char *path, int flags, ...)
{
	PATH_BUF(buf);
	uint8_t attr = 0;

	/* The kernel would silently ignore these */
	if (flags & ~0x7F)
		return __err(EINVAL);

	path = PATH_IN(path, buf);
	if (path == NULL)
		return -1;

	if (flags & O_CREAT) {
		va_list ap;

		va_start(ap, flags);
		attr = __mode2attr(S_IFREG | (va_arg(ap, mode_t) & 0777));
		va_end(ap);
	}

	return __ret(__sys_open(path, flags, attr));
}
