/* ret - convert a kernel result to the libc convention */
#include <errno.h>
#include "syscall.h"

int __err(int err)
{
	errno = err;
	return -1;
}

int __ret(int ret)
{
	return ret < 0 ? __err(-ret) : ret;
}
