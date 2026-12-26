/*
 * fclose.c - flush a stream and close the file
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "loc_incl.h"

int
fclose(FILE *fp)
{
	int i, retval = 0;

	for (i=0; i<FOPEN_MAX; i++)
		if (fp == __iotab[i]) {
			__iotab[i] = 0;
			break;
		}
	if (i >= FOPEN_MAX)
		return EOF;
	if (io_testflag(fp, _IOWRITING) && fflush(fp)) retval = EOF;
	if (close(fileno(fp))) retval = EOF;
	if ( io_testflag(fp,_IOMYBUF) && fp->_buf )
		free((void *)fp->_buf);
	fp->_buf = NULL;
	fp->_flags &= ~_IOMYBUF;
	if (fp != stdin && fp != stdout && fp != stderr)
		free((void *)fp);
	return retval;
}
