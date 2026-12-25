/* mode2attr - UNIX mode bits to kernel file attributes. There is only one set
 * of permissions, the one of the owner is used. */
#include <sys/stat.h>
#include "syscall.h"

uint8_t __mode2attr(mode_t mode)
{
	uint8_t attr = 0;

	switch (mode & S_IFMT) {
	case S_IFREG:	attr = KS_IFREG; break;
	case S_IFDIR:	attr = KS_IFDIR; break;
	case S_IFCHR:	attr = KS_IFCHR; break;
	case S_IFBLK:	attr = KS_IFBLK; break;
	case S_IFIFO:	attr = KS_IFIFO; break;
	}

	if (mode & S_IRUSR) attr |= KS_IR;
	if (mode & S_IWUSR) attr |= KS_IW;
	if (mode & S_IXUSR) attr |= KS_IX;

	return attr;
}
