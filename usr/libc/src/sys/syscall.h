/* Raw ZAKOS system calls.
 *
 * Arguments go on the stack (__sdcccall(0)), "rst 0x38" enters the kernel with
 * the number in A.  A negative result is a negated errno value.
 *
 * Every pointer passed here has to point to the stack, see bounce.h.
 */
#ifndef _SYSCALL_H
#define _SYSCALL_H

#include <stdint.h>
#include <sys/types.h>

/* Kernel's struct fs_dentry (usr/zlibc/include/bits/sys/fs.h) */
struct __dentry {
	uint8_t attr;
	int64_t ctime;
	int64_t atime;
	int64_t mtime;
	off_t size;
	char name[32];
};

/* File attributes (usr/zlibc/include/bits/fcntl.h) */
#define KS_IFREG 0x10
#define KS_IFBLK 0x08
#define KS_IFDIR 0x04
#define KS_IFCHR 0x02
#define KS_IFIFO 0x01
#define KS_IR    0x80
#define KS_IW    0x40
#define KS_IX    0x20

/* Present in the kernel */
int __sys_fork(void) __sdcccall(0);
int __sys_waitpid(int16_t pid, int *status, int8_t options) __sdcccall(0);
void __sys_exit(int status) __sdcccall(0);
int __sys_msleep(uint32_t mseconds) __sdcccall(0);
int __sys_execv(const char *path, char *const argv[]) __sdcccall(0);
int __sys_open(const char *path, uint8_t mode, uint8_t attr) __sdcccall(0);
int __sys_close(int8_t fd) __sdcccall(0);
int __sys_read(int8_t fd, void *buff, size_t bufflen) __sdcccall(0);
int __sys_write(int8_t fd, const void *buff, size_t bufflen) __sdcccall(0);
int __sys_truncate(const char *path, off_t size) __sdcccall(0);
int __sys_ftruncate(int8_t fd, off_t size) __sdcccall(0);
int __sys_readdir(int8_t dir, struct __dentry *dentry, uint16_t idx) __sdcccall(0);
int __sys_remove(const char *path) __sdcccall(0);
int __sys_dup2(int8_t oldfd, int8_t newfd) __sdcccall(0);

/* Proposed.  They return -ENOSYS until the kernel gets them. */

/* Move the file offset, return the new one. whence: 0 set, 1 current, 2 end */
long __sys_lseek(int8_t fd, off_t offset, uint8_t whence) __sdcccall(0);
/* Describe a file. The name field does not have to be filled */
int __sys_stat(const char *path, struct __dentry *dentry) __sdcccall(0);
int __sys_fstat(int8_t fd, struct __dentry *dentry) __sdcccall(0);
int __sys_rename(const char *oldpath, const char *newpath) __sdcccall(0);
/* attr as in open() */
int __sys_mkdir(const char *path, uint8_t attr) __sdcccall(0);
int __sys_rmdir(const char *path) __sdcccall(0);
int __sys_chmod(const char *path, uint8_t attr) __sdcccall(0);
/* times[0] access, times[1] modification */
int __sys_utime(const char *path, const int64_t *times) __sdcccall(0);
/* Request codes are in <sys/ioctl.h>. -ENOTTY if fd is not a device */
int __sys_ioctl(int8_t fd, uint16_t request, void *data) __sdcccall(0);
/* Commands are in <fcntl.h> */
int __sys_fcntl(int8_t fd, uint8_t cmd, int arg) __sdcccall(0);
/* fd[0] read end, fd[1] write end */
int __sys_pipe(int *fd) __sdcccall(0);
int __sys_chdir(const char *path) __sdcccall(0);
/* -ERANGE (34) if the path does not fit */
int __sys_getcwd(char *buff, size_t bufflen) __sdcccall(0);
/* As execv, main() gets envp as the third argument on the stack */
int __sys_execve(const char *path, char *const argv[], char *const envp[]) __sdcccall(0);
int __sys_getpid(void) __sdcccall(0);
int __sys_getppid(void) __sdcccall(0);
int __sys_kill(int16_t pid, uint8_t sig) __sdcccall(0);
int __sys_alarm(uint16_t seconds) __sdcccall(0);
/* Seconds since 1970 */
int __sys_time(int64_t *now) __sdcccall(0);
/* Process times and the time since boot (returned) in milliseconds */
long __sys_times(long *times) __sdcccall(0);
int __sys_sync(void) __sdcccall(0);

/* Convert a kernel result: set errno and return -1 if it is negative */
int __ret(int ret);

/* Common error exit: set errno, return -1 */
int __err(int err);

/* Kernel's fd is an int8_t, do not let a bigger number wrap to a valid one */
#define BAD_FD(fd)	((unsigned int) (fd) > 127)

/* Translate between struct stat's st_mode and the kernel attributes */
uint8_t __mode2attr(mode_t mode);

/* Terminate as if killed by a signal, see _exit.c */
void __sigexit(int sig);

#endif
