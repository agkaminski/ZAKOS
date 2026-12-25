/*
 * stdio.h - input/output definitions
 *
 * (c) copyright 1987 by the Vrije Universiteit, Amsterdam, The Netherlands.
 * See the copyright notice in the ACK home directory, in the file "Copyright".
 */

#ifndef _STDIO_H
#define _STDIO_H

#include <stdarg.h>
#include <stddef.h>

/*
 * Focus point of all stdio activity.
 */
typedef struct __iobuf {
	int		_count;
	int		_fd;
	int		_flags;
	int		_bufsiz;
	unsigned char	*_buf;
	unsigned char	*_ptr;
} FILE;

#define _IOFBF		0x000
#define _IOREAD		0x001
#define _IOWRITE	0x002
#define _IONBF		0x004
#define _IOMYBUF	0x008
#define _IOEOF		0x010
#define _IOERR		0x020
#define _IOLBF		0x040
#define _IOREADING	0x080
#define _IOWRITING	0x100
#define _IOAPPEND	0x200

/* The following definitions are also in <unistd.h>. They should not
 * conflict.
 */
#define SEEK_SET	0
#define SEEK_CUR	1
#define SEEK_END	2

#define stdin		(&__stdin)
#define stdout		(&__stdout)
#define stderr		(&__stderr)

#define BUFSIZ		512
#define EOF		(-1)

/* The kernel gives a process 16 file descriptors. */
#define FOPEN_MAX	16

#define FILENAME_MAX	256
#define TMP_MAX		999
#define L_tmpnam	16
#define P_tmpdir	"/TMP"

typedef long int	fpos_t;


extern FILE	*__iotab[FOPEN_MAX];
extern FILE	__stdin, __stdout, __stderr;

int remove(const char *_filename);
int rename(const char *_old, const char *_new);
FILE *tmpfile(void);
char *tmpnam(char *_s);
int fclose(FILE *_stream);
int fflush(FILE *_stream);
FILE *fopen(const char *_filename, const char *_mode);
FILE *freopen(const char *_filename, const char *_mode, FILE *_stream);
void setbuf(FILE *_stream, char *_buf);
int setvbuf(FILE *_stream, char *_buf, int _mode, size_t _size);
int fprintf(FILE *_stream, const char *_format, ...);
int printf(const char *_format, ...);
int sprintf(char *_s, const char *_format, ...);
int vfprintf(FILE *_stream, const char *_format, va_list _arg);
int vprintf(const char *_format, va_list _arg);
int vsprintf(char *_s, const char *_format, va_list _arg);
int fscanf(FILE *_stream, const char *_format, ...);
int scanf(const char *_format, ...);
int sscanf(const char *_s, const char *_format, ...);
int vfscanf(FILE *_stream, const char *_format, va_list _arg);
int vscanf(const char *_format, va_list _arg);
int vsscanf(const char *_s, const char *_format, va_list _arg);
int fgetc(FILE *_stream);
char *fgets(char *_s, int _n, FILE *_stream);
int fputc(int _c, FILE *_stream);
int fputs(const char *_s, FILE *_stream);
int getc(FILE *_stream);
int getchar(void);
char *gets(char *_s);
int putc(int _c, FILE *_stream);
int putchar(int _c);
int puts(const char *_s);
int ungetc(int _c, FILE *_stream);
size_t fread(void *_ptr, size_t _size, size_t _nmemb, FILE *_stream);
size_t fwrite(const void *_ptr, size_t _size, size_t _nmemb, FILE *_stream);
int fgetpos(FILE *_stream, fpos_t *_pos);
int fseek(FILE *_stream, long _offset, int _whence);
int fsetpos(FILE *_stream, const fpos_t *_pos);
long ftell(FILE *_stream);
void rewind(FILE *_stream);
void clearerr(FILE *_stream);
int feof(FILE *_stream);
int ferror(FILE *_stream);
void perror(const char *_s);
int snprintf(char *_s, size_t _n, const char *_format, ...);
int vsnprintf(char *_s, size_t _n, const char *_format, va_list _arg);

/* POSIX */
int fileno(FILE *_stream);
FILE *fdopen(int _fildes, const char *_types);
FILE *popen(const char *_command, const char *_type);
int pclose(FILE *_stream);

/* getc() and putc() are plain function calls on purpose: the classic inline
 * macros cost several times more code in every place they are used.
 */
#define getc(p)		fgetc(p)
#define putc(c, p)	fputc((c), (p))
#define getchar()	fgetc(stdin)
#define putchar(c)	fputc((c), stdout)

#define feof(p)		(((p)->_flags & _IOEOF) != 0)
#define ferror(p)	(((p)->_flags & _IOERR) != 0)
#define clearerr(p)	((void) ((p)->_flags &= ~(_IOERR | _IOEOF)))
#define fileno(p)	((p)->_fd)

#endif /* _STDIO_H */
