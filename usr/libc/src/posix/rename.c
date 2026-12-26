#include <stdio.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

int rename(const char *old, const char *new)
{
	PATH_BUF(buf_old);
	PATH_BUF(buf_new);

	old = PATH_IN(old, buf_old);
	new = PATH_IN(new, buf_new);
	if (old == NULL || new == NULL)
		return -1;

	return __ret(__sys_rename(old, new));
}
