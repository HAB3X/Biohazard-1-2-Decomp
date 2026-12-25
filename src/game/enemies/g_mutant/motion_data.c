/* BOTH GAMES | game > enemies > g mutant > motion_data.c */
/* The G mutant (enemy type 29): more animation tables, the joints that swell, and its patterns of moves.

   Games: Both games.
   Versions: Japanese. */
#include "g_mutant_actions.h"

/* Its stagger sequence (GMutant_StaggerSequence): three animations in a row, each with its blend time; 0x7FFF ends the
   list. */
u16 D_006E0670[7] = { 23, 10, 24, 10, 25, 10, 0x7FFF };

/* The 22 joints that swell and shrink on its body (GMutant_SwellJoint runs once for each). The first number picks a
   group of sizes in D_006DF170; the second is the joint in its model. */
GMutantJoint gGMutantScaleJoints[22] = {
    { 0, 56 }, { 0, 57 }, { 0, 58 }, { 0, 59 }, { 0, 60 }, { 0, 61 }, { 0, 62 },
    { 0, 63 }, { 0, 64 }, { 0, 65 }, { 0, 66 }, { 0, 67 }, { 0, 68 }, { 0, 69 },
    { 3, 79 }, { 3, 80 }, { 3, 81 }, { 3, 82 },
    { 6, 15 }, { 6, 16 }, { 6, 17 }, { 6, 18 },
};

/* When each joint starts to swell, in frames, so they do not all move at once. */
s8 gGMutantScaleDelays[22] = {
    1, 13, 9, 2, 10, 8, 6, 12, 3, 7, 4, 11, 9, 5, 19, 15, 14, 18, 1, 8, 1, 13,
};

/* Its patterns of moves: two random bits pick one of four rows (all four are the same); each number is a move, and the
   first 0xFF ends the row. */
u8 D_006E0710[4][6] = {
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
};

/* The patterns it uses while it follows a player. */
u8 D_006E0730[4][6] = {
    { 0, 2, 0, 2, 1, 0xFF },
    { 0, 2, 0, 2, 1, 0xFF },
    { 0, 2, 0, 2, 1, 0xFF },
    { 0, 2, 0, 2, 1, 0xFF },
};
