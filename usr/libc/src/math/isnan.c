#include <math.h>
#include <stdint.h>

int
__IsNan(double d)
{
	float f = d;

	return (*(uint32_t *)&f & 0x7FFFFFFF) > 0x7F800000;
}
