/* FILE 1 ONLY | game > enemies > thanatos > thanatos_should_leave_f1.c */
/* Thanatos, File 1: deciding to jump to another level of the room to reach its target.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "thanatos_apart.h"
#include "thanatos_should_leave_f1_decls.h"


/* Decides whether Thanatos should jump to another level of the room.

    What the player sees: when the character stays on another level for 5 seconds, Thanatos heads for a spot from
   which it can jump across.
   Called by Thanatos_WanderStep and Thanatos_WaitStep.
   In: t, Thanatos. Out: 1 when it should go (its next route point, the jump's goal and the jump's flags, from the
   table D_00707C3C in room 80 or D_0023B308 in room 86, are set); 0 when not. Only in rooms 80 and 86 (0x50 and
   0x56), and only on the machine that runs Thanatos. When no jump spot is found, one second is taken off the count,
   so it asks again a second later.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_ShouldLeaveForTarget(Thing *t) {
    ThanatosApartJumpView *v = (ThanatosApartJumpView *)t;
    s8 band;
    s8 node;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    /* Not apart for 300 sixtieths (5 seconds) yet. */
    if (v->timer < 300 / gFrameStep) {
        return 0;
    }
    band = Thanatos_GetRoomFloorBand(t->room, t->pos); /* which level of the room it stands on (-1: none) */
    switch (t->room) {
    case 0x50:
        if (band == -1) {
            v->timer -= (s16)(60 / gFrameStep);
            return 0;
        }
        node = flGetHierarchySI(t->pos, band + 3);
        if (node == -1) {
            v->timer -= (s16)(60 / gFrameStep);
            return 0;
        }
        band += 3;
        /* In room 80, from level 0 with the target on level 1: always use route point 22 (0x16). */
        if (band == 3) {
            if (Thanatos_GetRoomFloorBand(gThanatosTarget->room, gThanatosTarget->pos) == 1) {
                node = 0x16;
            }
        }
        t->nextNode = node;
        v->jumpNode = node;
        Nav_GetNodePos(&v->jumpGoal.x, t->nextNode);
        v->jumpFlags = D_00707C3C[t->nextNode];
        return 1;
    case 0x56:
        if (band == -1) {
            v->timer -= (s16)(60 / gFrameStep);
            return 0;
        }
        node = flGetHierarchySI(t->pos, band);
        if (node == -1) {
            v->timer -= (s16)(60 / gFrameStep);
            return 0;
        }
        t->nextNode = node;
        v->jumpNode = node;
        Nav_GetNodePos(&v->jumpGoal.x, t->nextNode);
        v->jumpFlags = D_0023B308[t->nextNode];
        return 1;
    default:
        return 0;
    }
}
