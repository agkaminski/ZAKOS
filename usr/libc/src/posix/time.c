#include <time.h>
#include "../sys/syscall.h"

time_t time(time_t *timeptr)
{
	int64_t now;
	int ret = __sys_time(&now);

	if (ret < 0)
		now = __ret(ret);

	if (timeptr != NULL)
		*timeptr = now;

	return now;
}
