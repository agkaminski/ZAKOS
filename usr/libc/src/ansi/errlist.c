/*
 * (c) copyright 1987 by the Vrije Universiteit, Amsterdam, The Netherlands.
 * See the copyright notice in the ACK home directory, in the file "Copyright".
 */

#include <errno.h>

const char * const _sys_errlist[] = {
	"Error 0",
	"Operation not permitted",	/* EPERM */
	"No such file or directory",	/* ENOENT */
	"No such process",	/* ESRCH */
	"Interrupted system call",	/* EINTR */
	"I/O error",	/* EIO */
	"Exec format error",	/* ENOEXEC */
	"Bad file descriptor",	/* EBADF */
	"No children",	/* ECHILD */
	"Resource temporarily unavailable",	/* EAGAIN */
	"Not enough memory",	/* ENOMEM */
	"Block device required",	/* ENOTBLK */
	"Resource busy",	/* EBUSY */
	"File exists",	/* EEXIST */
	"Not a directory",	/* ENOTDIR */
	"Is a directory",	/* EISDIR */
	"Invalid argument",	/* EINVAL */
	"File table overflow",	/* ENFILE */
	"Too many open files",	/* EMFILE */
	"Not a typewriter",	/* ENOTTY */
	"File too large",	/* EFBIG */
	"No space left on device",	/* ENOSPC */
	"Illegal seek",	/* ESPIPE */
	"Broken pipe",	/* EPIPE */
	"Function not implemented",	/* ENOSYS */
	"File name too long",	/* ENAMETOOLONG */
	"Timer expired",	/* ETIME */
	"Arg list too long",	/* E2BIG */
	"Permission denied",	/* EACCES */
	"Bad address",	/* EFAULT */
	"Resource deadlock avoided",	/* EDEADLK */
	"Too many links",	/* EMLINK */
	"No such device",	/* ENODEV */
	"Math argument",	/* EDOM */
	"Result too large",	/* ERANGE */
	"No locks available",	/* ENOLCK */
	"Directory not empty",	/* ENOTEMPTY */
	"No such device or address",	/* ENXIO */
	"Read-only file system",	/* EROFS */
	"Cross-device link",	/* EXDEV */
};

const int _sys_nerr = sizeof(_sys_errlist) / sizeof(_sys_errlist[0]);
