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
/* Step 125 (0x7D) of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E, the character plays one
   movement (D_006DC198, this step's list: animation 0x2DD; what it shows is not worked out yet), then goes back to
   step 0x74 (the holding pose of that move).
   What the player sees: one movement in that pose, then the character holds still again.
   In: o, the character. Out: nothing. Others see motion kind 0x2D (not named yet).
   Runs once a frame in that step.
   Name: worked out from what it does (the numbers are the animation 0x2DD and the step it goes back to).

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
/* Step 126 (0x7E) of action 1 (File 1): the way out of the special way of moving of steps 0x74 to 0x7E: the
   character plays one movement (D_006DC1A0, this step's list: animation 0x2E1), then stands in the normal action.
   What the player sees: the character comes out of that pose and stands normally.
   In: o, the character. Out: nothing. Others see motion kind 0x2D (not named yet).
   Runs once a frame in that step.
   Name: worked out from what it does (the numbers are the animation 0x2E1).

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
/* Step 222 (0xDE) of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E, the character turns
   about: it plays the turn (D_006DC1C8, this step's list: animation 0x2E3), turns half round (0x8000 of the 0x10000
   in a full turn), and goes back to step 0x74 in that move's holding pose (D_006DC170).
   What the player sees: the character turns round in that pose and holds still again.
   In: o, the character. Out: nothing. Others see motion kind 0x2D (not named yet).
   Runs once a frame in that step.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the animation 0x2E3).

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
/* Step 183 (0xB7) of action 1 (File 1): the character plays one animation (D_006DC3C0, this step's list: animation
   0xF6; what it shows is not worked out yet) at a fixed speed (D_00239DDC, animation frames for each game frame, a
   number kept in the game's data; its value is not read yet), then stands. An outside change of animation makes it
   stand at once. Unlike the others here, it does not stop hits.
   What the player sees: one animation, then the character stands normally.
   In: o, the character. Out: nothing. Others see motion kind 0x37 (not named yet).
   Runs once a frame in that step.
   Name: worked out from what it does (first given by a fan's label list; the numbers are the motion kind 0x37 and the
   animation 0xF6).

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
/* Step 111 (0x6F) of action 1 (File 1): the character plays its door animation (D_006DC128, this step's list:
   animation 0x2D6) while the door's model (doorModel) swings with it (Player_StartYawModelTask, movement 3 of the
   door), then stands.
   What the player sees: the character works the door as it swings, then stands.
   In: o, the character. Out: nothing. Others see motion kind 0x2B (at a door).
   Runs once a frame in that step.
   Name: worked out from what it does (the numbers are the animation 0x2D6).

   Games: File 1 only.
   Versions: Japanese. */
void play_descriptor_2d6_with_task(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40; /* mark 0x40 in its flags on (what it changes is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B, at a door (not named yet) */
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

/* Step 109 (0x6D) of action 1 (File 1): at a door, the item in the character's hand is hidden, the character casts
   no shadow, and it holds its pose (D_006DC138, this step's list: animation 0x64) until another step takes over.
   What the player sees: the character stands at the door with empty hands until the door scene moves it on.
   In: o, the character. Out: nothing. Others see motion kind 0x2B (at a door). Mark 0x20000000 in its status and mark
   0x40 in its flags are set every frame (what they change is not known yet).
   Runs once a frame in that step (after step 0x6C).
   Name: worked out from what it does (first given by a fan's label list; an older reading took the hidden item for a
   "resource"; holding the pose with the item hidden is what it does).

   Games: File 1 only.
   Versions: Japanese. */
void initialize_resource_flag(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->flags |= 0x40; /* mark 0x40 in its flags on (what it changes is not known yet) */
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0; /* no shadow while it plays */
    o->status |= 0x20000000; /* mark 0x20000000 in its status on (what it changes is not known yet) */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B; /* what others see it doing: number 0x2B, at a door (not named yet) */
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
