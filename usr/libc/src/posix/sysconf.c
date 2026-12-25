#include <errno.h>
#include <limits.h>
#include <time.h>
#include <unistd.h>

long sysconf(int name)
{
	switch (name) {
	case _SC_ARG_MAX:	return ARG_MAX;
	case _SC_CLK_TCK:	return CLOCKS_PER_SEC;
	case _SC_NGROUPS_MAX:	return NGROUPS_MAX;
	case _SC_OPEN_MAX:	return OPEN_MAX;
	case _SC_VERSION:	return _POSIX_VERSION;
	case _SC_STREAM_MAX:	return STREAM_MAX;
	case _SC_TZNAME_MAX:	return TZNAME_MAX;
	case _SC_CHILD_MAX:	/* no limit */
	case _SC_JOB_CONTROL:	/* not supported */
	case _SC_SAVED_IDS:
		return -1;
	}

	errno = EINVAL;
	return -1;
}
