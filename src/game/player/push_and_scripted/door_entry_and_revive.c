/* BOTH GAMES | game > player > push and scripted > door_entry_and_revive.c */
/* Character steps: the door entry, being revived, and the scripted steps at room objects. */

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
/* Goes to a door's spot, starts the door's model and the motion of step 0x71 or 0x72, then stands. File 2 blends
   the motion of 0x201B and 0x201C in from 16 frames back for character type 2 and 8 for the others.
   File 2 only. */
/* match: k is left unset for the other values of act[1] (the original reads an unset register there too). */
void Char_GoToDoorAndStartModelF2(DrawObjFull *o) {
    u16 k;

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
        o->motionKind = 0x2C;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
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
        o->act[2]++;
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
#endif

#ifdef VERSION_F2
/* Goes to a spot, plays motion D_0071DD10 without a shadow and goes on to step 0x81.
   File 2 sets status bit 0x2000 instead, and blends the motion in from 16 frames back for character type 2 and 8
   for the others.
   File 2 only. */
void Char_GoToSpotThenPlayMotionF2(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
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
        o->motionKind = 0x31;
        o->act[2]++;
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
        Char_SaveStart(o);
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Moves sideways (step 0x82 to one side, others to the other) without a shadow; what the probe to that side finds
   stops the movement or sends o on to step 0x80.
   File 2 asks its own copy of the side probe, which can also answer 4, and stops for descriptor 0x311 too.
   File 2 only. */
void func_00607140(DrawObjFull *o) {
    s32 angle;

    o->moveFlags |= 0x17;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)(D_0071DD10 + (o->act[1] == 0x82 ? 2 : 3) * 8));
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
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
                Char_SaveStart(o);
                Char_SendUpdate(o, 1);
            }
            break;
        }
        break;
    }
}
#endif

/* Starts an interaction at a door: walks to its spot (unless within 40), plays the entry motion (one for door type
   0x18 and one for the others) while sliding back onto the spot over 20 frames (10 at half rate), then goes on to
   step 0x89.
   File 2 starts the walk again on a motion change, starts the door motion with a blend of -16 or -8, and tells others
   when it moves on to action 0x89.
   Both games. */
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o) {
    u8 base;
    f32 nf;

    base = o->doorAction == 0x18 ? 0 : 5;
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
#ifdef VERSION_F2
        o->act[2] = 0; /* File 2 starts the walk again */
#else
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
#endif
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32;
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
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x89;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        Char_SendUpdate(o, 1);
#endif
        break;
    case 4:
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

#ifdef VERSION_F2
/* Ends an interaction and holds its waiting motion, one for door type 0x18 and one for the others.
   In File 2 a motion change of 1 restarts the step and 2 gives up, starting motion 0x2050 with no blend.
   File 2 only. */
void Char_EndInteractionAndWaitF2(DrawObjFull *o) {
    u8 base;

    base = o->doorAction == 0x18 ? 0 : 5;
    o->moveFlags |= 0x1F;
    /* File 2: 1 restarts the step, 2 gives up on it as File 1 does. */
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    Door_EndInteractionAdapter(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)(D_006DC220 + (base + 1) * 8));
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Ends an interaction and holds a motion for 3600 frames, then goes from step 0x90 to 0x94, or from 0x91 to 0x95.
   File 2 only. */
/* match: Char_StartMotionRef is declared with the motion last, so the float arguments are evaluated before the table
   index. */
void Char_EndInteractionAndHoldF2(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x100;
    /* File 2: 1 restarts the step, 2 gives up on it as File 1 does. */
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    Actor_QueueDoorReaction(o);
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->timer0 = gOptions.halfRate ? 0x708U : 0xE10U;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)(D_006DC270 + (u16)(o->act[1] == 0x90 ? 1 : 6) * 8));
        Actor_SetTrackRestartMarks(o);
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
                Char_SaveStart(o);
            }
        }
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Plays motion D_0071DE98 at a room grid object; when the object is gone o stands.
   File 2 clears its own status bit and only waits in step 3.
   File 2 only. */
void func_0060A420(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xC;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x4000000, 0x20000000);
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
    slot = o->unkCB0;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)D_0071DE98);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Plays the room grid object's sound and motion D_0071DEA0, sends request 4 about the object, then stands.
   File 2 clears its own status bit, asks its own copy of the object parameter and logs step 1, naming the box master.
   File 2 only. */
void func_0060A650(DrawObjFull *o) {
    u8 slot;
    s32 param;

    o->moveFlags |= 0xC;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x4000000, 0x20000000);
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
    slot = o->unkCB0;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        param = VER(Grid_GetParameter5, func_0068C420)(o->unkCB0);
        request_bank2_sound_unremapped(gRoomObjects[o->unkCB0].pos, 0x1C, (u8)param);
    case 1:
        o->act[2]++;
        /* File 2 logs the step, naming the box's master. */
        printf(D_00752E00, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_answer_and_send_item_message(o, 4, o->unkCB0);
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_0071DEA0);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->status &= ~VER(0x4000000, 0x20000000);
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

#ifdef VERSION_F2
/* Sends request 4 about the room grid object o uses, plays motion D_0071DEA8, then stands.
   File 2 clears its own status bit and sends the message in step 0, logging around it and handing the slot to
   Grid_ReleasePusher, before it starts the motion.
   File 2 only. */
void func_0060A960(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x4000000, 0x20000000);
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
    /* File 2 sends the message in step 0, logging around it and handing the slot to Grid_ReleasePusher, and only then
       starts the motion. */
    case 0:
        o->act[2]++;
        printf(D_00752E40, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        clear_answer_and_send_item_message(o, 4, o->unkCB0);
        printf(D_00752E80, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        Grid_ReleasePusher(o->unkCB0, o);
    case 1:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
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

#ifdef VERSION_F2
/* Ends o's push of a room grid object: turns o square to the grid and holds motion D_0071DEB0; when the object is
   gone o stands.
   File 2 clears its own status bit and, instead of telling the room grid, logs the step (naming the box master) and
   hands the slot to Grid_ReleasePusher.
   File 2 only. */
void func_0060B070(DrawObjFull *o) {
    u8 slot;

    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x4000000, 0x20000000);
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
    slot = o->unkCB0;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].unk28 == 0) {
        o->status &= ~VER(0x4000000, 0x20000000);
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        /* File 2 logs it (naming the box's master) and hands the slot to its own message. */
        printf(D_00752F60, gGamePlayFrames[0], o->kind, o->status & 0x20000000 ? D_00752B48 : D_00752B58);
        Grid_ReleasePusher(o->unkCB0, o);
    case 1:
        o->act[2]++;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, (MotRef *)D_0071DEB0);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}
#endif
