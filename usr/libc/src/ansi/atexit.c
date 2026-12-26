/*
 * atexit - register functions to be called by exit()
 */

#include <stdlib.h>

#define NEXITS	32

extern void (*_atexit_calls)(void);

static void (*functab[NEXITS])(void);
static unsigned char funccnt;

static void
calls(void)
{
	/* "Called in reversed order of their registration" */
	while (funccnt > 0)
		(*functab[--funccnt])();
}

int
atexit(void (*func)(void))
{
	if (funccnt >= NEXITS)
		return 1;
	_atexit_calls = calls;
	functab[funccnt++] = func;
	return 0;
}
