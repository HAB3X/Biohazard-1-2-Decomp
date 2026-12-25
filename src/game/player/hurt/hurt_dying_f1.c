/* FILE 1 ONLY | game > player > hurt > hurt_dying_f1.c */
/* Characters dying, File 1: three of the steps of the "dead" action (action 4).

   The dead action has a dozen steps, one for each way of dying; Actor_RunDeadAction in hurt_die_without_motion.c lists
   them all. The three here need no animation: the character is marked dead, and one of them also hides it. See hurt.c
   for how actions, steps and pieces work.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "game_effects_decls.h"
#include "hurt_dying_f1_decls.h"
#include "enums/actor_type.h"

/* Dead action, step 7: a dead character is taken out of the game, quietly.

   What the player sees: the character vanishes.
   When the game runs it: once a frame while the character is in action 4, step 7; only the first call does anything.
   In: o, the character. Out: nothing; the character itself is changed.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_RemoveDeadFromGame(DrawObjFull *o) {
    /* Every frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, and one more movement flag (0x10, what it does is not known yet). It can never be hit again. */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0 (the only real one): mark it dead and hidden, then move on to piece 1. */
        o->act[2]++;
        o->visible = 0; /* not drawn */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x1120; /* status flags: down (0x120) and 0x1000 (not known yet) */
        o->startingMotion = 1;
        o->hp = 0; /* no health */
        Char_SaveStart(o);
        /* Its animation must not move it. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        /* A player's character: tell the other players' machines it has left its room. */
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        break;
    case 1:
        break; /* piece 1: nothing more to do */
    }
}

/* Dead action, step 10: a character dies where it stands, in view.

   What the player sees: the character stays in sight, dead. If it is the character played on this machine, the first
   sound in that character's own sound set plays and the game notes that this player is out.
   When the game runs it: once a frame while the character is in action 4, step 10; only the first call does anything.
   In: o, the character. Out: nothing; the character itself is changed.

   How it differs from Char_RemoveDeadFromGame above: the character is not hidden, status flag 0x1000 is not set, and
   the local player's sound and "out" note are added.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_DieVisible(DrawObjFull *o) {
    /* Every frame: the same five movement flags as Char_RemoveDeadFromGame above, and it can never be hit again. */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0: mark it dead ("dying" for others to see, the "down" status flags, no health) and stop its animation
           from moving it. */
        o->act[2]++;
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x120;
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
        /* The character played on this machine: note that our character is out (the game then fades and ends the
           scenario) and play the first sound of its own sound set. */
        if (is_locally_controlled_actor(o) == 1) {
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Dead action, step 11: the same as Actor_DieVisible above. The game has it twice.

   What the player sees: the character stays in sight, dead; for the character played on this machine its own sound
   plays and the game notes that this player is out.
   When it runs: once a frame while the character is in step 11 of the dead action (Actor_RunDeadAction).
   In: o, the character. Out: nothing; the character itself is changed.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_DieVisibleB(DrawObjFull *o) {
    /* Every frame: all five movement flags (walls do not stop it, it keeps its floor, nothing can hit it, it moves
       as far as its animation does, and flag 0x10, not known yet), and it can never be hit again. */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* Piece 0, as in Actor_DieVisible: mark it dead, tell the others, and the local player's sound and note. */
        o->act[2]++;
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->status |= 0x120;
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
            gGame.ownCharOut = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}
