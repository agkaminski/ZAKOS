/* The <ctype.h> header file defines some macros used to identify characters.
 * It works by using a table stored in chartab.c. When a character is presented
 * to one of these macros, the character is used as an index into the table
 * (__ctype) to retrieve a byte.  The relevant bit is then extracted.
 */

#ifndef _CTYPE_H
#define _CTYPE_H

extern const unsigned char __ctype[];	/* property array defined in chartab.c */

#define __U		0x01	/* this bit is for upper-case letters [A-Z] */
#define __L		0x02	/* this bit is for lower-case letters [a-z] */
#define __N		0x04	/* this bit is for numbers [0-9] */
#define __S		0x08	/* this bit is for white space \t \n \f etc */
#define __P		0x10	/* this bit is for punctuation characters */
#define __C		0x20	/* this bit is for control characters */
#define __X		0x40	/* this bit is for hex digits [a-f] and [A-F]*/

/* Function Prototypes (have to go before the macros). */
int isalnum(int _c);	/* alphanumeric [a-z], [A-Z], [0-9] */
int isalpha(int _c);	/* alphabetic */
int iscntrl(int _c);	/* control characters */
int isdigit(int _c);	/* digit [0-9] */
int isgraph(int _c);	/* graphic character */
int islower(int _c);	/* lower-case letter [a-z] */
int isprint(int _c);	/* printable character */
int ispunct(int _c);	/* punctuation mark */
int isspace(int _c);	/* white space sp, \f, \n, \r, \t, \v*/
int isupper(int _c);	/* upper-case letter [A-Z] */
int isxdigit(int _c);	/* hex digit [0-9], [a-f], [A-F] */
int tolower(int _c);	/* convert to lower-case */
int toupper(int _c);	/* convert to upper-case */

/* Macros for identifying character classes. */
#define isalnum(c)	((__ctype+1)[c]&(__U|__L|__N))
#define isalpha(c)	((__ctype+1)[c]&(__U|__L))
#define iscntrl(c)	((__ctype+1)[c]&__C)
#define isgraph(c)	((__ctype+1)[c]&(__P|__U|__L|__N))
#define ispunct(c)	((__ctype+1)[c]&__P)
#define isspace(c)	((__ctype+1)[c]&__S)
#define isxdigit(c)	((__ctype+1)[c]&(__N|__X))

#define isdigit(c)	((unsigned) ((c)-'0') < 10)
#define islower(c)	((unsigned) ((c)-'a') < 26)
#define isupper(c)	((unsigned) ((c)-'A') < 26)
#define isprint(c)	((unsigned) ((c)-' ') < 95)

#endif /* _CTYPE_H */
