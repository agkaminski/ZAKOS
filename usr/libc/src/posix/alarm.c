#include <unistd.h>
#include "../sys/syscall.h"

unsigned int alarm(unsigned int seconds)
{
	int ret = __sys_alarm(seconds);

	if (ret < 0) {
		__ret(ret);
		return 0;
	}

	return ret;
}
