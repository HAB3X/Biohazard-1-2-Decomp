/* FILE 1 ONLY | game > player > char_walk_to_spot_then_slide_f1.c */
/* How a character of File 1 walks to a spot and slides into place. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "char_walk_to_spot_then_slide_f1_decls.h"


/* Action 0x25 at a door spot: (0) walks to its stand spot (unless within 40), (1) plays motion D_006D54C8, raises
   its event flag (unkAD6, below 0x200: ours, or anyone's offline) and works out where the motion's root travel of 20
   frames, turned to its heading, will take it, (2) slides there and turns to that heading over 20 frames (10 at
   half rate) while the motion plays, (3) stands.
   match: the second and third offsets are read through byte offsets from v, which loads them before the spot.
   File 2 blends the slide motion in from 16 frames back for character type 2 and 8 for the others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_WalkToSpotThenSlideWithMotion(DrawObjFull *o) {
    f32 v[3];
    s32 n;
    f32 nf;

    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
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
        o->act[2]++;
        o->motionKind = 0x10;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotionRef(o, D_006D54C8, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f);
#else
        Char_StartMotionRef(o, D_006D54C8, 0.0f, 10.0f);
#endif
        if (*(u16 *)o->unkAD6 < 0x200 && (o->kind == gGame.playerNo || is_session_offline() == 1)) {
            EvFlag_PutAsOurs(*(u16 *)o->unkAD6, 1);
        }
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, *(void **)((u8 *)o->model + 0x824));
        /* File 2 reads the other copy of 2 pi */
        flvecRotY(v, VER_LABEL(D_239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        o->moveStart[0] += v[0];
        o->moveStart[1] += *(f32 *)((u8 *)v + 4);
        o->moveStart[2] += *(f32 *)((u8 *)v + 8);
        break;
    case 2:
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
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}
