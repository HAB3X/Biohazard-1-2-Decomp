/* FILE 2 ONLY | game > other characters > commands > npc_models_0x65_0x67_f2.c */
/* File 2's code of two computer-run characters, NPC models 0x67 and 0x65 (who they are is not known): their updates
   (state machines, see npc_models_0x65_0x67.c) and the steps they call, laid out the way File 2 has the NPC. File
   1's copies are in npc_models_0x65_0x67_f1.c.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy_ai.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "job.h"
#include "object.h"
#include "options.h"
#include "enums/scenario.h"
#include "thing.h"
#include "ver.h"
#include "game_player_commands_decls.h"

/* An NPC's conversation turn (NpcCycle), at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void Npc67_Init(Npc *n);
void Npc65_Init(Npc *n);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original passes the flag
   word it just read as a second argument, which the callee ignores. */
void Npc67_AdvancePhase(ActorF2 *a, s32 flags);
void Npc67_FinishRoomScript(ActorF2 *a);
void Npc67_WalkToSpot(ActorF2 *a);
s32 Npc_GetLifeStatus(Npc *n);
void Npc_StepConversationTurn(Npc *n, NpcCycle *cycle);
void Npc_StepRestoreSavedPose(Npc *n);
void func_00600A70(Npc *n);
void Npc_WaitForLifeToSettle(Npc *n);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *n, u8 kind);
void Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_006CA7A0(Npc *t);
void Npc67_Start(Npc *n);
void Npc67_UpdateNormal(Npc *n);
void Npc67_Hurt(Npc *n);
void Npc67_RestoreSavedPose(Npc *n);
void Npc67_EndRoute(Npc *n);
void Npc67_ConversationTurn(Npc *n);
void Npc67_Dead(Npc *n);
void Npc67_RunRoomScript(ActorF2 *a);
void Npc67_WaitForEventFlag(ActorF2 *a);
void Npc65_Start(Npc *n);
void Npc65_UpdateNormal(Npc *n);
void Npc65_Hurt(Npc *n);
void Npc65_RestoreSavedPose(Npc *n);
void Npc65_EndRoute(Npc *n);
void Npc65_ConversationTurn(Npc *n);
void Npc65_Dead(Npc *n);
void Npc65_RunScenarioScript(Npc *t);

/* Runs every frame for a computer-run character of NPC model 0x67 (the NPC pool gives it this update by model when
   the scenario places it): runs the step for its state, then the common updates. Its states: 0 start-up
   (Npc67_Init), 1 start, 2 its scripted steps while it lives, 3 hurt (wait for its health to settle), 4 dead
   (nothing), 5 back to its saved pose, 6 walk its route to the next room, 7 a conversation turn. After the state it
   plays any queued message and sends its actions to the other players online. File 1's copy in
   npc_models_0x65_0x67_f1.c is the same code for its own layout.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_Update(Npc *n) {
    switch (n->state) {
    case 0:
        Npc67_Init(n);
        break;
    case 1:
        Npc67_Start(n);
        break;
    case 2:
        Npc67_UpdateNormal(n);
        break;
    case 3:
        Npc67_Hurt(n);
        break;
    case 5:
        Npc67_RestoreSavedPose(n);
        break;
    case 6:
        Npc67_EndRoute(n);
        break;
    case 7:
        Npc67_ConversationTurn(n);
        break;
    case 4:
        Npc67_Dead(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 1 of Npc67_Update: goes to state 2, shows the character and steps its conversation turn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 2 of Npc67_Update, every frame: while the character lives it runs its room script (Npc67_RunRoomScript) and
   its conversation turn. Hurt, it goes to state 3; dead, to state 4 with no health, and the other players are told.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_UpdateNormal(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        Npc67_RunRoomScript((ActorF2 *)n);
        Npc_StepConversationTurn(n, NPC_CYCLE(n));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}

/* State 3 of Npc67_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_Hurt(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 5 of Npc67_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_RestoreSavedPose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of Npc67_Update: walks the character's route into the next room (func_00600A70).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_EndRoute(Npc *n) {
    func_00600A70(n);
}

/* State 7 of Npc67_Update: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 4 of Npc67_Update: dead: does nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_Dead(Npc *n) {
}

/* Every frame while an NPC model 0x67 character lives: in room 0x16 it runs the step of its scene for its phase (0
   wait for event flag 0x79, 1 walk to a spot, 2 finish, 3 stand); in any other room it just stands.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_RunRoomScript(ActorF2 *a) {
    if (a->room == 0x16) {
        switch (a->unk1168) {
        case 0:
            Npc67_WaitForEventFlag(a);
            break;
        case 1:
            Npc67_WalkToSpot(a);
            break;
        case 2:
            Npc67_FinishRoomScript(a);
            break;
        case 3:
            ActorF2_EnterState(a, 0);
            break;
        }
    } else {
        ActorF2_EnterState(a, 0);
    }
}

/* Phase 0 of the room 0x16 scene: the character stands, then waits each frame until event flag 0x79 is set and moves
   the scene on.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_WaitForEventFlag(ActorF2 *a) {
    s32 flags;

    switch (a->unkFEE) {
    case 0:
        ActorF2_EnterState(a, 0);
        a->unkFEE++;
    case 1:
        flags = gWorldState.flagBanks[6][3];
        if (flags & 0x02000000) {
            Npc67_AdvancePhase(a, flags);
        }
        return;
    }
}

/* Runs every frame for a computer-run character of NPC model 0x65 (the NPC pool gives it this update by model when
   the scenario places it): runs the step for its state, then the common updates. Its states: 0 start-up
   (Npc65_Init), 1 start, 2 its scripted steps while it lives, 3 hurt (wait for its health to settle), 4 dead
   (nothing), 5 back to its saved pose, 6 walk its route to the next room, 7 a conversation turn. After the state it
   plays any queued message and sends its actions to the other players online. File 1's copy in
   npc_models_0x65_0x67_f1.c is the same code for its own layout.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_Update(Npc *n) {
    switch (n->state) {
    case 0:
        Npc65_Init(n);
        break;
    case 1:
        Npc65_Start(n);
        break;
    case 2:
        Npc65_UpdateNormal(n);
        break;
    case 3:
        Npc65_Hurt(n);
        break;
    case 5:
        Npc65_RestoreSavedPose(n);
        break;
    case 6:
        Npc65_EndRoute(n);
        break;
    case 7:
        Npc65_ConversationTurn(n);
        break;
    case 4:
        Npc65_Dead(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* State 1 of Npc65_Update: goes to state 2, shows the character and steps its conversation turn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 2 of Npc65_Update, every frame: while the character lives it runs its scenario scene
   (Npc65_RunScenarioScript) and its conversation turn. Hurt, it goes to state 3; dead, to state 4 with no health,
   and the other players are told.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_UpdateNormal(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        Npc65_RunScenarioScript(n);
        Npc_StepConversationTurn(n, NPC_CYCLE(n));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}

/* State 3 of Npc65_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_Hurt(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 5 of Npc65_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_RestoreSavedPose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of Npc65_Update: walks the character's route into the next room (func_00600A70).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_EndRoute(Npc *n) {
    func_00600A70(n);
}

/* State 7 of Npc65_Update: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 4 of Npc65_Update: dead: does nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_Dead(Npc *n) {
}

/* Every frame while an NPC model 0x65 character lives: runs its scene (func_006CA7A0, still in assembly) only in
   Flashback (scenario 26).
   Name: worked out from what it does.
   How the games differ: File 1's runs Npc65_RepeatRequest in The Hive (scenario 28) instead.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_RunScenarioScript(Npc *t) {
    switch (gOptionsScenario[0]) {
    case SCENARIO_FLASHBACK:
        func_006CA7A0(t);
        break;
    }
}
