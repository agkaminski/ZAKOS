#include <math.h>
#include <stdint.h>

double
__huge_val(void)
{
	static const uint32_t inf = 0x7F800000;

	return *(const float *)&inf;
}
