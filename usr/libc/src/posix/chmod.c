#include <sys/stat.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

int chmod(const char *path, mode_t mode)
{
	PATH_BUF(buf);

	path = PATH_IN(path, buf);
	if (path == NULL)
		return -1;

	return __ret(__sys_chmod(path, __mode2attr(mode & 0777)));
}
