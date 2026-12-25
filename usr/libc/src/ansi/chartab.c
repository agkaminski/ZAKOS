/* Character classes, see <ctype.h>. The first entry is for EOF. */
#include <ctype.h>

const unsigned char __ctype[1 + 256] = {
	0,
	__C, __C, __C, __C, __C, __C, __C, __C,
	__C, __C|__S, __C|__S, __C|__S, __C|__S, __C|__S, __C, __C,
	__C, __C, __C, __C, __C, __C, __C, __C,
	__C, __C, __C, __C, __C, __C, __C, __C,
	__S, __P, __P, __P, __P, __P, __P, __P,
	__P, __P, __P, __P, __P, __P, __P, __P,
	__N, __N, __N, __N, __N, __N, __N, __N,
	__N, __N, __P, __P, __P, __P, __P, __P,
	__P, __U|__X, __U|__X, __U|__X, __U|__X, __U|__X, __U|__X, __U,
	__U, __U, __U, __U, __U, __U, __U, __U,
	__U, __U, __U, __U, __U, __U, __U, __U,
	__U, __U, __U, __P, __P, __P, __P, __P,
	__P, __L|__X, __L|__X, __L|__X, __L|__X, __L|__X, __L|__X, __L,
	__L, __L, __L, __L, __L, __L, __L, __L,
	__L, __L, __L, __L, __L, __L, __L, __L,
	__L, __L, __L, __P, __P, __P, __P, __C,
	/* 128-255: 0 */
};
