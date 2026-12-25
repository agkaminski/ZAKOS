/*
 * fputc.c - print an unsigned character
 */

#include <stdio.h>
#include "loc_incl.h"

int
fputc(int c, FILE *stream)
{
	/* While reading, _count is what is left to read */
	if (!io_testflag(stream, _IOWRITE) ||
	    (io_testflag(stream, _IOREADING) && !feof(stream)))
		return __flushbuf(c, stream);

	if (--stream->_count >= 0) return *stream->_ptr++ = (unsigned char) c;
	return __flushbuf(c, stream);
}

/* The header defines these as macros */

int
(putc)(int c, FILE *stream)
{
	return fputc(c, stream);
}

int
(putchar)(int c)
{
	return fputc(c, stdout);
}
