/* BOTH GAMES | game > not sorted yet > char_walk_to_spot_steps.c */
/* Character steps that begin the same way: the character walks to a set spot, and then does something there (plays a
   long animation, climbs, falls). Most of them settle the character exactly onto the place the animation needs over a
   third of a second (10 frames at 30 a second in normal play; 20 at 60).

   Words: a "step" is one of action 1's numbered steps (action 1 is the normal actions: docs/VALUES.md, "Player
   actions"); each step's pieces are numbered in act[2]. Distances are in game units. Motion numbers such as 0x2050
   (the standing animation) pick one of the character's animations. "@bug" marks a mistake in the original game,
   kept so the game plays the same.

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

#ifdef VERSION_F1
/* Normal action, steps 19 and 71 (0x13 and 0x47): the character walks to its spot and plays one long animation there
   (a scripted move; which scenes use these two steps is not known yet).

   What the player sees: the character steps into place and carries out the move for this step.
   When the game runs it: once a frame while the character is in step 19 or 71.
   In: o, the character. moveStart is the spot. Out: nothing; at the end it stands.
   Name: worked out from what it does.

   The pieces, by the number in act[2]:
        0         within 40 game units of the spot, skip the walk; else start walking
        (others)  walk to the spot
        1         start the step's animation and work out where it will carry the character
        2         ease onto that place and heading over a third of a second (10 frames at 30 a second; 20 at 60)
                  while the animation plays. Step 71 goes on to piece 3 at the animation's frame 250
        3         step 71 only: play on to the end
        0xFF      stand
   Two guards against hits: movement flag 4 ("nothing can hit it") on every frame of both steps, and the hit timer
   (noHitTimer) held at 0xFF, which never counts down. Step 19 holds the timer all through, step 71 only from piece 3.
   Which hits each guard stops is not known yet.

   Games: File 1 only.
   Versions: Japanese. */
void Char_WalkToSpotThenPlayLongMotion(DrawObjFull *o) {
    f32 v[3]; /* how far the animation carries the character, then turned to its heading */
    f32 nf; /* how many frames the easing takes */

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->status |= 0x800000; /* status mark 0x800000 (what it does is not known yet) */
    if (o->act[1] != 0x47) {
        o->noHitTimer = NO_HIT_FOREVER; /* step 0x13: the hit timer never counts down */
    }
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: get ready; close enough already, start at piece 1, else start walking. */
        o->motionKind = 0xB; /* what others see it doing: 0xB, the code of these walk-to-a-spot moves */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionPassed = 0;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            /* the animation must not move it this frame */
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            /* With flag 2 of flags on, start the step's animation now (piece 1 starts it again). The two steps'
               animations are the two entries of D_006DC3E0. */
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
        Char_StepToDoorSpot(o, 0); /* first step of the walk; it sets act[2] to its own numbers (0xF0 and up) */
        break;
    default:
        /* On the way: keep walking; the call answers 1 once the character is on the spot. */
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        /* Piece 1: on the spot; start the step's animation. */
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB; /* what others see it doing: 0xB, the code of these walk-to-a-spot moves */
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
        /* Note where it starts (moveSum) and its heading (easeHeading), and ease over a third of a second (10 frames
           at 30 a second; 20 at 60). Work out how far the animation's base bone moves by its frame 20, turned to the
           heading it must end on (D_00239D30 holds two pi, which turns the game's 0-65535 angle into the maths
           unit). */
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, D_00239D30 * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        /* The place to ease onto: the spot plus that move. */
        o->standPos[0] = o->moveStart[0] + v[0];
        o->standPos[1] = o->moveStart[1] + v[1];
        o->standPos[2] = o->moveStart[2] + v[2];
        break;
    case 2:
        /* Piece 2: each frame move a little nearer the place and heading (smoothly, from where it started), with
           the animation's own move held at zero; on the last frame set them exactly. */
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->standPos, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
                o->rot[1] = o->moveHeading;
            }
        }
        /* Step 71 goes on to piece 3 as the animation passes its frame 250; the end of the animation finishes. */
        if (o->act[1] == 0x47 && Motion_PassesFrame(o, 0, 250.0f, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 3:
        /* Piece 3 (step 71): play on to the end, the hit timer now held too. */
        o->noHitTimer = NO_HIT_FOREVER; /* the hit timer never counts down */
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* Finished: stand. */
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
/* Normal action, steps 20 and 59 (0x14 and 0x3B): as steps 19 and 71 (the function above), but the character casts
   no shadow, holds its hit timer all through, and takes its two animations from another list in the program's data
   (D_006DC3F0).

   What the player sees: the character steps into place and carries out the move for this step.
   When the game runs it: once a frame while the character is in step 20 or 59.
   In: o, the character. moveStart is the spot. Out: nothing; at the end it stands. The pieces are those of
   Char_WalkToSpotThenPlayLongMotion, without piece 3; its easing also takes a third of a second.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_WalkToSpotPlayLongMotionNoShadow(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->status |= 0x800000; /* status mark 0x800000 (what it does is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* the hit timer never counts down */
    o->castsShadow = 0; /* no shadow under it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: as in the function above. */
        o->motionKind = 0xB; /* what others see it doing: 0xB, the code of these walk-to-a-spot moves */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionPassed = 0;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            /* the animation must not move it this frame */
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            /* With flag 2 of flags on, start the step's animation now (piece 1 starts it again). */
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
        Char_StepToDoorSpot(o, 0); /* first step of the walk; it sets act[2] to its own numbers (0xF0 and up) */
        break;
    default:
        /* On the way: keep walking; the call answers 1 once the character is on the spot. */
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        /* Piece 1: on the spot; start the step's animation. */
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB; /* what others see it doing: 0xB, the code of these walk-to-a-spot moves */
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
        /* Note where it starts (moveSum) and its heading (easeHeading), and ease over a third of a second (10 frames
           at 30 a second; 20 at 60), as in the function above. */
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, D_00239D30 * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        /* The place to ease onto: the spot plus that move. */
        o->standPos[0] = o->moveStart[0] + v[0];
        o->standPos[1] = o->moveStart[1] + v[1];
        o->standPos[2] = o->moveStart[2] + v[2];
        break;
    case 2:
        /* Piece 2: each frame move a little nearer the place and heading (smoothly, from where it started), with
           the animation's own move held at zero; on the last frame set them exactly. */
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->standPos, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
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
        /* Finished: stand. */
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

   What the player sees: the character collapses, lies in one of its two lying poses (face up or face down) for a
   second, and gets to its feet.
   When the game runs it: once a frame while the character is in this step.
   In: o, the character. Out: nothing; at the end it stands.
   Name: worked out from what it does.

   The pieces, by the number in act[2]:
        0, 1    fall, with the animation for its condition (skipped when it is already lying); 0 runs on into 1
        2       play the fall, then lie in the first lying pose (motion 0x1043)
        10      note in the player's file which enemy knocked it down (for the character played on this machine);
                lie in one of the two lying poses (motion 0x1043 or 0x1044), by which side its waist (bone 21) is on
        11      lie for one second (30 frames at 30 a second; 60 at 60)
        12      play the lying animation to its end
        13      get up, turning round first from pose 0x1044
        14      play the get-up animation
        0xFF    stand
   A change of animation ordered from outside sends it straight to piece 10.

   Games: File 1 only.
   Versions: Japanese. */
void Char_FallDownLieAndGetUp(DrawObjFull *o) {
    Thing *e;

    o->moveFlags |= 0x18; /* for this frame: it moves as far as its animation does, and movement flag 0x10 (what it
                             does is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* the hit timer never counts down */
    /* If it was just told to change its animation, lie down at once (piece 10). */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 10;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x28; /* what others see it doing: lying down for a while (0x28) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* status marks 0x80, 0x20 and 8 off, 0x10 and 8 on (what they do here is not known yet) */
        o->status &= ~0xA8;
        o->status |= 0x18;
        /* the animation must not move it this frame */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        Player_SetHealthClass(o); /* work out fine / caution / danger from its health */
        /* No "break": the game goes straight on into piece 1 in the same frame. */
    case 1:
        /* Piece 1: already in a lying pose, go to piece 10. Otherwise the fall for its condition last frame:
           fine or caution 0x1024, danger 0x1025, condition 3 (set while status mark 8 is on; no name yet) 0x1026. */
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
        /* Tilt from upright (0) to flat (1) evenly over the fall (half as many frames at 30 frames a second). */
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame);
        break;
    case 2:
        /* Piece 2: play the fall; at its end lie in pose 0x1043 and go to piece 10. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 10;
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    case 10:
        /* Piece 10: lie down for a second. */
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x28; /* what others see it doing: lying down for a while (0x28) */
        o->status &= ~0xA8; /* the same status marks as in piece 0 */
        o->status |= 0x18;
        o->timer0 = gOptions.halfRate ? 30 : 60; /* one second */
        /* The character played on this machine: if an enemy (hitter type 2, ACTOR_TYPE_ENEMY) knocked it down, or
           owns what did, add file event 13 (0xD, "knocked down by an enemy") to the player's file with that enemy's
           type and its record number. A table in the program's data (D_0071A031) turns a hitter number into a place in
           the enemy list. */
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
            /* Not lying yet: lie in pose 0x1043 when its waist (bone 21) lies within a quarter turn ahead of it,
               else 0x1044. */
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
        /* Piece 11: count the second down. */
        if (o->timer0 == 0) {
            o->act[2]++; /* on to the next piece */
        } else {
            o->timer0--;
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 12:
        /* Piece 12: play the lying animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 13:
        /* Piece 13: get up, with the first get-up animation of D_006DC400 (waist ahead), or turn round half a
           turn and use the second with no blend. */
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
        /* Piece 14: play the get-up animation. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* Finished: stand. */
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
/* Normal action, steps 53, 94 and 99 (0x35, 0x5E and 0x63): the character climbs up or down to the level of a door
   spot, then plays the step's animation.

   What the player sees: at a ladder-like door (door action 14, 0xE) the character climbs, 50 game units for each
   round of the climbing animation (motion 0x205E down, 0x205D up), until it is level with where it is going; then it
   plays the step's animation and steps off. At other doors it skips the climb.
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing; at the end it stands, or (step 99) goes on to step 116 (0x74).
   Name: worked out from what it does.

   The pieces, by the number in act[2]:
        0     get ready; door action 14 with height to climb: start climbing (piece 1), else piece 2
        1     climb, one round per 50 game units
        2     start the step's own animation (motion 0x2060 for step 53, 0x2061 for step 94, or the one named in the
              program's data at D_006DC1B8 for step 99)
        3     play it
        0xFF  one second in which it cannot be hit (30 frames at 30 a second; 60 at 60), then stand (or step 116)

   Games: File 1 only.
   Versions: Japanese. */
void Char_ClimbToDoorLevelThenPlayAction(DrawObjFull *o) {
    f32 dy;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->noHitTimer = NO_HIT_FOREVER; /* the hit timer never counts down */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        o->motion = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: get ready. Piece 2 comes next unless a climb is started below. */
        o->act[2] = 2;
        /* What others see it doing: moving to another place (0x1A: a door, a lift or a drop). */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->standPos[1];
        o->moveHeading = o->standHeading;
        /* Door action 14: count the rounds of climbing to the spot's height (plus 50 game units): the distance plus
           20, divided by 50, with the part after the point dropped, so a last part of 30 or more counts as one more
           round. None: piece 2. */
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
        /* Piece 1: each time the climbing animation ends a round, one fewer to go. */
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            if (--o->timer0 == 0) {
                o->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        /* Piece 2: start the step's own animation (step 94 first sets its height 50 game units above the spot). */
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
        /* Piece 3: play it to its end. */
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* Finished: one second in which it cannot be hit; steps 53 and 94 stand, step 99 goes on to step 116
           (0x74). */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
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

/* Normal action, step 18 (0x12): the character walks to its spot and plays three animations in a row.

   What the player sees: the character steps into place, plays the first animation while it is settled exactly onto the
   spot, walks on a set distance with the second, and finishes with the third.
   When the game runs it: once a frame while the character is in step 18.
   In: o, the character. Out: nothing; at the end it stands. A change of animation ordered from outside puts it back in
   action 1, standing, at piece 1; but nothing returns there, so the switch below runs piece 1 of this step at once and
   starts the first animation over the standing one.
   @bug: a mistake in the original game, kept: the stand does not stick.
   Name: worked out from what it does.

   The pieces, by the number in act[2]:
        0        get ready; within 40 game units of the spot go to piece 1, else start walking
        (others) walk to the spot
        1, 2     the first animation, easing onto the spot over a third of a second (10 frames at 30 a second; 20 at
                 60)
        3, 4     the second, until it has walked walkOn game units
        5        the second to its end
        6, 7     the third
        8, 0xFF  stand (piece 8 is never set; it shares the finish)

   How the games differ: File 2 also sets the character's flag 0x10000 (what it does is not named yet), blends the
   first animation in by condition
   (a blend of -16 in danger, else -8), reads two pi from its own stored copy, and at the end runs
   Scenario_RunSpecialStep where File 1 finishes a job with an object.

   Games: Both games.
   Versions: Japanese. */
void Char_WalkToSpotThenPlayThreeMotions(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    /* for this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does, flag 0x10 (not
       known yet) */
    o->moveFlags |= 0x1D;
    o->noHitTimer = NO_HIT_FOREVER; /* the hit timer never counts down */
#ifdef VERSION_F2
    o->flags |= 0x10000;
#endif
    /* A change of animation ordered from outside: stand (see the @bug above). */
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
        /* Piece 0: get ready; note the spot and heading from standPos and standHeading. */
        o->motionKind = 7; /* what others see it doing: 7, the code of this three-animation move */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0); /* first step of the walk; it sets act[2] to its own numbers (0xF0 and up) */
        break;
    default:
        /* On the way: keep walking; the call answers 1 once the character is on the spot. */
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        /* Piece 1: on the spot; start the first animation and work out where it carries the character. */
        o->act[2]++; /* on to the next piece */
        o->motionKind = 7; /* what others see it doing: 7, as above */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(10.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f),
                            (MotRef *)D_006FBAD0);
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, VER_LABEL(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case 2:
        /* Piece 2: each frame move a little nearer the place and heading (smoothly, from where it started), with
           the animation's own move held at zero; on the last frame set them exactly. */
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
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
        /* Piece 3: the second animation; it walks walkOn units (moveSum[2] counts them down in piece 4). */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006FBAD8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->moveSum[2] = flAbs(o->walkOn);
        break;
    case 4:
        /* Piece 4: walk on until the distance is used up. */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (o->moveSum[2] <= 0.0f) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        /* Piece 5: play the second animation to its end. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 6:
        /* Pieces 6 and 7: the third animation, to its end. */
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
        /* Finished: File 1 finishes its job with an object, File 2 runs Scenario_RunSpecialStep; then stand. */
        VER_LABEL(PoseJob_FinishForPlayer, Scenario_RunSpecialStep)(o);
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
