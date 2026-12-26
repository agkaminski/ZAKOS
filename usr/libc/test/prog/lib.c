#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include "check.h"
static int cmp(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return x < y ? -1 : x > y; }
static int v[200];
static void bye1(void) { say("bye1\n"); }
static void bye2(void) { say("bye2\n"); }
int main(void)
{
	static char s[60], t[60]; char *e, *p, *q; int i, k; div_t d; ldiv_t ld; unsigned h;
	/* string */
	STR(strcpy(s, "abc"), "abc"); STR(strcat(s, "def"), "abcdef"); STR(strncat(s, "ghijk", 2), "abcdefgh");
	memset(t, '#', 10); strncpy(t, "ab", 5); NUM(t[4], 0); NUM(t[5], '#');
	OK(strcmp("a", "b") < 0); OK(strcmp("b", "a") > 0); OK(strcmp("\x80", "a") > 0); NUM(strncmp("abx", "aby", 2), 0);
	OK(memcmp("a\0b", "a\0c", 3) < 0); NUM(strlen(""), 0);
	STR(strchr("hello", 'l'), "llo"); STR(strrchr("hello", 'l'), "lo"); OK(strchr("a", 'x') == NULL); NUM(*strchr("abc", 0), 0);
	STR(strstr("hello world", "o w"), "o world"); OK(strstr("abc", "abd") == NULL); STR(strstr("abc", ""), "abc");
	NUM(strspn("aabbc", "ab"), 4); NUM(strcspn("abc,d", ","), 3); STR(strpbrk("abc,d;", ";,"), ",d;");
	STR(memmove(strcpy(s, "123456") + 2, s, 3), "1236" + 0 ? s + 2 : ""); STR(s, "121236");
	strcpy(s, "123456"); memmove(s, s + 2, 5); STR(s, "3456"); STR((char *)memchr("abc", 'b', 3), "bc");
	strcpy(s, "a,b;;c"); STR(strtok(s, ",;"), "a"); STR(strtok(NULL, ",;"), "b"); STR(strtok(NULL, ",;"), "c"); OK(strtok(NULL, ",") == NULL);
	STR(strerror(ENOENT), "No such file or directory"); OK(strlen(strerror(999)) > 0);
	NUM(strcasecmp("HeLLo", "hEllO"), 0); NUM(strncasecmp("ABx", "aby", 2), 0); p = strdup("dup"); STR(p, "dup"); free(p);
	OK(strcoll("a", "b") < 0); NUM(strxfrm(s, "abc", 10), 3);
	/* ctype */
	for (i = k = 0; i < 128; i++) { if (isalpha(i)) k++; if (isdigit(i)) k += 100; if (ispunct(i)) k += 1; } NUM(k, 1084);
	OK(isspace('\t')); OK(!isspace('a')); OK(isxdigit('F')); OK(!isxdigit('g')); OK(iscntrl(127)); OK(isprint(' ')); OK(!isgraph(' '));
	OK(isupper('A')); OK(islower('z')); NUM(toupper('q'), 'Q'); NUM(tolower('Q'), 'q'); NUM(tolower('1'), '1'); NUM(isalpha(EOF), 0); NUM(isalpha(200), 0);
	/* numbers */
	NUM(atoi(" -123x"), -123); NUM(atol("99999"), 99999L); NUM(strtol("0x7fffz", &e, 0), 32767); NUM(*e, 'z');
	NUM(strtol("-0777", NULL, 0), -511); NUM(strtol("zz", NULL, 36), 1295); NUM(strtol("12", NULL, 2), 1);
	errno = 0; NUM(strtol("9999999999", NULL, 10), LONG_MAX); NUM(errno, ERANGE); errno = 0; NUM(strtol("-9999999999", NULL, 10), LONG_MIN); NUM(errno, ERANGE);
	errno = 0; NUM(strtoul("4294967295", NULL, 10), 0xffffffffUL); NUM(errno, 0); NUM(strtoul("4294967296", NULL, 10), 0xffffffffUL); NUM(errno, ERANGE);
	e = NULL; strtol("  xyz", &e, 10); STR(e, "  xyz");
	NUM(abs(-5), 5); NUM(labs(-70000L), 70000L); d = div(-7, 2); NUM(d.quot, -3); NUM(d.rem, -1); ld = ldiv(100000L, 7L); NUM(ld.quot, 14285); NUM(ld.rem, 5);
	/* qsort, bsearch, rand */
	srand(5); for (i = 0; i < 200; i++) v[i] = rand() - 16000; qsort(v, 200, sizeof v[0], cmp);
	for (i = 1; i < 200; i++) if (v[i - 1] > v[i]) { NUM(i, -1); break; }
	k = v[77]; p = bsearch(&k, v, 200, sizeof v[0], cmp); OK(p != NULL && *(int *)p == k); k = 32767; OK(bsearch(&k, v, 200, 2, cmp) == NULL);
	srand(5); i = rand(); srand(5); NUM(rand(), i);
	/* environment */
	OK(getenv("X") == NULL); NUM(putenv("X=1"), 0); STR(getenv("X"), "1"); NUM(putenv("XY=2"), 0); NUM(putenv("X=3"), 0); STR(getenv("X"), "3"); STR(getenv("XY"), "2");
	/* malloc: contents survive a mix of sizes */
	{
		static char *m[40]; static unsigned sz[40]; unsigned n; int j;
		for (n = 0; n < 1500; n++) {
			j = rand() % 40;
			if (m[j]) {
				for (h = 0; h < sz[j]; h += 7) if (m[j][h] != (char)(j + h)) { NUM(n, -1); break; }
				if (n & 1) { free(m[j]); m[j] = NULL; continue; }
			}
			h = rand() % 600; p = realloc(m[j], h + 1);
			OK(p != NULL); if (p == NULL) break;
			m[j] = p; sz[j] = h + 1; for (h = 0; h < sz[j]; h++) p[h] = j + h;
		}
		for (j = 0; j < 40; j++) free(m[j]);
	}
	p = calloc(10, 3); OK(p != NULL); for (i = 0; i < 30; i++) if (p[i]) failed++; free(p);
	errno = 0; OK(malloc(60000u) == NULL); NUM(errno, ENOMEM); OK(calloc(300, 300) == NULL);
	/* fill all of the memory up to the stack */
	p = NULL; k = 0; while ((q = malloc(1000)) != NULL) { memset(q, 0x55, 1000); *(char **)q = p; p = q; k++; }
	OK(k > 20); OK((unsigned)p < 0xF000u - 1000); 
	while (p) { q = *(char **)p; free(p); p = q; }
	p = malloc(20000); OK(p != NULL); free(p); 
	STR(setlocale(LC_ALL, "C"), "C"); STR(localeconv()->decimal_point, ".");
	NUM(system(NULL), 0);
	atexit(bye1); atexit(bye2);
	DONE();
}
