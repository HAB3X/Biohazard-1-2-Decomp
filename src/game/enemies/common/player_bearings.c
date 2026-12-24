/* BOTH GAMES | game > enemies > common > player_bearings.c */
/* What enemies share: which way a player is from an object, and whether the object is hidden from that player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "alpha_hunter_actions.h"

void Enemy_StartMotionOnAllTracks(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend);

/* The direction from thing o to player k relative to its heading, or to its own target angle when its override flag is
   set.
   Both games. */
u16 Enemy_GetPlayerAngleOrOverride(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x80) {
        return FIELD(o, u16, VER(0xBD8, 0xBF4));
    }
    return (u16)gPlayerRelations[k & 3][o->index].angle + 0x7FFF + 1 - o->unk92;
}

/* Whether thing o is hidden from player k; 0 for no thing or one with flag 0x10.
   Both games. */
u8 Enemy_IsHiddenFromPlayer(Actor *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x10) {
        return 0;
    }
    return gPlayerRelations[k & 3][o->index].hidden;
}

/* NOT USED BY FILE 2: its own is in game/enemies/common/common_f2.c. */
/* Starts motion 0x64 and keeps it running.
   File 1 only. */
void Enemy_PlayLoopingMotion(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Enemy_StartMotionOnAllTracks(o, 0x64, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
