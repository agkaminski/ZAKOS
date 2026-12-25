#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../sys/syscall.h"

DIR *opendir(const char *name)
{
	struct __dentry d;
	DIR *dp;
	int fd, ret;

	fd = open(name, O_RDONLY);
	if (fd < 0)
		return NULL;

	/* open() takes regular files too, but the kernel refuses to list them */
	ret = __sys_readdir(fd, &d, 0);
	if (ret == -EINVAL || ret == -ENOTDIR) {
		close(fd);
		errno = ENOTDIR;
		return NULL;
	}

	dp = malloc(sizeof(*dp));
	if (dp == NULL) {
		close(fd);
		errno = ENOMEM;
		return NULL;
	}

	dp->_fd = fd;
	dp->_idx = 0;
	return dp;
}

struct dirent *readdir(DIR *dp)
{
	struct __dentry d;
	int ret;

	/* -EAGAIN is a removed entry, take the next one */
	do {
		ret = __sys_readdir(dp->_fd, &d, dp->_idx);
		if (ret == 0 || ret == -EAGAIN)
			dp->_idx++;
	} while (ret == -EAGAIN);

	if (ret < 0) {
		if (ret != -ENOENT)	/* the end of the directory */
			errno = -ret;
		return NULL;
	}

	dp->_ent.d_ino = dp->_idx;
	d.name[sizeof(d.name) - 1] = '\0';
	strcpy(dp->_ent.d_name, d.name);
	return &dp->_ent;
}

int closedir(DIR *dp)
{
	int fd = dp->_fd;

	free(dp);
	return close(fd);
}

void rewinddir(DIR *dp)
{
	dp->_idx = 0;
}

void seekdir(DIR *dp, long loc)
{
	dp->_idx = loc;
}

long telldir(DIR *dp)
{
	return dp->_idx;
}
