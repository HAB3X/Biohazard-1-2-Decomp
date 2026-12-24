/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_action_2d_f1.c */
/* GAME.BIN: character action states: the long-running states of a character (an action and its step in act[0..3]) and
   the record-event writers that pass a changed byte on to the other players. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_player_push_and_scripted_decls.h"
#include "push_and_scripted_action_2d_f1_decls.h"
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Plays the motion D_006DC170 of action 0x2D and stays in it.
   File 1 only. */
void Char_PlayAction2DMotion(DrawObjFull *o) {
    o->moveFlags |= 0x14; /* for this frame: nothing can hit it, flag 0x10 (not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D; /* what others see it doing: number 0x2D (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC170);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
