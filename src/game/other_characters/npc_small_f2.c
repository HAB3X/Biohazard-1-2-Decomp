/* FILE 2 ONLY | game > other characters > npc_small_f2.c */
/* Story characters run by the computer (NPCs), File 2: the per-frame update of two kinds of NPC, and small helpers.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"
#include "object.h"
#include "options.h"
#include "game_player_commands_decls.h"

/* An NPC's turn in a conversation: its record sits at 0x10C0 in the NPC's work area. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))
s32 Npc_GetLifeStatus(Npc *n);
void Npc_StepConversationTurn(Npc *n, NpcCycle *cycle);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *n, u8 kind);
void Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_006A0A90(Person *n);
void func_00712E00(Npc *n);
void func_00712EB0(Npc *n);
void func_00712FF0(Npc *n);
void func_00712FC0(Npc *n);
void func_00712FA0(Npc *n);
void func_00712FB0(Npc *n);
void func_00712FD0(Npc *n);
void func_00712FE0(Npc *n);
void func_00713BB0(Npc *n);
void func_00713C90(Npc *n);
void run_npc_commands_while_alive(Npc *n);
void func_00713CD0(Npc *n);
void func_00713CB0(Npc *n);
void func_00713CC0(Npc *n);
void func_00713CE0(Npc *n);
void func_00713CF0(Npc *n);

/* State 2 of the first kind of NPC: alive.

   In: n, the NPC. Out: nothing.
        well: run its own step and its turn in the conversation
        dying: go to state 3
        dead: go to state 4, with no health, and queue the message that says so
   A change of state is sent to the other players.

   The first kind's update (func_006A07D0) runs it every frame in that state.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A0A10(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        func_006A0A90(&n->person);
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

/* Runs the second kind of NPC for one frame: the function for its state, then the parts every NPC shares (its reduced
   character step, any queued scene message, the regular messages to the other players).

   The code at 0x00662DC0 runs it every frame for each NPC of that kind.
   Games: File 2 only.
   Versions: Japanese. */
void func_00712D10(Npc *n) {
    switch (n->state) {
    case 0:
        func_00712E00(n);
        break;
    case 1:
        func_00712EB0(n);
        break;
    case 2:
        func_00712FF0(n);
        break;
    case 3:
        func_00712FC0(n);
        break;
    case 5:
        func_00712FA0(n);
        break;
    case 6:
        func_00712FB0(n);
        break;
    case 7:
        func_00712FD0(n);
        break;
    case 4:
        func_00712FE0(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* Runs the third kind of NPC for one frame: the function for its state, then the parts every NPC shares. The same shape
   as func_00712D10, with the third kind's state functions.

   The code at 0x00662DC0 runs it every frame for each NPC of that kind.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713AC0(Npc *n) {
    switch (n->state) {
    case 0:
        func_00713BB0(n);
        break;
    case 1:
        func_00713C90(n);
        break;
    case 2:
        run_npc_commands_while_alive(n);
        break;
    case 3:
        func_00713CD0(n);
        break;
    case 5:
        func_00713CB0(n);
        break;
    case 6:
        func_00713CC0(n);
        break;
    case 7:
        func_00713CE0(n);
        break;
    case 4:
        func_00713CF0(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* Moves the third kind of NPC on to its next step: adds one to its step counter (0x1168) and clears three of its step
   bytes.

   func_00713D80 calls it when a step is done.
   Games: File 2 only.
   Versions: Japanese. */
void func_00713EA0(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}
