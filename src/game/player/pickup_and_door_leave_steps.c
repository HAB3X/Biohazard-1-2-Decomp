/* BOTH GAMES | game > player > pickup_and_door_leave_steps.c */
/* Characters: getting into place to pick something up and waiting for the player's answer.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "doormot.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "model.h"
#include "pickup_and_door_leave_steps_decls.h"
#include "enums/condition.h"


/* Normal action, step 0x1A: a character walks to its spot beside something, bends to it, and waits for the "pick this
   up?" answer.

   What the player sees: the character steps up to the item, reaches for it and holds that pose while the question is on
   screen.
   When the game runs it: once a frame while the character is in action 1, step 0x1A.
   In: o, the character. standPos and standHeading are the spot. Out: nothing.

   The pieces, by the number in act[2]:
        0        note the spot; within 40 units of it, skip the walk
        (others) walk to the spot
        1, 10    start the reaching animation (0x204A); work out where it will carry the character; note event 0xF
                 in the record of the play if this machine plays the character
        11       ease onto that place and heading over a third of a second (10 frames at 30 a second) while the
                 animation plays
        12, 20   turn a quarter turn, tell the other players, start the holding animation (0x2025)
        21       hold
        30, 31   wait for the answer to the pick-up question (online: only on the machine that plays the character)
        32, 33   start the holding animation again and hold
   A change of animation ordered from outside goes back to piece 0, or to piece 20 from piece 20 on.

   How the games differ: File 2 sets status flag 0x800 in place of 0x20000000, clears unkD10 (File 1 sets it to 1),
   blends the reach in by the character's condition (over 16 sixtieths of a second in danger, else 8; File 1 always
   10), and uses its own copies of two pi and of the question function.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_AlignAndHoldForPickUpConfirm(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. Its own flag
       0x40 goes on (what it does is not known yet), and it can never be hit (the no-hit timer). */
    o->moveFlags |= 0xD;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->status |= VER(0x20000000, 0x800);
    if (Char_TakeMotionChange(o)) {
        if (o->act[2] >= 20) {
            o->act[2] = 20;
        } else {
            o->act[2] = 0;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xD; /* what others see it doing: number 0xD (not named yet) */
        o->unkD10[0] = VER(1, 0); /* File 2 clears it */
        Char_SaveStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 10;
    case 10:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xD; /* what others see it doing: number 0xD (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x204A, 0.0f, VER(-10.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f));
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, VER_LABEL(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(0xF, 0, 0);
        }
        break;
    case 11:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 12:
        o->act[2] = 20;
        o->rot[1] += 0x4000;
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    case 20:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xD; /* what others see it doing: number 0xD (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2025, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 21:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 30:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 9;
        break;
    case 31:
        if (is_session_submode_1_or_2() == 1 && o->kind != gGame.playerNo) {
            break;
        }
        /* File 2 asks its own copy */
        if (VER_LABEL(pickup_confirmation_ui_service(o, 0), pickup_confirmation_ui_service(o))) {
            o->act[2]++; /* on to the next piece */
            o->motionKind = 0xD; /* what others see it doing: number 0xD (not named yet) */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 32:
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, 0x2025, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 33:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    }
}
