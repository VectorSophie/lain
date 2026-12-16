#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

void TermPrim(void *p)
{
    setaddr(p, 0xffffff);
}
