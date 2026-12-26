/*
 * fltcvt.c - exact conversions between binary and decimal floating point
 *
 * MINIX does this with 64-bit extended precision and tables of powers of ten.
 * SDCC has only the 32-bit float, for which plain long arithmetic on bytes is
 * much smaller and gives correctly rounded results.
 */

#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "loc_incl.h"

union fbits {
	float f;
	uint32_t u;
};

/* Little endian number of n bytes times 10, returns what did not fit */
static uint8_t
mul10(uint8_t *p, uint8_t n)
{
	uint16_t acc = 0;

	do {
		acc += *p * 10u;
		*p++ = (uint8_t)acc;
		acc >>= 8;
	} while (--n);

	return (uint8_t)acc;
}

/* Number of n bytes divided by 10, returns the remainder */
static uint8_t
div10(uint8_t *p, uint8_t n)
{
	uint16_t acc = 0;

	p += n;
	do {
		acc = (acc << 8) | *--p;
		*p = (uint8_t)(acc / 10);
		acc %= 10;
	} while (--n);

	return (uint8_t)acc;
}

/* A float as a fixed point number, 1 is the smallest denormal / 8 */
#define FRAC	19		/* bytes after the point */
#define INTG	16		/* bytes before the point */

#define NDIGITS	(PRECMAX + 40)

static char *
cvt(double value, int ndigit, int *decpt, int *sign, int ecvtflag)
{
	static char buf[NDIGITS + 2];
	uint8_t num[FRAC + INTG + 1];
	union fbits v;
	uint8_t len, low, d;
	uint16_t exp;
	char *p = buf, *e;
	int n = 0, dp = 0;

	v.f = value;
	*sign = (v.u >> 31) != 0;
	exp = (uint8_t)(v.u >> 23);
	v.u &= 0x7FFFFF;
	if (exp) v.u |= 0x800000;
	else exp = 1;

	memset(num, 0, sizeof(num));
	exp += 2;
	v.u <<= exp & 7;
	memcpy(num + (exp >> 3), &v.u, 4);

	if (v.u) {
		/* Digits before the point, from the last one */
		len = INTG;
		e = buf + 39;
		do {
			while (len && !num[FRAC + len - 1]) len--;
			if (!len) break;
			*--e = '0' + div10(num + FRAC, len);
		} while (1);
		n = dp = buf + 39 - e;
		memmove(buf, e, n);
	}

	/* The number of digits to return, one more is needed for rounding */
	if (!ecvtflag) ndigit += dp;
	if (ndigit > NDIGITS) ndigit = NDIGITS;

	/* Digits after the point */
	low = 0;
	while (n <= ndigit) {
		while (low < FRAC && !num[low]) low++;
		if (low == FRAC) {
			/* nothing left */
			if (!v.u && !ecvtflag) break;
			buf[n++] = '0';
			continue;
		}
		d = mul10(num + low, FRAC - low);
		if (n == 0 && d == 0) {
			/* 0.0...: skip zeros at the beginning */
			dp--;
			if (!ecvtflag) ndigit--;
			continue;
		}
		buf[n++] = '0' + d;
	}
	*decpt = dp;

	if (ndigit < 0 || n <= ndigit) {
		/* less than a half of the last digit, or zero */
		*p = '\0';
		return buf;
	}

	/* Round to the nearest, a tie to an even digit */
	e = buf + ndigit;
	d = *e;
	if (d == '5') {
		while (low < FRAC && !num[low]) low++;
		if (low < FRAC) d++;
		for (p = e + 1; p < buf + n; p++)
			if (*p != '0') d++;
		if (d == '5' && ndigit && (e[-1] & 1)) d++;
	}
	*e = '\0';
	if (d > '5') {
		for (p = e; p > buf; ) {
			if (*--p != '9') {
				++*p;
				return buf;
			}
			*p = '0';
		}
		/* 99.9 -> 100 */
		++*decpt;
		if (!ecvtflag) {
			*e++ = '0';
			*e = '\0';
		}
		buf[0] = '1';
	}
	return buf;
}

char *
_ecvt(double value, int ndigit, int *decpt, int *sign)
{
	return cvt(value, ndigit, decpt, sign, 1);
}

char *
_fcvt(double value, int ndigit, int *decpt, int *sign)
{
	return cvt(value, ndigit, decpt, sign, 0);
}
