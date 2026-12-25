/* BOTH GAMES | game > player > player_action_30_descriptors.c */
/* Players: the steps of action 1 that play a room interaction's animation of action 0x30 (File 1's steps 0xBF, 0xC1
   and 0xC2), the catch that needs button mashing (falling in, struggling: steps 0xC5 to 0xC9), two turning stances,
   health and virus gauge bands, the item and object messages to the server, and who holds a claim slot. Frames are 30
   a second.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "caterpillar_init_f1.h"
#include "engine_models_and_animation_decls.h"
#include "player_movement.h"
#include "game_player_decls.h"
#include "player_start_action_steps_decls.h"
#include "player_action_30_descriptors_decls.h"
#include "enums/actor_type.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* An item message to the server (8 bytes). */
typedef struct {
    u8 kind;            /* 1 ask to pick up, 2 give up ... */
    u8 len;
    u8 unk2;
    u8 unk3;
    u8 item;
    u8 who;             /* filled with the player's room number (o->room), not its id, in every kind */
    u8 req;             /* the request's number */
    s8 dir;             /* the heading's high byte (3, 5) */
} ItemMsg;

f32 Virus_ToPercent(u32 n);

/* Action 1, step 0xBF (File 1's step table D_006DED10): the character plays one animation of a room interaction (the
   animation kept in D_006D5958; others see motion kind 0x30, an interaction at a room spot) once, with nothing able
   to hit it, then the interaction ends and it stands. It is the ending of the timed button press of step 0xBE when
   the player pressed in time (Char_SlideIntoSpotThenEndAction sends it here); which room spots use it is not known
   yet.
   When it runs: once a frame while the character is in step 0xBF.
   Pieces (act[2]): 0 starts the step and runs straight on into 1, which starts the animation; 2 plays it to its end;
   0xFF ends the player's interaction job (InteractionJob_FinishForPlayer) and goes back to normal standing (action 1,
   step 0, the standing animation 0x2050). An animation change ordered from outside goes straight back to standing,
   without ending the job.
   Name: worked out from what it does.
   How the games differ: File 2's step 0xBF is f2_func_0055C520.

   Games: File 1 only.
   Versions: Japanese. */
void Player_InteractionMotionA(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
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
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5958);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        /* Play the animation; at its end, go on. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* The interaction is over: end its job, then stand. */
        InteractionJob_FinishForPlayer(o);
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

/* Action 1, step 0xC1 (D_006DED10): the same as step 0xBF (Player_InteractionMotionA) with another animation (kept in
   D_006D5968): the ending of step 0xBE's timed press when the player did not press at all. Runs every frame while the
   character is in the step.
   Name: worked out from what it does.
   How the games differ: File 2's step 0xC1 is func_0055C870.

   Games: File 1 only.
   Versions: Japanese. */
void Player_InteractionMotionB(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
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
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5968);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        /* Play the animation; at its end, go on. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* The interaction is over: end its job, then stand. */
        InteractionJob_FinishForPlayer(o);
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

/* Action 1, step 0xC5 (D_006DED10): a caught character struggles (the first catch: 20 presses to break free). It plays
   the struggling animation (kept in D_006D5998) and stays in it, casts no shadow and is not stopped by walls. Its
   control check (Player_HeldUntilMashedOrHelped20) counts the button presses and sends it back to piece 1 on each one
   that counts, so the animation starts again.
   When it runs: once a frame while the character is in step 0xC5.
   Pieces: 0 starts the step and runs straight on into 1, which starts the animation (blended in over 20 animation
   frames); 2 plays it. An animation change ordered from outside starts the step again.
   Name: worked out from what it does. The name is an old guess made of code words; it is listed for a rename (to
   say "the first catch's struggle").
   How the games differ: File 2's step 0xC5 is func_0055D440.

   Games: File 1 only.
   Versions: Japanese. */
void hold_action30_descriptor7092c8(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* flags 0x40 and 0x1000000, set every frame of the catch steps (what each does is not known yet) */
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006D5998);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the struggling animation on by one frame */
        break;
    }
}

#ifdef VERSION_F2
/* File 2's action 1, step 0xC7: a character falls into a catch, like play_ba0_ba4_flagged_action30 (one animation,
   kept in D_007179A0, with nothing able to hit it and no shadow); at its end the character goes on to step 0xC8, the
   harder catch (60 presses to break free). Runs every frame while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it; 3 goes on to step
   0xC8.

   Games: File 2 only.
   Versions: Japanese. */
void f2_func_0055D6D0(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* status bit 0x2000 (File 2's place for File 1's scripted-move bit 0x800000) and flags 0x40 and 0x1000000, set
       every frame of the catch steps (what the flags do is not known yet) */
    o->status |= 0x2000;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_007179A0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        /* Play the animation; at its end, go on. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        /* Into the harder catch, step 0xC8. */
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}
#endif

#ifdef VERSION_F2
/* File 2's action 1, step 0x84: the character plays one animation at a room spot (kept in D_007179C0; others see
   motion kind 0x30, an interaction at a room spot) once, with nothing able to hit it and no shadow, then the player's
   room-script interaction job ends (func_00590380) and it stands (action 1, step 0, the standing animation 0x2050).
   Which room spots use it is not known yet. An animation change ordered from outside starts it again. Runs every
   frame while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it; 0xFF ends the job and
   stands.

   Games: File 2 only.
   Versions: Japanese. */
void func_0055DD90(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* status bit 0x2000 (File 2's scripted-move bit) and flag 0x40 (not known yet) */
    o->status |= 0x2000;
    o->flags |= 0x40;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_007179C0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        /* Play the animation; at its end, go on. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        func_00590380(o); /* end the player's interaction job */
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
#endif

/* A character falls into a catch (a trap or hold it must break out of by pressing buttons fast; which ones in the game
   is not known yet): it plays one animation (kept in D_006D59A0 in File 1), with nothing able to hit it and no
   shadow, then goes on to the struggling step.
   When it runs: once a frame while the character is in this step: action 1, step 0xC7 in File 1 (a hit during step 0xC5
   starts it: override_hit_reaction), step 0xC9 in File 2.
   Pieces: 0 starts the step and runs straight on into 1, which starts the animation (blended in over 20 animation
   frames); 2 plays it to its end; 3 starts the next step: 0xC8 in File 1 (the harder catch, 60 presses in 20 seconds),
   0xC5 in File 2. An animation change ordered from outside starts the step again.
   Name: worked out from what it does.
   How the games differ: the status bit set every frame is 0x800000 in File 1, 0x2000 in File 2 (the scripted-move bit
   File 1's monsters check). File 2's step 0xC7 is f2_func_0055D6D0.
   The name is an old guess made of code words (two field offsets and an action number); it is listed for a rename
   (to say "falls into the catch").

   Games: Both games.
   Versions: Japanese. */
void play_ba0_ba4_flagged_action30(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    /* flags 0x40 and 0x1000000, set every frame of the catch steps (what each does is not known yet) */
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006D59A0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        /* Play the animation; at its end, go on. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        /* Into the struggling step: 0xC8 in File 1, 0xC5 in File 2. */
        o->act[0] = 1;
        o->act[1] = VER(0xC8, 0xC5);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Action 1, step 0xC8 (D_006DED10): the harder catch (60 presses to break free). As step 0xC5
   (hold_action30_descriptor7092c8) with another struggling animation (kept in D_006D59A8); its control check is
   Player_HeldUntilMashedOrHelped60. Runs every frame while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it.
   Name: worked out from what it does. The name is an old guess made of code words; it is listed for a rename (to say
   "the harder catch's struggle").
   How the games differ: File 2's step 0xC8 is func_0055D830.

   Games: File 1 only.
   Versions: Japanese. */
void hold_action30_descriptor7092d8(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* flags 0x40 and 0x1000000, set every frame of the catch steps (what each does is not known yet) */
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006D59A8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 0xC9 (D_006DED10): as play_ba0_ba4_flagged_action30 (falling into the catch) with another animation
   (kept in D_006D59B0); at its end the character goes on to step 0xC5 (the first catch, 20 presses). Runs every frame
   while the character is in the step.
   Pieces (act[2]): 0 sets up and runs on into 1 (no break); 1 starts the animation; 2 plays it; 3 goes on to step
   0xC5.
   Name: worked out from what it does. The name is an old guess made of code words; it is listed for a rename.
   How the games differ: File 2's step 0xC9 is play_ba0_ba4_flagged_action30 itself.

   Games: File 1 only.
   Versions: Japanese. */
void play_ba0_ba4_flagged_action30_c5(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    /* status bit 0x800000 (the scripted-move bit File 1's monsters check) and flags 0x40 and 0x1000000 (what each
       does is not known yet) */
    o->status |= 0x800000;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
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
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006D59B0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        /* Play the animation; at its end, go on. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        /* Into the first catch, step 0xC5. */
        o->act[0] = 1;
        o->act[1] = 0xC5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Answers player i's health in four bands: 0 at 75% or more, 1 at 50% or more, 2 at 25% or more, 3 below. The partners'
   danger checks and fight plans use it, and so does one of the start steps (player_start_action_steps.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_GetHealthLevel(s32 i) {
    DrawObjFull *p = &gPlayers[i];
    f32 v;

    /* Health as a share of the most it can be (1 when that is 0). */
    if (p->maxHp != 0) {
        v = (f32)p->hp / (f32)p->maxHp;
    } else {
        v = 1.0f;
    }
    if (v >= 0.75f) {
        return 0;
    }
    if (v >= 0.5f) {
        return 1;
    }
    if (v >= 0.25f) {
        return 2;
    }
    return 3;
}

/* Answers player i's virus gauge in four bands: 0 below 50%, 1 from 50%, 2 from 80%, 3 from 90%. The partners' danger
   checks and fight plans and the status screen (player_status_bytes.c) use it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_GetVirusLevel(s32 i) {
    DrawObjFull *p = &gPlayers[i];
    s32 v = 100.0f * ((f32)(u32)p->virus / (f32)gVirusMax[p->character]); /* the gauge in %, by character */

    if (v >= 90) {
        return 3;
    }
    if (v >= 80) {
        return 2;
    }
    return v >= 50; /* 1 from 50%, else 0 */
}

/* Answers whether a character is in one of the steps of action 1 the code treats as moving about freely: standing,
   walking, running and turning (steps 0 to 0xE), the deep-water set (0x4A to 0x55), the sideways stance and its
   sideways moves (0xCD, 0xD0, 0xD1), and a few more groups (0x24, 0x31, 0x32, 0x74 to 0x7C, 0x81 to 0x83, 0x98 to
   0xA0) whose moves are not named yet. Online, only these let another machine's copy of the character slide smoothly
   to the place it was sent (player.c), and the update this machine sends marks them (status bit 0x8000000, the
   "moving freely" mark, send_char_update.c).
   Out: 1 in one of those steps, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_IsStandingStep(DrawObjFull *o) {
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x31:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            return 1;
        }
        break;
    }
    return 0;
}

/* For a character this machine plays: when the virus gauge rises from the amount `from` to the amount `to` past 50%,
   70% or 90%, it records play-log event 0x21, 0x22 or 0x23 (the play log keeps notable moments of the game; only the
   first point passed is recorded). It sends nothing to the other machines. The game calls it whenever the gauge rises
   (player.c, player_11.c, Char_ChangeVirusGauge).
   Name: worked out from what it does. The name says it sends messages, but it records log events; it is listed for a
   rename.

   Games: Both games.
   Versions: Japanese. */
void Virus_SendThresholdMessages(DrawObjFull *o, u32 from, u32 to) {
    f32 a;
    f32 b;

    /* Only the machine that plays the character records it; the first set point passed wins. */
    if (is_locally_controlled_actor(o)) {
        a = Virus_ToPercent(from);
        b = Virus_ToPercent(to);
        if (a < 50.0f && !(b < 50.0f)) {
            Log_EventRecordWithValues(0x21, 0, 0);
            return;
        }
        if (a < 70.0f && !(b < 70.0f)) {
            Log_EventRecordWithValues(0x22, 0, 0);
            return;
        }
        if (a < 90.0f && !(b < 90.0f)) {
            Log_EventRecordWithValues(0x23, 0, 0);
            return;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Answers this machine's player's virus gauge as a percentage (0 to 100). The results screen and the partners' item
   choices use it.
   Name: worked out from what it does.
   How the games differ: File 2's own copy is in player_36_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
f32 Player_GetVirusPercent(void) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    return 100.0f * ((f32)(u32)p->virus / (f32)gVirusMax[p->character]);
}

/* Answers a virus amount n as a percentage of the full gauge of this machine's player's character (each character's
   gauge holds a different amount, gVirusMax). Virus_SendThresholdMessages uses it as the gauge rises.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
f32 Virus_ToPercent(u32 n) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    return 100.0f * ((f32)n / (f32)gVirusMax[p->character]);
}

/* Answers this machine's player's virus gauge in four bands: 0 below 50%, 1 from 50%, 2 from 80%, 3 from 90%. The
   update sent to the other machines carries it (send_char_update.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 Player_GetVirusBandLocal(void) {
    f32 v = Player_GetVirusPercent();
    u8 r;

    if (!(v < 90.0f)) {
        r = 3;
    } else if (!(v < 80.0f)) {
        r = 2;
    } else if (!(v < 50.0f)) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* Action 1, steps 0x4D to 0x4F (D_006DED10), part of the set for floor kind 3 (deep water, as a good guess; see
   player_action_one_steps.c): the character holds the animation 0x1011 (others see motion kind 0x22) and stands still
   (step 0x4D) or turns one way (0x4E) or the other (0x4F) at its turn speed. What the animation shows is not known
   yet.
   When it runs: once a frame while the character is in one of these steps.
   Pieces: 0 and 1 start the animation (blended in over 40 animation frames, unless it already plays) and run straight
   on into 2, which plays it. An animation change ordered from outside sends it to step 0x4A.
   Name: worked out from what it does.
   How the games differ: File 2's copy is func_0064BDD0.

   Games: File 1 only.
   Versions: Japanese. */
void Player_TurnLoopA(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    /* told to change its animation: back to the first step of the set, 0x4A */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    /* Turn by the step: 0x4D stands still, 0x4E and 0x4F turn opposite ways. */
    switch (o->act[1]) {
    case 0x4D:
        break;
    case 0x4E:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x4F:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x22; /* what others see it doing: number 0x22 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->motion != 0x1011) {
            Char_StartMotion(o, 0x1011, 0.0f, 40.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, steps 0x50 to 0x52 (D_006DED10), the same deep-water set: as Player_TurnLoopA with another standing
   animation, 0x1015 (others see motion kind 0x24): 0x50 stands still, 0x51 and 0x52 turn. What the animation shows,
   and how it differs from 0x1011, is not known yet. Runs every frame while the character is in one of these steps.
   Name: worked out from what it does.
   How the games differ: File 2's copy is func_0064BF20.

   Games: File 1 only.
   Versions: Japanese. */
void Player_TurnLoopB(DrawObjFull *o) {
    o->moveFlags |= 0x10; /* for this frame: flag 0x10 (not known yet) */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    /* Turn by the step: 0x50 stands still, 0x51 and 0x52 turn opposite ways. */
    switch (o->act[1]) {
    case 0x50:
        break;
    case 0x51:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x52:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x24; /* what others see it doing: number 0x24 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->motion != 0x1015) {
            Char_StartMotion(o, 0x1015, 0.0f, 40.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Sends the server a message about an item or a room object (item) and clears the last answer (serverAnswer). Online,
   only this machine's own player sends: kinds 1, 3 and 5 are requests that wait for an answer (each gets a new request
   number, counted from 1); 2, 4 and 6 are notices. Kinds 3 and 5 also carry the player's heading. Every kind carries
   the player's room in the field called `who`. Offline there is no server, so kinds 1, 3 and 5 are granted at once
   (answer 1).
   When it runs: when a player asks to pick up an item (1), gives one up (2), leans on or pushes a room object (3, 4),
   and the like (5, 6: action_checks.c, player_room_start.c).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item) {
    ItemMsg m;

    memset(&o->serverAnswer, 0, 4); /* forget the last answer */
    /* Online: this machine's own player sends the message (8 bytes). Requests (1, 3, 5) get a new number. */
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo && item != 0) {
            m.unk3 = 0;
            m.unk2 = 0;
            switch (kind) {
            case 1:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 2:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 3:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->rot[1] >> 8;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 4:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 5:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->rot[1] >> 8;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 6:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            }
            Session_SendMessage(o->kind + 1, &m, 1, 4);
        }
    } else {
        /* Offline: no server, so a request is granted at once. */
        switch (kind) {
        case 1:
            o->serverAnswer = 1;
            break;
        case 3:
            o->serverAnswer = 1;
            break;
        case 5:
            o->serverAnswer = 1;
            break;
        }
    }
}

/* Stores the server's answer r (1 yes, 2 no) to request number req, for the player numbered `to` (1 is the first
   player). It stores it only in session modes 1 and 2 (online). The message code calls it when the answer comes in
   (aq09.c online; single.c, the offline stand-in, calls it too, but offline the request was already granted when it
   was sent, by clear_answer_and_send_item_message).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Item_SetRequestReply(s32 to, s32 r, s32 req) {
    DrawObjFull *p;

    if (is_session_submode_1_or_2() != 0) {
        p = &gPlayers[to - 1];
        p->serverAnswer = r;
        p->serverAnswerTo = req;
    }
}

/* Answers who holds a claim (a lock that lets one player at a time use something in a room script, held for a time):
   0 the owner asked about, 1 nobody (its time is 0), 2 someone else. Online the owner is this machine's player, and
   only when its claim is the latest: the claim's request count (claimCount, raised by each request) equals the count
   it was taken at (claimStamp), so a newer request from someone else has not overtaken it. Runs while a room-script
   job waits for a claim (InteractionJob_ClaimItemSlot).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Claim_WhoHolds(s32 slot, s32 owner) {
    /* Offline: the owner holds it when its number is the holder's. Online: this machine's player, and only when the
       two counts agree. */
    if (is_session_offline() == 1 || is_session_submode_1_or_2() == 0) {
        if ((u8)owner == gWorldState.claimHolder[slot]) {
            return 0;
        }
    } else if (gGamePlayerNo[0] == gWorldState.claimHolder[slot]) {
        if (gWorldState.claimCount[slot] == gWorldState.claimStamp[slot]) {
            return 0;
        }
    }
    return gWorldState.claimTime[slot] == 0 ? 1 : 2; /* no time left: nobody; else someone else */
}

#ifndef VERSION_F2
/* Back to normal standing: action 1, step 0, the standing animation 0x2050 blended in over 10 animation frames. */
#define FINISH_F1_ACTION30(a) \
    do { \
        (a)->motionKind = 0; \
        (a)->actionFlags &= ~1; \
        (a)->act[0] = 1; \
        (a)->act[1] = 0; \
        (a)->act[2] = 1; \
        (a)->act[3] = 0; \
        Char_SaveStart(a); \
        Char_StartMotion((a), 0x2050, 0.0f, 10.0f); \
        Actor_SetTrackRestartMarks(a); \
    } while (0)

/* Action 1, step 0xC2 in File 1 (D_006DED10; reaction 0x14 starts it, Player_StartAction1StepC2AndTell): the character
   lines up at a spot a room script saved for it (its place and facing) and plays one animation there (kept in
   D_006D5970; others see motion kind 0x30, an interaction at a room spot), then stands again. Which room spots use it
   is not known yet.
   When it runs: once a frame while the character is in step 0xC2.
   Pieces: 0 sets the goal from the saved place and runs straight on into 1, which starts the animation (D_006D5970) and
   moves the goal on by the animation's own travel over 20 animation frames; 2 eases the character to the goal over 10
   frames (a third of a second at 30 a second; 20 sixtieths under the 60-a-second rate) while the animation plays; 0xFF
   ends the player's interaction job and goes back to normal standing (action 1, step 0, motion 0x2050). An animation
   change ordered from outside goes straight back to standing.
   Name: worked out from what it does.
   How the games differ: File 2's is in player_39_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Char_AlignAction30ToGoal(DrawObjFull *a) {
    f32 delta[3];
    f32 total;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    a->moveFlags |= 0x1F;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(a) != 0) {
        FINISH_F1_ACTION30(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->motionKind = 0x30; /* what others see it doing: number 0x30 (not named yet) */
        a->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(a); /* remember where it stands as this begins */
        /* The animation must not move it this frame. */
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        a->moveStart[0] = a->standPos[0];
        a->moveStart[2] = a->standPos[2];
        a->moveStart[1] = a->pos[1];
        *(u16 *)&a->moveHeading = a->standHeading;
    case 1:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, 0.0f, 10.0f, D_006D5970);
        *(StepVec3Val *)a->moveSum = *(StepVec3Val *)a->pos;
        *(s16 *)a->unkC4E = a->rot[1];
        a->timer3 = (gOptionsHalfRate[0] != 0) ? 0xA : 0x14; /* a third of a second */
        flCalcTransVelocity(0.0f, 20.0f, delta, ((FlBone **)((Slot1468 *)a->model)->blockTable)[1]);
        /* turn that move by the goal's facing (D_00239D30 holds two pi, which turns the game's angle into radians) */
        flvecRotY(delta, D_00239D30 * (f32)(s32)*(u16 *)&a->moveHeading / 65536.0f);
        ((Vec3 *)a->moveStart)->x += ((Vec3 *)delta)->x;
        ((Vec3 *)a->moveStart)->y += ((Vec3 *)delta)->y;
        ((Vec3 *)a->moveStart)->z += ((Vec3 *)delta)->z;
        break;
    case 2:
        /* Ease towards the goal place and heading while time is left; then put it exactly there. */
        if (a->timer3 != 0) {
            total = (gOptionsHalfRate[0] != 0) ? 0xA : 0x14;
            a->timer3--;
            interpolate_position_smooth(a->pos, a->moveSum, a->moveStart, total - (f32)a->timer3, total);
            Angle_Ease(&a->rot[1], (s16 *)a->unkC4E, &a->moveHeading, total - (f32)a->timer3, total);
            /* The animation must not move it this frame. */
            a->rootMove[0] = 0.0f;
            a->rootMove[1] = 0.0f;
            a->rootMove[2] = 0.0f;
            if (a->timer3 == 0) {
                *(StepVec3Val *)a->pos = *(StepVec3Val *)a->moveStart;
                a->rot[1] = a->moveHeading;
            }
        }
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) { /* the animation has ended */
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        InteractionJob_FinishForPlayer(a);
        FINISH_F1_ACTION30(a);
        break;
    }
}
#endif
