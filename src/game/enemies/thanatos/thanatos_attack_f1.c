/* FILE 1 ONLY | game > enemies > thanatos > thanatos_attack_f1.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "enemy_ai.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"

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
   File 1 only. */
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
                t->act[2]++;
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
                if (func_006C4EE0(t) != 0) {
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
   File 1 only. */
void Thanatos_Attack(Thing *t) {
    D_00707B10[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Tells whether something blocks the line from the actor to its current target (gThanatosTarget).
   File 1 only. */
s32 Thanatos_IsPathToTargetBlocked(u8 *o) {
    s32 hit;

    return Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), (f32 *)(gThanatosTarget + 0x38), 0x20FFFF, 0, &hit) != 0;
}
