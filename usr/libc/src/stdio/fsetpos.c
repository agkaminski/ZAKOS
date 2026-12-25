/*
 * fsetpos.c - set the position in the file
 */

#include <stdio.h>

int
fsetpos(FILE *stream, const fpos_t *pos)
{
	return fseek(stream, *pos, SEEK_SET);
}
