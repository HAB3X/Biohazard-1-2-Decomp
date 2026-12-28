/* FILE 1 ONLY | game > player > char_wait_by_goal_f1.c */
/* A character waiting in front of its goal, then turning away (File 1). */

#include "common.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_step.h"
#include "char_wait_by_goal_f1_decls.h"

/* Action 0x30 at a spot 10 in front of the goal: walks there (unless within 40), plays motion 0x2001 and slides back
   onto it over 20 frames (10 at half rate); after 300 frames (150 at half rate) plays D_006D5978, then D_006D5990
   turning a quarter right, and finishes.
   File 2 uses its own status bit and its own copy of 2 pi, and starts the wait with a blend of -16 or -8, by
   the byte at 0xBB2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_WaitByGoalThenTurnAway(DrawObjFull *a) {
    f32 delta[3];
    f32 total;

    a->moveFlags |= 0x1F;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        STAND_AGAIN(a, 10.0f);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x30;
        a->startingMotion = 1;
        Char_SaveStart(a);
        a->status |= 0x80000;
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        a->moveStart[0] = a->standPos[0];
        a->moveStart[2] = a->standPos[2];
        a->moveStart[1] = a->pos[1];
        *(u16 *)&a->moveHeading = a->standHeading;
        delta[0] = 10.0f;
        delta[1] = 0.0f;
        delta[2] = 0.0f;
        flvecRotY(delta, D_00239D30 * (f32)(s32)*(u16 *)&a->moveHeading / 65536.0f);
        ((Vec3 *)a->moveStart)->x += ((Vec3 *)delta)->x;
        ((Vec3 *)a->moveStart)->y += ((Vec3 *)delta)->y;
        ((Vec3 *)a->moveStart)->z += ((Vec3 *)delta)->z;
        if (flvecCalcDistance(a->moveStart, a->pos) <= 40.0f) {
            a->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(a, 0);
        break;
    default:
        if (Char_StepToDoorSpot(a, 0)) {
            a->act[2] = 1;
        }
        break;
    case 1:
        a->act[2]++;
        a->timer0 = (gOptionsHalfRate[0] != 0) ? 150 : 300;
        or_primary_motion_track_flags_82(a);
        Char_StartMotion(a, 0x2001, 0.0f, 10.0f);
        *(StepVec3Val *)a->moveSum = *(StepVec3Val *)a->pos;
        *(s16 *)a->unkC4E = a->rot[1];
        a->timer3 = (gOptionsHalfRate[0] != 0) ? 0xA : 0x14;
        break;
    case 2:
        if (a->timer3 != 0) {
            total = (gOptionsHalfRate[0] != 0) ? 0xA : 0x14;
            a->timer3--;
            interpolate_position_smooth(a->pos, a->moveSum, a->moveStart, total - (f32)a->timer3, total);
            Angle_Ease(&a->rot[1], (s16 *)a->unkC4E, &a->moveHeading, total - (f32)a->timer3, total);
            a->rootMove[0] = 0.0f;
            a->rootMove[1] = 0.0f;
            a->rootMove[2] = 0.0f;
            if (a->timer3 == 0) {
                *(StepVec3Val *)a->pos = *(StepVec3Val *)a->moveStart;
                a->rot[1] = a->moveHeading;
            }
        }
        if (--a->timer0 == 0) {
            a->act[2] = 0xFF;
            break;
        }
        Actor_AdvanceMotionTracks(a, 1.0f);
        break;
    case 3:
        a->act[2]++;
        *(StepVec3Val *)a->pos = *(StepVec3Val *)a->moveStart;
        a->rot[1] = a->moveHeading;
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, D_006D5978, 0.0f, 10.0f);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++;
        }
        break;
    case 5:
        a->act[2]++;
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, D_006D5990, 0.0f, 0.0f);
        a->rot[1] -= 0x4000;
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2] = 0xFF;
        }
        break;
    case 7:
    case 0xFF:
        a->status &= ~0x80000;
        STAND_AGAIN(a, 10.0f);
        break;
    }
}
