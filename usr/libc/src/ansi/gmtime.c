/*
 * gmtime - convert the calendar time into broken down time
 */

#include <time.h>
#include <limits.h>
#include "loc_time.h"

struct tm *
gmtime(const time_t *timer)
{
	static struct tm br_time;
	struct tm *timep = &br_time;
	time_t time = *timer;
	long dayclock, dayno;
	int year = EPOCH_YR;

	dayno = time / SECS_DAY;
	dayclock = time % SECS_DAY;
	if (dayclock < 0) {
		dayclock += SECS_DAY;
		dayno--;
	}

	timep->tm_sec = dayclock % 60;
	timep->tm_min = (dayclock % 3600) / 60;
	timep->tm_hour = dayclock / 3600;
	if ((timep->tm_wday = (dayno + 4) % 7) < 0)	/* day 0 was a thursday */
		timep->tm_wday += 7;
	while (dayno < 0) {
		year--;
		dayno += YEARSIZE(year);
	}
	while (dayno >= YEARSIZE(year)) {
		dayno -= YEARSIZE(year);
		year++;
	}
	timep->tm_year = year - YEAR0;
	timep->tm_yday = dayno;
	timep->tm_mon = 0;
	while (dayno >= _ytab[LEAPYEAR(year)][timep->tm_mon]) {
		dayno -= _ytab[LEAPYEAR(year)][timep->tm_mon];
		timep->tm_mon++;
	}
	timep->tm_mday = dayno + 1;
	timep->tm_isdst = 0;

	return timep;
}
