#include <sys/times.h>
#include "../sys/syscall.h"

clock_t times(struct tms *buffer)
{
	struct tms tms;
	long ret = __sys_times((long *)&tms);

	if (ret < 0)
		return __err(-(int)ret);

	*buffer = tms;
	return ret;
}
