#include <sys/stat.h>

/* The mask cannot be inherited without the help of the kernel, and permissions
 * of the only user are not worth masking. It is remembered, but not used. */

static mode_t mask;

mode_t umask(mode_t cmask)
{
	mode_t old = mask;

	mask = cmask & 0777;
	return old;
}
