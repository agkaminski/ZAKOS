/*
 * interactive.c - find out if a stream should be handled like a terminal
 */

#include <errno.h>
#include <termios.h>
#include <sys/ioctl.h>
#include "../sys/syscall.h"
#include "loc_incl.h"

int
__interactive(int fd)
{
	struct termios t;
	int ret = __sys_ioctl(fd, TCGETS, &t);

	/* As long as the kernel cannot tell, assume that the standard streams
	 * are connected to a terminal.
	 */
	return ret >= 0 || (ret == -ENOSYS && fd <= 2);
}
