/*
 * (c) copyright 1988 by the Vrije Universiteit, Amsterdam, The Netherlands.
 * See the copyright notice in the ACK home directory, in the file "Copyright".
 *
 * Author: Ceriel J.H. Jacobs
 */

#include <math.h>
#include <float.h>
#include <errno.h>
#include "localmath.h"

double
pow(double x, double y)
{
	double dummy;
	int	result_neg = 0;

	if (y == 0) return 1;

	if (x < 0 && modf(y, &dummy) != 0) {
		errno = EDOM;
		return 0;
	}
	if (x == 0) {
		if (y > 0) return 0;
		errno = EDOM;
		return HUGE_VAL;
	}

	/* Small integer powers: multiplications are faster and more exact */
	if (y >= -32 && y <= 32 && y == (int)y) {
		int n = y < 0 ? -(int)y : (int)y;
		double base = x, r = 1;

		for (;;) {
			if (n & 1) r *= base;
			if (!(n >>= 1)) break;
			base *= base;
		}
		/* If it overflows, let the code below set errno */
		if (r != 0 && fabs(r) <= DBL_MAX) return y < 0 ? 1 / r : r;
	}

	if (x < 0) {
		if (modf(y/2.0, &dummy) != 0) {
			/* y was odd */
			result_neg = 1;
		}
		x = -x;
	}
	x = log(x);

	if (x < 0) {
		x = -x;
		y = -y;
	}
	/* Beware of overflow in the multiplication */
	if (x > 1.0 && y > DBL_MAX/x) {
		errno = ERANGE;
		return result_neg ? -HUGE_VAL : HUGE_VAL;
	}

	x = exp(x * y);
	return result_neg ? -x : x;
}
