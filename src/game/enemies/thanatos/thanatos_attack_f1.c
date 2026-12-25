/* FILE 1 ONLY | game > enemies > thanatos > thanatos_attack_f1.c */
/* Thanatos Tyrant (type 43).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "enemy_ai.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"
#include "thanatos_attack_f1_decls.h"

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

typedef struct {
    u8 pad0[0xD50];
    s16 timer; /* 0xD50 */
} V6C0A30;

void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);

extern u8 *gThanatosTarget;
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of
   Thanatos_CompareFloorWithDoor: starts the follow-up action 8, arms the 0xD50 timer, or hands over.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_WaitStep(Thing *t) {
    V6C0A30 *v = (V6C0A30 *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, t->act[1], 0, 0.0f, 20.0f);
        t->tellOthers = 0x3D;
        break;
    case 0:
        t->act[2] = 1;
        Thanatos_SetMotion(t, t->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_0023BFFC = Actor_AdvanceMotionTracks(t, 1.0f);
        if (--t->timer1 <= 0) {
            if (D_0023BFFC != 0) {
                Thanatos_ChooseNext(t);
            } else {
                t->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            switch (Thanatos_CompareFloorWithDoor(t) & 0xFF) {
            case 1:
                t->act[0] = THANATOS_ACT_GO_TO_NEXT_ROOM;
                t->act[1] = 0;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                break;
            case 2:
            case 3:
                v->timer = 0x12C / gFrameStep;
                if (Thanatos_ShouldLeaveForTarget(t) != 0) {
                    t->act[0] = THANATOS_ACT_ROAM;
                    t->act[1] = 4;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                }
                break;
            default:
                Thanatos_ChooseNext(t);
                break;
            }
        }
        break;
    }
}

/* Runs the handler for the actor's sub-action and sets player flag 0x50.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Attack(Thing *t) {
    D_00707B10[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Action 2, steps 0, 1 and 3: strikes at its target with the step's motion (D_0023B2C0), turned toward it first when
   it is out of view, setting its two strike sizes (0xC78, 0xC68) from D_0023B2C8. It stops (Thanatos_ChooseNext) on the
   motion's event bit 0x40. Past the step's frame (D_0023B2A8) it turns after a target that has left its view, as
   Thanatos_TurnAndWatchTarget does.
   File 2 clears its motion tracks from step 255 too, and in step 1 waits until the target is out of view.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_StrikeStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, D_0023B2C0[t->act[1]], 0, 0.0f, 10.0f);
        if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, 0xB6);
        }
        t->unkC80 = 1;
        t->unkC81 = 1;
        t->postureQuat.v[2] = D_0023B2C8[t->act[1]][0];
        t->unkC68 = D_0023B2C8[t->act[1]][1];
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, 0xB6);
        }
        t->unkC80 = 1;
        t->unkC81 = 1;
        t->postureQuat.v[2] = D_0023B2C8[t->act[1]][0];
        t->unkC68 = D_0023B2C8[t->act[1]][1];
        Thanatos_SetMotion(t, D_0023B2C0[t->act[1]], 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(&t->actor);
        break;
    case 1:
        /* File 2 waits until the target is out of view. */
        if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, 0x1554) != 0) {
            t->act[2] = 2;
            t->timer0 = -1;
        }
        /* fall through */
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (((MotionTrack *)&t->layers[0])->event & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (!(t->layers[0].frame < (f32)D_0023B2A8[t->act[1]])) {
            if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
                t->act[3] = 1;
                Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, D_0023B2B8[t->act[1]]);
            } else {
                t->act[3] = 99;
            }
        }
        break;
    case 1:
        if (Enemy_IsInView(&t->actor, ((Thing *)gThanatosTarget)->pos, D_0023B2B0[t->act[1]]) != 0) {
            t->act[3]++;
        } else if (Thanatos_IsInStrikeFrames(t) != 0) {
            t->rot[1] += t->turnStep;
        }
        break;
    }
}

/* Tells whether something blocks the line from the actor to its current target (gThanatosTarget).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_IsPathToTargetBlocked(u8 *o) {
    s32 hit;

    return Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), (f32 *)(gThanatosTarget + 0x38), 0x20FFFF, 0, &hit) != 0;
}
