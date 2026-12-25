#include <unistd.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

int unlink(const char *path)
{
	PATH_BUF(buf);

	path = PATH_IN(path, buf);
	if (path == NULL)
		return -1;

	return __ret(__sys_remove(path));
}
