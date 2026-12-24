/* BOTH GAMES | game > sound > sound.c */
/* Sound. */

#include "common.h"
#include "thing.h"
#include "enemy_splash.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "vu0.h"
#include "crow_actions.h"
#include "motionm.h"
#include "game_sound_decls.h"


#include "room_model_task.h"

typedef struct {
    u8 unk0[0xB20];
    Mat44 pose[1];
} SoundPoseTab;

#define RPART(k) (&((SoundPoseTab *)(r + (k) * 0x40))->pose[0])

#ifdef VERSION_F1
/* Task_MoveFourRoomParts' child: slides room model `model` along Z by curve D_006DA5C0[curve] (twice a pass at half
   rate), tells the parent, waits `wait` frames, tells it again, slides it by curve + 2, tells it a third time and
   ends.
   File 1 only. */
void RoomPart_SlideZWithAcks(SlideTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    f32 f;
    f32 z;
    u8 *parent;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_pose(t->model, &t->mtx);
        break;
    case 1:
    case 3:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            k = D_006DA5C0[t->curve] + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                t->state++;
                if ((parent = t->parent) != NULL) {
                    parent[0x89]++;
                }
            }
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            z = RPART(t->model)->m[3][2];
            t->mtx.m[3][2] = z + f;
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            if ((parent = t->parent) != NULL) {
                parent[0x89]++;
            }
            t->state++;
            t->frame = 0;
            t->key = 0;
            t->curve += 2;
        }
        break;
    case 4:
        Model_ClearSlotFlag(t->model);
        Task_Free(t);
        break;
    }
}

/* A child task that turns room model `model` around X by curve D_006DA6E0[curve] once its parent sets curve below 3
   (3: idle). When curve 1 ends it plays sound 0x18 and puts the matrix back and ends; any other curve starts it
   over from the model's matrix. unkB is cleared at each curve's end.
   File 1 only. */
void RoomPart_TurnXOnSignal(SlideTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->curve = 3;
        t->mtx = ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->curve >= 3) {
                continue;
            }
            k = D_006DA6E0[t->curve] + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                if (t->curve == 1) {
                    t->state++;
                    request_bank2_sound_remapped(NULL, 0x18);
                } else {
                    t->state = 0;
                    t->curve = 3;
                }
                t->unkB = 0;
            }
            Mtx_SetAngles(flConvertRtoS(f) & 0xFFFF, 0, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->model);
        ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}
#endif


/* Plays the sounds of six motions of a related actor as their listed frames pass.
   File 1 only. */
void Sound_PlayMotionCrossings(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        if (gGame.playFrames & 1) {
            Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(0xC, t, 1, 0, speed);
        }
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0, 1, speed);
        break;
    case 0x70:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x52, t, 3, 2, speed);
        break;
    case 0x12E:
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        break;
    }
}

#pragma push
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original reads
   gOptions.halfRate again on every pass of the step loop instead of hoisting it. */
#pragma opt_loop_invariants off
/* Turns a bound room model slot around Y along keyframe curve D_0023AAF0[t->curve] while awake, then restores its
   matrix on step 2.
   Both games. */
void ModelSlot_TurnYByCurve(TurnTask *t) {
    SwitchKey *k;
    f32 f;
    Mat44 m;
    s8 j;
    u8 *r = D_00470090;

    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = &D_0023AAF0[t->curve][t->key];
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            Mtx_SetAngles(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit(&t->mtx);
            flmatMul33(&t->mtx, RPART(t->model), &m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->model);
        ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}

/* Turns a bound room model slot around X along keyframe curve D_0023AAF8[t->curve] while awake, clearing both signal
   halfwords when the curve finishes.
   Both games. */
void ModelSlot_TurnXByCurve(TurnTask *t) {
    SwitchKey *k;
    f32 f;
    Mat44 m;
    s8 j;
    u8 *r = D_00470090;

    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = &D_0023AAF8[t->curve][t->key];
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                t->go = 0;
                t->unk12 = 0;
                t->state = 0;
            }
            Mtx_SetAngles(flConvertRtoS(f) & 0xFFFF, 0, 0, &m);
            flmatInit(&t->mtx);
            flmatMul33(&t->mtx, RPART(t->model), &m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->model);
        ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}
#pragma pop

/* Turns a bound room model slot around Y along the one keyframe curve whose values are in D_0023AB00 and times in
   D_0023AB04 while awake, then restores its matrix on step 2.
   File 1 only. */
void ModelSlot_TurnYByFixedCurve(TurnTask *t) {
    s8 j;
    u8 *r;
    SwitchKey *k;
    SwitchKey *e;
    f32 f;
    Mat44 m;

    r = D_00470090;
    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = *(Mat44 *)((u32)(t->model << 6) + (u32)r + 0xB20);
        bind_model_slot_to_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = D_0023AB00 + t->key;
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            e = D_0023AB04 + t->key;
            f += k[0].v;
            t->frame++;
            if (e[1].t <= t->frame) {
                t->key++;
                e++;
            }
            if (e[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            Mtx_SetAngles(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&t->mtx);
            flmatMul33((f32 *)&t->mtx, (f32 *)RPART(t->model), (f32 *)&m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->model);
        ((SoundPoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass.
   File 1 only. */
void AlphaHunter_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x66:
        Enemy_PlaySoundAtFrame(8, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0x15, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0x14, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 0x17, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(8, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x10, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 1, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xC, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x10, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0xA, 0, speed);
        Enemy_SetAttackAtFrame(0x2E, t, 0, 0x67, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(8, t, 0xA, 0, speed);
        if (t->act[0] == 7) {
            Enemy_SetAttackAtFrame(0x18, t, 0, 0x86, speed);
            Enemy_SetAttackAtFrame(0x1A, t, 2, 0, speed);
        } else {
            Enemy_SetAttackAtFrame(6, t, 0, 0x63, speed);
        }
        break;
    case 0x137:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x12, 0, speed);
        Enemy_SetAttackAtFrame(0x16, t, 0, 0x66, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xC4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 0, speed);
        Enemy_SetAttackAtFrame(0x9C, t, 0, 0x65, speed);
        break;
    case 0x139:
        Enemy_PlaySoundAtFrame(0x14, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 0, speed);
        Enemy_SetAttackAtFrame(0x14, t, 0, 0x64, speed);
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(0x1C, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        Enemy_SetAttackAtFrame(0x1A, t, 0, 0x7F, speed);
        break;
    case 0x190:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        if (t->act[0] == 7) {
            Enemy_StartDoorModelAtFrame(0x28, t, speed);
        }
        break;
    case 0x191:
    case 0x192:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(6, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        Enemy_PlaySoundAtFrame(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(8, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 4, 0, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays enemy type 30's sounds as its animations pass set frames: for each of eleven motions (0x6E to 0x136), the
   sound and the frame to play it on (Enemy_PlaySoundAtFrame: frame, enemy, sound, how many to pick from).

   When the game runs it: every frame, from Enemy_RunMotionEvents for an enemy of type 30. In: t, the enemy; speed,
   its animation's speed. Out: nothing. File 2's copy is in sound_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x6E:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(4, t, 8, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(6, t, 2, 2, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(6, t, 7, 2, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(0, t, 5, 2, speed);
        break;
    }
}
#endif
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of fourteen primary motions as their listed frames pass.
   File 1 only. */
void Crow_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x69:
        Enemy_PlaySoundAtFrame(6, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x21, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(0, t, 0, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0xA, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        Enemy_PlaySoundAtFrame(0, t, 6, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(2, t, 0xA, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        Enemy_PlaySoundAtFrame(4, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 1, 0, speed);
        break;
    }
}
#endif

/* Three floats and four halfword angles, for copying pos and rot into prevPos and prevRot. */
typedef struct {
    f32 v[3];
} PropVec3Copy;

typedef struct {
    s16 a[4];
} PropRot4Copy;

/* Sets up a static room prop on its first frame with a 100x100x100 type-0x86 trigger zone around its position, then
   queues the prop for frame work each tick.
   Both games. */
void StaticProp_InitZoneAndQueue(Thing *t) {
    s32 corners[4][2];
#ifdef VERSION_F2
    QuadUnitCorners unit = D_0071E2E0;
#else
    QuadUnitCorners unit = D_006DC750;
#endif
    s32 i;
    Zone *z;

    t->moveFlags = 0x13;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x309;
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1; /* drawn */
        t->castsShadow = 0;
        flmatInit(t->mtx);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
        if (t->def == 1) {
            t->moveFlags &= ~4;
#ifdef VERSION_F2
            t->shadowDef = D_0071E2A0;
#else
            t->shadowDef = D_006DC710;
#endif
        } else {
            t->moveFlags |= 4; /* for this frame: nothing can hit it */
            t->shadowDef = NULL;
        }
        *(PropVec3Copy *)t->prevPos = *(PropVec3Copy *)t->pos;
        *(PropRot4Copy *)t->prevRot = *(PropRot4Copy *)t->rot;
        for (i = 0; i < 4; i++) {
            corners[i][0] = (s32)(t->pos[0] + 50.0f * unit.c[i][0]);
            corners[i][1] = (s32)(t->pos[2] + 50.0f * unit.c[i][1]);
        }
        z = Zone_CreateKind86(corners, (s32)(t->pos[1] - 50.0f), (s32)(t->pos[1] + 50.0f));
#ifdef VERSION_F2
        *(u8 *)&z->unk44 = t->params[0];
        z->u.def = (s32 *)t;
#else
        *(u8 *)&z->u.id = t->params[0];
#endif
        break;
    case 1:
        break;
    }
    Enemy_AddToHittableList(t);
}

/* Plays the sounds of thirty-seven motions of the actor as their listed frames pass, and spatial sound 0x11 every 30
   frames.
   File 1 only. */
void Leechman_PlayMotionEvents(Thing *t, f32 speed) {
    if (gFrameCounter % 30 == 0) {
        request_spatial_actor_sound_bank12(t, 0x11, 0);
    }

    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x14, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xA8, t, 0x13, 6, speed);
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x18, t, 0x13, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0x13, 0, speed);
        Sound_PlayFootstep(0xC, t, 3, speed);
        Sound_PlayFootstep(0xCC, t, 3, speed);
        break;
    case 0x78:
        Enemy_PlaySoundAtFrame(0x70, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xFA, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x1AE, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x50, t, 3, speed);
        Sound_PlayFootstep(0x84, t, 3, speed);
        Sound_PlayFootstep(0xBE, t, 3, speed);
        Sound_PlayFootstep(0x106, t, 3, speed);
        Sound_PlayFootstep(0x15A, t, 3, speed);
        Sound_PlayFootstep(0x1B0, t, 3, speed);
        break;
    case 0x79:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x22, t, 1, speed);
        Sound_PlayFootstep(0x3E, t, 1, speed);
        Sound_PlayFootstep(0x54, t, 1, speed);
        Sound_PlayFootstep(0x76, t, 1, speed);
        Sound_PlayFootstep(0x92, t, 1, speed);
        Sound_PlayFootstep(0xB4, t, 1, speed);
        Sound_PlayFootstep(0xCE, t, 1, speed);
        Sound_PlayFootstep(0xEC, t, 1, speed);
        break;
    case 0x7A:
        Enemy_PlaySoundAtFrame(0, t, 0x13, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x20, t, 1, speed);
        Sound_PlayFootstep(0x4A, t, 1, speed);
        Sound_PlayFootstep(0x60, t, 1, speed);
        break;
    case 0x7B:
        Enemy_PlaySoundAtFrame(0x50, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x7A, t, 0, speed);
        break;
    case 0x7C:
        Enemy_PlaySoundAtFrame(0x28, t, 0x13, 6, speed);
        break;
    case 0x7D:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 3, speed);
        break;
    case 0x7E:
        Enemy_PlaySoundAtFrame(0x12, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x3C, t, 3, speed);
        break;
    case 0x7F:
        Enemy_PlaySoundAtFrame(0xC, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 0, speed);
        break;
    case 0x80:
        Enemy_PlaySoundAtFrame(0x38, t, 8, 0, speed);
        break;
    case 0x81:
        Sound_PlayFootstep(8, t, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x13, 6, speed);
        break;
    case 0x82:
        Enemy_PlaySoundAtFrame(0, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 3, speed);
        break;
    case 0x83:
        Enemy_PlaySoundAtFrame(0x3C, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 3, speed);
        Sound_PlayFootstep(0xD8, t, 3, speed);
        break;
    case 0xC8:
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x20, t, 0xB, 0, speed);
        Sound_PlayFootstep(0x2C, t, 0, speed);
        Sound_PlayFootstep(0x4C, t, 0, speed);
        break;
    case 0xCA:
        Sound_PlayFootstep(0xC, t, 0, speed);
        Sound_PlayFootstep(0x14, t, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xE, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x1C, t, 0, speed);
        Sound_PlayFootstep(0x36, t, 0, speed);
        Sound_PlayFootstep(0x4A, t, 0, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0x18, t, 0xD, 0, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xD, 0, speed);
        break;
    case 0xCE:
        Enemy_PlaySoundAtFrame(0xA, t, 6, 0, speed);
        Sound_PlayFootstep(0x16, t, 0, speed);
        Sound_PlayFootstep(0x2E, t, 0, speed);
        Sound_PlayFootstep(0x4E, t, 0, speed);
        break;
    case 0xCF:
        Sound_PlayFootstep(0x16, t, 0, speed);
        Sound_PlayFootstep(0x20, t, 0, speed);
        break;
    case 0xD0:
        Enemy_PlaySoundAtFrame(0x22, t, 0xD, 0, speed);
        break;
    case 0xD1:
        Enemy_PlaySoundAtFrame(0x16, t, 0xD, 0, speed);
        break;
    case 0xD2:
        Enemy_PlaySoundAtFrame(0x32, t, 6, 0, speed);
        Sound_PlayFootstep(0x40, t, 0, speed);
        Sound_PlayFootstep(0x5A, t, 0, speed);
        Sound_PlayFootstep(0x78, t, 0, speed);
        Sound_PlayFootstep(0xD0, t, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x7E, t, 3, speed);
        Sound_PlayFootstep(0x9C, t, 3, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0x13, 6, speed);
        Enemy_PlaySoundAtFrame(0x8C, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x46, t, 0, speed);
        Sound_PlayFootstep(0x60, t, 0, speed);
        break;
    case 0x12E:
        Sound_PlayFootstep(0xC, t, 0, speed);
        Sound_PlayFootstep(0x20, t, 0, speed);
        Sound_PlayFootstep(0x46, t, 0, speed);
        Sound_PlayFootstep(0x74, t, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, 0x13, 6, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x28, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x24, t, 0, speed);
        Sound_PlayFootstep(0x3A, t, 0, speed);
        Sound_PlayFootstep(0x6C, t, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x1C, t, 0, speed);
        Sound_PlayFootstep(0x36, t, 0, speed);
        Sound_PlayFootstep(0x4E, t, 0, speed);
        Sound_PlayFootstep(0x80, t, 2, speed);
        Sound_PlayFootstep(0x86, t, 2, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x19, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x18, t, 0, speed);
        Sound_PlayFootstep(0x2E, t, 0, speed);
        Sound_PlayFootstep(0x6A, t, 4, speed);
        Sound_PlayFootstep(0x84, t, 2, speed);
        break;
    case 0x132:
    case 0x133:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0x13, 6, speed);
        Sound_PlayFootstep(0x22, t, 4, speed);
        Sound_PlayFootstep(0x50, t, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(2, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0x12, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x16, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0x12, 0, speed);
        break;
    case 0x136:
    case 0x137:
        Enemy_PlaySoundAtFrame(0xA, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0x13, 6, speed);
        break;
    }
}

/* The rat's animation events: in animation 0x66, one of three sounds at random as it starts and one of two at frame
   12. Enemy_RunMotionEvents runs it once a frame for each rat.
   In: t, the rat; speed, how fast its animation plays. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void Rat_PlayMotionEvents(Thing *t, f32 speed) {
    u16 motion = t->layers[0].motion;

    switch (motion) {
    case 0x66:
        if (t->motion != motion) {
            t->motion = motion;
            Enemy_PlaySoundAtFrame(0, t, 2, 3, speed);
        }
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds of an actor motion list as their listed frames pass; motion 0x134 depends on its health.
   File 1 only. */
void GiantBee_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0xA0:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x54, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(2, t, 4, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x2C, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (t->hp > 0) {
            Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        } else {
            Enemy_PlaySoundAtFrame(2, t, 7, 0, speed);
        }
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        break;
    }
}


/* Plays the sounds, surface effects and events of the 6ce actor's motions as their listed frames pass.
   File 1 only. */
void Neptune_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        break;
    case 0x6F:
    case 0x70:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_SetAttackAtFrame(0xE, t, 0, 0x54, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(4, t, 3, 2, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0xD8, t, 0xB, 0, speed);
        Enemy_SetAttackAtFrame(0x60, t, 0, 0x55, speed);
        Enemy_SpawnFloorEffectAtFrame(0x6E, t, 3, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x8C, t, 3, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0xB4, t, 3, 0, 4, speed);
        break;
    case 0xD2:
        Enemy_PlaySoundAtFrame(0xA, t, 3, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0, t, 2, 0, 0xE, speed);
        break;
    case 0xD3:
        Enemy_PlaySoundAtFrame(0x1A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        Enemy_SetAttackAtFrame(0x3E, t, 0, 0x6B, speed);
        break;
    case 0xD4:
        Enemy_PlaySoundAtFrame(0x28, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 0xB, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x96, t, 2, 0, 0xE, speed);
        break;
    case 0xD5:
        Enemy_PlaySoundAtFrame(0x1E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0xB, 0, speed);
        break;
    case 0xD6:
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(0x5A, t, 2, 0, 0xE, speed);
        Enemy_SetAttackAtFrame(0x58, t, 0, 0x6B, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 4, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(2, t, 6, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(4, t, 6, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(8, t, 6, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(4, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0xB, 0, speed);
        Enemy_SpawnFloorEffectAtFrame(4, t, 2, 0, 0xE, speed);
        Enemy_SpawnFloorEffectAtFrame(6, t, 2, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 3, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x1E, t, 2, 0, 0x1A, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 3, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 4, speed);
        Enemy_SpawnFloorEffectAtFrame(0x3C, t, 1, 0, 0x1A, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Plays the sounds of the 6d actor's primary motions as their listed frames pass.
   File 1 only. */
void GiantSpider_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0x10, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        Enemy_PlaySoundAtFrame(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        Enemy_PlaySoundAtFrame(0x14, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        Enemy_PlaySoundAtFrame(0x16, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(0x36, t, 2, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x76, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(0, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        Enemy_PlaySoundAtFrame(8, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 4, 0, speed);
        break;
    }
}
#endif
