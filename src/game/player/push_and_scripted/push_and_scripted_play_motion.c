/* BOTH GAMES | game > player > push and scripted > push_and_scripted_play_motion.c */
/* Three steps that play set animations: George's own special action (File 1), a walk to a spot with a wait (File 1),
   and one animation with a sound (both games).

   Frames: the game runs at 30 a second; the wait counts those frames. Blends count animation frames.

   Games: Both games.
   Versions: Japanese. */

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
/* George's own special action in File 1 (action 2, step 0x17; File 1's list of action 2's steps, D_006DF100, holds
   the eight characters' special actions at steps 0x14 to 0x1B). The character plays George's special animation
   (D_006DC4A0, its list), nothing can hit it meanwhile, and at the end it goes on to action 2, step 0x10 (what that
   step shows is not worked out yet).
   What the player sees: George's special move; nothing can hurt him while it plays.

   When the game runs it: once a frame while George is in this step.
   In: o, the character. Out: nothing. For this machine's own character it adds one to D_00389660, a count the unarmed
   attack (aiming_and_firing.c) also adds to. Entered at piece 5 instead, it goes on to action 2, step 0xF as soon as
   the animation is past frame 40. File 2's copy is func_0060D7E0 (push_and_scripted_play_to_end_f2.c).
   Name: worked out from what it does (first given by a fan's label list).

   Pieces (act[2]):
     0  start; count the action (runs on into 1)
     1  start the animation
     2  play it to frame 40
     3  play it to its end
     4  go on to action 2, step 0x10
     5  (entered from outside) play to frame 40, then action 2, step 0xF

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayMotionThenStep10(DrawObjFull *o) {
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
        o->aimPitch = 0; /* aim level */
        /* count the action for this machine's own character */
        if (is_locally_controlled_actor(o) == 1) { /* only for our own player */
            D_00389660[0]++;
        }
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4A0); /* start the animation D_006DC4A0, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (!(o->motionTracks[0].frame < 40.0f)) { /* past frame 40 */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* the animation has ended */
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        /* on to action 2, step 0x10 */
        o->act[0] = 2;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    case 5:
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (!(o->motionTracks[0].frame < 40.0f)) { /* past frame 40: on to action 2, step 0xF */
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
/* A character walks to a set spot and heading, waits there, then walks on a set distance and stands. File 2's copy is
   Char_AlignWaitThenMoveF2 (align_wait_then_move_f2.c).

   What the player sees: the character steps into place, pauses, walks forward a little and stops.
   When the game runs it: once a frame while the character is in action 1, step 0x61 (File 1's step table D_006DED10).
   In: o, the character. standPos and standHeading are the spot; unkAEA (two bytes at 0xAEA) is the wait, counted at
   30 a second (30 is one second; 0: no wait); walkOn the distance to walk after, in game units. Out: nothing; at the
   end it stands in the normal action.
   Name: worked out from what it does (first given by a fan's label list).

   Pieces (act[3]):
     0, 1  walk to the spot (Char_StepToDoorSpot)
     2     snap exactly onto the spot; with a wait, start the standing animation 0x2051 (the unhurt standing pose)
     3     wait
     4     walk on until the distance is covered; then stand

   Games: File 1 only.
   Versions: Japanese. */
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
        /* the spot to walk to: the set spot, at the character's own height */
        o->moveStart[0] = o->standPos[0]; /* walk from here to the door's spot and heading */
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0); /* the first step towards it */
        break;
    case 1:
        if (Char_StepToDoorSpot(o, 0)) { /* it has reached the spot */
            o->act[3] = 2;
            o->motionKind = 0x40; /* what others see it doing: number 0x40, waiting at the spot (not named yet) */
        }
        break;
    case 2:
        o->motionKind = 0x40; /* what others see it doing: number 0x40 (not named yet) */
        /* snap exactly onto the spot and heading */
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn; /* the distance still to walk after the wait */
        o->timer0 = FIELD(o, s16, 0xAEA); /* the wait (unkAEA), at 30 a second */
        if (o->timer0 == 0) { /* no wait: walk on at once */
            o->act[3] = 4;
            break;
        }
        o->act[3]++;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f); /* a standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        /* count the wait down a frame at a time */
        if (o->timer0 == 0) {
            o->act[3]++;
        } else {
            o->timer0--; /* one frame less to wait */
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 4:
        Char_StepWalk(o); /* one frame of walking */
        o->moveSum[2] -= o->rootMove[2]; /* take off the distance this frame's step covered */
        if (o->moveSum[2] <= 0.0f) { /* covered: stand */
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

/* Step 184 (0xB8) of action 1 in both games: the character plays animation 0x2034 (the first entry of D_006E77E0, a
   short list of animation numbers; what it shows is not worked out yet), with a sound at a set frame, then stands.
   Others see motion kind 0x3F (not named yet).

   What the player sees: one animation and a sound, then the character stands normally.
   When the game runs it: once a frame while the character is in step 0xB8; its control check lets a player's zone
   action or lean break it off.
   In: o, the character. Out: nothing. The sound's frame comes from D_006E76F0 (a list of frames, one row per shared
   animation set, one column per condition: frame 26 to 48). File 1 always plays sound 0x28 of sound bank 1 there.
   Name: worked out from what it does (first given by a fan's label list; 0x3F is its motion kind, 0x2034 its
   animation).

   Pieces (act[2]):
     0  start (runs on into 1)
     1  start the animation
     2  play it; the sound at its frame
     3  stand

   How the games differ: File 2 picks the sound by a two-byte value the character keeps (unkCAE; what it holds is not
   worked out yet): 0x3201 or 0x2B02 play sound 0x28 of bank 1, 0x2CF4 plays sound 0x38, 0xA0 plays none.

   Games: Both games.
   Versions: Japanese. */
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
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[0], 0.0f, 10.0f); /* blended in over 10 frames */
        break;
    case 2:
        /* the sound, as the animation passes the frame set for this motion set and condition */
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

