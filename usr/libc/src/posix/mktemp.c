/* mktemp - make a name for a temporary file
 * mkstemp - make a temporary file */
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Replaces the trailing XXXXXX with a number and checks that there is no such
 * file. MINIX used the pid here, but the kernel cannot tell it.
 */
char *mktemp(char *template)
{
	static unsigned int count;
	unsigned int tries, n;
	char *end = template + strlen(template);
	char *start = end;
	char *p;
	int fd;

	while (start > template && start[-1] == 'X')
		start--;

	for (tries = 0; tries < 1000; tries++) {
		n = count++;
		for (p = end; p > start; n /= 10)
			*--p = '0' + n % 10;

		fd = open(template, O_RDONLY);
		if (fd < 0)
			return template;
		close(fd);
	}

	errno = EEXIST;
	*template = '\0';
	return template;
}

int mkstemp(char *template)
{
	mktemp(template);
	if (*template == '\0')
		return -1;

	/* The kernel has no O_EXCL, this is not atomic */
	return open(template, O_RDWR | O_CREAT, 0600);
}
