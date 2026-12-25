/*
 * vsprintf, vsnprintf, sprintf, snprintf - print formatted output on an array
 */

#include <stdio.h>
#include <stdarg.h>
#include <limits.h>
#include "loc_incl.h"

int
vsnprintf(char *s, size_t n, const char *format, va_list arg)
{
	int retval;
	FILE tmp_stream;

	tmp_stream._fd     = -1;
	tmp_stream._flags  = _IOWRITE + _IONBF + _IOWRITING;
	tmp_stream._buf    = (unsigned char *) s;
	tmp_stream._ptr    = (unsigned char *) s;
	/* When there is no more space, __flushbuf() drops the characters,
	 * because the file descriptor is negative.
	 */
	tmp_stream._count  = n > INT_MAX ? INT_MAX : n ? n-1 : 0;

	retval = _doprnt(format, arg, &tmp_stream);
	if (n) *tmp_stream._ptr = '\0';

	return retval;
}

int
vsprintf(char *s, const char *format, va_list arg)
{
	return vsnprintf(s, INT_MAX, format, arg);
}

int
snprintf(char *s, size_t n, const char *format, ...)
{
	va_list ap;
	int retval;

	va_start(ap, format);
	retval = vsnprintf(s, n, format, ap);
	va_end(ap);
	return retval;
}

int
sprintf(char *s, const char *format, ...)
{
	va_list ap;
	int retval;

	va_start(ap, format);
	retval = vsnprintf(s, INT_MAX, format, ap);
	va_end(ap);
	return retval;
}
