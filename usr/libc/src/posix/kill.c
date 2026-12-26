#include <signal.h>
#include "../sys/syscall.h"

int kill(pid_t pid, int sig)
{
	return __ret(__sys_kill(pid, sig));
}
