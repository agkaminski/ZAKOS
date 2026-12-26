/*
 * (c) copyright 1987 by the Vrije Universiteit, Amsterdam, The Netherlands.
 * See the copyright notice in the ACK home directory, in the file "Copyright".
 */

#include <stdlib.h>

size_t
mbstowcs(wchar_t *pwcs, const char *s, size_t n)
{
	size_t i;

	for (i = 0; i < n; i++)
		if (!(pwcs[i] = (unsigned char) s[i]))
			break;
	return i;
}
