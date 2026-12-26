#include <unistd.h>
#include "../sys/syscall.h"

int sync(void)
{
	return __ret(__sys_sync());
}
