/* BOTH GAMES | game > not sorted yet > char_walk_to_spot_steps.c */
/* Character steps that begin the same way: the character walks to a set spot, and then does something there (plays a
   long animation, climbs, falls). Most of them settle the character exactly onto the place the animation needs over 20
   frames of game time.

   How the games differ: Four of the five steps here are File 1's.

   Games: Both games.
   Versions: Japanese. */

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

/* Looks up the floor under another place for a character, without moving the character.

   Games: Both games.
   Versions: Japanese. */
static inline void Char_FloorUnder(DrawObjFull *o, f32 *at) {
    Vec3 keep;

    keep = *(Vec3 *)o->pos;
    *(Vec3 *)o->pos = *(Vec3 *)at;
    o->pos[1] = keep.y;
    Char_UpdateFloor(o);
    *(Vec3 *)o->pos = keep;
}

/* Adds two sets of three numbers: d = a + b.

   Games: Both games.
   Versions: Japanese. */
static inline void Vec_AddTo(f32 *d, f32 *a, f32 *b) {
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

#ifdef VERSION_F1
/* Normal action, steps 0x13 and 0x47: the character walks to its spot and plays one long animation there.

   What the player sees: the character steps into place and carries out the move for this step.
   When the game runs it: once a frame while the character is in step 0x13 or 0x47.
   In: o, the character. moveStart is the spot. Out: nothing; at the end it stands.

   The pieces, by the number in act[2]:
        0         within 40 units of the spot, skip the walk; else start walking
        (others)  walk to the spot
        1         start the step's animation and work out where it will carry the character
        2         ease onto that place and heading over 20 frames while the animation plays. Step 0x47 goes on to
                  piece 3 at frame 250
        3         step 0x47 only: play on, with the hit timer at 0xFF too
        0xFF      stand
   Two guards against hits: both steps set movement flag 4 ("nothing can hit it") on every frame; step 0x13 also keeps
   its hit timer (unk31[1], the byte other files call noHitTimer) at 0xFF all through, step 0x47 only from piece 3.
   Which hits each guard stops is not known yet.

   Games: File 1 only.
   Versions: Japanese. */
void Char_WalkToSpotThenSlideActions13And47(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->status |= 0x800000;
    if (o->act[1] != 0x47) {
        o->unk31[1] = 0xFF;
    }
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionPassed = 0;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
            o->act[2]++; /* on to the next piece */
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
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}
#endif

#ifdef VERSION_F1
/* Normal action, steps 0x14 and 0x3B: the character walks to its spot and plays one long animation there, with no
   shadow.

   What the player sees: the character steps into place and carries out the move for this step.
   When the game runs it: once a frame while the character is in step 0x14 or 0x3B.
   In: o, the character. moveStart is the spot. Out: nothing; at the end it stands. The pieces are those of
   Char_WalkToSpotThenSlideActions13And47, without piece 3.

   Games: File 1 only.
   Versions: Japanese. */
void Char_WalkToSpotThenSlideWithDoorMotion(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->status |= 0x800000;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionPassed = 0;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB; /* what others see it doing: number 0xB (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}
#endif

#ifdef VERSION_F1
/* A character falls down, lies there, and gets up.

   What the player sees: the character collapses, lies on its back or its front for a second, and gets to its feet.
   When the game runs it: once a frame while the character is in this step.
   In: o, the character. Out: nothing; at the end it stands.

   The pieces, by the number in act[2]:
        0 to 2  fall, with the animation for its condition (skipped when it is already lying)
        10      note in the record of the play who knocked it down (for the character played on this machine); lie
                face up (0x1043) or face down (0x1044), by which side its waist is on
        11      lie for 60 frames of game time
        13      get up, turning round first if it lay face down
        0xFF    stand

   Games: File 1 only.
   Versions: Japanese. */
void Char_FallDownLieAndGetUp(DrawObjFull *o) {
    Thing *e;

    o->moveFlags |= 0x18; /* for this frame: it moves as far as its animation does, flag 0x10 (not known yet) */
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 10;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x28; /* what others see it doing: number 0x28 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->status &= ~0xA8;
        o->status |= 0x18;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Player_SetHealthClass(o); /* work out fine / caution / danger from its health */
    case 1:
        o->act[2]++; /* on to the next piece */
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
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    case 10:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x28; /* what others see it doing: number 0x28 (not named yet) */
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
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            break;
        case 0x1044:
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            break;
        default:
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            if ((u16)((s16)Geom_HeadingTo(o->pos, ((FlBone **)((Slot1468 *)o->model)->blockTable)[21]->world[3]) -
                      o->rot[1] + 0x4000) < 0x8000) {
                Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 11:
        if (o->timer0 == 0) {
            o->act[2]++; /* on to the next piece */
        } else {
            o->timer0--;
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 12:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 13:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        if ((u16)((s16)Geom_HeadingTo(o->pos, ((FlBone **)((Slot1468 *)o->model)->blockTable)[21]->world[3]) -
                  o->rot[1] + 0x4000) < 0x8000) {
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC400);
        } else {
            o->rot[1] += (s16)0x8000;
            Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)&D_006DC400[2]);
        }
        Player_SetHealthClass(o); /* work out fine / caution / danger from its health */
        break;
    case 14:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}
#endif

#ifdef VERSION_F1
/* Normal action, steps 0x35, 0x5E and 0x63: the character climbs up or down to the level of a door spot, then plays the
   step's animation.

   What the player sees: the character climbs (one rung-length of 50 units for each round of the climbing animation)
   until it is level with where it is going, then steps off.
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing; at the end it stands, or (step 0x63) goes on to step 0x74.

   Games: File 1 only.
   Versions: Japanese. */
void Char_ClimbToDoorLevelThenPlayAction(DrawObjFull *o) {
    f32 dy;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        o->motion = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 2;
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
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
                    /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                    or_primary_motion_track_flags_82(o);
                    Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
                }
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            } else {
                if (o->motion != 0x205D) {
                    /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                    or_primary_motion_track_flags_82(o);
                    Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
                }
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            }
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            if (--o->timer0 == 0) {
                o->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        o->act[2]++; /* on to the next piece */
        if (o->act[1] == 0x5E) {
            o->pos[1] = o->moveStart[1] + 50.0f;
        }
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        switch (o->act[1]) {
        case 0x35:
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        case 0x5E:
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        case 0x63:
            o->act[0] = 1;
            o->act[1] = 0x74;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        break;
    }
}
#endif

/* Normal action, step 0x12: the character walks to its spot and plays three animations in a row.

   What the player sees: the character steps into place, plays the first animation while it is settled exactly onto the
   spot, walks on a set distance with the second, and finishes with the third.
   When the game runs it: once a frame while the character is in step 0x12.
   In: o, the character. Out: nothing; at the end it stands. A change of animation ordered from outside puts it back in
   action 1, standing, at piece 1; but nothing returns there, so the switch below runs piece 1 of this step at once and
   starts the first animation over the standing one. @bug (in the original game): the stand does not stick.

   How the games differ: File 2 also sets flag 0x10000, blends the first animation by character type, has its own copy
   of two pi, and at the end runs Scenario_RunSpecialStep where File 1 finishes a job with an object.

   Games: Both games.
   Versions: Japanese. */
void Char_WalkToSpotThenPlayThreeMotions(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    /* for this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does, flag 0x10 (not
       known yet) */
    o->moveFlags |= 0x1D;
    o->unk31[1] = 0xFF;
#ifdef VERSION_F2
    o->flags |= 0x10000;
#endif
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 7; /* what others see it doing: number 7 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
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
        o->act[2]++; /* on to the next piece */
        o->motionKind = 7;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006FBAD8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->moveSum[2] = flAbs(o->walkOn);
        break;
    case 4:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (o->moveSum[2] <= 0.0f) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}
