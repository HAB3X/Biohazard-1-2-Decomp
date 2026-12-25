/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_play_to_end_f2.c */
/* File 2's own copies of two of the characters' special actions: George's, and the second form of Yoko's. Each plays
   one set animation to its end and then hands the character on to another step of action 2 (aiming and the special
   actions). File 2's action-2 step table f2_D_00720000 holds the eight characters' specials twice, Kevin to Cindy at
   entries 0xA to 0x11 and again at 0x14 to 0x1B.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "object.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "player_push_and_scripted_f2_decls.h"
#include "and_scripted_play_to_end_f2_decls.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* George's special action (File 2's action-2 step table f2_D_00720000, entries 0xD and 0x17, 13 and 23): he plays
   his special animation (D_0071E010, its list) through, and then goes on to action 2, step 0x10 (what that step shows
   is not worked out yet).
   What the player sees: George's special move; nothing can hurt him while it plays.
   When the game runs it: once a frame while he is in that step.
   In: o, the character. Out: nothing. Pieces, by act[2]:
     0  set up: motion kind 0x41 (a special action), its start saved, the animation does not move him this frame, aim
        level; our own player's count of these actions (D_00389660, which bare-handed attacks also raise) goes up by 1
     1  nothing can hit him; start the animation, blended in over 10 frames
     2  play to frame 40
     3  play to the end
     4  go on to action 2, step 0x10
     5  (entered from elsewhere) play to frame 40, then go on to action 2, step 0xF
   A change of animation asked from outside starts the step again from piece 0. Piece 0 runs on into piece 1.

   How the games differ: File 1's George step is Char_PlayMotionThenStep10 (push_and_scripted_play_motion.c).

   Games: File 2 only.
   Versions: Japanese. */
void func_0060D7E0(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41, a character's own special action */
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
        /* runs on into piece 1 */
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

/* The second form of Yoko's special action (File 2's action-2 step table f2_D_00720000, entry 0x1A; the first form,
   entry 0x10, is Char_StepTiltTurnF2): she plays her special animation (D_0071E088, its list) through, and then goes
   on to action 2, step 0x14 (20). The pieces are func_0060D7E0's; entered at piece 5 she goes on to step 0x13 (19)
   instead. What those two steps show is not worked out yet.
   What the player sees: Yoko's special move; nothing can hurt her while it plays.
   When the game runs it: once a frame while she is in that step.
   In: o, the character. Out: nothing. Piece 0 runs on into piece 1.

   Games: File 2 only.
   Versions: Japanese. */
void func_0060E340(DrawObjFull *o) {
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41; /* what others see it doing: number 0x41, a character's own special action */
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
        /* runs on into piece 1 */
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
