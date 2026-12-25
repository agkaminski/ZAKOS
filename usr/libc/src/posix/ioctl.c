#include <errno.h>
#include <string.h>
#include <sys/ioctl.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

int ioctl(int fd, unsigned int request, void *data)
{
#if STACK_ARGS
	char buf[64];
	size_t size = _IOC_SIZE(request);
	int ret;
#endif

	if (BAD_FD(fd))
		return __err(EBADF);

#if STACK_ARGS
	if (size && !ON_STACK(data)) {
		if (request & _IOC_OUT)
			memcpy(buf, data, size);

		ret = __sys_ioctl(fd, request, buf);

		if (ret >= 0 && (request & _IOC_IN))
			memcpy(data, buf, size);

		return __ret(ret);
	}
#endif

	return __ret(__sys_ioctl(fd, request, data));
}
