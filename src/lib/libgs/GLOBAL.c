/* LIBGS active subdivision limits and current packet and drawing state. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>

long GsADIVZ = 0;
short GsADIVW = 1023;
short GsADIVH = 511;

PACKET *GsOUT_PACKET_P;
u_long GsMATE_C, GsLMODE, GsLIGNR, GsLIOFF, GsZOVER, GsBACKC, GsNDIV;
u_long GsTRATE, GsTON, GsDISPON;
