/* FILE 1 ONLY | game > player > push and scripted > play_visual_descriptors_f1.c */
/* File 1's steps 0x96, 0x97 and 0x81 of action 1 (the character's normal moving about; act[1] is the step), from File
   1's step table D_006DED10 (game_extra_tables_f1.c). Each plays one set animation. File 2 gives steps 0x96 and 0x97
   plain standing (Char_StepStand); its step 0x81 is func_00607050.

   Frames: the game runs at 30 a second. Blends count animation frames.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "player_movement.h"
#include "player_push_and_scripted_f1_decls.h"
#include "push_and_scripted_5_f1_decls.h"
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* Step 150 (0x96) of action 1 (File 1): the character plays one animation (D_006DC2C0, this step's list: animation
   0x16D; what it shows is not worked out yet, and no C code found so far starts this step), then stands. Nothing can
   hit it meanwhile, walls do not stop it and the animation moves it.
   What the player sees: one animation, then the character stands normally.
   Runs once a frame in that step; an outside change of animation starts it again. In: o, the character. Out: nothing.
   Others see motion kind 0x34 (not named yet).
   Name: worked out from what it does (first given by a fan's label list; the numbers are the motion kind 0x34 and the
   animation 0x16D).

   Pieces (act[2]):
     0  start (runs on into 1)
     1  start the animation, blended in over 20 frames
     2  play it to its end
     3  stand

   Games: File 1 only.
   Versions: Japanese. */
void play_visual34_descriptor16d(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x34; /* what others see it doing: number 0x34 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC2C0); /* start the animation D_006DC2C0, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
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

/* Step 151 (0x97) of action 1 (File 1): as play_visual34_descriptor16d (step 0x96), with the next animation in the
   list (D_006DC2C8: animation 0x16E; what it shows is not worked out yet). The character plays it, then stands;
   nothing can hit it meanwhile.
   What the player sees: one animation, then the character stands normally.
   Runs once a frame in that step; an outside change of animation starts it again. In: o, the character. Out: nothing.
   Others see motion kind 0x34 (not named yet).
   Name: worked out from what it does (first given by a fan's label list; the numbers are the motion kind 0x34 and the
   animation 0x16E).

   Games: File 1 only.
   Versions: Japanese. */
void play_visual34_descriptor16e(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x34; /* what others see it doing: number 0x34 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC2C8); /* start the animation D_006DC2C8, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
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

/* Step 129 (0x81) of action 1 (File 1): the character sits against a wall and keeps the sitting pose (D_006DC1D8,
   the second entry of the sitting list: animation 0x3A1), with no shadow, until another step takes over: edging
   sideways (steps 0x82 and 0x83) or getting up (step 0x80). The walk-and-sit step 0x7F leads into it.
   What the player sees: the character sits against the wall.
   Runs once a frame in that step; an outside change of animation starts it again. In: o, the character. Out: nothing.
   Others see motion kind 0x31 (sitting against a wall, not named yet).
   Name: worked out from what it does (first given by a fan's label list; 0x31 is its motion kind; "loop" is the pose
   kept playing).

   Games: File 1 only.
   Versions: Japanese. */
void initialize_visual31_and_loop(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->castsShadow = 0; /* no shadow while it plays */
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC1D8); /* start the animation D_006DC1D8, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
