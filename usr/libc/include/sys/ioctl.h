/* The <sys/ioctl.h> header.  A request code holds the size of its argument, so
 * that the library knows how much data to carry through the stack:
 *
 *	bit 15 out (user -> kernel), bit 14 in (kernel -> user),
 *	bits 8-13 size, bits 0-7 number
 */
#ifndef _IOCTL_H
#define _IOCTL_H

#define _IOC_IN		0x4000u
#define _IOC_OUT	0x8000u
#define _IOC_SIZE(req)	(((req) >> 8) & 0x3Fu)

#define _IO(nr)		(nr)
#define _IOR(nr, type)	(_IOC_IN | (sizeof(type) << 8) | (nr))
#define _IOW(nr, type)	(_IOC_OUT | (sizeof(type) << 8) | (nr))
#define _IORW(nr, type)	(_IOC_IN | _IOC_OUT | (sizeof(type) << 8) | (nr))

/* Terminal */
#define TCGETS		_IOR(1, struct termios)
#define TCSETS		_IOW(2, struct termios)
#define TCSETSW		_IOW(3, struct termios)
#define TCSETSF		_IOW(4, struct termios)
#define TCDRAIN		_IO(5)
#define TCFLOW		_IOW(6, int)
#define TCFLSH		_IOW(7, int)
#define TCSBRK		_IOW(8, int)

int ioctl(int _fd, unsigned int _request, void *_data);

#endif /* _IOCTL_H */
