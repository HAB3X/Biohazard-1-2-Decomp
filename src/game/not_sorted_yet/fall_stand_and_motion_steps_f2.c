/* FILE 2 ONLY | game > not sorted yet > fall_stand_and_motion_steps_f2.c */
/* File 2 code that has no folder of its own yet: a falling effect, the start of a standing character, a task that plays
 * a sound that follows a place, and four small enemy steps that start or tick a motion. */

#include "common.h"
#include "motionm.h"
#include "options.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "ver.h"
#include "sce.h"
#include "actor_f2.h"
#include "vu0.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "engine_sound_decls.h"
#include "shared_decls.h"
#include "player_movement.h"
#include "enemy_ai.h"
#include "fall_stand_and_motion_steps_f2_decls.h"

/* A falling-pose effect (a body part or an item that tumbles forward and lands). */
typedef struct FallingPose {
    u8 pad00;
    s8 visible; /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step; /* 0x008 */
    u8 pad09[0x28 - 0x9];
    void *owner; /* 0x028: the actor it came from */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3]; /* 0x038 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3]; /* 0x090 */
    u8 pad96[0xC4 - 0x96];
    f32 fallSpeed; /* 0x0C4 */
    u8 padC8[0xD0 - 0xC8];
    f32 gravity; /* 0x0D0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags115; /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floorY; /* 0x170 */
} FallingPose;

/* The smoothing block of a positional sound task: gain and pan move from their old value to a new one over four
   updates. */
typedef struct SoundSmoothing {
    s16 gainFrames; /* 0x00: updates left for the gain */
    s16 panFrames; /* 0x02 */
    s32 gain; /* 0x04: the value sent to the sound */
    s32 pan; /* 0x08 */
    s32 gainTarget; /* 0x0C */
    s32 panTarget; /* 0x10 */
    f32 gainStep; /* 0x14 */
    f32 panStep; /* 0x18 */
    s16 id; /* 0x1C: the sound */
    u8 option; /* 0x1E: the sound option the sound was started with */
    u8 pad1F;
} SoundSmoothing;

typedef struct PositionalSoundTask {
    u8 pad00[8];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 id; /* 0x0C */
    u8 pad0E[0x70 - 0xE];
    f32 pos[3]; /* 0x70: where the sound is */
    u8 pad7C[0x80 - 0x7C];
    SoundSmoothing smooth; /* 0x80 */
} PositionalSoundTask;

void Sound_StartFromBank(void *o, s32 a, s32 b);
void Shot_HideAndFree(void *o);
void request_spatial_actor_sound_bank12(DrawObjFull *owner, s32 sound, s32 a);
s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);
void Actor_SetTrackRestartMarks(DrawObjFull *t);

s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);   /* > 0: the motion has ended */
void Enemy_PlayOrContinueMotion(Thing *t, s32 a);

extern void (*D_00750340[])(ActorF2 *);

/* The actor's rotation and position, copied whole. */
typedef struct Rot4 {
    s16 v[4];
} Rot4;
typedef struct Pos3 {
    f32 v[3];
} Pos3;

/* A falling effect: it starts a fall at speed -2, moves forward by one and a half times its facing and down by the
   fall speed, and when it reaches the floor lands, frees its work area and plays the owner's landing sound.
   File 2 only. */
void Pose_FallForward(FallingPose *e) {
    f32 rot[16];
    f32 moved[3];
    f32 forward[3];
    u8 kind;

    flmatInit(rot);
    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 1; /* drawn */
        e->fallSpeed = -2.0f;
        e->gravity = D_0024917C;
        e->floorY = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        Sound_StartFromBank(e, 3, 1);
        Effect_StartAtTargetBone(e);
        Eff_SpawnBoneFollow65(e);
        break;
    case 1:
        Mtx_RotAngles(e->angle[0], e->angle[1], e->angle[2], rot);
        forward[0] = 0.0f;
        forward[1] = 0.0f;
        forward[2] = 1.0f;
        flvecApplyMat33(moved, forward, rot);
        e->pos[0] += (f32)(1.5 * moved[0]);
        e->pos[2] += (f32)(1.5 * moved[2]);
        e->pos[1] += e->fallSpeed;
        if (e->pos[1] > e->floorY) {
            e->fallSpeed += e->gravity;
            break;
        }
        e->step++;
        e->pos[1] = e->floorY;
        e->flags115 |= 1;
        Shot_HideAndFree(e);
        request_spatial_actor_sound_bank12(e->owner, 7, 0);
        break;
    }
}

/* Puts the character in action 1, step 0 and starts its standing motion.
   File 2 only. */
void Char_StartStanding(DrawObjFull *t) {
    t->unk31[1] = 0xFF;
    t->motionKind = 0; /* what others see it doing: nothing special */
    t->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    /* Back to action 1 (moving about normally), standing. */
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    Char_SaveStart(t); /* remember where it stands as this begins */
    Char_StartMotion(t, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A task for a sound that follows a place: it starts the sound at the volume and pan the listener's position gives
   and, each update, eases them toward the new values over four updates (restarting the sound when the sound option
   changes).
   File 2 only. */
void Sound_StepPositional(PositionalSoundTask *t) {
    SoundSmoothing *s = &t->smooth;
    s32 gain;
    s32 pan;
    s32 optionChanged;
    s32 update;

    switch (t->step) {
    case 0:
        t->step++;
        s->option = gOptions.sound;
        s->id = t->id;
        compute_placed_sound_volume_pan(t->pos, D_0021C954[0], &s->gainTarget, &s->panTarget);
        s->gain = s->gainTarget;
        s->pan = s->panTarget;
        play_bank_sound(2, (u16)s->id, 0, s->gainTarget, s->panTarget, -1, 0);
        change_bank_sound(2, (u16)s->id, 0, s->gainTarget, s->panTarget, 0x2000);
        t->id = 4;
        /* fall through */
    case 1:
        optionChanged = 0;
        if (s->option != gOptions.sound) {
            s->option = gOptions.sound;
            optionChanged = 1;
        }
        compute_placed_sound_volume_pan(t->pos, D_0021C954[0], &gain, &pan);
        if (!optionChanged) {
            if (s->gainTarget != gain) {
                s->gain = s->gainTarget;
                s->gainTarget = gain;
                s->gainFrames = 4;
                s->gainStep = (f32)(s->gainTarget - s->gain) / 4.0f;
            }
            if (s->panTarget != pan) {
                s->pan = s->panTarget;
                s->panTarget = pan;
                s->panFrames = 4;
                s->panStep = (f32)(s->panTarget - s->pan) / 4.0f;
            }
            update = 0;
            if (s->gainFrames != 0) {
                if (--s->gainFrames == 0) {
                    s->gain = s->gainTarget;
                } else {
                    s->gain = (f32)s->gain + s->gainStep;
                }
                update = 1;
            }
            if (s->panFrames != 0) {
                if (--s->panFrames == 0) {
                    s->pan = s->panTarget;
                } else {
                    s->pan = (f32)s->pan + s->panStep;
                }
                update = 1;
            }
        } else {
            update = 1;
            s->gainTarget = gain;
            s->gain = s->gainTarget;
            s->panTarget = pan;
            s->pan = s->panTarget;
        }
        if (update != 0) {
            change_bank_sound(2, (u16)s->id, 0, s->gain, s->pan, 0x2000);
        }
        return;
    }
}

/* Starts a motion from the given frame, blended over 10 frames in action 1, unless it is playing already, in which
   case the animation just goes on.
   File 2 only. */
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            blend = 10.0f;
        }
        Enemy_StartMotionF2(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Step that starts motion 2 in its first phase and keeps the animation going in its second.
   File 2 only. */
void Enemy_PlayMotion2Step(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_PlayOrContinueMotion(t, 2);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Starts the given motion (blended, unless the enemy is in action 0) or lets it go on when it is playing already.
   File 2 only. */
void Enemy_PlayOrContinueMotion(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)gFrameStep;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        Enemy_StartMotionLayers(t, motion, 0.0f, blend);
        return;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Runs one frame of this enemy: saves its previous position and angles, then runs the handler for its action.
   File 2 only. */
void Enemy_RunFrameSavingPlace(ActorF2 *a) {
    a->moveFlags = 0x17;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    *(Pos3 *)a->prevPos = *(Pos3 *)a->pos;
    *(Rot4 *)a->prevRot = *(Rot4 *)a->rot;
    D_00750340[a->act[0]](a);
    apply_variant_e_deltas(a);
}
