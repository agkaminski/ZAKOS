/* Counts lines, words and characters, like wc. */

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int count(const char *name)
{
	unsigned long lines = 0, words = 0, chars = 0;
	int c, in_word = 0;
	FILE *file = fopen(name, "r");

	if (file == NULL) {
		fprintf(stderr, "%s: %s\n", name, strerror(errno));
		return -1;
	}

	while ((c = getc(file)) != EOF) {
		chars++;
		if (c == '\n')
			lines++;
		if (isspace(c)) {
			in_word = 0;
		} else if (!in_word) {
			in_word = 1;
			words++;
		}
	}

	if (ferror(file)) {
		perror(name);
		fclose(file);
		return -1;
	}
	fclose(file);

	printf("%7lu %7lu %7lu %s\n", lines, words, chars, name);
	return 0;
}

int main(int argc, char *argv[])
{
	int i, status = EXIT_SUCCESS;

	if (argc < 2) {
		fprintf(stderr, "usage: example file...\n");
		return EXIT_FAILURE;
	}

	for (i = 1; i < argc; i++) {
		if (count(argv[i]) < 0)
			status = EXIT_FAILURE;
	}

	return status;
}
