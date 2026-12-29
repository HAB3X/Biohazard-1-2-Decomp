/* FILE 2 ONLY | game > enemies > g mutant > motion_data_f2.c */
/* The G mutant (enemy type 29), File 2: its tables of animations. */
#include "g_mutant_actions.h"

/* Its heavy-hit sequence (GMutant_HeavyHitSequence), by the side the hit came from: three animations in a row, each
   with its blend time (frames to change over to it); 0x7FFF ends a list. The first seven numbers are for one side, the
   next seven for the other. */
u16 D_007213B0[14] = {
    17, 10, 19, 10, 21, 10, 0x7FFF,
    18, 10, 20, 10, 22, 10, 0x7FFF,
};

/* Which of its five animation layers keep their own animation when a new one starts (GMutant_SetMotion): 1 keeps it.
   Row 0 changes all of them, row 1 all but the first, row 2 only the first. */
u8 gGMutantKeptLayers[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};
