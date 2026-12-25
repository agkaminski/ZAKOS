#include <errno.h>
#include <limits.h>
#include <termios.h>
#include <unistd.h>

long fpathconf(int fd, int name)
{
	(void)fd;

	switch (name) {
	case _PC_LINK_MAX:	return LINK_MAX;
	case _PC_NAME_MAX:	return NAME_MAX;
	case _PC_PATH_MAX:	return PATH_MAX;
	case _PC_PIPE_BUF:	return PIPE_BUF;
	case _PC_NO_TRUNC:	return _POSIX_NO_TRUNC;
	case _PC_VDISABLE:	return _POSIX_VDISABLE;
	case _PC_CHOWN_RESTRICTED: return _POSIX_CHOWN_RESTRICTED;
	case _PC_MAX_CANON:	/* no limit */
	case _PC_MAX_INPUT:
		return -1;
	}

	errno = EINVAL;
	return -1;
}

long pathconf(const char *path, int name)
{
	(void)path;
	return fpathconf(-1, name);
}
