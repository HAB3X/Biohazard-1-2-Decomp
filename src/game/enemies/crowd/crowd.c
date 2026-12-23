// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > crowd > crowd.c */
/* Flat zombies that fill out crowds (enemy type 17): emptying their tables. */

#include "common.h"
#include "collection_f2.h"


extern u8 gCrowdFigures[0x280];    /* the 32 figures */
extern u8 D_00386BD0[0x800];
extern u8 gCrowdFigurePositions[0x180];
extern u8 D_00710900[0x180];
extern u8 D_00710880[0x80];
extern s8 D_0023BF40;           /* how many are used */
extern s8 D_0023BF3C;
extern s32 D_0023BF38;
extern s32 D_0023BF34;

/* Empties the table of figures and the four work areas beside it, and their counters.
   Both games. */
void Crowd_ClearFigures(void) {
    memset(gCrowdFigures, 0, sizeof(gCrowdFigures));
    memset(D_00386BD0, 0, sizeof(D_00386BD0));
    D_0023BF40 = 0;
    D_0023BF3C = 0;
    memset(gCrowdFigurePositions, 0, sizeof(gCrowdFigurePositions));
    memset(D_00710900, 0, sizeof(D_00710900));
    memset(D_00710880, 0, sizeof(D_00710880));
    D_0023BF38 = 0;
    D_0023BF34 = 0;
}
