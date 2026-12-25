/* FILE 1 ONLY | game > enemies > licker > licker_sent_pose_f1.c */
/* Licker (type 0).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "giant_spider_f1_decls.h"
#include "game_enemies_licker_decls.h"
#include "world_state.h"

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Licker_SetMotion(Thing *t, s32 id, f32 blend);

void Licker_ChangeAction(DrawObjFull *o, s32 act, s32 step);

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 6 (7 when it is more than 200
   away), then takes over the action and timers sent with it.
   Name: from a community label, not checked against the game.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_GlideToSentPose(Thing *t) {

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->slideTime = 0x14;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->slideRun != 0) {
            Licker_SetMotion(t, 7, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Licker_SetMotion(t, 6, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] = t->rot[1] + t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}

/* In scenario 2, room 0x23, event flag 0x85, 0x86 or 0x87 puts an actor in action 1, substate 0x12 with the flag's
   number in act[3], unless it is busy (act[1] 0xF or 0x12 and up); returns 1 when it did.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Licker_StartEventAction(DrawObjFull *o) {
    if (gOptionsScenario[0] != 2 || gOptionsRoom[0] != 0x23) {
        return 0;
    }
    if (((u8 *)&o->status)[3] == 0) {
        if (o->act[1] != 0xF && o->act[1] < 0x12) {
            if ((gWorldState.flagBanks[6][4] & 0x20) || (gWorldState.flagBanks[6][4] & 0x40) ||
                (gWorldState.flagBanks[6][4] & 0x80)) {
                Licker_ChangeAction(o, 1, 0x12);
                if (gWorldState.flagBanks[6][4] & 0x20) {
                    o->act[3] = 0x85;
                } else if (gWorldState.flagBanks[6][4] & 0x40) {
                    o->act[3] = 0x86;
                } else if (gWorldState.flagBanks[6][4] & 0x80) {
                    o->act[3] = 0x87;
                }
                return 1;
            }
        }
    }
    return 0;
}
