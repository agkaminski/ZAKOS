/*	execle() - execute with a specific environment	Author: Kees J. Bot
 *								21 Jan 1994
 */
#include <unistd.h>

int execle(const char *path, const char *arg1, ...)
/* execle("/BIN/ZESH.ZEX", "ZESH", "example", (char *) 0, envp); */
{
	const char * const *envp = &arg1;

	/* Find the end of the argument array, envp is after it. */
	while (*envp++ != NULL) {}

	return execve(path, (char * const *) &arg1, *(char * const * const *) envp);
}
