/* BOTH GAMES | game > player > push and scripted > scripted_descriptor_plays.c */
/* File 1's steps of action 1 that play one set animation and then hand on: three of the special way of moving of steps
   0x74 to 0x7E (the one step 0x63 leads into after a climb; what it looks like in the game is not proven yet), and
   four others. File 2 has its own copies, under the same names, in push_and_scripted_f2.c.

   Each runs once a frame while the character is in its step (File 1's step table D_006DED10 in
   game_extra_tables_f1.c). While one plays, nothing can hit the character. An outside change of animation starts the
   step again from its first piece (play_visual37_descriptorf6 stands instead).

   Frames: the game runs at 30 a second. Blends count animation frames. Angles: 0x10000 is a full turn.

   Games: File 1 only.
   Versions: Japanese. */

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
/* Step 0x7D of action 1 (File 1): the character plays the animation D_006DC198, then goes back to step 0x74 (the
   holding pose of that special way of moving).
   In: o, the character. Out: nothing. Others see motion kind 0x2D.
   Runs once a frame in that step. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void play_descriptor_2dd_then_step_74(DrawObjFull *o) {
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC198); /* start the animation D_006DC198, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[0] = 1;
            o->act[1] = 0x74;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Step 0x7E of action 1 (File 1): the character plays the animation D_006DC1A0, which ends that special way of moving,
   then stands in the normal action.
   In: o, the character. Out: nothing. Others see motion kind 0x2D.
   Runs once a frame in that step. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void play_descriptor_2e1_then_return(DrawObjFull *o) {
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC1A0); /* start the animation D_006DC1A0, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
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

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Step 0xDE of action 1 (File 1): the character plays the animation D_006DC1C8, turns half round (0x8000), and goes
   back to step 0x74 of that special way of moving, in its holding animation D_006DC170.
   In: o, the character. Out: nothing. Others see motion kind 0x2D.
   Runs once a frame in that step. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void play_descriptor2e3_turn_half_circle(DrawObjFull *o) {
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC1C8); /* start the animation D_006DC1C8, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) { /* move the animation on a frame; true once it has ended */
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->rot[1] += -0x8000; /* turn half round */
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC170); /* start the animation D_006DC170 at once */
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Step 0xB7 of action 1 (File 1): the character plays the animation D_006DC3C0 at the speed D_00239DDC (animation
   frames a game frame), then stands. An outside change of animation makes it stand at once. Unlike the others here,
   it does not stop hits.
   In: o, the character. Out: nothing. Others see motion kind 0x37.
   Runs once a frame in that step. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void play_visual37_descriptorf6(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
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
    } else {
        switch (o->act[2]) {
        case 0:
            o->motionKind = 0x37; /* what others see it doing: number 0x37 (not named yet) */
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
            /* start the animation D_006DC3C0, blended in over 10 frames */
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3C0);
            break;
        case 2:
            /* move the animation on a frame; true once it has ended */
            if (Actor_AdvanceMotionTracks(o, D_00239DDC) == 1) {
                o->act[2]++; /* on to the next piece */
            }
            break;
        case 3:
        case 0xFF:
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
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Step 0x6F of action 1 (File 1): the character plays the animation D_006DC128 while a door's model (doorModel) swings
   with it (Player_StartYawModelTask, kind 3), then stands.
   In: o, the character. Out: nothing. Others see motion kind 0x2B.
   Runs once a frame in that step. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void play_descriptor_2d6_with_task(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40; /* flag 0x40 on (what it does is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC128); /* start the animation D_006DC128, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        Player_StartYawModelTask(o, o->doorModel, 3); /* the door's model swings with the character */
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

/* Step 0x6D of action 1 (File 1): the item in the character's hand is hidden, the character casts no shadow, and it
   plays the animation D_006DC138 and stays in it until another step takes over.
   In: o, the character. Out: nothing. Others see motion kind 0x2B. Status bit 0x20000000 is set every frame (what it
   does is not known yet).
   Runs once a frame in that step. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void initialize_resource_flag(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40; /* flag 0x40 on (what it does is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0; /* no shadow while it plays */
    o->status |= 0x20000000; /* status bit 0x20000000 on (what it does is not known yet) */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        ItemSlot_SetModelShown(o->handItem, 0); /* hide the item in hand */
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC138); /* start the animation D_006DC138 at once */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
