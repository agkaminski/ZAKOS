/* Instead of the shell: prints what it got */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[], char *envp[])
{
	if (argc == 2) {
		return strcmp(envp[0], "A=1") == 0 && strcmp(envp[1], "B=2") == 0 && envp[2] == NULL ? 12 : 1;
	}
	printf("ran <%s>\n", argv[2]);
	return argc == 3 && strcmp(argv[1], "-c") == 0 ? 5 : 1;
}
