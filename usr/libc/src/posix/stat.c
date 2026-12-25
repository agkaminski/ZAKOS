#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

static int dentry2stat(int ret, const struct __dentry *d, struct stat *st)
{
	mode_t mode;

	if (ret < 0)
		return __ret(ret);

	memset(st, 0, sizeof(*st));

	if (d->attr & KS_IFREG)		mode = S_IFREG;
	else if (d->attr & KS_IFDIR)	mode = S_IFDIR;
	else if (d->attr & KS_IFCHR)	mode = S_IFCHR;
	else if (d->attr & KS_IFBLK)	mode = S_IFBLK;
	else				mode = S_IFIFO;

	if (d->attr & KS_IR) mode |= S_IRUSR | S_IRGRP | S_IROTH;
	if (d->attr & KS_IW) mode |= S_IWUSR | S_IWGRP | S_IWOTH;
	if (d->attr & KS_IX) mode |= S_IXUSR | S_IXGRP | S_IXOTH;

	st->st_mode = mode;
	st->st_nlink = 1;
	st->st_size = d->size;
	st->st_atime = d->atime;
	st->st_mtime = d->mtime;
	st->st_ctime = d->ctime;

	return 0;
}

int stat(const char *path, struct stat *st)
{
	struct __dentry d;
	PATH_BUF(buf);

	path = PATH_IN(path, buf);
	if (path == NULL)
		return -1;

	return dentry2stat(__sys_stat(path, &d), &d, st);
}

int fstat(int fd, struct stat *st)
{
	struct __dentry d;

	if (BAD_FD(fd))
		return __err(EBADF);

	return dentry2stat(__sys_fstat(fd, &d), &d, st);
}
