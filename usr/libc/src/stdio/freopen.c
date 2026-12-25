/*
 * freopen.c - open a file and associate a stream with it
 */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "loc_incl.h"

#define PMODE		0666

FILE *
freopen(const char *name, const char *mode, FILE *stream)
{
	int i;
	int fd = -1, flags, rwflags;

	(void) fflush(stream);				/* ignore errors */
	(void) close(fileno(stream));

	flags = __openmode(mode, &rwflags);
	if (flags) fd = open(name, rwflags, PMODE);

	if (fd < 0) {
		for( i = 0; i < FOPEN_MAX; i++) {
			if (stream == __iotab[i]) {
				__iotab[i] = 0;
				break;
			}
		}
		if (io_testflag(stream, _IOMYBUF)) free((void *)stream->_buf);
		if (stream != stdin && stream != stdout && stream != stderr)
			free((void *)stream);
		return (FILE *)NULL;
	}

	/* Give the buffer back. The new file gets its own one, and the
	 * buffering mode that fits it.
	 */
	if (io_testflag(stream, _IOMYBUF)) free((void *)stream->_buf);
	stream->_buf = NULL;
	stream->_ptr = NULL;
	stream->_count = 0;
	stream->_fd = fd;
	stream->_flags = flags;
	return stream;
}
