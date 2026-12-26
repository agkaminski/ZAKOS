/*
 * openmode.c - decode the mode of fopen(), freopen() and fdopen()
 */

#include <fcntl.h>
#include <stdio.h>
#include "loc_incl.h"

int
__openmode(const char *mode, int *oflags)
{
	int flags, rwflags;

	switch(*mode++) {
	case 'r':
		flags = _IOREAD | _IOREADING;
		rwflags = O_RDONLY;
		break;
	case 'w':
		flags = _IOWRITE | _IOWRITING;
		rwflags = O_WRONLY | O_CREAT | O_TRUNC;
		break;
	case 'a':
		flags = _IOWRITE | _IOWRITING | _IOAPPEND;
		rwflags = O_WRONLY | O_CREAT | O_APPEND;
		break;
	default:
		return 0;
	}

	/* "b" has no meaning, other characters are ignored */
	for (; *mode; mode++) {
		if (*mode == '+') {
			rwflags = (rwflags & ~O_ACCMODE) | O_RDWR;
			flags |= _IOREAD | _IOWRITE;
			flags &= ~(_IOREADING | _IOWRITING);
		}
	}

	*oflags = rwflags;
	return flags;
}
