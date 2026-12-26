/*
 * fputs - print a string
 */

#include <stdio.h>

int
fputs(const char *s, FILE *stream)
{
	int i = 0;

	while (*s) 
		if (putc(*s++, stream) == EOF) return EOF;
		else i++;

	return i;
}
