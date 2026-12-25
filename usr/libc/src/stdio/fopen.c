/*
 * fopen.c - open a stream
 */

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include "loc_incl.h"

#define PMODE		0666

FILE *
fopen(const char *name, const char *mode)
{
	FILE *stream;
	int fd, rwflags;

	if (!__openmode(mode, &rwflags)) return (FILE *)NULL;

	fd = open(name, rwflags, PMODE);
	if (fd < 0) return (FILE *)NULL;

	stream = fdopen(fd, mode);
	if (!stream) close(fd);
	return stream;
}
