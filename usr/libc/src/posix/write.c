#include <string.h>
#include <unistd.h>
#include <errno.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

ssize_t write(int fd, const void *buf, size_t n)
{
#if STACK_ARGS
	char tmp[BOUNCE_SIZE];
	const char *p = buf;
	int done = 0;
#endif

	if (BAD_FD(fd))
		return __err(EBADF);

	if (n > SSIZE_MAX)
		n = SSIZE_MAX;

#if STACK_ARGS
	if (!ON_STACK(buf)) {
		do {
			int chunk = n > sizeof(tmp) ? sizeof(tmp) : n;
			int ret;

			memcpy(tmp, p, chunk);
			ret = __sys_write(fd, tmp, chunk);

			if (ret < 0)
				return done ? done : __ret(ret);

			p += ret;
			done += ret;
			n -= ret;

			if (ret != chunk)
				break;
		} while (n);

		return done;
	}
#endif

	return __ret(__sys_write(fd, buf, n));
}
