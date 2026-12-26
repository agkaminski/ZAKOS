#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include "check.h"
static char b[200];
static int vf(const char *fmt, ...)
{ va_list ap; int n; va_start(ap, fmt); n = vsprintf(b, fmt, ap); va_end(ap); return n; }
int main(void)
{
	int a, n; long l; unsigned u; unsigned char c; short s; char w[20], v[20]; char *p;
	NUM(sprintf(b, "%d %i %u", INT_MIN, 32767, 65535u), 18); STR(b, "-32768 32767 65535");
	sprintf(b, "[%-5d|%05d|%+d|% d|%5d]", 12, -34, 7, 8, -9); STR(b, "[12   |-0034|+7| 8|   -9]");
	sprintf(b, "%x %X %#x %#o %o %#x", 0xbeef, 0xbeef, 255, 8, 8, 0); STR(b, "beef BEEF 0xff 010 10 0");
	sprintf(b, "%ld %lu %lx %li", LONG_MIN, ULONG_MAX, 0x12345678L, -1L); STR(b, "-2147483648 4294967295 12345678 -1");
	sprintf(b, "%8.4d|%-8.4d|%.0d|%+.3d", 42, 42, 0, 5); STR(b, "    0042|0042    ||+005");
	sprintf(b, "%*d|%-*d|%.*s|%*d", 6, 1, 4, 2, 2, "abc", -3, 1); STR(b, "     1|2   |ab|1  ");
	sprintf(b, "%.3s|%5s|%-5s|%c|%%", "abcdef", "xy", "xy", 'Z'); STR(b, "abc|   xy|xy   |Z|%");
	sprintf(b, "%s", (char *)0); STR(b, "(null)");
	sprintf(b, "%hd %hu", -5, 5); STR(b, "-5 5");
	sprintf(b, "ab%ncd", &n); NUM(n, 2);
	sprintf(b, "%p", (void *)0x1234); OK(strstr(b, "1234") != 0);
	NUM(vf("%d%s", 1, "x"), 2); STR(b, "1x");
	memset(b, '#', 20); NUM(snprintf(b, 5, "%s", "abcdefgh"), 8); STR(b, "abcd"); NUM(b[5], '#');
	b[0] = 'q'; NUM(snprintf(b, 0, "xyz"), 3); NUM(b[0], 'q');
	NUM(snprintf(b, 4, "xyz"), 3); STR(b, "xyz");
	{ static char big[301]; memset(big, 'k', 300); NUM(snprintf(b, sizeof b, "%s", big), 300); NUM(strlen(b), 199); }

	NUM(sscanf("17 hello -99999", "%d %7s %ld", &a, w, &l), 3); NUM(a, 17); STR(w, "hello"); NUM(l, -99999L);
	NUM(sscanf("0x1F 077 12", "%i %i %i", &a, &n, &u), 3); NUM(a, 31); NUM(n, 63); NUM(u, 12);
	NUM(sscanf("ff 17", "%x %o", &u, &a), 2); NUM(u, 255); NUM(a, 15);
	NUM(sscanf("abc123", "%[a-z]%d", w, &a), 2); STR(w, "abc"); NUM(a, 123);
	NUM(sscanf("abc,def", "%[^,],%s", w, v), 2); STR(w, "abc"); STR(v, "def");
	NUM(sscanf("12345", "%2d%3d", &a, &n), 2); NUM(a, 12); NUM(n, 345);
	NUM(sscanf("5 6", "%*d %d", &a), 1); NUM(a, 6);
	NUM(sscanf("x", "%d", &a), 0); NUM(sscanf("", "%d", &a), EOF);
	NUM(sscanf("ab", "%c%c", &w[0], &w[1]), 2); NUM(w[1], 'b');
	NUM(sscanf("7 abc", "%hd%n", &s, &n), 1); NUM(s, 7); NUM(n, 1);
	NUM(sscanf("99%", "%d%%", &a), 1); NUM(a, 99);
	NUM(sscanf("-2147483648", "%ld", &l), 1); NUM(l, LONG_MIN);
	(void)c; (void)p;
	DONE();
}
