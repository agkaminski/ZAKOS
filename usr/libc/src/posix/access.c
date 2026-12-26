#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int access(const char *path, int amode)
{
	struct stat st;

	if (stat(path, &st) < 0) {
		int fd;

		if (errno != ENOSYS)
			return -1;

		/* No stat() in the kernel yet: see if it opens at least */
		fd = open(path, O_RDONLY);
		if (fd < 0)
			return -1;
		return close(fd);
	}

	/* amode has the same bits as the permissions of "others" */
	if ((st.st_mode & amode) != amode) {
		errno = EACCES;
		return -1;
	}

	return 0;
}
