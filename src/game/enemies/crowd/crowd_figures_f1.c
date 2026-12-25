/* FILE 1 ONLY | game > enemies > crowd > crowd_figures_f1.c */
/* The crowds of far-off zombies (enemy type 17), File 1: the flat "figures". A figure is a picture of a zombie that
   sways from side to side. This file sways them and hands out free ones; crowd_update_f1.c places them.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "enemy_ai.h"
#include "collection_f2.h"
#include "low_detail_zombie.h"


/* The crowd enemy's own two facts: which of the 32 figures are its own. */
typedef struct {
    u8 pad0[0xCD8];
    s8 firstPart;           /* 0xCD8 */ /* its first figure's number */
    s8 partCount;           /* 0xCD9 */ /* how many figures it has */
} CrowdOwner;

extern s8 gCrowdFigureCount;               /* figures used */

f32 Angle_Sin16(s16 a);

/* Sways every figure of one crowd.

   What the player sees: the zombies of the far-off crowd rock gently from side to side, each in its own rhythm.
   When the game runs it: once a frame for each crowd enemy, after its figures have been placed.
   In: t, the crowd enemy. Out: nothing; each of its figures gets its sideways shift for this frame.

   How it works: each place in the crowd has a swing size (in game units) and a length of one swing in frames (30 a
   second), from the crowd table, which has one row for each kind of crowd. The shift is the size times the sine of how
   far through the swing the figure is (the sine rises and falls smoothly between -1 and 1). A length of 0 is a figure
   that stands still.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Crowd_SwayFigures(u8 *t) {
    CrowdOwner *owner = (CrowdOwner *)t; /* the same enemy, seen as its two crowd facts */
    s8 first = owner->firstPart; /* its first figure */
    s8 i; /* which of its figures */
    s32 part; /* the same number, as a full-size number */

    for (i = 0; (part = i) < owner->partCount; i++) {
        CrowdPart *s = &gCrowdFigures[first + part]; /* the figure */
        u16 period = D_006E3F30[s->type][part].period; /* the frames one swing takes at this place */

        if (period != 0) {
            /* The sine of the figure's place in its swing (a full turn, 0x10000, divided by the swing's length, times
               the frames so far), times the swing's size. Then one frame further on; at the end of the swing, start
               again. */
            s->sway = D_006E3F30[s->type][part].amplitude * Angle_Sin16((s16)(0x10000 / period) * s->phase);
            s->phase++;
            if (s->phase >= D_006E3F30[s->type][part].period) {
                s->phase = 0;
            }
        }
    }
}

/* Hands out the next free figure.

   When the game runs it: when a crowd enemy places its figures (Crowd_Update).
   In: type, which row of the crowd table the figure belongs to.
   Out: the figure, emptied and with its type set; or nothing when all 32 are in use.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
CrowdPart *Crowd_TakeFigure(s8 type) {
    CrowdPart *part; /* the figure handed out */

    if (gCrowdFigureCount >= 32) {
        return NULL;
    }
    memset(&gCrowdFigures[gCrowdFigureCount], 0, sizeof(CrowdPart));
    part = &gCrowdFigures[gCrowdFigureCount];
    part->type = type;
    gCrowdFigureCount++;
    return part;
}
