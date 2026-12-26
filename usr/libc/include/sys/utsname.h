/* The <sys/utsname.h> header gives the system name. */
#ifndef _UTSNAME_H
#define _UTSNAME_H

struct utsname {
  char sysname[8];
  char nodename[8];
  char release[8];
  char version[8];
  char machine[8];
};

int uname(struct utsname *_name);

#endif /* _UTSNAME_H */
