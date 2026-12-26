#include <stdio.h>
#include "check.h"
int main(int argc, char *argv[])
{
	NUM(argc, 4); STR(argv[0], "child"); STR(argv[1], "arg one"); STR(argv[2], ""); STR(argv[3], "3"); OK(argv[4] == NULL);
	return failed ? 1 : 42;
}
