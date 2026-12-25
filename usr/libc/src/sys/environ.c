/* environ - the environment, empty until the kernel starts to pass it */
#include <stddef.h>

static char *empty[1] = { NULL };

char **environ = empty;
