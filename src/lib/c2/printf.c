#include <sys/types.h>
#include <stdarg.h>
#include "c2_int.h"

/* Original: Sony's LIBC2:PRINTF is a 4-argument K&R wrapper spilling $a1-$a3 via va_start; variadic ... emits a different prologue in GCC 2.7.2 */
int printf(format, first, second, third)
char *format;
unsigned long first, second, third;
{
    va_list ap;
    unsigned long *args;

    va_start(ap, format);
    args = (unsigned long *)ap;
    args[0] = first;
    args[1] = second;
    args[2] = third;
    return prnt(1, (const signed char *)format, ap);
}
