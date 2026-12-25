/*
 * tmpnam.c - create a unique filename
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *
tmpnam(char *s) {
	static char name_buffer[L_tmpnam];

	if (!s) s = name_buffer;

	/* mktemp() finds a name that is not used */
	return *mktemp(strcpy(s, P_tmpdir "/TMPXXXXX")) ? s : (char *)NULL;
}
