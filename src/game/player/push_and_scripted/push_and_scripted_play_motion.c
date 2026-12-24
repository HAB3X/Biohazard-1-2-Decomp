/* BOTH GAMES | game > player > push and scripted > push_and_scripted_play_motion.c */
/* GAME.BIN: the players' action states that play one or two set motions: at a door, at a fixed spot, with another
   character, and dying. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "player_push_and_scripted_f1_decls.h"
#include "player_push_and_scripted_f2_decls.h"
#include "game_player_f1_decls.h"
#include "and_scripted_play_motion_f1_decls.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 start, f32 blend);

#ifndef VERSION_F2
/* Plays the motion D_006DC4A0 names and goes on to step 0x10 when it ends; entered at sub-step 5, it goes on to step
   0xF at frame 40.
   File 1 only. */
void Char_PlayMotionThenStep10(DrawObjFull *o) {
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4A0);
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
#endif

#ifndef VERSION_F2
/* Walks to a spot and heading, waits there for a set number of frames, then walks on for a set distance and stands.
   File 1 only. */
void align_scripted_target_wait_then_move(DrawObjFull *o) {
    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        /* What others see it doing: 0x38, "being moved to a spot (a door's, or one a script gives)". */
        o->motionKind = 0x38;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[3] = 2;
            o->motionKind = 0x40; /* what others see it doing: number 0x40 (not named yet) */
        }
        break;
    case 2:
        o->motionKind = 0x40; /* what others see it doing: number 0x40 (not named yet) */
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        o->timer0 = FIELD(o, s16, 0xAEA);
        if (o->timer0 == 0) {
            o->act[3] = 4;
            break;
        }
        o->act[3]++;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        if (o->timer0 == 0) {
            o->act[3]++;
        } else {
            o->timer0--;
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 4:
        Char_StepWalk(o);
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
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
        break;
    }
}
#endif

/* Plays the motion D_006E77E0 names, with sound 0x28 at the frame given for the character's motion set and
   condition, then stands.
   File 2 picks the sound by the held motion (unkCAE).
   Both games. */
void play_visual3f_motion2034_and_emit_sound(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x3F; /* what others see it doing: number 0x3F (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[0], 0.0f, 10.0f);
        break;
    case 2:
        if (Motion_PassesFrame(
                o, 0, D_006E76F0[(u8)o->motionGroup].e[o->condition].frame, 1.0f)) {
#ifdef VERSION_F2
            switch (o->unkCAE) {
            case 0x3201:
            case 0x2B02:
                request_bank1_sound_no_owner(o->pos, 0x28);
                break;
            case 0x2CF4:
                request_bank1_sound_no_owner(o->pos, 0x38);
                break;
            case 0xA0:
                break;
            }
#else
            request_bank1_sound_no_owner(o->pos, 0x28);
#endif
        }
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

