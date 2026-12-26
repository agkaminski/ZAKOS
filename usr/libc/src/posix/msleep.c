#include <unistd.h>
#include <errno.h>
#include "../sys/syscall.h"

int msleep(unsigned long mseconds)
{
	int ret = __sys_msleep(mseconds);

	/* This is how the kernel says that the time has passed */
	if (ret == -ETIME)
		return 0;

	return __ret(ret);
}
