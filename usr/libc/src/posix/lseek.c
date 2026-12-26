#include <errno.h>
#include <unistd.h>
#include "../sys/syscall.h"

off_t lseek(int fd, off_t offset, int whence)
{
	long ret;

	if (BAD_FD(fd))
		return __err(EBADF);

	ret = __sys_lseek(fd, offset, whence);
	return ret < 0 ? __err(-(int)ret) : ret;
}
