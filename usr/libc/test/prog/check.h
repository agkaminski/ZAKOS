#ifndef CHECK_H
#define CHECK_H
/* Failures go straight to write(), stdio may be what is broken */
#include <string.h>
#include <unistd.h>

static int failed;

static void say(const char *s) { write(2, s, strlen(s)); }

static void say_num(long n)
{
	char buf[12], *p = buf + sizeof(buf);
	unsigned long u = n < 0 ? -(unsigned long)n : n;

	*--p = 0;
	do *--p = '0' + u % 10; while (u /= 10);
	if (n < 0) *--p = '-';
	say(p);
}

static void check_num(int line, const char *what, long got, long want)
{
	if (got == want) return;
	failed++;
	say("line "); say_num(line); say(": "); say(what);
	say(" is "); say_num(got); say(", not "); say_num(want); say("\n");
}

static void check_str(int line, const char *what, const char *got, const char *want)
{
	if (got != 0 && strcmp(got, want) == 0) return;
	failed++;
	say("line "); say_num(line); say(": "); say(what);
	say(" is ["); say(got ? got : "NULL"); say("], not ["); say(want); say("]\n");
}

#define NUM(got, want)	check_num(__LINE__, #got, (long)(got), (long)(want))
#define STR(got, want)	check_str(__LINE__, #got, got, want)
#define OK(cond)	check_num(__LINE__, #cond, !!(cond), 1)
#define FAILS(call, err) do { errno = 0; NUM(call, -1); NUM(errno, err); } while (0)
#define DONE()		return failed != 0
#endif
