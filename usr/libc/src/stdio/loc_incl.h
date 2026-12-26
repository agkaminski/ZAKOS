/*
 * loc_incl.h - local include file for stdio library
 */

#include <stdio.h>

#define io_testflag(p,x)	((p)->_flags & (x))

#include <stdarg.h>

int _doprnt(const char *format, va_list ap, FILE *stream);
int _doscan(FILE * stream, const char *format, va_list ap);
char *_i_compute(unsigned long val, int base, char *s, int nrdigits);

int __fillbuf(FILE *stream);
int __flushbuf(int c, FILE *stream);
void __cleanup(void);

/* write() may write less than it was asked to, this does not. 0 on error. */
int __write_all(int fd, char *buf, int nbytes);

/* Convert an fopen() mode to _IO* and O_* flags. Returns 0 if it is wrong. */
int __openmode(const char *mode, int *oflags);

/* Can there be a terminal behind this descriptor? */
int __interactive(int fd);

/* exit() calls it to flush the streams */
extern void (*_clean)(void);

#ifndef NOFLOAT
/* Print a floating point number, returns the end. See fltpr.c */
char *_f_print(double val, int flags, char *s, char c, int precision);

/* Decimal digits of a number, see fltcvt.c */
char *_ecvt(double value, int ndigit, int *decpt, int *sign);
char *_fcvt(double value, int ndigit, int *decpt, int *sign);
#endif

/* The longest number printf() can make: 39 digits before the point and
 * PRECMAX after it.  It limits only the precision, not the width.
 */
#define	PRECMAX		80
#define	NUMBUF		(PRECMAX + 48)

#define FL_LJUST	0x0001		/* left-justify field */
#define FL_SIGN		0x0002		/* sign in signed conversions */
#define FL_SPACE	0x0004		/* space in signed conversions */
#define FL_ALT		0x0008		/* alternate form */
#define FL_ZEROFILL	0x0010		/* fill with zero's */
#define FL_SHORT	0x0020		/* optional h */
#define FL_LONG		0x0040		/* optional l */
#define FL_LONGDOUBLE	0x0080		/* optional L */
#define FL_WIDTHSPEC	0x0100		/* field width is specified */
#define FL_PRECSPEC	0x0200		/* precision is specified */
#define FL_SIGNEDCONV	0x0400		/* may contain a sign */
#define FL_NOASSIGN	0x0800		/* do not assign (in scanf) */
#define FL_NOMORE	0x1000		/* all flags collected */
