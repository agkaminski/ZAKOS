/*
 * (c) copyright 1987 by the Vrije Universiteit, Amsterdam, The Netherlands.
 * See the copyright notice in the ACK home directory, in the file "Copyright".
 */

#include <errno.h>
#include <stdlib.h>

/* The ZAKOS shell cannot run a command given as an argument ("-c") yet, so
 * there is no command processor to use.  popen() has the same problem.
 */
int
system(const char *str)
{
	if (!str) return 0;		/* just testing for a shell */

	errno = ENOSYS;
	return -1;
}
