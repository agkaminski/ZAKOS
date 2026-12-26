/* Runs /BIN/TEST.ZEX with the arguments from /RUN.TXT, one in a line, and
 * prints how it ended. zaksim.py puts it in INIT.INI. */
#include <errno.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

static char text[400];
static char *args[20];

int main(void)
{
	FILE *file = fopen("/RUN.TXT", "r");
	int n = 0, status;
	size_t len;
	pid_t pid;
	char *p;

	if (file == NULL) {
		printf("[no /RUN.TXT: %d]\n", errno);
		return 1;
	}
	len = fread(text, 1, sizeof(text) - 1, file);
	fclose(file);
	for (p = text; p < text + len; p = strchr(p, 0) + 1) {
		args[n++] = p;
		*strchr(p, '\n') = '\0';
	}

	printf("[start]\n");
	pid = fork();
	if (pid == 0) {
		execv("/BIN/TEST.ZEX", args);
		printf("[exec: %d]\n", errno);
		_exit(127);
	}
	if (pid < 0) {
		printf("[fork: %d]\n", errno);
		return 1;
	}
	if (waitpid(pid, &status, 0) != pid)
		printf("[wait: %d]\n", errno);
	else if (WIFSIGNALED(status))
		printf("[signal %d]\n", WTERMSIG(status));
	else
		printf("[exit %d]\n", WEXITSTATUS(status));
	return 0;
}
