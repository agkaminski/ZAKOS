/*
 * fgetc - get an unsigned character and return it as an int
 */

#include <stdio.h>
#include "loc_incl.h"

int
fgetc(FILE *stream)
{
	if (--stream->_count >= 0) return *stream->_ptr++;
	return __fillbuf(stream);
}

/* The header defines these as macros */

int
(getc)(FILE *stream)
{
	return fgetc(stream);
}

int
(getchar)(void)
{
	return fgetc(stdin);
}
