/* memccpy - copy bytes up to a certain char */
#include <string.h>

void *memccpy(void *dst, const void *src, int c, size_t size)
{
  unsigned char *d = dst;
  const unsigned char *s = src;

  for (; size > 0; size--)
	if ((*d++ = *s++) == (unsigned char) c) return d;

  return NULL;
}
