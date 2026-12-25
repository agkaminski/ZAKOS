/*	execl() - execute				Author: Kees J. Bot
 *								21 Jan 1994
 */
#include <unistd.h>

int execl(const char *path, const char *arg1, ...)
/* execl("/BIN/ZESH.ZEX", "ZESH", "example", (char *) 0); */
{
	/* The arguments are pushed from right to left, which makes a perfect
	 * argument array.
	 */
	return execve(path, (char * const *) &arg1, environ);
}
