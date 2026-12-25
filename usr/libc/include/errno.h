/* The <errno.h> header defines the error numbers.
 *
 * Numbers 1-26 are the ABI of the ZAKOS kernel (kernel/lib/errno.h): a system
 * call returns the negated value.  The remaining ones are only used by the
 * library.  EDOM and ERANGE have to stay 33 and 34, because the SDCC runtime
 * library was compiled with these values.
 */
#ifndef _ERRNO_H
#define _ERRNO_H

extern int errno;		/* place where the error numbers go */

#define EPERM		1	/* operation not permitted */
#define ENOENT		2	/* no such file or directory */
#define ESRCH		3	/* no such process */
#define EINTR		4	/* interrupted function call */
#define EIO		5	/* input/output error */
#define ENOEXEC		6	/* exec format error */
#define EBADF		7	/* bad file descriptor */
#define ECHILD		8	/* no child process */
#define EAGAIN		9	/* resource temporarily unavailable */
#define EWOULDBLOCK	EAGAIN
#define ENOMEM		10	/* not enough space */
#define ENOTBLK		11	/* extension: not a block special file */
#define EBUSY		12	/* resource busy */
#define EEXIST		13	/* file exists */
#define ENOTDIR		14	/* not a directory */
#define EISDIR		15	/* is a directory */
#define EINVAL		16	/* invalid argument */
#define ENFILE		17	/* too many open files in system */
#define EMFILE		18	/* too many open files */
#define ENOTTY		19	/* inappropriate I/O control operation */
#define EFBIG		20	/* file too large */
#define ENOSPC		21	/* no space left on device */
#define ESPIPE		22	/* invalid seek */
#define EPIPE		23	/* broken pipe */
#define ENOSYS		24	/* function not implemented */
#define ENAMETOOLONG	25	/* file name too long */
#define ETIME		26	/* timer expired */

#define E2BIG		27	/* argument list too long */
#define EACCES		28	/* permission denied */
#define EFAULT		29	/* bad address */
#define EDEADLK		30	/* resource deadlock avoided */
#define EMLINK		31	/* too many links */
#define ENODEV		32	/* no such device */
#define EDOM		33	/* domain error (ANSI C) */
#define ERANGE		34	/* result too large (ANSI C) */
#define ENOLCK		35	/* no locks available */
#define ENOTEMPTY	36	/* directory not empty */
#define ENXIO		37	/* no such device or address */
#define EROFS		38	/* read-only file system */
#define EXDEV		39	/* improper link */

#endif /* _ERRNO_H */
