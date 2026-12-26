#include <errno.h>
#include <string.h>
#include <unistd.h>
#include "../sys/syscall.h"
#include "../sys/bounce.h"

#if STACK_ARGS
/* The array of pointers goes to *where, the strings after it.  Returns the
 * copy, *where is moved behind it.  NULL if it does not fit. */
static char *const *strings_in(char *const *strs, char **where, size_t *left)
{
	char **copy = (char **)*where;
	char *str;
	size_t len;
	int n = 0, i;

	while (strs[n] != NULL)
		n++;

	if (n >= ARG_MAX / sizeof(char *))
		return NULL;

	len = (n + 1) * sizeof(char *);
	if (len > *left)
		return NULL;

	str = *where + len;
	*left -= len;

	for (i = 0; i < n; i++) {
		len = strlen(strs[i]) + 1;
		if (len > *left)
			return NULL;

		copy[i] = memcpy(str, strs[i], len);
		str += len;
		*left -= len;
	}
	copy[n] = NULL;
	*where = str;

	return copy;
}
#endif

/* Returns the kernel's result */
static int exec(const char *path, char *const argv[], char *const envp[])
{
	PATH_BUF(buf);
#if STACK_ARGS
	char args[ARG_MAX];
	char *where = args;
	size_t left = sizeof(args);
#endif

	path = PATH_IN(path, buf);
	if (path == NULL)
		return -errno;

#if STACK_ARGS
	argv = strings_in(argv, &where, &left);
	if (argv == NULL)
		return -E2BIG;

	if (envp != NULL) {
		envp = strings_in(envp, &where, &left);
		if (envp == NULL)
			return -E2BIG;
	}
#endif

	return envp != NULL ? __sys_execve(path, argv, envp) : __sys_execv(path, argv);
}

int execve(const char *path, char *const argv[], char *const envp[])
{
	if (envp != NULL && envp[0] == NULL)
		envp = NULL;

	/* ENOSYS with an environment: do not lose what the caller asks for */
	return __ret(exec(path, argv, envp));
}

int execv(const char *path, char *const argv[])
{
	/* The kernel does not pass the environment to a new program yet. Here
	 * it is not an explicit argument: go on without it. */
	if (environ != NULL && environ[0] != NULL && execve(path, argv, environ) < 0 &&
	    errno != ENOSYS)
		return -1;

	return execve(path, argv, NULL);
}
