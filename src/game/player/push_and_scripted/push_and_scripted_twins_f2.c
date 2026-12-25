/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_twins_f2.c */
/* File 2's step that plays one looping animation (D_0071DD18) and holds the character in it.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "player_push_and_scripted_f2_decls.h"
#include "push_and_scripted_11_f2_decls.h"
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Plays the looping animation D_0071DD18 and keeps the character in it: walls do not stop it, nothing can hit it,
   and it casts no shadow. Others see motion kind 0x31. Runs once a frame while the character is in action 1, step
   0x81 (File 2's step table, action_tables_f2.c).
   Pieces (act[2]): 0 start (runs on into 1); 1 start the animation, blended in over 10 frames; 2 play it on.

   Games: File 2 only.
   Versions: Japanese. */
void func_00607050(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31; /* what others see it doing: number 0x31 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DD18);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
