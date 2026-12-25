/* FILE 1 ONLY | game > player > hurt > hurt_forwards_and_zero_health_hides_f1.c */
/* Characters hurt and dying, File 1: two steps that only hand over to another function, and three steps of the "dead"
   action (action 4) in which the character dies and is hidden.

   See hurt.c for how actions, steps and pieces work, and Actor_RunDeadAction (hurt_die_without_motion.c) for the list
   of the dead action's steps.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "game_player_hurt_decls.h"
#include "game_effects_decls.h"
#include "hurt_3_f1_decls.h"
#include "enums/actor_type.h"

/* A step of the hurt action that does nothing itself: it hands the character to Char_StepStruck, which plays "struck by
   a hit". The game has a function of its own for it; its name is an older guess.

   What the player sees: the character reels from a hit that throws it forwards.
   When it runs: once a frame while the character is in the hurt action (action 3), step 0x4A, one of its two "thrown
   forwards" steps (the hurt action's step list picks it).
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_HurtStepToStruck(void *o) {
    Char_StepStruck(o);
}

/* A second step that hands over to Char_StepStruck in the same way.

   What the player sees: the character reels from a hit that throws it forwards.
   When it runs: once a frame while the character is in the hurt action (action 3), step 0x46, the other "thrown
   forwards" step.
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_HurtStepToStruck2(void *o) {
    Char_StepStruck(o);
}

/* Dead action, step 5: a character dies and is hidden, with the local player's sound.

   What the player sees: the character vanishes. If it is the character played on this machine, the first sound in
   that character's own sound set plays and the game notes that this player is out.
   When the game runs it: once a frame while the character is in action 4, step 5; only the first call does anything.
   In: o, the character. Out: nothing; the character itself is changed.

   How it differs from Char_RemoveDeadFromGame (hurt_dying_f1.c): the local player's sound and "out" note.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_DieHiddenLoud(DrawObjFull *o) {
    /* Every frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, and flag 0x10 (not known yet); and it can never be hit again. */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: hide it and mark it dead ("dying" for others to see, the "down" status flags and 0x1000, no health);
           its animation must not move it. */
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x1120;
        o->startingMotion = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* A player's character: tell the other machines it has left its room. */
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        /* The character played on this machine: note that our character is out, and play the first sound of its own
           sound set. */
        if (is_locally_controlled_actor(o) == 1) {
            gGameOwnCharOut[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Dead action, step 6: the same as Actor_DieHiddenLoud above. The game has it three times.

   What the player sees: the character vanishes; for the character played on this machine its own sound plays and the
   game notes that this player is out.
   When it runs: once a frame while the character is in step 6 of the dead action (Actor_RunDeadAction).
   In: o, the character. Out: nothing; the character itself is changed.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_DieHiddenLoudB(DrawObjFull *o) {
    /* Every frame: all five movement flags (walls do not stop it, it keeps its floor, nothing can hit it, it moves
       as far as its animation does, flag 0x10, not known yet), and it can never be hit again. */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0, as in Actor_DieHiddenLoud: hide it, mark it dead, tell the others, local sound and note. */
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x1120;
        o->startingMotion = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGameOwnCharOut[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Dead action, step 8: the third copy of Actor_DieHiddenLoud.

   What the player sees: the character vanishes; for the character played on this machine its own sound plays and the
   game notes that this player is out.
   When it runs: once a frame while the character is in step 8 of the dead action (Actor_RunDeadAction).
   In: o, the character. Out: nothing; the character itself is changed.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_DieHiddenLoudC(DrawObjFull *o) {
    /* Every frame: all five movement flags (walls do not stop it, it keeps its floor, nothing can hit it, it moves
       as far as its animation does, flag 0x10, not known yet), and it can never be hit again. */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0, as in Actor_DieHiddenLoud: hide it, mark it dead, tell the others, local sound and note. */
        o->act[2]++;
        o->visible = 0;
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x1120;
        o->startingMotion = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGameOwnCharOut[0] = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}
