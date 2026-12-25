/*
 * tmpfile.c - create and open a temporary file
 */

#include <stdio.h>
#include <unistd.h>

FILE *
tmpfile(void) {
	char name[L_tmpnam];
	FILE *file;

	if (!tmpnam(name)) return (FILE *)NULL;

	file = fopen(name, "wb+");
	if (!file) return (FILE *)NULL;

	/* UNIX removes the file here, it disappears when it is closed. The
	 * ZAKOS kernel does not remove an open file (EBUSY), so then it stays.
	 */
	(void) unlink(name);
	return file;
}
