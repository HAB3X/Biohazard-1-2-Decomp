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
/* Steps 113 to 115 (0x71 to 0x73) of action 1, the door-working steps (File 2's copy of Char_GoToDoorAndStartModel):
   the character goes to a door's spot, starts the door moving and plays the step's animation, then stands.

   What the player sees: the character steps up to the door and works it; in step 0x71 the door slides, in step 0x72 it
   swings.
   When the game runs it: once a frame while the character is in one of these steps (File 2's step table).
   In: o, the character. Out: nothing; at the end it stands.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) k is never set for step 0x73, and the original
   reads a leftover value there too; step 0x73 starts no door.

   Games: File 2 only.
   Versions: Japanese. */
void Char_GoToDoorAndStartModelF2(DrawObjFull *o) {
    u16 k;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF; /* its no-hit timer (byte 0x32): 0xFF, nothing can hit it */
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
        o->motionKind = 0x2C; /* what others see it doing: number 0x2C, working a door (not named yet) */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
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
            /* After the walk animations 0x201B and 0x201C, File 2 blends in from 16 frames back in Danger, 8
               otherwise. D_0071DC90 holds the door animations: 0x365 slide, 0x368 swing. */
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
/* Step 127 (0x7F) of action 1 (File 2's copy of Char_GoToSpotThenPlayMotion): the character walks to a set spot,
   plays one animation there (the first of D_0071DD10, this step's list: animation 0x399) with no shadow, and goes on to
   step 0x81, sitting against a wall (struck_f2.c also ends in step 0x81).

   What the player sees: the character walks to its place and settles down into the sitting pose. Which scenes use this
   step is not known yet.
   When the game runs it: once a frame while the character is in step 0x7F (the step table jtbl_006DED10).
   In: o, the character. standPos and standHeading are the spot. Out: nothing. Pieces, by act[2]:
     0 and others  walk to the spot (Char_StepToDoorSpot); there, piece 1
     1             start the animation, blended in from 16 frames back in danger, 8 otherwise
     2             play it to its end
     0xFF          go on to step 0x81
   While it plays: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation does,
   and movement mark 0x10 (not known yet) is set. What others see it doing is motion kind 0x31 (sitting against a
   wall, not named yet).
   Name: worked out from what it does.

   How the games differ: File 2 sets mark 0x2000 in the character's status (File 1: 0x800000; what it changes is not
   known yet), and its blend depends on the character's condition (File 1: 10 for all).

   Games: File 2 only.
   Versions: Japanese. */
void Char_GoToSpotThenPlayMotionF2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000); /* a mark in its status for others to read (what it changes is not known yet) */
    o->unk31[1] = 0xFF; /* its no-hit timer (byte 0x32): 0xFF, nothing can hit it */
    o->castsShadow = 0; /* no shadow while it plays */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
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
/* Steps 130 and 131 (0x82, 0x83) of action 1 (File 2's play_side_motion_and_classify_collision): the character,
   sitting against a wall, moves sideways, one way or the other, with no shadow (animations 0x39A and 0x39B, entries 2
   and 3 of D_0071DD10).

   What the player sees: the character edges sideways until something stops it.
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing. Each frame a side test (Char_FindSideOfRoomModel, File 2's own copy) looks a
   quarter turn to that side: nothing there (0 or 4) and it keeps moving; blocked (1 or 3) and it stays put; an edge
   (2) and it stays put if its animation set has entry 0x304 or 0x311, else goes on to step 0x80.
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
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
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
        switch (Char_FindSideOfRoomModel(o, angle)) { /* File 2's side test, a quarter turn to that side */
        case 0: /* nothing there: keep moving */
            break;
        case 4: /* File 2's fifth answer, taken as nothing there */
            break;
        case 1: /* blocked: no move this frame */
        case 3:
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        case 2: /* an edge: stop when its animation set has entry 0x304 or 0x311, else go on to step 0x80 */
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

/* Step 136 (0x88) of action 1: a character's work at a door begins. It walks to the door's spot and plays the
   getting-into-place animation, then goes on to step 0x89 (the waiting pose).

   What the player sees: the character steps up to the door and takes hold.
   When the game runs it: once a frame while the character is in step 0x88 (both games).
   In: o, the character. Out: nothing.
   Pieces (act[2]): 0 walk to the spot (skipped within 40 game units); 1 start the animation (D_006DC220, the door-work
   animations: one set for door type 0x18, one for the others); 2 while it plays, ease the character onto the spot over
   a third of a second (20 frames at 60 a second, 10 at 30); 3 go on to step 0x89. Piece 4 (stand) is never reached:
   nothing sets act[2] to 4.
   Name: worked out from what it does.

   How the games differ: File 2 starts the walk again when an animation change is ordered from outside, blends by the
   character's condition (from 16 frames back in Danger, 8 otherwise; File 1 blends over 20), and tells the other
   players' machines when it goes on.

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
        o->motionKind = 0x32; /* what others see it doing: number 0x32, at a door (not named yet) */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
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
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos; /* the ease starts from where it stands now */
        o->easeHeading = o->rot[1]; /* and from the way it faces now */
        o->timer3 = gOptions.halfRate ? 10 : 20; /* a third of a second: 10 frames at 30 a second (20 at 60) */
        break;
    case 2:
        if (o->timer3 != 0) { /* still easing onto the spot: move and turn it a share of the way */
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) { /* the ease is done: put it exactly on the spot */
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
    case 4: /* never reached (nothing sets piece 4): stand */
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
/* Step 137 (0x89) of action 1 (File 2's copy of Char_EndInteractionAndWait): the character ends its work at a door
   and holds its waiting animation (from D_006DC220, the door-work animations: one for door type 0x18, one for the
   others).
   What the player sees: the character stands at the door in its waiting pose until something moves it on.
   When the game runs it: once a frame while the character is in step 0x89. Each frame it also calls
   Door_EndInteraction: when the door has a record, that marks the door as no longer in use and queues reaction 0x12
   for the character (what the reaction does is in reaction_steps.c).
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
    /* every frame it waits: free the door and queue reaction 0x12 (only for a door with a record) */
    Door_EndInteractionAdapter(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32 (not named yet) */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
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
/* Steps 144 and 145 (0x90, 0x91) of action 1 (File 2's copy of Char_EndInteractionAndHold): the character ends its
   work at a door and holds one animation (entry 1 or 6 of D_006DC270, the door-hold animations 0x36C and 0x371) for at
   least a minute; then step 0x90 goes on to 0x94, and step 0x91 to 0x95.
   What the player sees: the character stays at the door, playing its holding animation, for a minute.
   When the game runs it: once a frame while the character is in one of these steps. Each frame it also queues the
   door's reaction (Actor_QueueDoorReaction).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) Char_StartMotionRef takes the animation last, so
   the game works out the two numbers before the animation's place in the list.

   Games: File 2 only.
   Versions: Japanese. */
void Char_EndInteractionAndHoldF2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x100; /* a mark in its flags for this frame (what it changes is not known yet) */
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
    /* every frame: queue the door's reaction (reaction 0x12 when the door has a record, 0x27 when it is closed) */
    Actor_QueueDoorReaction(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33; /* what others see it doing: number 0x33, holding at a door (not named yet) */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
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
/* Step 175 (0xAF) of action 1 (File 2's copy of Char_PlayAtPushBox): at the heavy object it pushes, the character
   plays its push animation (D_0071DE98, this step's one animation) once, then holds there (piece 3 does nothing until
   another step takes over); if the object is gone, it stands.
   What the player sees: the character leans into the box, ready to push.
   When the game runs it: once a frame while the character is in step 0xAF.
   In: o, the character (unkCB0, the object's slot). Out: nothing.
   Name: worked out from what it does.

   How the games differ: the mark in the character's status for "leads the push" is 0x20000000 in File 2 (0x4000000
   in File 1).

   Games: File 2 only.
   Versions: Japanese. */
void Char_PlayAtPushBoxF2(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->unk31[1] = 0xFF; /* its no-hit timer (byte 0x32): 0xFF, nothing can hit it */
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
    /* the object is gone: not in use, not placed (flag 1), or with no thing in the world (unk28, its thing) */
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
        o->motionKind = 8; /* what others see it doing: number 8, pushing */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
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
    case 3: /* the animation is over: hold here until another step takes over */
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Step 176 (0xB0) of action 1 (File 2's copy of Char_PushBoxWithSound): the character shoves the object it pushes.

   What the player sees: the object's push sound plays at the object, the character plays the shove (D_0071DEA0, this
   step's animation 0x21E), then stands.
   When the game runs it: once a frame while the character is in step 0xB0.
   In: o, the character (unkCB0, the object's slot). Out: nothing. It sends message 4 ("this player pushes it") about
   the object to the other players' machines, so the box moves for them too.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_PushBoxWithSoundF2(DrawObjFull *o) {
    u8 slot;
    s32 param;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->unk31[1] = 0xFF; /* its no-hit timer (byte 0x32): 0xFF, nothing can hit it */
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
    /* the object is gone: not in use, not placed (flag 1), or with no thing in the world (unk28, its thing) */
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
        o->motionKind = 8; /* what others see it doing: number 8, pushing */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* the push sound: sound 0x1C of sound bank 2, at the object, with the push-sound value of the object's kind */
        param = VER(Grid_GetPushSound, Grid_GetPushSoundF2)(o->unkCB0);
        request_bank2_sound_unremapped(gRoomObjects[o->unkCB0].pos, 0x1C, (u8)param);
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* File 2 writes a line to its debug log (D_00752E00: "Box02A: nbSendPlayerOther 04", the frame and the
           player), with D_00752B48 or D_00752B58 saying whether this player leads the push (status mark
           0x20000000) */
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
/* Step 177 (0xB1) of action 1 (File 2's copy of Char_SendPushRequestAndStand): the character's last shove of the
   object it pushes. On the first frame it sends message 4 ("this player pushes it") about the object to the other
   players' machines, then gives back its place as a pusher (Grid_ReleasePusher); then it plays this step's animation
   (D_0071DEA8) and stands.
   What the player sees: the character gives the box a last push and lets go.
   When the game runs it: once a frame while the character is in step 0xB1.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_SendPushRequestAndStandF2(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF; /* its no-hit timer (byte 0x32): 0xFF, nothing can hit it */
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
    /* Piece 0: File 2 sends the message first, writing a debug log line before and after it, then gives back the
       pusher's place, and only then starts the animation. */
    case 0:
        o->act[2]++; /* on to the next piece */
        /* debug log (D_00752E40: "Box03A: nbSendPlayerOther 04", the frame, the player, whether it leads the push) */
        printf(D_00752E40, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_answer_and_send_item_message(o, 4, o->unkCB0); /* message 4 about the object: the push */
        /* debug log (D_00752E80: "Box03A: nboEndOshi", the push ends) */
        printf(D_00752E80, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        Grid_ReleasePusher(o->unkCB0, o); /* give back its place as one of the object's pushers */
        /* runs on into piece 1 */
    case 1:
        o->motionKind = 8; /* what others see it doing: number 8, pushing */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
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
/* Step 180 (0xB4) of action 1 (File 2's copy of Char_EndPush): the character ends its push of a heavy object. It is
   turned square to the room's four main directions and holds this step's animation (D_0071DEB0, animation 0x21A);
   when the object is gone it stands.
   What the player sees: the character stops pushing and stands square to the box.
   When the game runs it: once a frame while the character is in step 0xB4.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_EndPushF2(DrawObjFull *o) {
    u8 slot;

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF; /* its no-hit timer (byte 0x32): 0xFF, nothing can hit it */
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
    /* the object is gone: not in use, not placed (flag 1), or with no thing in the world (unk28, its thing) */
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
        o->motionKind = 8; /* what others see it doing: number 8, pushing */
        o->unkD10[0] = 1; /* startingMotion (byte 0xD10): a special animation is being started */
        Char_ClearStart(o); /* forget the place it started from: the push moved it */
        o->act[2]++; /* on to the next piece */
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* File 2 writes a line to its debug log (D_00752F60: "Box06A: nboEndOshi", the push ends, with the frame,
           the player and whether it leads the push), then gives the pusher's place back (Grid_ReleasePusher). */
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
        /* rootMove (unk4E4): the animation's own move this frame, x, y and z; none yet */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}
#endif
