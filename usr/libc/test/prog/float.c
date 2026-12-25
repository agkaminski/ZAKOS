/* Compares with the results of the host, one test in a line of /VEC:
 *	p format bits... expected	printf
 *	s string bits			strtod
 *	m function x y expected		math, the last digits may differ */
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"
static char line[400], out[200];
static union { float f; unsigned long u; } x, y, z, w;
static long ulps(void)
{
	long a = w.u, c = z.u;
	if (a == c) return 0;
	if (a < 0) a = 0x80000000L - a; if (c < 0) c = 0x80000000L - c;
	a -= c; return a < 0 ? -a : a;
}
static void bad(const char *got) { if (++failed > 25) exit(1); say(line); say(" got "); say(got); say("\n"); }
int main(int argc, char *argv[])
{
	FILE *f = fopen("/VEC", "r"); char *a[6]; int n; long worst[26], d; int count = 0; char *e; 
	memset(worst, 0, sizeof worst); OK(f != NULL); (void)argc; (void)argv;
	while (fgets(line, sizeof line, f)) {
		line[strlen(line) - 1] = 0; count++;
		for (n = 0, e = strtok(line, "\t"); e; e = strtok(NULL, "\t")) a[n++] = e;
		switch (line[0]) {
		case 'p': x.u = strtoul(a[2], NULL, 16); sprintf(out, a[1], x.f); if (strcmp(out, a[3])) { line[1] = ' '; a[1][strlen(a[1])] = ' '; bad(out); } break;
		case 's': x.f = strtod(a[1], &e); z.u = strtoul(a[2], NULL, 16); if (x.u != z.u || *e) { sprintf(out, "%08lx %s", x.u, a[2]); line[1] = ' '; bad(out); } break;
		case 'm':
			x.u = strtoul(a[2], NULL, 16); y.u = strtoul(a[3], NULL, 16); z.u = strtoul(a[4], NULL, 16);
			switch (a[1][0]) {
			case 'a': w.f = sin(x.f); break; case 'b': w.f = cos(x.f); break; case 'c': w.f = tan(x.f); break;
			case 'd': w.f = asin(x.f); break; case 'e': w.f = acos(x.f); break; case 'f': w.f = atan(x.f); break;
			case 'g': w.f = atan2(x.f, y.f); break; case 'h': w.f = exp(x.f); break; case 'i': w.f = log(x.f); break;
			case 'j': w.f = log10(x.f); break; case 'k': w.f = sqrt(x.f); break; case 'l': w.f = pow(x.f, y.f); break;
			case 'm': w.f = sinh(x.f); break; case 'n': w.f = cosh(x.f); break; case 'o': w.f = tanh(x.f); break;
			case 'p': w.f = floor(x.f); break; case 'q': w.f = ceil(x.f); break; case 'r': w.f = fmod(x.f, y.f); break;
			case 's': w.f = fabs(x.f); break; case 't': w.f = hypot(x.f, y.f); break; 
			case 'u': w.f = frexp(x.f, &n); w.f = ldexp(w.f, n); break;
			}
			d = ulps(); if (d > worst[a[1][0] - 'a']) worst[a[1][0] - 'a'] = d;
			if (d > (strchr("pqrsuk", a[1][0]) ? 1 : a[1][0] == 'l' ? 64 : 4)) { sprintf(out, "%.9g %.9g = %.9g, not %.9g (%s)", x.f, y.f, w.f, z.f, a[1]); bad(out); }
		}
	}
	printf("%d tests, worst ulps:", count); for (n = 0; n < 21; n++) printf(" %c%ld", 'a' + n, worst[n]); putchar('\n');
	{ double ip; OK(modf(-3.25, &ip) == -0.25F && ip == -3.0F); OK(HUGE_VAL > FLT_MAX); }
	{ float g; char s[10]; NUM(sscanf("1.5e2 abc", "%f %s", &g, s), 2); OK(g == 150.0F); NUM(sscanf("-.25", "%lf", (double *)&g), 1); OK(g == -0.25F); OK(atof("2.5") == 2.5F); }
	DONE();
}
