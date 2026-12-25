/* The <limits.h> header.  The sizes of the language types come from SDCC, only
 * the POSIX part is defined here.
 */
#ifndef _LIMITS_H
#define _LIMITS_H

#ifdef __SDCC_CHAR_UNSIGNED
#define CHAR_MIN	0
#define CHAR_MAX	UCHAR_MAX
#else
#define CHAR_MIN	SCHAR_MIN
#define CHAR_MAX	SCHAR_MAX
#endif

#define CHAR_BIT	8
#define SCHAR_MIN	(-128)
#define SCHAR_MAX	127
#define UCHAR_MAX	255
#define MB_LEN_MAX	1

#define SHRT_MIN	(-32767-1)
#define SHRT_MAX	32767
#define USHRT_MAX	0xFFFFu
#define INT_MIN		(-32767-1)
#define INT_MAX		32767
#define UINT_MAX	0xFFFFu
#define LONG_MIN	(-2147483647L-1)
#define LONG_MAX	2147483647L
#define ULONG_MAX	0xFFFFFFFFuL
#define LLONG_MIN	(-9223372036854775807LL-1)
#define LLONG_MAX	9223372036854775807LL
#define ULLONG_MAX	0xFFFFFFFFFFFFFFFFuLL

/* Minimum sizes required by POSIX.1 */
#define _POSIX_ARG_MAX    4096
#define _POSIX_CHILD_MAX     6
#define _POSIX_LINK_MAX      8
#define _POSIX_MAX_CANON   255
#define _POSIX_MAX_INPUT   255
#define _POSIX_NAME_MAX     14
#define _POSIX_NGROUPS_MAX   0
#define _POSIX_OPEN_MAX     16
#define _POSIX_PATH_MAX    255
#define _POSIX_PIPE_BUF    512
#define _POSIX_STREAM_MAX    8
#define _POSIX_TZNAME_MAX    3
#define _POSIX_SSIZE_MAX 32767

/* Values implemented by ZAKOS */
#define ARG_MAX		1024	/* argv strings and pointers in execv() */
#define NAME_MAX	31	/* __FS_NAME_LENGTH_MAX - 1 */
#define PATH_MAX	256	/* path name, including the final '\0' */
#define OPEN_MAX	16	/* kernel file descriptor table */
#define STREAM_MAX	16	/* the same as FOPEN_MAX */
#define TZNAME_MAX	10
#define NGROUPS_MAX	0
#define LINK_MAX	1	/* no hard links */
#define PIPE_BUF	512
#define SSIZE_MAX	32767

#endif /* _LIMITS_H */
