/* FILE 2 ONLY | game > other characters > commands > commands_f2.c */
/* The updates of two kinds of computer-run character in File 2 (func_006A44C0 and func_006A4A10) and the steps
   of their scenes. Their states 3 to 7 are in commands_retry_f2.c.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "thing.h"
#include "job.h"
#include "options.h"
#include "ver.h"
#include "game_player_commands_decls.h"

void Player_StepReduced(Npc *n);
void send_periodic_actions_to_others(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_006A45B0(Npc *n);
void func_006A4630(Npc *n);
void func_006A46A0(Npc *n);
void func_006A4670(Npc *n);
void func_006A4650(Npc *n);
void NpcCC_WalkRoute(Npc *n);
void f2_func_006A4680(Npc *n);
void func_006A4690(Npc *n);
void func_006A4B00(Npc *n);
void func_006A4B80(Npc *n);
void func_006A4BF0(Npc *n);
void func_006A4BC0(Npc *n);
void func_006A4BA0(Npc *n);
void NpcCD_WalkRoute(Npc *n);
void func_006A4BD0(Npc *n);
void func_006A4BE0(Npc *n);

/* An NPC's conversation turn (NpcCycle), at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void Npc_StepConversationTurn(Npc *n, NpcCycle *c);
s32 Npc_GetLifeStatus(Npc *n);
void queue_actor_message_with_zero_payload(u8 slot);
void Npc_SendActionToOthers(Npc *n, u8 kind);
void func_006A4720(Npc *n);
void f2_func_006A4C70(Npc *n);

extern Vec3 D_0073CBC8;
extern Vec3 D_0073CBD8;
void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);
void Npc_AdvanceScriptPhase(void *o);
extern NpcRecord gNpcRecords[];

/* File 2: runs every frame for a computer-run character with a scene like File 1's NPC model 0xCB in Decisions,
   Decisions (stand, walk to a place, then turn and go; see func_006A4720). File 2's code that hands it out by NPC model
   is still in assembly, so which model gets it is not shown here. Its states: 0 reset (func_006A45B0), 1 start
   (func_006A4630), 2 its scene while it lives (func_006A46A0), 3 hurt (func_006A4670), 4 dead (func_006A4690), 5 back
   to its saved pose (func_006A4650), 6 walk its route to the next room (NpcCC_WalkRoute), 7 a turn in a conversation
   (f2_func_006A4680). After the state it moves its body (Player_StepReduced), plays any message waiting for it, sends
   its actions to the other players online, and runs an empty step the original keeps.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A44C0(Npc *n) {
    switch (n->state) {
    case 0:
        func_006A45B0(n);
        break;
    case 1:
        func_006A4630(n);
        break;
    case 2:
        func_006A46A0(n);
        break;
    case 3:
        func_006A4670(n);
        break;
    case 5:
        func_006A4650(n);
        break;
    case 6:
        NpcCC_WalkRoute(n);
        break;
    case 7:
        f2_func_006A4680(n);
        break;
    case 4:
        func_006A4690(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* File 2: state 0 of func_006A44C0: clears the character's scene steps, actions and way (back to 0, standing) and moves
   it on to state 1 (start); unless it is held (status bit 0x08000000: a scripted action running) it is also shown. Runs
   once, on the frame the character is placed.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A45B0(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & 0x8000000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1; /* drawn */
    }
}

/* State 1 of func_006A44C0: goes to state 2, shows the character and steps its conversation turn.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4630(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 2 of func_006A44C0, every frame: while the character lives it runs its scene (func_006A4720) and its
   conversation turn. Hurt, it goes to state 3; dead, to state 4 with no health, and the other players are told.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A46A0(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        func_006A4720(n);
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

/* File 2: phase 1 of func_006A44C0's scene, every frame: the character walks (way 1) to a set place (2910, 0, 4200 in
   game units: across, height, along; D_0073CBC8); within 20 game units of it the scene moves on to phase 2.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4820(ActorF2 *n) {
    Vec3 goal;

    goal = D_0073CBC8;
    n->unk113C[0] = goal.x;
    n->unk113C[1] = goal.y;
    n->unk113C[2] = goal.z;
    Npc_WalkTo(n, n->unk113C);
    ActorF2_EnterState(n, 1);
    if (20.0f <= Char_GetDistance(n, n->unk113C)) {
        return;
    }
    Npc_AdvanceScriptPhase(n);
}

/* File 2: runs every frame for a computer-run character with a scene of its own (f2_func_006A4C70: wait for event flag
   0x2E, walk to a place, then leave the game). File 2's code that hands it out by NPC model is still in assembly, so
   which model gets it is not shown here. Its states: 0 reset (func_006A4B00), 1 start (func_006A4B80), 2 its scene
   while it lives (func_006A4BF0), 3 hurt (func_006A4BC0), 4 dead (func_006A4BE0), 5 back to its saved pose
   (func_006A4BA0), 6 walk its route to the next room (NpcCD_WalkRoute), 7 a turn in a conversation (func_006A4BD0).
   After the state it moves its body (Player_StepReduced), plays any message waiting for it, sends its actions to the
   other players online, and runs an empty step the original keeps.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4A10(Npc *n) {
    switch (n->state) {
    case 0:
        func_006A4B00(n);
        break;
    case 1:
        func_006A4B80(n);
        break;
    case 2:
        func_006A4BF0(n);
        break;
    case 3:
        func_006A4BC0(n);
        break;
    case 5:
        func_006A4BA0(n);
        break;
    case 6:
        NpcCD_WalkRoute(n);
        break;
    case 7:
        func_006A4BD0(n);
        break;
    case 4:
        func_006A4BE0(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* File 2: state 0 of func_006A4A10: clears the character's scene steps, actions and way (back to 0, standing) and moves
   it on to state 1 (start); unless it is held (status bit 0x08000000: a scripted action running) it is also shown. Runs
   once, on the frame the character is placed.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4B00(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & 0x8000000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1; /* drawn */
    }
}

/* State 1 of func_006A4A10: goes to state 2, shows the character and steps its conversation turn.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4B80(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 7 of func_006A4A10: steps the character's turn in a conversation (Npc_StepConversationTurn).
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4BD0(Npc *n) {
    Npc_StepConversationTurn(n, NPC_CYCLE(n));
}

/* State 2 of func_006A4A10, every frame: while the character lives it runs its scene (f2_func_006A4C70) and its
   conversation turn. Hurt, it goes to state 3; dead, to state 4 with no health, and the other players are told.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4BF0(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        f2_func_006A4C70(n);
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

/* File 2: phase 1 of func_006A4A10's scene, every frame: the character walks (way 1) to a set place (2447, 0, 500 in
   game units: across, height, along; D_0073CBD8); within 20 game units of it the scene moves on to phase 2.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4D80(ActorF2 *n) {
    Vec3 goal;

    goal = D_0073CBD8;
    n->unk113C[0] = goal.x;
    n->unk113C[1] = goal.y;
    n->unk113C[2] = goal.z;
    Npc_WalkTo(n, n->unk113C);
    ActorF2_EnterState(n, 1);
    if (20.0f <= Char_GetDistance(n, n->unk113C)) {
        return;
    }
    Npc_AdvanceScriptPhase(n);
}

/* File 2: phase 2 of func_006A4A10's scene: the character leaves the game. It is hidden and its saved record is marked
   as not placed (bit 0 of the record's byte 7 cleared), so it does not come back in any room; then it stays in the last
   step.
   Games: File 2 only.
   Versions: Japanese. */
void func_006A4E50(ActorF2 *a) {
    NpcRecord *row = &gNpcRecords[a->unkFD1];

    switch (a->unkFEE) {
    case 0:
        a->visible = 0; /* not drawn */
        row->unk7 &= 0xFE;
        a->unkFEE += 1;
        break;
    case 1:
        break;
    }
}
