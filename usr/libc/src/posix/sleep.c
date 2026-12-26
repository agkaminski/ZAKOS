#include <unistd.h>

unsigned int sleep(unsigned int seconds)
{
	/* There are no signals that could interrupt it */
	(void)msleep(seconds * 1000ul);
	return 0;
}
