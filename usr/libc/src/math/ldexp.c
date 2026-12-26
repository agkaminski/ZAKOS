/*
 * ldexp - multiply by a power of two
 */

#include <errno.h>
#include <math.h>
#include <stdint.h>

double
ldexp(double fl, int exp)
{
	union {
		float f;
		uint32_t u;
	} v;
	int currexp;
	uint32_t m;

	v.f = frexp(fl, &currexp);
	if (!(v.u & 0x7FFFFFFF) || (uint8_t)(v.u >> 23) == 255) return fl;

	/* no more than that has any effect, and it does not overflow the sum */
	if (exp > 400) exp = 400;
	if (exp < -400) exp = -400;
	exp += currexp + 126;			/* the exponent field */

	if (exp >= 255) {
		errno = ERANGE;
		return fl < 0 ? -HUGE_VAL : HUGE_VAL;
	}
	if (exp <= 0) {				/* denormal */
		if (exp < -24) {
			errno = ERANGE;
			return 0.0;
		}
		m = (v.u & 0x7FFFFF) | 0x800000;
		m = ((m >> -exp) + 1) >> 1;
		v.u = (v.u & 0x80000000) | m;
		return v.f;
	}

	v.u = (v.u & 0x807FFFFF) | ((uint32_t)exp << 23);
	return v.f;
}
