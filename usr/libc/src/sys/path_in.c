/* path_in - copy a path to the stack for the kernel */
#include <errno.h>
#include <string.h>
#include "bounce.h"

#if STACK_ARGS
const char *__path_in(const char *path, char *buf)
{
	if (ON_STACK(path))
		return path;

	if (strlen(path) >= PATH_MAX) {
		errno = ENAMETOOLONG;
		return NULL;
	}

	return strcpy(buf, path);
}
#endif
