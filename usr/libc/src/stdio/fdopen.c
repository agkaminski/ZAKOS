/*
 * fdopen.c - associate a stream with a file descriptor
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include "loc_incl.h"

FILE *
fdopen(int fd, const char *mode)
{
	int i, flags, rwflags;
	FILE *stream;

	if (fd < 0) return (FILE *)NULL;

	if (!(flags = __openmode(mode, &rwflags))) return (FILE *)NULL;

	for (i = 0; __iotab[i] != 0; i++)
		if (i >= FOPEN_MAX-1) {
			errno = EMFILE;
			return (FILE *)NULL;
		}

	if ((stream = (FILE *) malloc(sizeof(FILE))) == NULL)
		return (FILE *)NULL;

	stream->_count = 0;
	stream->_fd = fd;
	stream->_flags = flags;
	stream->_buf = NULL;
	__iotab[i] = stream;
	return stream;
}
