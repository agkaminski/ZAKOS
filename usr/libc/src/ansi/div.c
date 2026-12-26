/*
 * (c) copyright 1987 by the Vrije Universiteit, Amsterdam, The Netherlands.
 * See the copyright notice in the ACK home directory, in the file "Copyright".
 */

#include <stdlib.h>

div_t
div(int numer, int denom)
{
	div_t r;

	/* SDCC truncates toward zero, as the standard wants it here */
	r.quot = numer / denom;
	r.rem = numer % denom;
	return r;
}
