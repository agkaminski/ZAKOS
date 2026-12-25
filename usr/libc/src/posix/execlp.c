/*	execlp() - execute with PATH search		Author: Kees J. Bot
 *								22 Jan 1994
 */
#include <unistd.h>

int execlp(const char *file, const char *arg1, ...)
/* execlp("ZESH.ZEX", "ZESH", "example", (char *) 0); */
{
	return execvp(file, (char * const *) &arg1);
}
