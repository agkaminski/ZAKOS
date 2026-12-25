/*
 * fseek.c - perform an fseek
 */

#include <stdio.h>
#include <unistd.h>
#include "loc_incl.h"

int
fseek(FILE *stream, long int offset, int whence)
{
	int adjust = 0;

	if (io_testflag(stream, _IOREADING)) {
		if (whence == SEEK_CUR && stream->_count > 0)
			adjust = stream->_count;
	} else if (io_testflag(stream,_IOWRITING)) {
		if (fflush(stream)) return -1;
	} else	/* neither reading nor writing. The buffer must be empty */
		/* EMPTY */ ;

	/* If it fails, the stream stays as it was */
	if (lseek(fileno(stream), offset - adjust, whence) == -1) return -1;

	/* Clear both the end of file and error flags */
	stream->_flags &= ~(_IOEOF | _IOERR);
	stream->_count = 0;
	if (io_testflag(stream, _IOREAD) && io_testflag(stream, _IOWRITE))
		stream->_flags &= ~(_IOREADING | _IOWRITING);

	stream->_ptr = stream->_buf;
	return 0;
}
