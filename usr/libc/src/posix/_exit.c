#include <unistd.h>
#include "../sys/syscall.h"

/* The kernel hands the whole int to the parent. 0-255 is an exit status,
 * 0x100 + sig means "terminated by a signal", waitpid() translates it. */

void _exit(int status)
{
	__sys_exit(status & 0xFF);
}

void __sigexit(int sig)
{
	__sys_exit(0x100 + sig);
}
