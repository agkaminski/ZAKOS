/*
 * remove.c - remove a file
 */

#include <stdio.h>
#include <unistd.h>

int
remove(const char *filename) {
	return unlink(filename);
}
