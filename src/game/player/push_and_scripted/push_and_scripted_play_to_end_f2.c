/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_play_to_end_f2.c */
/* Plays a set motion to its end, then goes on to action 2, step 0x10 (File 2). */
#include "common.h"
#include "object.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "player_push_and_scripted_f2_decls.h"
#include "and_scripted_play_to_end_f2_decls.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Plays the motion D_0071E010 to its end and goes on to action 2, substate 0x10; from step 5 it goes to substate 0xF as
   soon as frame 40 is past. Counts the action in D_00389660 for our own character.
   File 2 only. */
void func_0060D7E0(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389660[0]++;
        }
    case 1:
        o->act[2]++; /* on to the next piece */
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E010);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (!(o->motionTracks[0].frame < 40.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        o->act[0] = 2;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    case 5:
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (!(o->motionTracks[0].frame < 40.0f)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    }
}

/* Plays the motion D_0071E088 to its end and goes on to action 2, substate 0x14; from step 5 it goes to substate 0x13
   as soon as frame 40 is past. Counts the action in D_00389660 for our own character.
   File 2 only. */
void func_0060E340(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389660[0]++;
        }
    case 1:
        o->act[2]++; /* on to the next piece */
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E088);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (!(o->motionTracks[0].frame < 40.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        o->act[0] = 2;
        o->act[1] = 0x14;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    case 5:
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (!(o->motionTracks[0].frame < 40.0f)) {
            o->act[0] = 2;
            o->act[1] = 0x13;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    }
}
