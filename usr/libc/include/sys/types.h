/* The <sys/types.h> header contains important data type definitions. */
#ifndef _TYPES_H
#define _TYPES_H

#include <stddef.h>

typedef int ssize_t;

/* These have to match the kernel (usr/zlibc/include/bits). */
typedef long long time_t;	/* time in sec since 1 Jan 1970 0000 GMT */
typedef long off_t;		/* offset within a file */
typedef int pid_t;		/* process id (must be signed) */

typedef long clock_t;		/* unit for system accounting, ms */
typedef unsigned long sigset_t;	/* set of signals */
typedef int dev_t;		/* holds (major|minor) device pair */
typedef unsigned int ino_t;	/* i-node number */
typedef unsigned int mode_t;	/* file type and permissions bits */
typedef int nlink_t;		/* number of links to a file */
typedef int uid_t;		/* user id */
typedef int gid_t;		/* group id */

#endif /* _TYPES_H */
