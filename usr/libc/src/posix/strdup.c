#include <stdlib.h>
#include <string.h>

char *strdup(const char *s)
{
	size_t len = strlen(s) + 1;
	char *new = malloc(len);

	return new == NULL ? NULL : memcpy(new, s, len);
}
