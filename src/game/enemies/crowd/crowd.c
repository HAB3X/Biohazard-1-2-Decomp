// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > crowd > crowd.c */
/* The crowds of far-off zombies: emptying their tables.

   A crowd is made of two kinds of cheap stand-in. "Figures" are flat pictures of zombies (enemy type 17). "Low-detail
   zombies" are simple models that walk about (see low_detail_zombie.c). Each kind has a table of 32.

   The two games' code is the same.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "collection_f2.h"


extern u8 gCrowdFigures[0x280];    /* the 32 figures */
extern u8 gLowZombies[0x800]; /* the 32 low-detail zombies */
extern u8 gCrowdFigurePositions[0x180]; /* where each figure is */
extern u8 gLowZombiePositions[0x180]; /* where each low-detail zombie is drawn */
extern u8 gLowZombieHeadings[0x80]; /* which way each one faces */
extern s8 gCrowdFigureCount;           /* how many are used */
extern s8 gLowZombieCount; /* how many low-detail zombies are used */
/* Two more counters that this file only clears; what they count is not known yet. */
extern s32 D_0023BF38;
extern s32 D_0023BF34;

/* Empties both crowd tables.

   What the player sees: nothing by itself; the next room starts with no crowd left over from the last one.
   When the game runs it: when the game clears everything for a new game, and when you leave a room
   (Game_ClearAllSubsystems, Room_ClearForLeaving).
   In: nothing. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Crowd_ClearFigures(void) {
    /* "memset(x, 0, size)" fills x with zeros. First the figures and the low-detail zombies themselves, */
    memset(gCrowdFigures, 0, sizeof(gCrowdFigures));
    memset(gLowZombies, 0, sizeof(gLowZombies));
    /* then the two "how many are used" counters, */
    gCrowdFigureCount = 0;
    gLowZombieCount = 0;
    /* then where each figure is, where each low-detail zombie is and which way it faces, */
    memset(gCrowdFigurePositions, 0, sizeof(gCrowdFigurePositions));
    memset(gLowZombiePositions, 0, sizeof(gLowZombiePositions));
    memset(gLowZombieHeadings, 0, sizeof(gLowZombieHeadings));
    /* and the two counters whose use is not known yet. */
    D_0023BF38 = 0;
    D_0023BF34 = 0;
}
