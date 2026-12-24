/* BOTH GAMES | game > player > push and scripted > door_entry_and_revive.c */
/* Character steps at doors and at things in the room that can be pushed: getting into place, the moves themselves, and
   ending them.

   How the games differ: All but one of the steps here are File 2's.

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


#ifdef VERSION_F2
/* Normal action, steps 0x71 and 0x72: the character goes to a door's spot, starts the door's own program and plays the
   step's animation.

   What the player sees: the character steps up to the door and works it; the door moves with it.
   When the game runs it: once a frame while the character is in step 0x71 or 0x72.
   In: o, the character. Out: nothing; at the end it stands.

   Games: File 2 only.
   Versions: Japanese. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: k is left unset for the
   other values of act[1] (the original reads an unset register there too).
   Games: File 2 only.
   Versions: Japanese. */
void Char_GoToDoorAndStartModelF2(DrawObjFull *o) {
    u16 k;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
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
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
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
            Player_StartZModelTask(o, o->doorModel, 0);
            break;
        case 0x72:
            k = 1;
            Player_StartYawModelTask((u8 *)o, o->doorModel, 0);
            break;
        }
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
            Char_StartMotionRef(o, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f, (MotRef *)(D_0071DC90 + k * 8));
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)(D_0071DC90 + k * 8));
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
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
/* The character goes to a spot, plays one animation there (with no shadow) and goes on to step 0x81.

   When the game runs it: once a frame while the character is in this step.
   In: o, the character. Out: nothing.

   Status flag 0x2000 is set meanwhile; the animation blends in by character type.

   Games: File 2 only.
   Versions: Japanese. */
void Char_GoToSpotThenPlayMotionF2(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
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
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotionRef(o, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f, (MotRef *)D_0071DD10);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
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
/* Normal action, step 0x82 and its twin: the character moves sideways, one way or the other, with no shadow.

   What the player sees: the character edges sideways until something stops it.
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character. Out: nothing. Each frame it tests what lies to that side: the answer stops the move or sends
   the character on to step 0x80.

   Games: File 2 only.
   Versions: Japanese. */
void Char_EdgeSideways(DrawObjFull *o) {
    s32 angle;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, flag 0x10 (not known yet) */
    o->moveFlags |= 0x17;
    o->castsShadow = 0;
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
        switch (func_00559050(o, angle)) { /* File 2's own copy of the probe */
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

/* Starts a character's work at a door: it walks to the door's spot and plays the getting-into-place animation.

   What the player sees: the character steps up to the door and takes hold.
   When the game runs it: once a frame while the character is in this step.
   In: o, the character. Out: nothing; at the end it goes on to step 0x89.

   The pieces: walk to the spot (skipped within 40 units); play the animation (one for door type 0x18, one for the
   others) while it is eased back onto the spot over 20 frames; go on.

   How the games differ: File 2 starts the walk again when an animation change is ordered from outside, blends by
   character type, and tells the other players when it goes on.

   Games: Both games.
   Versions: Japanese. */
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o) {
    u8 base;
    f32 nf;

    base = o->doorAction == 0x18 ? 0 : 5;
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
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(20.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f), (MotRef *)(D_006DC220
            + base * 8));
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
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
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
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
/* Ends a character's work at a door and holds its waiting animation (one for door type 0x18, one for the others).

   In: o, the character. An animation change ordered from outside: 1 starts the step again; 2 gives up and stands.
   Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void Char_EndInteractionAndWaitF2(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5;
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
    Door_EndInteractionAdapter(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32; /* what others see it doing: number 0x32 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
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
/* Ends a character's work at a door and holds one animation for a minute (3600 frames); then step 0x90 goes on to 0x94,
   and step 0x91 to 0x95.

   Games: File 2 only.
   Versions: Japanese. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: Char_StartMotionRef is
   declared with the motion last, so the float arguments are evaluated before the table index.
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
    Actor_QueueDoorReaction(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33; /* what others see it doing: number 0x33 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->timer0 = gOptions.halfRate ? 0x708U : 0xE10U;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)(D_006DC270 + (u16)(o->act[1] == 0x90 ? 1 : 6) * 8));
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (o->timer0 != 0) {
            o->timer0--;
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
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
/* The character plays one animation (D_0071DE98) at a thing in the room that can be pushed; if the thing is gone, it
   stands.

   Games: File 2 only.
   Versions: Japanese. */
void Char_PlayAtPushBoxF2(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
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
    slot = o->unkCB0;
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
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)D_0071DE98);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        break;
    }
}
#endif

#ifdef VERSION_F2
/* The character plays a pushable thing's sound and the animation D_0071DEA0, sends "request 4" about the thing to the
   other players, then stands.

   Games: File 2 only.
   Versions: Japanese. */
void Char_PushBoxWithSoundF2(DrawObjFull *o) {
    u8 slot;
    s32 param;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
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
    slot = o->unkCB0;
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
        param = VER(Grid_GetParameter5, func_0068C420)(o->unkCB0);
        request_bank2_sound_unremapped(gRoomObjects[o->unkCB0].pos, 0x1C, (u8)param);
    case 1:
        o->act[2]++; /* on to the next piece */
        /* File 2 logs the step, naming the box's master. */
        printf(D_00752E00, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_answer_and_send_item_message(o, 4, o->unkCB0);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_0071DEA0);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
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
/* The character sends "request 4" about the pushable thing it is using, plays the animation D_0071DEA8, then stands.

   The message is sent on the first frame, and the thing's "pusher" place is given back first.

   Games: File 2 only.
   Versions: Japanese. */
void Char_SendPushRequestAndStandF2(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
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
    case 0:
        o->act[2]++; /* on to the next piece */
        printf(D_00752E40, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_answer_and_send_item_message(o, 4, o->unkCB0);
        printf(D_00752E80, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        Grid_ReleasePusher(o->unkCB0, o);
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
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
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
/* Ends a character's push of a thing in the room: the character is turned square to the room's grid and holds the
   animation D_0071DEB0; when the thing is gone it stands.

   Games: File 2 only.
   Versions: Japanese. */
void Char_EndPushF2(DrawObjFull *o) {
    u8 slot;

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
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
    slot = o->unkCB0;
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
    case 1:
        o->act[2]++; /* on to the next piece */
        o->rot[1] = (o->rot[1] + 0x2000) & 0xC000;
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
