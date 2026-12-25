/* BOTH GAMES | game > enemies > licker > licker_jump_down.c */
/* Licker (type 0): action 1, the step in which it jumps down to the floor (Licker_JumpDownStep).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "alpha_hunter_actions.h"
#include "giant_moth.h"

#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
#endif

/* The members of a dropping actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xAC];
    f32 fallSpeed;
    u8 padB0[0xD0 - 0xB0];
    f32 gravity;
    u8 padD4[VER(0xBA3, 0xBBB) - 0xD4];
    s8 posture;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[VER(0xC2B, 0xC48) - VER(0xBA6, 0xBBE)];
    s8 unkC2B;
    u8 padC2C[VER(0xC36, 0xC54) - VER(0xC2C, 0xC49)];
    s8 unkC36;
    u8 padC37[VER(0xC40, 0xC5C) - VER(0xC37, 0xC55)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    u8 padD0C[VER(0xD2C, 0xD44) - VER(0xD0C, 0xD24)];
    f32 surfaceOfs;
} DropView;


void Licker_ChooseNextAction(DrawObjFull *o);
void Licker_SetMotion(DrawObjFull *t, s32 motion,
                                                                                     f32 start);
void Licker_LeaveRestingPoseStep(DrawObjFull *t);

void Char_BounceHeadingOffWall(Actor *o, f32 *v);
void Licker_StartFall(DrawObjFull *o, f32 height, f32 speed);

/* Action 1, step 14 (File 2: step 11). Jumps down to the floor: motion 0x12, then 0x13 stretched to the length of
   the fall, lands in motion 0x14 and picks the next action.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_JumpDownStep(DrawObjFull *o) {
    DropView *v = (DropView *)o;
    f32 height;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x12, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            v->unkBA5 = 1;
            Licker_SetMotion(o, 0x13, 0.0f);
            height = o->pos[1] - v->surfaceOfs;
            v->dropHeight = height;
            if (height == 0.0f) {
                v->dropHeight = kEpsilon;
            }
            Licker_StartFall(o, v->dropHeight, -10.0f);
            o->timer1 *= gFrameStep;
        }
        break;
    case 2:
        v->unkBA5 = 1;
        v->fallSpeed -= v->gravity;
        o->pos[1] += v->fallSpeed;
        if (Actor_AdvanceMotionTracks(o, 20.0f / (f32)o->timer1) > 0) {
            o->act[2]++; /* on to the next piece */
            v->posture = 0;
            Char_BounceHeadingOffWall(&o->actor, v->refVec);
            o->pos[1] = v->surfaceOfs;
            Licker_SetMotion(o, 0x14, 0.0f);
            v->unkC36 = 7;
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Licker_ChooseNextAction(o);
        }
        break;
    case 10:
    case 11:
        Licker_LeaveRestingPoseStep(o);
        break;
    }
}
