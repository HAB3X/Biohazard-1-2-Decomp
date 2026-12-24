/* FILE 1 ONLY | game > enemies > thanatos > thanatos_should_leave_f1.c */
/* Checks whether Thanatos has stayed on another floor band from its target for three seconds in scenarios 0x50 or
   0x56, and if so picks the jump node and flags to cross over. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "thanatos_apart.h"
#include "thanatos_should_leave_f1_decls.h"


/* Checks whether Thanatos has stayed on another floor band from its target for three seconds in scenarios 0x50 or
   0x56, and if so picks the jump node and flags to cross over.
   File 1 only. */
s32 Thanatos_ShouldLeaveForTarget(Thing *t) {
    ThanatosApartJumpView *v = (ThanatosApartJumpView *)t;
    s8 band;
    s8 node;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    if (v->timer < 300 / gFrameStep) {
        return 0;
    }
    band = Thanatos_GetRoomFloorBand(t->room, t->pos);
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
