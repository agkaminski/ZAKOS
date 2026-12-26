#include <utime.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

int utime(const char *path, const struct utimbuf *times)
{
	PATH_BUF(buf);
	int64_t t[2];

	path = PATH_IN(path, buf);
	if (path == NULL)
		return -1;

	if (times != NULL) {
		t[0] = times->actime;
		t[1] = times->modtime;
	}

	return __ret(__sys_utime(path, times != NULL ? t : NULL));
}
