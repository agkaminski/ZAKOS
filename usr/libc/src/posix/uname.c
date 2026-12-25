#include <string.h>
#include <sys/utsname.h>

int uname(struct utsname *name)
{
	strcpy(name->sysname, "ZAKOS");
	strcpy(name->nodename, "zakos");
	strcpy(name->release, "0");
	strcpy(name->version, "0");
	strcpy(name->machine, "z180");
	return 0;
}
