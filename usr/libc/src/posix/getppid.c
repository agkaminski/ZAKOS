#include <unistd.h>
#include "../sys/syscall.h"

pid_t getppid(void)
{
	return __ret(__sys_getppid());
}
