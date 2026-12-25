/* BOTH GAMES | game > player > push and scripted > door_entry_and_revive.c */
/* Steps of action 1 (the character's normal moving about) at doors and at heavy objects that can be pushed: getting
   into place, the moves themselves, and ending them. All but Char_WalkToSpotThenPlayDoorEntry are File 2's own copies
   of File 1 steps in push_and_scripted.c; each says how it differs.

   Frames: 60 a second; with gOptions.halfRate the game runs at 30 and halves its frame counts.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "game.h"
#include "savedtarget.h"
#include "relation.h"
#include "room.h"
#include "vu0.h"
#include "task.h"
#include "doormot.h"
#ifdef VERSION_F2
/* File 2's own versions of these. */
#define Player_StartZModelTask start_door_slide_along_z_task
#endif
#include "door_entry_and_revive_decls.h"
#include "enums/condition.h"


#ifdef VERSION_F2
/* Steps 0x71 to 0x73 of action 1 (File 2's copy of Char_GoToDoorAndStartModel): the character goes to a door's spot,
   starts the door moving and plays the step's animation, then stands.

   What the player sees: the character steps up to the door and works it; in step 0x71 the door slides, in step 0x72 it
   swings.
   When the game runs it: once a frame while the character is in one of these steps (File 2's step table).
   In: o, the character. Out: nothing; at the end it stands.
   Name: worked out from what it does.
   Code note: written this way so it rebuilds the original exactly (match: k is left unset for the other values of
   act[1]; the original reads an unset register there too, so step 0x73 starts no door).

   Games: File 2 only.
   Versions: Japanese. */
void Char_GoToDoorAndStartModelF2(DrawObjFull *o) {
    u16 k;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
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
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2C; /* what others see it doing: number 0x2C (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0); /* the first step towards the spot */
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) { /* there: on to piece 1 */
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x71:
            k = 0;
            Player_StartZModelTask(o, o->doorModel, 0); /* the door's model slides with the character */
            break;
        case 0x72:
            k = 1;
            Player_StartYawModelTask((u8 *)o, o->doorModel, 0);
            break;
        }
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            /* File 2 blends in from 16 frames back in danger, 8 otherwise */
            Char_StartMotionRef(o, 0.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f,
                                (MotRef *)(D_0071DC90 + k * 8));
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)(D_0071DC90 + k * 8));
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* the animation has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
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

#ifdef VERSION_F2
/* Step 0x7F of action 1 (File 2's copy of Char_GoToSpotThenPlayMotion): the character walks to a set spot, plays one
   animation there (D_0071DD10) with no shadow, and goes on to step 0x81, sitting against a wall (struck_f2.c also ends
   in step 0x81).

   What the player sees: the character walks to its place and settles down into the sitting pose. Which scenes use this
   step is not known yet.
   When the game runs it: once a frame while the character is in step 0x7F (the step table jtbl_006DED10).
   In: o, the character. standPos and standHeading are the spot. Out: nothing. Pieces, by act[2]:
     0 and others  walk to the spot (Char_StepToDoorSpot); there, piece 1
     1             start the animation, blended in from 16 frames back in danger, 8 otherwise
     2             play it to its end
     0xFF          go on to step 0x81
   While it plays: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation does,
   and movement flag 0x10 (not known yet) is set. What others see it doing is motion kind 0x31 (not named yet).
   Name: worked out from what it does.

   How the games differ: File 2 sets status bit 0x2000 (File 1: 0x800000) and its blend depends on danger (File 1: 10
   for all).

   Games: File 2 only.
   Versions: Japanese. */
void Char_GoToSpotThenPlayMotionF2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    o->castsShadow = 0; /* no shadow while it plays */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0); /* the first step towards the spot */
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) { /* there: on to piece 1 */
            o->act[2] = 1;
        }
        break;
    case 1:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        /* File 2 blends in from 16 frames back in danger, 8 otherwise */
        Char_StartMotionRef(o, 0.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f, (MotRef *)D_0071DD10);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* the animation has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Steps 0x82 and 0x83 of action 1 (File 2's play_side_motion_and_classify_collision): the character moves sideways,
   one way or the other, with no shadow.

   What the player sees: the character edges sideways until something stops it.
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing. Each frame it tests what lies to that side: the answer stops the move or sends
   the character on to step 0x80.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_EdgeSideways(DrawObjFull *o) {
    s32 angle;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    o->moveFlags |= 0x17;
    o->castsShadow = 0; /* no shadow while it plays */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)(D_0071DD10 + (o->act[1] == 0x82 ? 2 : 3) * 8));
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        angle = o->act[1] == 0x82 ? 0xC000 : 0x4000;
        switch (Char_FindSideOfRoomModel(o, angle)) { /* File 2's own copy of the probe */
        case 0:
            break;
        case 4:
            break;
        case 1:
        case 3:
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        case 2:
            if (Char_LookUpMotionVariantEntry(o, 0x304)
                || Char_LookUpMotionVariantEntry(o, 0x311) /* File 2 also stops for 0x311 */
                ) {
                o->unk4E4[0] = 0;
                o->unk4E4[1] = 0;
                o->unk4E4[2] = 0;
            } else {
                o->act[0] = 1;
                o->act[1] = 0x80;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            }
            break;
        }
        break;
    }
}
#endif

/* Step 0x88 of action 1: a character's work at a door begins. It walks to the door's spot and plays the
   getting-into-place animation, then goes on to step 0x89 (the waiting pose).

   What the player sees: the character steps up to the door and takes hold.
   When the game runs it: once a frame while the character is in step 0x88 (both games).
   In: o, the character. Out: nothing.
   Pieces: walk to the spot (skipped within 40 game units); play the animation (one for door type 0x18, one for the
   others) while it is eased back onto the spot over 20 frames; go on.
   Name: worked out from what it does.

   How the games differ: File 2 starts the walk again when an animation change is ordered from outside, blends by
   character type, and tells the other players' machines when it goes on.

   Games: Both games.
   Versions: Japanese. */
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o) {
    u8 base;
    f32 nf;

    base = o->doorAction == 0x18 ? 0 : 5; /* its waiting set: 0 for door type 0x18, 5 for the others */
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
#ifdef VERSION_F2
        o->act[2] = 0; /* File 2 starts the walk again */
#else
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
        return;
#endif
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0); /* the first step towards the spot */
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) { /* there: on to piece 1 */
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(20.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f),
                            (MotRef *)(D_006DC220 + base * 8));
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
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
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* the animation has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x89;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
#ifdef VERSION_F2
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
#endif
        break;
    case 4:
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

#ifdef VERSION_F2
/* Step 0x89 of action 1 (File 2's copy of Char_EndInteractionAndWait): the character ends its work at a door and
   holds its waiting animation (one for door type 0x18, one for the others).
   When the game runs it: once a frame while the character is in step 0x89.
   In: o, the character. An animation change ordered from outside: 1 starts the step again; 2 gives up and stands.
   Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_EndInteractionAndWaitF2(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5; /* its waiting set: 0 for door type 0x18, 5 for the others */
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* File 2: 1 restarts the step, 2 gives up on it as File 1 does. */
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    Door_EndInteractionAdapter(o); /* end its work at the door */
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)(D_006DC220 + (base + 1) * 8));
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Steps 0x90 and 0x91 of action 1 (File 2's copy of Char_EndInteractionAndHold): the character ends its work at a
   door and holds one animation for a minute (3600 frames at 60 a second); then step 0x90 goes on to 0x94, and step
   0x91 to 0x95.
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Code note: written this way so it rebuilds the original exactly (match: Char_StartMotionRef is declared with the
   animation last, so the number arguments are worked out before the table index).

   Games: File 2 only.
   Versions: Japanese. */
void Char_EndInteractionAndHoldF2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x100;
    /* File 2: 1 restarts the step, 2 gives up on it as File 1 does. */
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    Actor_QueueDoorReaction(o); /* queue the door's reaction */
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33; /* what others see it doing: number 0x33 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->timer0 = gOptions.halfRate ? 0x708U : 0xE10U; /* a minute: 3600 frames (1800 at 30 a second) */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)(D_006DC270 + (u16)(o->act[1] == 0x90 ? 1 : 6) * 8));
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (o->timer0 != 0) { /* still waiting */
            o->timer0--; /* one frame less to wait */
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* the animation has ended */
            if (o->timer0 == 0) {
                o->act[0] = 1;
                o->act[1] = o->act[1] == 0x90 ? 0x94 : 0x95;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            }
        }
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Step 0xAF of action 1 (File 2's copy of Char_PlayAtPushBox): at the heavy object it pushes, the character plays one
   animation (D_0071DE98) and keeps it playing; if the object is gone, it stands.
   When the game runs it: once a frame while the character is in step 0xAF.
   In: o, the character (unkCB0, the object's slot). Out: nothing.
   Name: worked out from what it does.

   How the games differ: the "leads the push" status bit is 0x20000000 in File 2 (0x4000000 in File 1).

   Games: File 2 only.
   Versions: Japanese. */
void Char_PlayAtPushBoxF2(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->status &= ~VER(0x4000000, 0x20000000);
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
        return;
    }
    slot = o->unkCB0; /* the heavy object it pushes (its slot in gRoomObjects) */
    /* the object is gone or can no longer be pushed */
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8; /* what others see it doing: number 8 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)D_0071DE98);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) { /* the animation has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Step 0xB0 of action 1 (File 2's copy of Char_PushBoxWithSound): the character shoves the object it pushes.

   What the player sees: the object's push sound plays at the object, the character plays the shove D_0071DEA0, then
   stands.
   When the game runs it: once a frame while the character is in step 0xB0.
   In: o, the character (unkCB0, the object's slot). Out: nothing. It sends "request 4" about the object to the other
   players.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_PushBoxWithSoundF2(DrawObjFull *o) {
    u8 slot;
    s32 param;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->status &= ~VER(0x4000000, 0x20000000);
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
        return;
    }
    slot = o->unkCB0; /* the heavy object it pushes (its slot in gRoomObjects) */
    /* the object is gone or can no longer be pushed */
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8; /* what others see it doing: number 8 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        param = VER(Grid_GetPushSound, Grid_GetPushSoundF2)(o->unkCB0);
        request_bank2_sound_unremapped(gRoomObjects[o->unkCB0].pos, 0x1C, (u8)param);
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* File 2 logs the step, naming the box's master. */
        printf(D_00752E00, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_answer_and_send_item_message(o, 4, o->unkCB0); /* message 4 about the object: the push */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_0071DEA0);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) { /* the animation has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->status &= ~VER(0x4000000, 0x20000000);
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

#ifdef VERSION_F2
/* Step 0xB1 of action 1 (File 2's copy of Char_SendPushRequestAndStand): the character sends "request 4" about the
   object it pushes, plays the animation D_0071DEA8, then stands. When the game runs it: once a frame while the
   character is in step 0xB1. In: o, the character. Out: nothing. The message goes on the first frame, after the
   object's "pusher" place is given back. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_SendPushRequestAndStandF2(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->status &= ~VER(0x4000000, 0x20000000);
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
        return;
    }
    switch (o->act[2]) {
    /* File 2 sends the message in step 0, logging around it and handing the slot to Grid_ReleasePusher, and only then
       starts the motion. */
        /* runs on into piece 0 */
    case 0:
        o->act[2]++; /* on to the next piece */
        printf(D_00752E40, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_answer_and_send_item_message(o, 4, o->unkCB0); /* message 4 about the object: the push */
        printf(D_00752E80, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        Grid_ReleasePusher(o->unkCB0, o);
        /* runs on into piece 1 */
    case 1:
        o->motionKind = 8; /* what others see it doing: number 8 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_0071DEA8);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) { /* the animation has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~VER(0x4000000, 0x20000000);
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

#ifdef VERSION_F2
/* Step 0xB4 of action 1 (File 2's copy of Char_EndPush): the character ends its push of a heavy object. It is turned
   square to the room's four main directions and holds the animation D_0071DEB0; when the object is gone it stands.
   When the game runs it: once a frame while the character is in step 0xB4.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_EndPushF2(DrawObjFull *o) {
    u8 slot;

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) { /* told from outside to change its animation: give up */
        o->status &= ~VER(0x4000000, 0x20000000);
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
        return;
    }
    slot = o->unkCB0; /* the heavy object it pushes (its slot in gRoomObjects) */
    /* the object is gone or can no longer be pushed */
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8; /* what others see it doing: number 8 (not named yet) */
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* File 2 writes a line to its debug log (naming the box's master), then gives the pusher's place back
           (Grid_ReleasePusher). */
        printf(D_00752F60, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        Grid_ReleasePusher(o->unkCB0, o);
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->rot[1] = (o->rot[1] + 0x2000) & 0xC000; /* square it to the nearest of the room's four main directions */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)D_0071DEB0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}
#endif
