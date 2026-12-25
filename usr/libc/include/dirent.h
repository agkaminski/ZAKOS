/* The <dirent.h> header declares the directory reading routines. */
#ifndef _DIRENT_H
#define _DIRENT_H

#include <sys/types.h>

struct dirent {
  ino_t d_ino;			/* position in the directory, never 0 */
  char d_name[32];		/* null terminated name (NAME_MAX + 1) */
};

typedef struct {
  int _fd;			/* file descriptor of the open directory */
  unsigned int _idx;		/* next entry to ask the kernel for */
  struct dirent _ent;
} DIR;

int closedir(DIR *_dirp);
DIR *opendir(const char *_dirname);
struct dirent *readdir(DIR *_dirp);
void rewinddir(DIR *_dirp);

/* Extensions */
void seekdir(DIR *_dirp, long _loc);
long telldir(DIR *_dirp);

#endif /* _DIRENT_H */
