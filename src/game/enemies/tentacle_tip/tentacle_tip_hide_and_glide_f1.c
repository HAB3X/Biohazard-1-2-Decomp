/* FILE 1 ONLY | game > enemies > tentacle tip > tentacle_tip_hide_and_glide_f1.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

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
#include "prompt_wait_step.h"
#include "enemy_ai.h"
#include "giant_spider_f1_decls.h"
#include "enums/scenario.h"

/* The pose and action an enemy glides to (as Thing has them for File 1). */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Variant_KeepOrPickMotion(Thing *t, s32 id, f32 blend);
void TentacleTip_StartActionSavingOld(Thing *t, s32 a, s32 b);

/* In scenario 0x1C, room 0x21, at stage 6 of the timer, hides the enemy (action 5 step 0xA) and tells the others.
   File 1 only. */
void TentacleTip_HideInScenario1C(Thing *t) {
    if (t->visible != 0) {
        if (t->act[0] == 5 && t->act[1] == 0xA) {
            return;
        }
        if (gOptions.scenario == SCENARIO_THE_HIVE && gOptions.room == 0x21 && gRoomCamerasCurrent[0] == 6) {
            t->visible = 0; /* not drawn */
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0xB;
            gEnemySets[t->set].hiddenStep = 0xB;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 5, 0xA);
        }
    }
}

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 1 (2 when it is more than 200
   away), then takes over the action and timers sent with it.
   File 1 only. */
void TentacleTip_GlideToSentPose(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            Variant_KeepOrPickMotion(t, 2, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Variant_KeepOrPickMotion(t, 1, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->timer1 = l->savedE;
        }
        break;
    }
}
