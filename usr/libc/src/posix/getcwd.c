#include <errno.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include "../sys/syscall.h"

char *getcwd(char *buf, size_t size)
{
	char tmp[PATH_MAX];
	int ret = size ? __sys_getcwd(tmp, sizeof(tmp)) : -EINVAL;

	if (ret >= 0 && strlen(tmp) >= size)
		ret = -ERANGE;

	if (ret < 0) {
		errno = -ret;
		return NULL;
	}

	return strcpy(buf, tmp);
}
