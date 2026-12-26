/* There is one user and one group, the super user */
#include <errno.h>
#include <unistd.h>

uid_t getuid(void)
{
	return 0;
}

uid_t geteuid(void)
{
	return 0;
}

gid_t getgid(void)
{
	return 0;
}

gid_t getegid(void)
{
	return 0;
}

int setuid(uid_t uid)
{
	if (uid == 0)
		return 0;

	errno = EINVAL;
	return -1;
}

int setgid(gid_t gid)
{
	return setuid(gid);
}
