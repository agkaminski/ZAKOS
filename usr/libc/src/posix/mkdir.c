#include <sys/stat.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

int mkdir(const char *path, mode_t mode)
{
	PATH_BUF(buf);

	path = PATH_IN(path, buf);
	if (path == NULL)
		return -1;

	return __ret(__sys_mkdir(path, __mode2attr(S_IFDIR | (mode & 0777))));
}
