/*
 * fflush.c - flush stream(s)
 */

#include <errno.h>
#include <stdio.h>
#include <unistd.h>
#include "loc_incl.h"

int
fflush(FILE *stream)
{
	int count, i, retval = 0;

	if (!stream) {
	    for(i= 0; i < FOPEN_MAX; i++)
		if (__iotab[i] && fflush(__iotab[i]))
			retval = EOF;
	    return retval;
	}

	if (!stream->_buf
	    || (!io_testflag(stream, _IOREADING)
		&& !io_testflag(stream, _IOWRITING)))
		return 0;
	if (io_testflag(stream, _IOREADING)) {
		int adjust = 0;
		int err = errno;

		if (stream->_count > 0)
			adjust = -stream->_count;
		if (lseek(fileno(stream), (off_t) adjust, SEEK_CUR) == -1) {
			/* Not seekable: keep what has been read ahead.  It is
			 * an error only when a write is going to follow.
			 */
			if (io_testflag(stream, _IOWRITE)) return EOF;
			errno = err;
			return 0;
		}
		stream->_count = 0;
		if (io_testflag(stream, _IOWRITE))
			stream->_flags &= ~(_IOREADING | _IOWRITING);
		stream->_ptr = stream->_buf;
		return 0;
	} else if (io_testflag(stream, _IONBF)) return 0;

	if (io_testflag(stream, _IOREAD))		/* "a" or "+" mode */
		stream->_flags &= ~_IOWRITING;

	count = stream->_ptr - stream->_buf;
	stream->_ptr = stream->_buf;
	stream->_count = 0;

	if ( count <= 0 || __write_all(stream->_fd, (char *)stream->_buf, count) )
		return 0;

	stream->_flags |= _IOERR;
	return EOF;
}

void
__cleanup(void)
{
	int i;

	for(i= 0; i < FOPEN_MAX; i++)
		if (__iotab[i] && io_testflag(__iotab[i], _IOWRITING))
			(void) fflush(__iotab[i]);
}
