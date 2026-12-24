/* FILE 1 ONLY | game > enemies > targeting > target_priorities_f1.c */
/* Enemies choosing a target, File 1: how fast interest fades, and the order in which players are tried.

   Games: File 1 only.
   Versions: Japanese. */
#include "common.h"

/* An enemy's interest in a player drops each time by 2500 divided by one of these numbers, plus one. */
u32 D_006FB4C0[8] = { 2, 20, 40, 60, 66, 88, 132, 2500 };

/* The order in which an enemy tries the four players: by target choice (0 to 2), then by the enemy's row in the room's
   record. For choice 1, a 4 in front switches to choice 2, and the four players follow it. 0xFF ends a row. */
u8 D_006FB4E0[3][8][5] = {
    {
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
    },
    {
        { 0, 1, 2, 3, 4 },
        { 3, 2, 1, 0, 4 },
        { 1, 3, 0, 2, 4 },
        { 2, 1, 3, 0, 4 },
        { 4, 0, 1, 2, 3 },
        { 4, 3, 2, 1, 0 },
        { 4, 1, 3, 0, 2 },
        { 4, 2, 1, 3, 0 },
    },
    {
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
    },
};
