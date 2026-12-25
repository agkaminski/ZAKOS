/* The <setjmp.h> header.  __setjmp() and longjmp() come from the SDCC runtime
 * library.  The signal mask is not saved.
 */
#ifndef _SETJMP_H
#define _SETJMP_H

typedef unsigned char jmp_buf[6];	/* return address, sp, ix */

int __setjmp(jmp_buf _env);
#define setjmp(env)	__setjmp(env)

_Noreturn void longjmp(jmp_buf _env, int _val);

/* POSIX */
typedef jmp_buf sigjmp_buf;
#define sigsetjmp(env, savemask)	((void) (savemask), __setjmp(env))
#define siglongjmp(env, val)		longjmp((env), (val))

#endif /* _SETJMP_H */
