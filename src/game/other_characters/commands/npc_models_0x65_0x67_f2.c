/* FILE 2 ONLY | game > other characters > commands > npc_models_0x65_0x67_f2.c */
/* File 2's code of NPC models 0x67 and 0x65: their update functions (state machines, see npc_models_0x65_0x67.c) and
   the step functions they call, laid out the way File 2 has the NPC. File 1's are in npc_models_0x65_0x67_f1.c. */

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

/* Update function of NPC model 0x67: runs the handler of its state (n->state), then the common updates (resources
   and pose, queued control publication, transition message scheduler).
   File 2 only. */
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

/* State 1 of Npc67: sets state 2, shows the NPC and runs its conversation turn.
   File 2 only. */
void Npc67_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 2 of Npc67: while the NPC lives, runs its room script and its conversation turn; when it is hurt it goes to
   state 3, when dead to state 4 with no health, and either change is sent.
   File 2 only. */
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

/* State 3 of Npc67, the hurt state (UpdateNormal moves the NPC here when it is hurt): looks for a change of the
   NPC's command.
   File 2 only. */
void Npc67_Hurt(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 5 of Npc67: runs the sequence that puts the NPC back at its saved pose.
   File 2 only. */
void Npc67_RestoreSavedPose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of Npc67: runs the sequence that takes the NPC to the end of its route and into the next room.
   File 2 only. */
void Npc67_EndRoute(Npc *n) {
    func_00600A70(n);
}

/* State 7 of Npc67: runs the NPC's conversation turn.
   File 2 only. */
void Npc67_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 4 of Npc67: does nothing.
   File 2 only. */
void Npc67_Dead(Npc *n) {
}

/* In room 0x16 runs the step of Npc67's room script that the actor's phase count selects (0 wait for the event flag,
   1 walk to a spot, 2 finish, 3 stand); in any other room the actor just enters state 0.
   File 2 only. */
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

/* Phase 0 of Npc67's room script (File 2): puts the actor into state 0; both phases wait for event flag 0x79 (bit 25
   of the event words) and then go on to the next phase.
   File 2 only. */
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

/* Update function of NPC model 0x65: runs the handler of its state (n->state), then the common updates (resources
   and pose, queued control publication, transition message scheduler).
   File 2 only. */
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

/* State 1 of Npc65: sets state 2, shows the NPC and runs its conversation turn.
   File 2 only. */
void Npc65_Start(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 2 of Npc65: while the NPC lives, runs its scenario script and its conversation turn; when it is hurt it goes to
   state 3, when dead to state 4 with no health, and either change is sent.
   File 2 only. */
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

/* State 3 of Npc65, the hurt state (UpdateNormal moves the NPC here when it is hurt): looks for a change of the
   NPC's command.
   File 2 only. */
void Npc65_Hurt(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* State 5 of Npc65: runs the sequence that puts the NPC back at its saved pose.
   File 2 only. */
void Npc65_RestoreSavedPose(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* State 6 of Npc65: runs the sequence that takes the NPC to the end of its route and into the next room.
   File 2 only. */
void Npc65_EndRoute(Npc *n) {
    func_00600A70(n);
}

/* State 7 of Npc65: runs the NPC's conversation turn.
   File 2 only. */
void Npc65_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 4 of Npc65: does nothing.
   File 2 only. */
void Npc65_Dead(Npc *n) {
}

/* Runs Npc65's scripted sequence (func_006CA7A0, not decompiled) in scenario 26 (SCENARIO_FLASHBACK) only.
   File 2 only. */
void Npc65_RunScenarioScript(Npc *t) {
    switch (gOptionsScenario[0]) {
    case SCENARIO_FLASHBACK:
        func_006CA7A0(t);
        break;
    }
}
