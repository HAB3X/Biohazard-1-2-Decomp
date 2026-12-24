/* BOTH GAMES | game > not sorted yet > char_walk_to_spot_steps.c */
/* Character steps that walk to a spot and then slide, climb, fall or play motions there. */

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
#include "model.h"
#include "char_walk_to_spot_steps_decls.h"
#include "enums/condition.h"

/* Puts o's floor under the spot at, keeping o where it is.
   Both games. */
static inline void Char_FloorUnder(DrawObjFull *o, f32 *at) {
    Vec3 keep;

    keep = *(Vec3 *)o->pos;
    *(Vec3 *)o->pos = *(Vec3 *)at;
    o->pos[1] = keep.y;
    Char_UpdateFloor(o);
    *(Vec3 *)o->pos = keep;
}

/* Adds two vectors into d.
   Both games. */
static inline void Vec_AddTo(f32 *d, f32 *a, f32 *b) {
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

#ifdef VERSION_F1
/* Action 0x13 or 0x47 at a door spot, like Char_WalkToSpotThenSlideWithDoorMotion: (0) walks to its stand spot
   (unless within 40), (1) plays the door motion for the action and works out where its root travel will take it,
   (2) slides there over 20 frames (10 at half rate) while the motion plays; for 0x47, passing frame 250 moves on to
   (3), where it keeps playing with unk31[1] set; (0xFF) stands. For 0x47 unk31[1] is left alone until then.
   File 1 only. */
void Char_WalkToSpotThenSlideActions13And47(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0xF;
    o->status |= 0x800000;
    if (o->act[1] != 0x47) {
        o->unk31[1] = 0xFF;
    }
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motionPassed = 0;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            or_primary_motion_track_flags_82(o);
            if (o->flags & 2) {
                switch (o->act[1]) {
                case 0x13:
                    Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC3E0);
                    break;
                case 0x47:
                    Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)&D_006DC3E0[2]);
                    break;
                }
            }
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
        o->motionKind = 0xB;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x13:
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC3E0);
            break;
        case 0x47:
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)&D_006DC3E0[2]);
            break;
        }
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, D_00239D30 * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        o->standPos[0] = o->moveStart[0] + v[0];
        o->standPos[1] = o->moveStart[1] + v[1];
        o->standPos[2] = o->moveStart[2] + v[2];
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->standPos, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
                o->rot[1] = o->moveHeading;
            }
        }
        if (o->act[1] == 0x47 && Motion_PassesFrame(o, 0, 250.0f, 1.0f)) {
            o->act[2]++;
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 3:
        o->unk31[1] = 0xFF;
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_motion_track_flags_82(o);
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
#endif

#ifdef VERSION_F1
/* Action 0x3B or 0x14 at a door spot (motion kind 0xB): (0) walks to its stand spot (unless within 40), (1) plays the
   door motion for the action, works out where the motion's root travel of 20 frames, turned to its heading, will take
   it, (2) slides there and turns to that heading over 20 frames (10 at half rate) while the motion plays, (0xFF)
   stands.
   File 1 only. */
void Char_WalkToSpotThenSlideWithDoorMotion(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0xF;
    o->status |= 0x800000;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motionPassed = 0;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            or_primary_motion_track_flags_82(o);
            if (o->flags & 2) {
                switch (o->act[1]) {
                case 0x14:
                    Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC3F0);
                    break;
                case 0x3B:
                    Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)&D_006DC3F0[2]);
                    break;
                }
            }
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
        o->motionKind = 0xB;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x14:
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC3F0);
            break;
        case 0x3B:
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)&D_006DC3F0[2]);
            break;
        }
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, D_00239D30 * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        o->standPos[0] = o->moveStart[0] + v[0];
        o->standPos[1] = o->moveStart[1] + v[1];
        o->standPos[2] = o->moveStart[2] + v[2];
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->standPos, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
                o->rot[1] = o->moveHeading;
            }
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_motion_track_flags_82(o);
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
#endif

#ifdef VERSION_F1
/* Being knocked down (motion kind 0x28): (0-2) falls with the motion for its condition, unless already lying in
   0x1043 or 0x1044, and then lies in 0x1043; (10) reports who knocked it down when it is ours and lies face up
   (0x1043) or face down (0x1044) by the side its waist is on, (11) for 60 frames (30 at half rate), (13) gets up the
   same way, turning round when face down, (0xFF) stands.
   File 1 only. */
void Char_FallDownLieAndGetUp(DrawObjFull *o) {
    Thing *e;

    o->moveFlags |= 0x18;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 10;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x28;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->status &= ~0xA8;
        o->status |= 0x18;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Player_SetHealthClass(o);
    case 1:
        o->act[2]++;
        switch (o->motion) {
        case 0x1043:
            o->act[2] = 10;
            break;
        case 0x1044:
            o->act[2] = 10;
            break;
        default:
            switch (o->prevCondition) {
            case CONDITION_FINE:
            case CONDITION_CAUTION:
                Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                break;
            case CONDITION_DANGER:
                Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                break;
            case 3:
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            }
            break;
        }
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 10;
            or_primary_motion_track_flags_82(o);
            Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    case 10:
        o->act[2]++;
        o->motionKind = 0x28;
        o->status &= ~0xA8;
        o->status |= 0x18;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        if (is_locally_controlled_actor(o) == 1) {
            e = NULL;
            if (o->hitterType == 2) {
                e = &gEnemyPool[D_0071A031[o->hitterIndex].v];
            }
            if (o->hitterOwnerType == 2) {
                e = &gEnemyPool[D_0071A031[o->hitterOwnerIndex].v];
            }
            if (e != NULL) {
                Log_EventRecordWithValues(0xD, e->kind, e->def);
            }
        }
        switch (o->motion) {
        case 0x1043:
            Actor_AdvanceMotionTracks(o, 1.0f);
            break;
        case 0x1044:
            Actor_AdvanceMotionTracks(o, 1.0f);
            break;
        default:
            or_primary_motion_track_flags_82(o);
            if ((u16)((s16)Geom_HeadingTo(o->pos, ((FlBone **)((Slot1468 *)o->model)->blockTable)[21]->world[3]) -
                      o->rot[1] + 0x4000) < 0x8000) {
                Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
        Actor_SetTrackRestartMarks(o);
        break;
    case 11:
        if (o->timer0 == 0) {
            o->act[2]++;
        } else {
            o->timer0--;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 12:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 13:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        if ((u16)((s16)Geom_HeadingTo(o->pos, ((FlBone **)((Slot1468 *)o->model)->blockTable)[21]->world[3]) -
                  o->rot[1] + 0x4000) < 0x8000) {
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC400);
        } else {
            o->rot[1] += (s16)0x8000;
            Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)&D_006DC400[2]);
        }
        Player_SetHealthClass(o);
        break;
    case 14:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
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
#endif

#ifdef VERSION_F1
/* Actions 0x35, 0x5E and 0x63 (motion kind 0x1A): from the door spot it climbs or drops to 50 above it for door action
   0xE, cycling motion 0x205D up or 0x205E down once per 50 of height (with 20 to spare); then it plays the action's
   motion (0x2060, 0x2061 at the new height, or D_006DC1B8) and stands, action 0x63 going on to action 0x74.
   File 1 only. */
void Char_ClimbToDoorLevelThenPlayAction(DrawObjFull *o) {
    f32 dy;

    o->moveFlags |= 0xF;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        o->motion = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 2;
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->standPos[1];
        o->moveHeading = o->standHeading;
        if (o->doorAction == 0xE) {
            dy = (o->moveStart[1] + 50.0f) - o->pos[1];
            o->timer0 = (u32)((flAbs(dy) + 20.0f) / 50.0f);
            if (o->timer0 == 0) {
                o->act[2] = 2;
                break;
            }
            o->act[2] = 1;
            if (dy < 0.0f) {
                if (o->motion != 0x205E) {
                    or_primary_motion_track_flags_82(o);
                    Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
                }
                Actor_SetTrackRestartMarks(o);
            } else {
                if (o->motion != 0x205D) {
                    or_primary_motion_track_flags_82(o);
                    Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
                }
                Actor_SetTrackRestartMarks(o);
            }
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            if (--o->timer0 == 0) {
                o->act[2]++;
            }
        }
        break;
    case 2:
        o->act[2]++;
        if (o->act[1] == 0x5E) {
            o->pos[1] = o->moveStart[1] + 50.0f;
        }
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x35:
            Char_StartMotion(o, 0x2060, 0.0f, 6.0f);
            break;
        case 0x5E:
            Char_StartMotion(o, 0x2061, 0.0f, 6.0f);
            break;
        case 0x63:
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC1B8);
            break;
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = gOptions.halfRate ? 30 : 60;
        or_primary_motion_track_flags_82(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        switch (o->act[1]) {
        case 0x35:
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
        case 0x5E:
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
        case 0x63:
            o->act[0] = 1;
            o->act[1] = 0x74;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}
#endif

/* Action one, step 0x12 (motion kind 7): walks to its spot (unless within 40), plays D_006FBAD0 sliding where its
   root travel takes it, then D_006FBAD8 until it has moved the spot's walk-on distance, then D_006FBAE0, and stands.
   A motion change makes it stand first.
   File 2 also sets flag 0x10000, starts the first motion with a blend of -16 or -8, reads its own copy of 2 pi
   and at the end runs Scenario_RunSpecialStep instead of finishing a pose job.
   Both games. */
void Char_WalkToSpotThenPlayThreeMotions(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0x1D;
    o->unk31[1] = 0xFF;
#ifdef VERSION_F2
    o->flags |= 0x10000;
#endif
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
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 7;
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
        o->motionKind = 7;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(10.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f), (MotRef *)D_006FBAD0);
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, VER_LABEL(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case 2:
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
    case 3:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006FBAD8);
        Actor_SetTrackRestartMarks(o);
        o->moveSum[2] = flAbs(o->walkOn);
        break;
    case 4:
        Actor_AdvanceMotionTracks(o, 1.0f);
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (o->moveSum[2] <= 0.0f) {
            o->act[2]++;
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 6:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006FBAE0);
        break;
    case 7:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
    case 0xFF:
        VER_LABEL(PoseJob_FinishForPlayer, Scenario_RunSpecialStep)(o); /* File 2 calls its own copy */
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
