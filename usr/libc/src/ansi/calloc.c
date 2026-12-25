#include <stdlib.h>

#define ALIGN(x)	(((x) + (sizeof(size_t) - 1)) & ~(sizeof(size_t) - 1))

void *
calloc(size_t nelem, size_t elsize)
{
	char *p;
	size_t *q;
	size_t size = ALIGN(nelem * elsize);

	if (elsize && nelem > (size_t) -2 / elsize) return NULL;	/* overflow */

	p = malloc(size);
	if (p == NULL) return NULL;
	q = (size_t *) (p + size);
	while ((char *) q > p) *--q = 0;
	return p;
}
