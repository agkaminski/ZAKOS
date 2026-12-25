#include <unistd.h>
#include "../sys/syscall.h"

int pipe(int fildes[2])
{
	int fd[2];
	int ret = __sys_pipe(fd);

	if (ret < 0)
		return __ret(ret);

	fildes[0] = fd[0];
	fildes[1] = fd[1];
	return 0;
}
