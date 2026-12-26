/*	execvp() - execute with PATH search and prepared arguments
 *							Author: Kees J. Bot
 *								21 Jan 1994
 */

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

/* Used when there is no $PATH */
#define DEFAULT_PATH "/BIN"

int execvp(const char *file, char * const *argv)
/* Execute the file with a path search on $PATH, just like the shell.  The
 * search continues on the errors ENOENT (not there), and EACCES (file not
 * executable or leading directories protected.)
 * No shell is started for scripts.
 */
{
	const char *path;		/* $PATH */
	char *full;			/* Full name to try. */
	char *f;
	size_t full_size;
	int err= ENOENT;		/* Error return on failure. */

	if (strchr(file, '/') != NULL)
		path= "";
	else if ((path= getenv("PATH")) == NULL)
		path= DEFAULT_PATH;

	/* Compute the maximum length the full name may have. */
	full_size= strlen(path) + 1 + strlen(file) + 1;

	/* Claim space. */
	if ((full= malloc(full_size)) == NULL) {
		errno= E2BIG;
		return -1;
	}

	/* For each directory in the path... */
	do {
		f= full;
		while (*path != 0 && *path != ':') *f++= *path++;

		if (f > full) *f++= '/';

		strcpy(f, file);

		(void) execv(full, argv);

		/* Prefer more interesting errno values then "not there". */
		if (errno != ENOENT) err= errno;

		/* Continue only on some errors. */
		if (err != ENOENT && err != EACCES) break;
	} while (*path++ != 0);

	free(full);
	errno= err;
	return -1;
}
