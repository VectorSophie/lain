/* Reverb work-area bases in 8-byte SPU RAM units. */
#include "spu_int.h"

long _spu_rev_startaddr[SPU_REV_MODE_MAX] = {
    0xfffe, /* OFF */
    0xfb28, /* ROOM */
    0xfc18, /* STUDIO_A */
    0xf6f8, /* STUDIO_B */
    0xf204, /* STUDIO_C */
    0xea44, /* HALL */
    0xe128, /* SPACE */
    0xcff8, /* ECHO */
    0xcff8, /* DELAY */
    0xf880  /* PIPE */
};
