/*
 * clock - determine the processor time used
 */

#include <time.h>
#include <sys/times.h>

clock_t
clock(void)
{
	struct tms tms;

	if (times(&tms) == (clock_t) -1) return (clock_t) -1;
	return tms.tms_utime + tms.tms_stime;
}
