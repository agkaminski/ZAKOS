#include <unistd.h>
#include "../sys/syscall.h"

pid_t fork(void)
{
	return __ret(__sys_fork());
}
