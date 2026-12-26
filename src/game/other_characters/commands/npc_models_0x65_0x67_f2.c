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
#include "commands_f2_decls.h"
#include "npc_models_0x65_0x67_f2.h"

/* An NPC's conversation turn (NpcCycle), at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void Npc67_Init(Npc *n);
void Npc65_Init(Npc *n);
void Npc67_FinishRoomScript(ActorF2 *a);
void Npc67_WalkToSpot(ActorF2 *a);
s32 Npc_GetLifeStatus(Npc *n);
void Npc_StepConversationTurn(Npc *n, NpcCycle *cycle);
void Npc_StepRestoreSavedPose(Npc *n);
void Npc_WalkRouteToNextRoom(Npc *n);
void Npc_WaitForLifeToSettle(Npc *n);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *n, u8 kind);
void Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void Npc_WaitForFlagThenWalk();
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

/* File 2: runs every frame for a computer-run character of NPC model 0x67 (103; which person it is is not known yet;
   the NPC code gives it this update by its model when the scenario places it): runs the step for its state, then the
   updates every such character gets. Its states: 0 set up (Npc67_Init), 1 start, 2 its scene while it lives, 3 hurt
   (wait for its health to settle), 4 dead (nothing), 5 back to its saved pose, 6 walk its route to the next room, 7 a
   turn in a conversation. After the state it moves its body (Player_StepReduced), plays any message waiting for it,
   sends its actions to the other players online, and runs an empty step the original keeps. File 1's copy in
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

/* File 2: state 6 of Npc67_Update: walks the character along its route into the next room (Npc_WalkRouteToNextRoom:
   File 2's walk, as File 1's Npc_WalkRouteToNextRoom). Runs every frame while the character is in that state.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_EndRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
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

/* File 2: every frame while an NPC model 0x67 character lives: in room 0x16 (room 22) it runs the step of its scene for
   its phase (0 wait for event flag 0x79, which the room's script sets; 1 walk to a set place; 2 finish and set event
   flag 0x7A; 3 stand); in any other room it just stands (way 0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_RunRoomScript(ActorF2 *a) {
    if (a->room == 0x16) {
        switch (a->scriptPhase) {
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

/* File 2: moves NPC model 0x67's room 0x16 scene on to its next phase and clears the phase's steps.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void Npc67_AdvancePhase(ActorF2 *a) {
    a->unkFEC = 0;
    a->scriptPhase++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* File 2: phase 0 of NPC model 0x67's room 0x16 scene: the character stands (way 0), then waits each frame until event
   flag 0x79 is set (the room's script sets it; what story moment that is is not known yet) and moves the scene on to
   phase 1.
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
            Npc67_AdvancePhase(a);
        }
        return;
    }
}

/* File 2: phase 1 of NPC model 0x67's room 0x16 scene, every frame: the character walks to a set place. Within 20 game
   units it turns to face 0x5780 (about 123 degrees; 0x10000 is a full turn), marks that a scripted move is under way
   (byte 0xFE8 set to 1; the way sets it back to 0 when the turn is done) and the scene moves on to phase 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_WalkToSpot(ActorF2 *a) {
    Vec3 goal;

    goal = D_006FD8E0;
    a->unk113C[0] = goal.x;
    a->unk113C[1] = goal.y;
    a->unk113C[2] = goal.z;
    Npc_WalkTo((Npc *)a, &goal.x);
    ActorF2_EnterState(a, 1);
    if (!(20.0f <= Char_GetDistance((DrawObjFull *)a, a->unk113C))) {
        a->unk1014 = 0x5780;
        a->unkFE8 = 1;
        ActorF2_EnterState(a, 0xD);
        Npc67_AdvancePhase(a);
    }
}

/* File 2: phase 2 of NPC model 0x67's room 0x16 scene: once its turn has ended (the way has set byte 0xFE8 back to 0),
   sets event flag 0x7A, moves the scene on and saves where it stands to its record. It calls Npc67_SaveToRecord
   without handing over the character; the character is still in the processor's first argument place.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc67_FinishRoomScript(ActorF2 *a) {
    if (a->unkFE8 == 0) {
        EvFlag_PutAsOurs(0x7A, 1);
        Npc67_AdvancePhase(a);
        Npc67_SaveToRecord();
    }
}

/* File 2: runs every frame for a computer-run character of NPC model 0x65 (101; which person it is is not known yet;
   the NPC code gives it this update by its model): the same states and updates as Npc67_Update, with its own scene in
   state 2 (Npc65_RunScenarioScript). After the state it moves its body (Player_StepReduced), plays any message waiting
   for it, sends its actions to the other players online, and runs an empty step the original keeps.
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

/* File 2: state 6 of Npc65_Update: walks the character along its route into the next room (Npc_WalkRouteToNextRoom:
   File 2's walk, as File 1's Npc_WalkRouteToNextRoom). Runs every frame while the character is in that state.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Npc65_EndRoute(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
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

/* File 2: every frame while an NPC model 0x65 character lives: runs its scene only in Flashback (scenario 26). The
   scene is Npc_WaitForFlagThenWalk; it walks the character to places (it calls Npc_WalkTo and
   Char_GetDistance), and what it shows the player is not known yet.
   Name: worked out from what it does.

   How the games differ: File 1's runs its scene in The Hive (scenario 28) instead.

   Games: File 2 only.
   Versions: Japanese. */
void Npc65_RunScenarioScript(Npc *t) {
    switch (gOptionsScenario[0]) {
    case SCENARIO_FLASHBACK:
        Npc_WaitForFlagThenWalk(t);
        break;
    }
}
