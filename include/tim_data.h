#ifndef TIM_DATA_H
#define TIM_DATA_H

#include <sys/types.h>

/* The assembly labels expose the magic word, the two-word header, or the
 * flags at +4. The declaration sizes affect PsyQ's address generation. */
extern u_long gHorizonTim[], gHorizonTimFlags[];
extern u_long gLifLogoTim[2];
extern u_long gLifeInstinctFunctionTim[2];
extern u_long gTextBandBarTim[2];
extern u_long gSiteALevelTim[2];
extern u_long gSiteBLevelTim[2];
extern u_long gRingTim[], gRingTimFlags[];
extern u_long gLevelDigitsTim[2], gLevelDigitsTimFlags[];
extern u_long gEvenLevelTensTim[2], gEvenLevelTensTimFlags[];
extern u_long gEvenLevelOnesTim[2], gEvenLevelOnesTimFlags[];
extern u_long gOddLevelTensTim[2], gOddLevelTensTimFlags;
extern u_long gOddLevelOnesTim[2], gOddLevelOnesTimFlags[];
extern u_long gQuadTim[], gQuadTimFlags[];
extern u_long gGateSlabTim, gGateSlabTimFlags;
extern u_long gGateBackdropTim, gGateBackdropTimFlags;

extern u_long gCubePieceTim, gCubePieceSelectedTim;

#endif
