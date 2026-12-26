/*
 * (c) copyright 1987 by the Vrije Universiteit, Amsterdam, The Netherlands.
 * See the copyright notice in the ACK home directory, in the file "Copyright".
 */

#include <stdlib.h>
#include <unistd.h>

/* set by atexit() and stdio, so that a program without them does not get the
 * code */
void (*_atexit_calls)(void) = NULL;
void (*_clean)(void) = NULL;

void
exit(int status)
{
	if (_atexit_calls) _atexit_calls();
	if (_clean) _clean();
	_exit(status);
}
