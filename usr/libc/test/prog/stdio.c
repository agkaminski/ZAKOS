/* Built twice: with the calls of the present kernel, and with SEEK */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"
#ifdef SEEK
#define TELL(f, n) NUM(ftell(f), n)
#else
#define TELL(f, n) FAILS(ftell(f), ENOSYS)
#endif
static char b[700];
int main(void)
{
	FILE *f, *g; int i, c; char st[40]; long l;
	NUM(printf("out %d\n", 5), 6); puts("line"); putchar('c'); putchar('\n');
	fputs("err\n", stderr);

	OK((f = fopen("/T", "w")) != NULL);
	for (i = 0; i < 300; i++) if (fprintf(f, "line %d\n", i) < 0) failed++;
	TELL(f, 2590); NUM(fclose(f), 0);
	OK((f = fopen("/T", "r")) != NULL);
	for (i = 0; i < 300; i++) { fgets(b, sizeof b, f); sprintf(st, "line %d\n", i); if (strcmp(b, st)) { STR(b, st); break; } }
	NUM(feof(f), 0); NUM(getc(f), EOF); OK(feof(f)); OK(fgets(b, 10, f) == NULL); NUM(fclose(f), 0);

	f = fopen("/T", "r"); fgets(b, 4, f); STR(b, "lin"); TELL(f, 3);
	c = getc(f); NUM(c, 'e'); NUM(ungetc('L', f), 'L'); TELL(f, 3); NUM(getc(f), 'L');
	NUM(fscanf(f, "%d", &i), 1); NUM(i, 0); NUM(fscanf(f, " line %d", &i), 1); NUM(i, 1);
	OK(fputc('x', f) == EOF); OK(ferror(f)); clearerr(f); NUM(ferror(f), 0); fclose(f);

	f = fopen("/T", "a"); fputs("end\n", f); fclose(f);
	f = fopen("/T", "r"); NUM(fread(b, 1, 600, f), 600); NUM(fread(b, 100, 5, f), 5);
	i = 1100; while (getc(f) != EOF) i++; NUM(i, 2594); fclose(f);

	/* binary, structures, big blocks */
	for (i = 0; i < 700; i++) b[i] = i;
	f = fopen("/B", "wb"); NUM(setvbuf(f, NULL, _IOFBF, 64), 0); NUM(fwrite(b, 7, 100, f), 100); fclose(f);
	memset(b, 0, sizeof b); f = fopen("/B", "rb"); setvbuf(f, NULL, _IONBF, 0);
	NUM(fread(b, 7, 101, f), 100); for (i = 0; i < 700; i++) if (b[i] != (char)i) { NUM(i, -1); break; } fclose(f);

	OK(fopen("/NONE", "r") == NULL); NUM(errno, ENOENT); OK(fopen("/T", "q") == NULL);
	f = fopen("/T", "w"); fputs("abc", f); NUM(fflush(f), 0); g = fopen("/T", "r"); NUM(fread(b, 1, 9, g), 3); fclose(g); fclose(f);
	OK((f = freopen("/B", "w", fopen("/T", "r"))) != NULL); fputs("re", f); fclose(f);
	f = fopen("/B", "r"); fgets(b, 9, f); STR(b, "re"); fclose(f);
	f = fdopen(open("/B", O_RDONLY), "r"); NUM(getc(f), 'r'); fclose(f);
	NUM(remove("/B"), 0); NUM(remove("/B"), -1); NUM(errno, ENOENT);

	f = fopen("/T", "r+"); OK(f != NULL); fputs("XY", f); fclose(f);
	f = fopen("/T", "r"); fgets(b, 9, f); STR(b, "XYc"); fclose(f);
	OK(tmpnam(NULL) != NULL);
	/* every stream closed: this many can be open */
	for (i = 0; i < 13; i++) if ((g = fopen("/T", "r")) == NULL) break; else if (i == 5) f = g; NUM(i, 13);
	OK(fopen("/T", "r") == NULL); fflush(NULL);
#ifdef SEEK
	fclose(f);
	{ int fd = open("/S", O_RDWR | O_CREAT | O_TRUNC, 0666); f = fdopen(fd, "w+"); }
	OK(f != NULL); if (f == NULL) DONE();
	for (i = 0; i < 200; i++) fprintf(f, "%04d\n", i);
	NUM(fseek(f, 50L, SEEK_SET), 0); fgets(b, 9, f); STR(b, "0010\n"); NUM(ftell(f), 55);
	NUM(fseek(f, 5L, SEEK_CUR), 0); fgets(b, 9, f); STR(b, "0012\n");
	NUM(fseek(f, -5L, SEEK_END), 0); fgets(b, 9, f); STR(b, "0199\n");
	NUM(fseek(f, 0L, SEEK_SET), 0); fputs("zero", f); fseek(f, 995L, SEEK_SET); fputs("last", f);
	rewind(f); fgets(b, 9, f); STR(b, "zero\n"); fseek(f, 0L, SEEK_END); NUM(l = ftell(f), 1000);
	{ fpos_t pos; fseek(f, 10L, SEEK_SET); NUM(fgetpos(f, &pos), 0); fgets(b, 9, f); fsetpos(f, &pos); fgets(b, 9, f); STR(b, "0002\n"); }
	NUM(fseek(f, -1L, SEEK_SET), -1);
	fclose(f);
#else
	(void)l;
	fclose(f); f = fdopen(open("/T", O_RDONLY), "r"); 
	OK(f != NULL); if (f) { errno = 0; NUM(fseek(f, 0L, SEEK_END), -1); NUM(errno, ENOSYS); }
#endif
	/* the rest is flushed and closed by exit() */
	f = stdout; fputs("tail", f);
	exit(failed != 0);
}
