/* BOTH GAMES | game > player > reaction_steps.c */
/* The reaction table: Char_StartReaction (player.c) runs the function that slot `o->reaction` of the table holds
   (File 1: D_006DDA80, 44 slots; File 2: the table at 0x71EC70, 48 slots; the slots below are the same in both) when
   something has queued a reaction for a character (Actor_QueueReaction). The functions here are the ones whose whole
   job is to put the character into one step of action 1 (or 3), save where it starts (Char_SaveStart) and, for most,
   send its new state to the other players (state message kind 3). A name gives the slot and the step, both in hex:
   Reaction18_EnterStep12 is slot 0x18, which enters step 0x12 of action 1. File 1's other slots are in
   player/commands/room2_route_commands_f1.c and player/player_start_action_steps.c. Doors queue reactions 0x12 and 0x27
   (Door_EndInteraction); slot 0x12 holds set_actor_secondary8c_or8d, not a function of this file.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "enemy_update.h"
#include "player_movement.h"

/* Puts the character into step `step` of action `action`. */
#define ENTER_STEP(o, action, step) \
    (o)->act[0] = (action);         \
    (o)->act[1] = (step);           \
    (o)->act[2] = 0;                \
    (o)->act[3] = 0


/* Reaction 0x18: puts the character into action 1, step 0x12 (the character walks to its spot and plays three
   animations), remembers where it starts and tells the other players' machines (update kind 3). Runs when something
   queues reaction 0x18 for the character (Char_StartReaction). Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Reaction18_EnterStep12(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x12);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x21: puts the character into action 3, step 0x13 (a hurt step; what it shows is not worked out), remembers
   where it starts and tells the other players' machines (update kind 3). Runs when something queues reaction 0x21 for
   the character (Char_StartReaction). Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Reaction21_EnterAction3Step13(DrawObjFull *o) {
    ENTER_STEP(o, 3, 0x13);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

#ifdef VERSION_F2

/* Reaction 2: puts the character into action 1, step 0x1D (pushing a door: walks to the door spot and plays a push
   animation), remembers where it starts and tells the other players' machines (update kind 3). Runs when something
   queues reaction 2 for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction02_EnterStep1D(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x1D);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 3: puts the character into action 1, step 0x1A (walks to a spot beside something, bends to it and waits for
   the "pick this up?" answer), remembers where it starts and tells the other players' machines (update kind 3). Runs
   when something queues reaction 3 for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction03_EnterStep1A(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x1A);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 4: puts the character into action 1, step 0x6B (lines up with a spot, then plays an animation), remembers
   where it starts and tells the other players' machines (update kind 3). Runs when something queues reaction 4 for the
   character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction04_EnterStep6B(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x6B);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0xF: puts the character into action 1, step 0x70 (stands at the door's spot and heading and holds an
   animation there), remembers where it starts and does not tell the other players' machines. Runs when something queues
   reaction 0xF for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction0F_EnterStep70(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x70);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0x11: puts the character into action 1, step 0x6C (plays an animation with the door's model moving along,
   then turns half round), remembers where it starts and does not tell the other players' machines. Runs when something
   queues reaction 0x11 for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction11_EnterStep6C(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x6C);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0x14: puts the character into action 1, step 0xC2 (lines up with a goal spot), remembers where it starts and
   tells the other players' machines (update kind 3). Runs when something queues reaction 0x14 for the character
   (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction14_EnterStepC2(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0xC2);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x15: puts the character into action 1, step 0xC3 (lines up with a goal spot, waits, then plays a two-part
   exit animation), remembers where it starts and tells the other players' machines (update kind 3). Runs when something
   queues reaction 0x15 for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction15_EnterStepC3(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0xC3);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x1B: puts the character into action 1, step 0xCE (walks to a spot, plays an animation and turns a quarter
   turn), remembers where it starts and tells the other players' machines (update kind 3). Runs when something queues
   reaction 0x1B for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction1B_EnterStepCE(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0xCE);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x1D: puts the character into action 1, step 0x61 (walks to a spot, waits there, then walks on a set
   distance and stands), remembers where it starts and tells the other players' machines (update kind 3). Runs when
   something queues reaction 0x1D for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction1D_EnterStep61(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x61);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x1E: puts the character into action 1, step 0x39 (stands on its spot and holds the middle animation of a
   door push), remembers where it starts and tells the other players' machines (update kind 3). Runs when something
   queues reaction 0x1E for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction1E_EnterStep39(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x39);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x1F: puts the character into action 1, step 0x7F (goes to a spot and plays an animation there with no
   shadow), remembers where it starts and tells the other players' machines (update kind 3). Runs when something queues
   reaction 0x1F for the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction1F_EnterStep7F(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x7F);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x20: puts the character into action 1, step 0x80 (plays two animations with no shadow, then stands),
   remembers where it starts and does not tell the other players' machines. Runs when something queues reaction 0x20 for
   the character (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction20_EnterStep80(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x80);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0x2A: puts the character into action 1, step 0x41 (stands idle), remembers where it starts and tells the
   other players' machines (update kind 3). Runs when something queues reaction 0x2A for the character
   (Char_StartReaction). Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Reaction2A_EnterStep41(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0x41);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Puts the character into action 1, step 0xB6 (two animations one after the other, then standing), remembers where it
   starts and tells the other players' machines (update kind 1). Runs when the character picks up item 0x193
   (func_0061FFC0); it is not in the reaction table. Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_EnterStepB6(DrawObjFull *o) {
    ENTER_STEP(o, 1, 0xB6);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

#endif

#ifndef VERSION_F2
/* Action 1, step 0x12's control check (from File 1's table gActionOneStepChecks): does nothing and answers 0. Name:
   worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Action1_RunStep12(void) {
    return 0;
}
#endif
