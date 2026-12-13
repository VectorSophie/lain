#ifndef LEVEL_LABEL_TMD_H
#define LEVEL_LABEL_TMD_H

#include <sys/types.h>

/* The scene units address the two-word TMD headers, not the full model extents. */
struct TmdIdFlags {
    u_long id;
    u_long flags;
};
extern struct TmdIdFlags gEvenLevelLabelTmd;
extern struct TmdIdFlags gOddLevelLabelTmd;
extern u_long gPointTmd[2];

#endif
