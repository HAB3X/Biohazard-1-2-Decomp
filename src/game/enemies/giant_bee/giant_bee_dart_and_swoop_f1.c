/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_dart_and_swoop_f1.c */
/* The giant bee (enemy type 6), File 1's own: its dart attack (action 2, step 0) and its move in a swoop, and lining it
   up with its surface. File 2's copies are in giant_bee_dart_and_swoop_f2.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "ver.h"
#include "object.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_giant_bee_decls.h"
#include "shared_decls.h"
#include "bee_tail.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
void GiantBee_CommitMovement(Thing *t);

/* Lines the bee's body up with the surface it holds on to and moves it by this frame's pushes
   (GiantBee_CommitMovement). While it moves onto another surface (action 1, step 7) its drawing matrix (the grid of
   numbers that places it on screen) first gets its new position.
   When the game runs it: through Enemy_AlignToFloorByType, when a message from another player's machine moves the bee
   (online); you see the bee jump to where the other machine has it. In: t, the bee. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_ApplyTiltAndMove(Thing *t) {
    BeeTail *bee = (BeeTail *)t;

    if (t->act[0] == GIANT_BEE_ACT_MOVE && t->act[1] == 7) {
        /* The matrix's place (its last column) is the bee's position. */
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    Quat_AlignToAxis(bee->alignQuat, &bee->refVec.x, t->posture);
    GiantBee_CommitMovement(t);
}

/* Moves the bee one frame along its flight heading in a swoop. Its move swings up and down,
   turning round every 12 frames, and its forward speed grows each frame up to 40 game units a frame. Over a floor it
   never goes below the floor height.

   When the game runs it: each frame of the swoop (GiantBee_SwoopAndBob). In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_MoveInSwoop(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    Vec3 d;

    /* Up and down, turning round every 12 frames; forward, at most 40. */
    bee->swoop.y += t->accel[1];
    if (--bee->swoopTimer <= 0) {
        bee->swoopTimer = 12;
        t->accel[1] = -t->accel[1];
    }
    bee->swoop.z += t->accel[2];
    if (!(bee->swoop.z < 40.0f)) {
        bee->swoop.z = 40.0f;
    }
    /* Move along its flight heading (two pi / 65536 turns the game's angle into radians). */
    d = bee->swoop;
    flvecRotY(&d.x, kTwoPi * (f32)(s32)(u16)t->turnStep / 65536.0f);
    t->pos[0] += d.x;
    t->pos[1] += d.y;
    t->pos[2] += d.z;
    if (t->floorKind != FLOOR_KIND_NONE && t->pos[1] < bee->lowerHeight) {
        t->pos[1] = bee->lowerHeight;
    }
}

void Sound_StartFromBank(Thing *t, u8 sound, s32 a);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
s32 Enemy_HasTouchedCharacter(Thing *t);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut, Vec3 *pointOut, s16 yawOffset, f32 len);
void GiantBee_PlayMotionNoBlend(Thing *t, s32 m, f32 d);
void GiantBee_FlyOn(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);

/* Action 2, step 0: the bee's dart. It rises 2 game units a frame for 15 frames (half a second) while it turns to face
   its target (at most about 11 degrees a frame), takes aim (its aim motion, 0xB), then darts down and forward (25 game
   units each a frame) with a buzz (sound 0x6D of its bank) for up to 10 frames (a third of a second). Its body can
   touch during the dart. When it touches someone it stings (its sting sound, 8); time up or a wall within 50 game
   units also ends the dart. It never goes below the floor. Then it turns half way round and flies on (GiantBee_FlyOn).
   With no target it does nothing.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start; 1 rise and aim; 2 take aim; 3 dart; 4 pull out.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_DartAttackStep(Thing *t) {
    Vec3 hit;
    Vec3 normal;
    Vec3 v;
    void *tg = t->target;
    t->posture = 3; /* in the air */
    t->noFloor = 1; /* it is not put on the floor */
    if (tg != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            t->timer1 = 0xF;
            t->accel[1] = 2.0f;
            GiantBee_PlayMotion(t, 8, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            break;
        case 1:
            /* Rise and turn toward the target (at most 0x800 a frame); then take aim. */
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
            t->pos[1] += t->accel[1];
            t->rot[1] += S16_ClampAbs(t->targetAngle, 0x800);
            if (--t->timer1 <= 0) {
                t->act[2]++; /* on to the next piece */
                GiantBee_PlayMotion(t, 0xB, 0.0f);
                Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            }
            break;
        case 2:
            /* At frame 24: dart along its heading (gGiantBeeDartMove: down 25, forward 25) for 10 frames. */
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
            if (!(t->layers[0].frame < 24.0f)) {
                t->act[2]++; /* on to the next piece */
                v = gGiantBeeDartMove;
                flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
                *(Vec3 *)t->accel = v;
                t->timer1 = 0xA;
                t->contactFlags &= 0xFE; /* its body counts in hits and collision again */
                Sound_StartFromBank(t, 0x6D, 1);
            }
            break;
        case 3:
            /* Dart; never below the floor. */
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
            Vec3_Add((f32 *)t->pos, (f32 *)t->pos, t->accel);
            if (t->floorKind != FLOOR_KIND_NONE) {
                if (!(t->floorY < t->pos[1])) {
                    t->pos[1] = t->floorY;
                }
            }
            /* Touched someone: sting. Time up or a wall near: stop. Either way it pulls out (motion 0xC). */
            if (Enemy_HasTouchedCharacter(t)) {
                t->act[2]++; /* on to the next piece */
                t->contactFlags |= 1; /* left out of hits and collision */
                request_spatial_actor_sound_bank12(t, 8, 0);
                GiantBee_PlayMotion(t, 0xC, 0.0f);
            } else if (--t->timer1 <= 0 ||
                    GiantBee_FindWallAhead(t, &hit, &normal, 0, 50.0f)) {
                t->act[2]++; /* on to the next piece */
                t->contactFlags |= 1; /* left out of hits and collision */
                GiantBee_PlayMotion(t, 0xC, 0.0f);
            }
            break;
        case 4:
            /* Pulled out: turn half way round, fly and go on. */
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
                t->rot[1] += (s16)0x8000;
                GiantBee_PlayMotionNoBlend(t, 2, 48.0f);
                GiantBee_FlyOn(t);
            }
            break;
        }
    }
}
