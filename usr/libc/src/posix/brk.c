/* brk, sbrk - the heap
 *
 * The kernel gives every process the whole 0x1000-0xEFFF, so there is no need
 * for a system call: the heap is everything between .bss and the stack.
 */
#include <errno.h>
#include <unistd.h>

#define HEAP_END 0xF000u

extern const unsigned int __heap_start;		/* crt0.s */

static unsigned int curr;

int brk(void *addr)
{
	unsigned int a = (unsigned int)addr;

	if (a < __heap_start || a > HEAP_END) {
		errno = ENOMEM;
		return -1;
	}

	curr = a;
	return 0;
}

void *sbrk(int incr)
{
	unsigned int old, new;

	if (curr == 0)
		curr = __heap_start;

	old = curr;
	new = old + (unsigned int)incr;

	/* Overflow or underflow of the address */
	if (incr < 0 ? new > old : new < old) {
		errno = ENOMEM;
		return (void *)-1;
	}

	if (brk((void *)new) < 0)
		return (void *)-1;

	return (void *)old;
}
