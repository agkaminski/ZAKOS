/*
 * fileno.c - the file descriptor of a stream
 */

#include <stdio.h>

int
(fileno)(FILE *stream)
{
	return stream->_fd;
}
