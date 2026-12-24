/* BOTH GAMES | game > player > char_slide_into_spot.c */
/* Motion kind 0x30 at a spot 10 ahead of it: walks there (unless within 40), then slides into place on motion
   D_006D5950. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "game.h"
#include "zonerec.h"
#include "relation.h"
#include "uiscreen.h"
#include "model.h"
#include "char_slide_into_spot_decls.h"


/* Motion kind 0x30 at a spot 10 ahead of it: walks there (unless within 40), then slides into place on motion
   D_006D5950. Past frame 130 of it, step 2 goes on to action one state 0xC1, step 3 to 0xBF and step 4 to 0xC0
   (the last two telling the others).
   File 2 starts the slide with a blend of -16 or -8, by the byte at 0xBB2, and reads
   its own copy of 2 pi.
   Both games. */
void Char_SlideIntoSpotThenEndAction(DrawObjFull *o) {
    f32 w[3];
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        w[0] = 10.0f;
        w[2] = 0.0f;
        w[1] = 0.0f;
        flvecRotY(w, VER_LABEL(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)w)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)w)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)w)->z;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
            o->timer0 = 300;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(10.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f), (MotRef *)D_006D5950);
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptionsHalfRate[0] ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, VER_LABEL(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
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
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xC1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 3:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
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
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xBF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_SendUpdate(o, 1);
            break;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 4:
        if (o->timer3 != 0) {
            nf = gOptionsHalfRate[0] ? 10 : 20;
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
        if (o->motionTracks[0].frame >= 130.0f) {
            o->act[0] = 1;
            o->act[1] = 0xC0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_SendUpdate(o, 1);
            break;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
