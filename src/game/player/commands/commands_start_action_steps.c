/* BOTH GAMES | game > player > commands > commands_start_action_steps.c */
/* Reaction-table starts and small control checks. Most functions here are slots of the reaction table D_006DDA80
   (Char_StartReaction runs slot o->reaction when something queued a reaction for a character, such as a door or a
   script): each puts the character into one step of action 1, saves where it starts (Char_SaveStart) and, for many,
   tells the other players' machines (update kind 1 or 3). reaction_steps.c holds more slots.
   The last four are control checks of steps 0x82, 0x83, 0x89 and 0x8B. The first word of these
   names (Npc) is an old guess: the reactions are for any character.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "enemy_update.h"
#include "game_player_commands_decls.h"
#include "player_movement.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

/* Reaction 0x11: puts the character into step 0x6C of the normal action (action 1): a door animation
   plays with the door moving along, then the character turns half round. You see it work a door.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x11 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step6C(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6C);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0xF: puts the character into step 0x70 of the normal action: it is put at the door's spot
   at once and holds an animation there. You see it stand fixed at a door.
   When it runs: when other code (a door, a script or an item job) queues reaction 0xF for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step70(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x70);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0x20: puts the character into step 0x80 of the normal action: two animations play with no
   shadow (the ledge's end), then it stands.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x20 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step80(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x80);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Gives a person command sel: the person's two command bytes at 0x114C and 0x114D get "a command is
   waiting" (1) and which command (sel); the person's own command code then carries it out. Job_StartKind6AAndFree
   (an item job) calls it.
   Name: worked out from what it does ("Npc" is an old guess: see the file top).

   Games: File 1 only.
   Versions: Japanese. */
void Npc_QueueCommandSelector(void *o, u8 sel) {
    FIELD(o, u8, CHR(0x114C)) = 1;
    FIELD(o, u8, CHR(0x114D)) = sel;
}

/* Reaction 5: a script takes the character's controls (unkBD0, the "script holds its controls" mark) and a
   command is noted as pending in the world state (gWorldState); the script then moves the character. You see it
   stop answering the pad.
   When it runs: when other code (a door, a script or an item job) queues reaction 5 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_MarkCommandPending(DrawObjFull *o) {
    o->unkBD0 = 1;
    gWorldState.commandPending = 1;
}

/* Reaction 0x24: puts on the "script's command" status mark (bit 0x200000), which Player_CancelForReaction
   takes off again; while it is on the character is under a script's command.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x24 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_SetTransientCommand(DrawObjFull *o) {
    o->status |= 0x200000;
}

/* Reaction 0x28: puts on the "script's command" status mark (bit 0x200000) and a script takes the
   character's controls (unkBD0). You see it stop answering the pad while a scene plays.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x28 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_SetTransientCommandAndMark(DrawObjFull *o) {
    o->status |= 0x200000;
    o->unkBD0 = 1;
}

/* Reaction 2: puts the character into step 0x1D of the normal action (it walks to a door's spot, plays
   the door-pushing animations and turns round) and tells the other players' machines. You see it push a door.
   When it runs: when other code (a door, a script or an item job) queues reaction 2 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step1DAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1D);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 3: puts the character into step 0x1A of the normal action (it walks beside something, bends
   to it and waits for the "pick this up?" answer) and tells the other players' machines.
   When it runs: when other code (a door, a script or an item job) queues reaction 3 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step1AAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1A);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 4: puts the character into step 0x6B of the normal action (it lines up at a door and plays a
   door animation) and tells the other players' machines.
   When it runs: when other code (a door, a script or an item job) queues reaction 4 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step6BAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6B);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x1D: puts the character into step 0x61 of the normal action (it walks to a set spot and
   heading, waits there, then walks on a set distance and stands) and tells the other players' machines. You see it
   take up a place a scene asks for.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x1D for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step61AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x61);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 1: the character stands (normal action, step 0) with a script holding its controls (unkBD0),
   and the other players' machines are told. You see it stop and stand while a scene plays.
   When it runs: when other code (a door, a script or an item job) queues reaction 1 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1Step0AndTell(DrawObjFull *o) {
    o->unkBD0 = 1;
    ENTER_ACTION_ONE(o, 0);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Reaction 6: puts the character into step 0x2E of the normal action, a scripted animation (no C for
   that step yet), with its sub-step 2 set to 0, which picks which of five such animations plays; a script holds the
   controls (unkBD0) meanwhile.
   When it runs: when other code (a door, a script or an item job) queues reaction 6 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 0;
    o->unkBD0 = 1;
}

/* Reaction 7: puts the character into step 0x2E of the normal action, a scripted animation (no C for
   that step yet), with its sub-step 2 set to 1, which picks which of five such animations plays; a script holds the
   controls (unkBD0) meanwhile.
   When it runs: when other code (a door, a script or an item job) queues reaction 7 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub1(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 1;
    o->unkBD0 = 1;
}

/* Reaction 8: puts the character into step 0x2E of the normal action, a scripted animation (no C for
   that step yet), with its sub-step 2 set to 2, which picks which of five such animations plays; a script holds the
   controls (unkBD0) meanwhile.
   When it runs: when other code (a door, a script or an item job) queues reaction 8 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 2;
    o->unkBD0 = 1;
}

/* Reaction 9: puts the character into step 0x2E of the normal action, a scripted animation (no C for
   that step yet), with its sub-step 2 set to 3, which picks which of five such animations plays; a script holds the
   controls (unkBD0) meanwhile.
   When it runs: when other code (a door, a script or an item job) queues reaction 9 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 3;
    o->unkBD0 = 1;
}

/* Reaction 0xA: puts the character into step 0x2E of the normal action, a scripted animation (no C for
   that step yet), with its sub-step 2 set to 4, which picks which of five such animations plays; a script holds the
   controls (unkBD0) meanwhile.
   When it runs: when other code (a door, a script or an item job) queues reaction 0xA for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub4(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 4;
    o->unkBD0 = 1;
}

/* Reaction 0x10: drops what the character was doing (Player_CancelForReaction) and puts it into step
   0x6F of the normal action: a door animation plays, then it stands.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x10 for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_CancelAndStartAction1Step6F(DrawObjFull *o) {
    Player_CancelForReaction(o);
    ENTER_ACTION_ONE(o, 0x6F);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0x1C: a character in step 0x6D (holding a door animation with the door moving along; motion
   kind 0x2B) goes on to step 0xE0 (a 1-second wait, then the door animation that lets go, a sound, and it stands);
   anyone else is left alone. You see it let go of the door.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x1C for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1StepE0From6D(DrawObjFull *o) {
    if (o->motionKind == 0x2B && o->act[1] == 0x6D) {
        ENTER_ACTION_ONE(o, 0xE0);
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
}

/* Reaction 0x1E: puts the character into step 0x39 of the normal action (it is put on its stand point and
   heading and holds a door animation) and tells the other players' machines.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x1E for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step39AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x39);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x1F: puts the character into step 0x7F of the normal action (it goes to a ledge's spot and
   steps onto it) and tells the other players' machines. You see it climb onto a ledge.
   When it runs: when other code (a door, a script or an item job) queues reaction 0x1F for the character;
   Char_StartReaction then runs this entry of the reaction table.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step7FAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x7F);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Puts the character into step 0xB6 of the normal action (two animations one after the other, then it
   stands) and tells the other players' machines (update kind 1). route_item_to_npc_step_b6_or_b8 (rooms_2.c) calls
   it when an item goes to a person; you see the person play the two animations.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1StepB6AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB6);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Puts the character into step 0xB8 of the normal action (an item animation with a sound, then it
   stands) and tells the other players' machines (update kind 1). route_item_to_npc_step_b6_or_b8 (rooms_2.c) calls
   it when an item goes to a person; you see the person use the item.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1StepB8AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB8);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* The control check of step 0x82, edging right along a ledge (Char_StepCddEdgeAction starts it while
   right is held): letting go of right (button 8) puts the character back into step 0x81, holding on. Answers 1
   when it did, else 0. File 1's control-check table runs it once a frame in the step.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_StartStep81OnRightReleased(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x83, edging left along a ledge (Char_StepCddEdgeAction starts it while left
   is held): letting go of left (button 4) puts the character back into step 0x81, holding on. Answers 1 when it
   did, else 0. File 1's control-check table runs it once a frame in the step.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_StartStep81OnLeftReleased(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x89 (the character has finished at a door and holds its waiting animation):
   with forward let go, it starts step 0x8A (it leaves the door's zone, plays an animation and stands). Answers 1 when
   it did, else 0. File 1's control-check table runs it once a frame in the step.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_StartStep8AWithoutUp(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x8B (holding the third waiting animation at a door): with forward let go,
   it starts step 0x8A, the same test as step 0x89's. Answers 1 when it did, else 0. File 1's control-check table runs
   it once a frame in the step.
   Name: worked out from what it does ("ViaAdapter": the same test as Npc_StartStep8AWithoutUp, reached through
   another table entry).

   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_StartStep8AWithoutUpViaAdapter(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}
