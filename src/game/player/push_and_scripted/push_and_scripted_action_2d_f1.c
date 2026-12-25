/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_action_2d_f1.c */
/* File 1's step 0x74 of action 1: it plays one fixed animation (D_006DC170) and holds the character in it.

   Games: File 1 only.
   Versions: Japanese. */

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

/* Step 116 (0x74) of action 1 (File 1): the held pose of the special way of moving of steps 0x74 to 0x7E, the one
   step 0x63 leads into after a climb (what the move looks like is not worked out yet). The character holds the pose
   (D_006DC170, this step's animation list) and nothing can hit it meanwhile. Others see motion kind 0x2D (not named
   yet).
   What the player sees: the character keeps still in that pose until the player moves it on.
   When the game runs it: once a frame while the character is in step 0x74 (File 1's step table,
   game_extra_tables_f1.c); steps 0x77 to 0x7C come back here when cut short.
   Pieces (act[2]): 0 start (runs on into 1); 1 start the animation, blended in over 20 frames; 2 play it on.
   Name: worked out from what it does (first given by a fan's label list; 0x2D is its motion kind).

   Games: File 1 only.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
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
