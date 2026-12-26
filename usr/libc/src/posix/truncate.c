#include <unistd.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

int truncate(const char *path, off_t size)
{
	PATH_BUF(buf);

	path = PATH_IN(path, buf);
	if (path == NULL)
		return -1;

	return __ret(__sys_truncate(path, size));
}
