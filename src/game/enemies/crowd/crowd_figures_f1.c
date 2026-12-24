/* FILE 1 ONLY | game > enemies > crowd > crowd_figures_f1.c */
/* Flat zombies that fill out crowds (enemy type 17), File 1 only: swaying the figures (Crowd_SwayFigures) and taking a
   free one (Crowd_TakeFigure). */

#include "common.h"
#include "enemy_ai.h"
#include "collection_f2.h"
#include "low_detail_zombie.h"


/* The enemy that owns a run of figures. */
typedef struct {
    u8 pad0[0xCD8];
    s8 firstPart;           /* 0xCD8 */
    s8 partCount;           /* 0xCD9 */
} CrowdOwner;

extern s8 gCrowdFigureCount;               /* figures used */

f32 Angle_Sin16(s16 a);

/* Sways every figure of the crowd along x, by a sine of its phase.
   File 1 only. */
void Crowd_SwayFigures(u8 *t) {
    CrowdOwner *owner = (CrowdOwner *)t;
    s8 first = owner->firstPart;
    s8 i;
    s32 part;

    for (i = 0; (part = i) < owner->partCount; i++) {
        CrowdPart *s = &gCrowdFigures[first + part];
        u16 period = D_006E3F30[s->type][part].period;

        if (period != 0) {
            s->sway = D_006E3F30[s->type][part].amplitude * Angle_Sin16((s16)(0x10000 / period) * s->phase);
            s->phase++;
            if (s->phase >= D_006E3F30[s->type][part].period) {
                s->phase = 0;
            }
        }
    }
}

/* Takes the next of the 32 figures, cleared and with its type set; NULL when all are used.
   File 1 only. */
CrowdPart *Crowd_TakeFigure(s8 type) {
    CrowdPart *part;

    if (gCrowdFigureCount >= 32) {
        return NULL;
    }
    memset(&gCrowdFigures[gCrowdFigureCount], 0, sizeof(CrowdPart));
    part = &gCrowdFigures[gCrowdFigureCount];
    part->type = type;
    gCrowdFigureCount++;
    return part;
}
