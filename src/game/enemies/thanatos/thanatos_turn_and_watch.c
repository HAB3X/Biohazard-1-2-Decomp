/* BOTH GAMES | game > enemies > thanatos > thanatos_turn_and_watch.c */
/* Thanatos Tyrant (type 43): turning to face its target and watching it.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"

extern Thing *gThanatosTarget;

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);

/* Plays motion 0x14 and watches the target: once it is far enough away and out of view, turns toward it until it is
   in view again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_TurnAndWatchTarget(Thing *t) {
    ThanatosHitView *v = (ThanatosHitView *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, 0x14, 0, 0.0f, 10.0f);
        v->waitTimer = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        Thanatos_SetMotion(t, 0x14, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            Thanatos_ChooseNext(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (!(v->targetDist < (f32)D_0023B2A8[t->act[1]])) {
            if (Enemy_IsInView(&t->actor, gThanatosTarget->pos, 0x1554) == 0) {
                t->act[3] = 1;
                Thanatos_SetTurnToPoint(t, (Vec3 *)gThanatosTarget->pos, D_0023B2B8[t->act[1]]);
            } else {
                t->act[3] = 99;
            }
        }
        break;
    case 1:
        if (Enemy_IsInView(&t->actor, gThanatosTarget->pos, D_0023B2B0[t->act[1]]) != 0) {
            t->act[3]++;
        } else if (Thanatos_IsInStrikeFrames(t) != 0) {
            t->rot[1] += t->turnStep;
        }
        break;
    }
}
