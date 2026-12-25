/* Passing memory to the kernel.
 *
 * During a system call only the user stack (0xF000-0xFFFF) stays mapped, so
 * the kernel cannot follow a pointer to .data, .rodata or the heap.  Wrappers
 * therefore carry such data through a buffer on the stack.
 *
 * This is the only place that knows about this convention.  If the kernel gets
 * copy_from_user()/copy_to_user(), build the library with STACK_ARGS=0: all the
 * macros below become no-ops and the buffers disappear.
 */
#ifndef _BOUNCE_H
#define _BOUNCE_H

#include <limits.h>
#include <stddef.h>

#ifndef STACK_ARGS
#define STACK_ARGS 1
#endif

#if STACK_ARGS

#define STACK_BOTTOM	0xF000u
#define ON_STACK(p)	((unsigned int) (p) >= STACK_BOTTOM)

/* The biggest chunk read() and write() pass at once */
#define BOUNCE_SIZE	512

/* Declares a buffer for a path */
#define PATH_BUF(name)	char name[PATH_MAX]

/* Makes path usable by the kernel. NULL and errno if it is too long */
#define PATH_IN(path, buf)	__path_in((path), (buf))
const char *__path_in(const char *path, char *buf);

#else

#define ON_STACK(p)	1
#define PATH_BUF(name)
#define PATH_IN(path, buf)	(path)

#endif

#endif
