/*
 * frexp, modf - take a number apart
 *
 * MINIX has these in the assembler of the 8086.
 */

#include <math.h>
#include <stdint.h>

union fbits {
	float f;
	uint32_t u;
};

double
frexp(double x, int *exp)
{
	union fbits v;
	int e;

	v.f = x;
	*exp = 0;
	if (!(v.u & 0x7FFFFFFF)) return x;

	e = (uint8_t)(v.u >> 23);
	if (e == 255) return x;			/* infinity and NaN */
	if (e == 0) {				/* denormal */
		e = 1;
		do {
			v.u = (v.u & 0x80000000) | ((v.u & 0x7FFFFF) << 1);
			e--;
		} while (!(v.u & 0x800000));
	}

	*exp = e - 126;
	v.u = (v.u & 0x807FFFFF) | 0x3F000000;
	return v.f;
}

double
modf(double x, double *iptr)
{
	union fbits v;
	uint8_t e;

	v.f = x;
	e = (uint8_t)(v.u >> 23);
	if (e < 127) {				/* only the fraction */
		*iptr = 0.0;
		return x;
	}
	/* Not 0x7FFFFF >> (e - 127), see sdk/share/check.awk */
	if (e < 127 + 23) v.u &= 0xFFFFFFFFuL << (127 + 23 - e);

	*iptr = v.f;
	return e == 255 ? 0.0 : x - v.f;
}
