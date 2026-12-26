/*
 * (c) copyright 1987 by the Vrije Universiteit, Amsterdam, The Netherlands.
 * See the copyright notice in the ACK home directory, in the file "Copyright".
 */

#include <stdlib.h>
#include <locale.h>
#include <limits.h>

size_t
wcstombs(char *s, const wchar_t *pwcs, size_t n)
{
	size_t i;

	for (i = 0; i < n; i++) {
		if (pwcs[i] > 0xFF) return (size_t) -1;
		if (!(s[i] = pwcs[i]))
			break;
	}
	return i;
}
