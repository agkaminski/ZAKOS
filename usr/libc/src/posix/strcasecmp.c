/* strcasecmp, strncasecmp - compare strings ignoring the case */
#include <ctype.h>
#include <string.h>

int strncasecmp(const char *s1, const char *s2, size_t len)
{
	int c1, c2;

	while (len-- > 0) {
		c1 = tolower((unsigned char)*s1++);
		c2 = tolower((unsigned char)*s2++);

		if (c1 != c2)
			return c1 - c2;

		if (c1 == '\0')
			break;
	}

	return 0;
}

int strcasecmp(const char *s1, const char *s2)
{
	return strncasecmp(s1, s2, (size_t)-1);
}
