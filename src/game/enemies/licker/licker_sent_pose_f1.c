/* FILE 1 ONLY | game > enemies > licker > licker_sent_pose_f1.c */
/* Licker (type 0). */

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
void Licker_SetMotion(Thing *t, s32 id, f32 blend);

void Licker_ChangeAction(DrawObjFull *o, s32 act, s32 step);

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 6 (7 when it is more than 200
   away), then takes over the action and timers sent with it.
   File 1 only. */
void Licker_GlideToSentPose(Thing *t) {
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
            Licker_SetMotion(t, 7, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Licker_SetMotion(t, 6, 0.0f);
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

/* In scenario 2, room 0x23, event flag 0x85, 0x86 or 0x87 puts an actor in action 1, substate 0x12 with the flag's
   number in act[3], unless it is busy (act[1] 0xF or 0x12 and up); returns 1 when it did.
   File 1 only. */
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
