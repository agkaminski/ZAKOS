#include <unistd.h>
#include "../sys/syscall.h"

pid_t getpid(void)
{
	return __ret(__sys_getpid());
}
