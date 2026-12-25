/*
 * fmod - the remainder, exact: the divisor is subtracted bit by bit
 */

#include <errno.h>
#include <float.h>
#include <math.h>

double
fmod(double x, double y)
{
	double r = fabs(x), t;
	int er, ey;

	y = fabs(y);
	if (y == 0 || r > DBL_MAX || __IsNan(x) || __IsNan(y)) {
		errno = EDOM;
		return 0;
	}

	(void) frexp(y, &ey);
	while (r >= y) {
		(void) frexp(r, &er);
		t = ldexp(y, er - ey);
		if (t > r) t = ldexp(y, er - ey - 1);
		r -= t;
	}
	return x < 0 ? -r : r;
}
