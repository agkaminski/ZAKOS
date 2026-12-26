/*
 * strtod.c - convert a string to a floating point number
 *
 * See the comment in stdio/fltcvt.c, this is the other direction.
 */

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* The digits are collected in the first 8 bytes. There is space above them for
 * multiplications by ten, before divisions they are moved to the top.
 */
#define SIZE	36
#define TOP	(SIZE - 8)
#define DIGITS	18		/* what fits in 8 bytes */

static uint16_t
mul10(uint8_t *num, uint8_t n, uint16_t acc)
{
	do {
		acc += *num * 10u;
		*num++ = (uint8_t)acc;
		acc >>= 8;
	} while (--n);
	return acc;
}

/* sticky: there were more digits */
static double
scale(uint8_t *num, int exp10, uint8_t sticky)
{
	union {
		float f;
		uint32_t u;
	} v;
	uint32_t m;
	uint16_t acc;
	int8_t i;
	int exp;
	uint8_t keep;

	if (exp10 > 38) goto overflow;
	if (exp10 < -65) goto underflow;

	if (exp10 >= 0) {
		exp = 0;
		for (; exp10 > 0; exp10--) mul10(num, 24, 0);
	} else {
		memcpy(num + TOP, num, 8);
		memset(num, 0, 8);
		exp = -TOP * 8;
		for (; exp10 < 0; exp10++) {
			acc = 0;
			for (i = SIZE - 1; i >= 0; i--) {
				acc = (acc << 8) | num[i];
				num[i] = (uint8_t)(acc / 10);
				acc %= 10;
			}
			if (acc) sticky = 1;
		}
	}

	/* The highest 32 bits, starting with a 1 */
	i = SIZE - 1;
	while (num[i] == 0) i--;
	exp += i * 8 + 7;
	m = 0;
	for (keep = 0; keep < 4; keep++) {
		m <<= 8;
		if (i >= 0) m |= num[i--];
	}
	acc = i >= 0 ? num[i--] : 0;
	while (!(m & 0x80000000)) {
		m <<= 1;
		acc <<= 1;
		if (acc & 0x100) m |= 1;
		exp--;
	}
	if ((uint8_t)acc) sticky = 1;
	for (; i >= 0; i--)
		if (num[i]) sticky = 1;

	/* The value is 1.xxx * 2^exp. Denormals have less bits */
	if (exp > 127) goto overflow;
	keep = 24;
	if (exp < -126) {
		if (exp < -150) goto underflow;
		keep = 24 + 126 + exp;
	}

	/* Round to the nearest, a tie to even */
	if (m & (0x7FFFFFFF >> keep)) sticky = 1;
	acc = (m & (0x80000000 >> keep)) != 0;
	m = keep ? m >> (32 - keep) : 0;
	if (acc && (sticky || (m & 1))) m++;

	if (exp >= -126) m += (uint32_t)(exp + 126) << 23;
	else if (m == 0) goto underflow;
	if (m >= 0x7F800000) goto overflow;
	v.u = m;
	return v.f;

overflow:
	errno = ERANGE;
	return HUGE_VAL;
underflow:
	errno = ERANGE;
	return 0.0;
}

double
strtod(const char *s, char **ss)
{
	const char *p = s;
	uint8_t num[SIZE];
	uint8_t digits = 0, more = 0;
	int exp10 = 0, exp1 = 0;
	uint8_t neg = 0, dotseen = 0, digitseen = 0, expneg = 0;
	char c;
	double val;

	if (ss) *ss = (char *)s;

	memset(num, 0, sizeof(num));
	while (isspace(*p)) p++;
	if (*p == '-') {
		neg = 1;
		p++;
	} else if (*p == '+') p++;

	for (;; p++) {
		c = *p;
		if (c == '.' && !dotseen) {
			dotseen = 1;
			continue;
		}
		if (!isdigit(c)) break;
		digitseen = 1;
		if (digits < DIGITS) {
			mul10(num, 8, c - '0');
			if (digits || c != '0') digits++;
			if (dotseen) exp10--;
		} else {
			if (c != '0') more = 1;
			if (!dotseen) exp10++;
		}
	}
	if (!digitseen) return 0.0;

	if (ss) *ss = (char *)p;

	if (c == 'e' || c == 'E') {
		c = *++p;
		if (c == '-') expneg = 1;
		if (c == '-' || c == '+') p++;
		if (isdigit(*p)) {
			do {
				if (exp1 < 1000) exp1 = exp1 * 10 + (*p - '0');
				p++;
			} while (isdigit(*p));
			if (ss) *ss = (char *)p;
			exp10 += expneg ? -exp1 : exp1;
		}
	}

	val = digits ? scale(num, exp10, more) : 0.0;
	return neg ? -val : val;
}
