/* FILE 2 ONLY | game > enemies > caterpillar > move_choices_f2.c */
/* The giant caterpillar's move tables, File 2. Each entry holds an action, a step, a piece (set to 0xFF when the move
   starts) and a mark. A random number from 0 to 15 picks the entry, so an entry repeated n times has an n in 16
   chance.

   Games: File 2 only.
   Versions: Japanese. */
#include "caterpillar_moves_f2.h"

/* Caterpillar_ChoosePatternMove's four patterns:
     0  moving about (action 1, step 0) 13 in 16, wait (action 5) 3 in 16
     1  wait 11 in 16, crawl after the target (action 1, step 2) 5 in 16
     2  wait 5 in 16, wait and rear up (action 1, step 7) 11 in 16
     3  moving about (action 1, step 0) always */
u8 D_0073C790[4][16][4] = {
    {
        { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 },
        { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 },
        { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 },
        { 1, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 },
    },
    {
        { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 },
        { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 },
        { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 1, 2, 0, 0 },
        { 1, 2, 0, 0 }, { 1, 2, 0, 0 }, { 1, 2, 0, 0 }, { 1, 2, 0, 0 },
    },
    {
        { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 },
        { 5, 0, 0, 0 }, { 1, 7, 0, 0 }, { 1, 7, 0, 0 }, { 1, 7, 0, 0 },
        { 1, 7, 0, 0 }, { 1, 7, 0, 0 }, { 1, 7, 0, 0 }, { 1, 7, 0, 0 },
        { 1, 7, 0, 0 }, { 1, 7, 0, 0 }, { 1, 7, 0, 0 }, { 1, 7, 0, 0 },
    },
    {
        { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 },
        { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 },
        { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 },
        { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 0, 0, 0 },
    },
};

/* Caterpillar_ChooseMove: always action 1, step 1. */
u8 D_0073C890[16][4] = {
    { 1, 1, 0, 0 }, { 1, 1, 0, 0 }, { 1, 1, 0, 0 }, { 1, 1, 0, 0 },
    { 1, 1, 0, 0 }, { 1, 1, 0, 0 }, { 1, 1, 0, 0 }, { 1, 1, 0, 0 },
    { 1, 1, 0, 0 }, { 1, 1, 0, 0 }, { 1, 1, 0, 0 }, { 1, 1, 0, 0 },
    { 1, 1, 0, 0 }, { 1, 1, 0, 0 }, { 1, 1, 0, 0 }, { 1, 1, 0, 0 },
};

/* Caterpillar_ChooseMoveFromTable2: action 2, step 2 eleven times in 16, step 4 (the lunge) five times. */
u8 D_0073C8D0[16][4] = {
    { 2, 2, 0, 0 }, { 2, 2, 0, 0 }, { 2, 2, 0, 0 }, { 2, 2, 0, 0 },
    { 2, 2, 0, 0 }, { 2, 2, 0, 0 }, { 2, 2, 0, 0 }, { 2, 2, 0, 0 },
    { 2, 2, 0, 0 }, { 2, 2, 0, 0 }, { 2, 2, 0, 0 }, { 2, 4, 0, 0 },
    { 2, 4, 0, 0 }, { 2, 4, 0, 0 }, { 2, 4, 0, 0 }, { 2, 4, 0, 0 },
};
