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

/* Reaction 0x11: starts action 1, step 0x6C. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step6C(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6C);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0xF: starts action 1, step 0x70. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step70(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x70);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0x20: starts action 1, step 0x80. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step80(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x80);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Gives an NPC command sel (bytes 0x114C and 0x114D: a command is waiting, and which). Job_StartKind6AAndFree calls
   it. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_QueueCommandSelector(void *o, u8 sel) {
    FIELD(o, u8, 0x114C) = 1;
    FIELD(o, u8, 0x114D) = sel;
}

/* Reaction 5: a script takes the character's controls (unkBD0) and a command is pending (gWorldState). Name: worked
   out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_MarkCommandPending(DrawObjFull *o) {
    o->unkBD0 = 1;
    gWorldState.commandPending = 1;
}

/* Reaction 0x24: sets status bit 0x200000 (a script's command). Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_SetTransientCommand(DrawObjFull *o) {
    o->status |= 0x200000;
}

/* Reaction 0x28: sets status bit 0x200000 (a script's command) and a script takes the character's controls (unkBD0).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_SetTransientCommandAndMark(DrawObjFull *o) {
    o->status |= 0x200000;
    o->unkBD0 = 1;
}

/* Reaction 2: starts action 1, step 0x1D, and tells the other players' machines. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step1DAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1D);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 3: starts action 1, step 0x1A, and tells the other players' machines. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step1AAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1A);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 4: starts action 1, step 0x6B, and tells the other players' machines. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step6BAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6B);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x1D: starts action 1, step 0x61, and tells the other players' machines. Name: worked out from what it
   does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step61AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x61);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 1: the character stands (action 1, step 0) with a script holding its controls (unkBD0), and the other
   players' machines are told. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1Step0AndTell(DrawObjFull *o) {
    o->unkBD0 = 1;
    ENTER_ACTION_ONE(o, 0);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Reaction 6: starts action 1, step 0x2E with sub-step 2 at 0, a script holding the controls (unkBD0). Name: worked
   out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 0;
    o->unkBD0 = 1;
}

/* Reaction 7: starts action 1, step 0x2E with sub-step 2 at 1, a script holding the controls (unkBD0). Name: worked
   out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub1(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 1;
    o->unkBD0 = 1;
}

/* Reaction 8: starts action 1, step 0x2E with sub-step 2 at 2, a script holding the controls (unkBD0). Name: worked
   out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 2;
    o->unkBD0 = 1;
}

/* Reaction 9: starts action 1, step 0x2E with sub-step 2 at 3, a script holding the controls (unkBD0). Name: worked
   out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 3;
    o->unkBD0 = 1;
}

/* Reaction 0xA: starts action 1, step 0x2E with sub-step 2 at 4, a script holding the controls (unkBD0). Name: worked
   out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step2ESub4(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 4;
    o->unkBD0 = 1;
}

/* Reaction 0x10: drops what the character was doing (Player_CancelForReaction) and starts action 1, step 0x6F. Name:
   worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_CancelAndStartAction1Step6F(DrawObjFull *o) {
    Player_CancelForReaction(o);
    ENTER_ACTION_ONE(o, 0x6F);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Reaction 0x1C: a character in step 0x6D with motion kind 0x2B starts step 0xE0; anyone else is left alone. Name:
   worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1StepE0From6D(DrawObjFull *o) {
    if (o->motionKind == 0x2B && o->act[1] == 0x6D) {
        ENTER_ACTION_ONE(o, 0xE0);
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
}

/* Reaction 0x1E: starts action 1, step 0x39, and tells the other players' machines. Name: worked out from what it
   does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step39AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x39);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x1F: starts action 1, step 0x7F, and tells the other players' machines. Name: worked out from what it
   does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1Step7FAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x7F);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0xB6, and tells the other players' machines (update kind 1). route_item_to_npc_step_b6_or_b8
   (rooms_2.c) calls it when an item goes to a person. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1StepB6AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB6);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Starts action 1, step 0xB8, and tells the other players' machines (update kind 1). route_item_to_npc_step_b6_or_b8
   (rooms_2.c) calls it when an item goes to a person. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StartAction1StepB8AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB8);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* The control check of step 0x82 (Char_StepCddEdgeAction starts it while right is held): letting go of right (8)
   starts step 0x81 again. Returns 1 when it did. Name: worked out from what it does; "Left" in it is wrong, the button
   is right.

   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_StartStep81OnLeftReleased(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x83 (Char_StepCddEdgeAction starts it while left is held): letting go of left (4) starts
   step 0x81 again. Returns 1 when it did. Name: worked out from what it does; "Right" in it is wrong, the button is
   left.

   Games: File 1 only.
   Versions: Japanese. */
s32 Npc_StartStep81OnRightReleased(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x89: with forward let go, starts step 0x8A. Returns 1 when it did. Name: worked out from
   what it does.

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

/* The control check of step 0x8B: with forward let go, starts step 0x8A (the same test as step 0x89's). Returns 1 when
   it did. Name: worked out from what it does.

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
