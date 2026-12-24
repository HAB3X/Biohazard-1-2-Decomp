/* BOTH GAMES | game > player > push and scripted > scripted_descriptor_plays.c */
/* GAME.BIN: the confirmation prompt jobs (message, notification, event flag, player flag outcome), the related-actor
   request states and the played motions of action one. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_items_inventory_decls.h"
#include "game_player_push_and_scripted_decls.h"
#include "scripted_descriptor_plays_decls.h"
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Player_StartYawModelTask(DrawObjFull *o, u8 a, s32 b);

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC198 of action 0x2D, then puts the actor in action 1, substate 0x74.
   File 1 only. */
void play_descriptor_2dd_then_step_74(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC198);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[0] = 1;
            o->act[1] = 0x74;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC1A0 of action 0x2D, then puts the actor back in action 1, standing (motion 0x2050).
   File 1 only. */
void play_descriptor_2e1_then_return(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC1A0);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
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

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC1C8 of action 0x2D, then turns the actor half a circle and puts it in action 1, substate
   0x74.
   File 1 only. */
void play_descriptor2e3_turn_half_circle(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC1C8);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->rot[1] += -0x8000;
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC170);
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC3C0 of action 0x37 at speed D_00239DDC, then puts the actor back in action 1, standing
   (motion 0x2050); a pending motion change puts it back at once.
   File 1 only. */
void play_visual37_descriptorf6(DrawObjFull *o) {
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
    } else {
        switch (o->act[2]) {
        case 0:
            o->motionKind = 0x37;
            o->unk_D10 = 1;
            Char_SaveStart(o);
            o->act[2]++;
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
        case 1:
            o->act[2]++;
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3C0);
            break;
        case 2:
            if (Actor_AdvanceMotionTracks(o, D_00239DDC) == 1) {
                o->act[2]++;
            }
            break;
        case 3:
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
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC128 of action 0x2B, with the task that holds the room model unkABB, then puts the actor back
   in action 1, standing (motion 0x2050).
   File 1 only. */
void play_descriptor_2d6_with_task(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC128);
        Actor_SetTrackRestartMarks(o);
        Player_StartYawModelTask(o, o->doorModel, 3);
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

/* Clears the top flag of the object in hand, then plays the motion D_006DC138 of action 0x2B and stays in it.
   File 1 only. */
void initialize_resource_flag(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    o->status |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        set_resource_instance_high_flag(o->handItem, 0);
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC138);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
