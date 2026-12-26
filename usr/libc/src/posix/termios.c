#include <errno.h>
#include <stddef.h>
#include <termios.h>
#include <sys/ioctl.h>

int tcgetattr(int fd, struct termios *termios_p)
{
	return ioctl(fd, TCGETS, termios_p);
}

int tcsetattr(int fd, int actions, const struct termios *termios_p)
{
	unsigned int request;

	switch (actions) {
	case TCSANOW:	request = TCSETS; break;
	case TCSADRAIN:	request = TCSETSW; break;
	case TCSAFLUSH:	request = TCSETSF; break;
	default:
		errno = EINVAL;
		return -1;
	}

	return ioctl(fd, request, (void *)termios_p);
}

int tcsendbreak(int fd, int duration)
{
	return ioctl(fd, TCSBRK, &duration);
}

int tcdrain(int fd)
{
	return ioctl(fd, TCDRAIN, NULL);
}

int tcflush(int fd, int queue_selector)
{
	return ioctl(fd, TCFLSH, &queue_selector);
}

int tcflow(int fd, int action)
{
	return ioctl(fd, TCFLOW, &action);
}
