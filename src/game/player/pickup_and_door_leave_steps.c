/* BOTH GAMES | game > player > pickup_and_door_leave_steps.c */
/* Character steps: aligning for a pick-up, the scripted pick-up, and walking through a door to leave. */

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


/* Action one, step 0x1A: (0) walks to its spot (unless within 40), (10) plays motion 0x204A and slides to where its
   root travel takes it, logging event 0xF when it is ours, (12) turns a quarter left, tells the others and (20)
   holds motion 0x2025. From step 30 it waits for the pickup confirmation (only ours online) and then holds 0x2025.
   A motion change goes back to step 0, or to 20 from step 20 on.
   File 2 sets status bit 0x800, clears unkD10, starts the align with a blend of -16 or -8 and asks its own copies
   of 2 pi and the pickup confirmation.
   Both games. */
void Char_AlignAndHoldForPickUpConfirm(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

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
        o->motionKind = 0xD;
        o->unkD10[0] = VER(1, 0); /* File 2 clears it */
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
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
        o->act[2]++;
        o->motionKind = 0xD;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x204A, 0.0f, VER(-10.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f));
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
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
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 12:
        o->act[2] = 20;
        o->rot[1] += 0x4000;
        Char_SendUpdate(o, 1);
    case 20:
        o->act[2]++;
        o->motionKind = 0xD;
        o->motionSpeed = 1.0f;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2025, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 21:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    case 30:
        o->act[2]++;
        o->motionKind = 9;
        break;
    case 31:
        if (is_session_submode_1_or_2() == 1 && o->kind != gGame.playerNo) {
            break;
        }
        /* File 2 asks its own copy */
        if (VER_LABEL(pickup_confirmation_ui_service(o, 0), pickup_confirmation_ui_service(o))) {
            o->act[2]++;
            o->motionKind = 0xD;
            Char_SendUpdate(o, 1);
        }
        break;
    case 32:
        o->act[2]++;
        Char_StartMotion(o, 0x2025, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 33:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    }
}
