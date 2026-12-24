/* FILE 1 ONLY | game > other characters > command steps > room8_command_steps_f1.c */
/* Steps of the commands of computer-run characters. */

#include "common.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "uiscreen.h"
#include "npc_script_f1.h"
#include "other_characters_command_steps_decls.h"

s32 Npc_GetLifeStatus(Npc *n);
void dispatch_room8_four_demo_phases(Npc *n);
s32 Npc_StepConversationTurn(Npc *n, u8 *c);
void queue_actor_message_with_zero_payload(u8 id);
void Npc_SendActionToOthers(Npc *o, u8 kind);
void wait_global4_then_resolve_target_enqueue(Npc *n);

typedef struct {
    u8 pad[0xBA0];
    s32 bits;        /* 0xBA0 */
    u8 padBA4[0xBB4 - 0xBA4];
    u16 unkBB4;
    u8 padBB6[0xFB7 - 0xBB6];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;
    u8 padFD3;
    s16 request;     /* 0xFD4 */
    u8 padFD6[0x1155 - 0xFD6];
    s8 flag1155;
} ScenarioView;


/* Runs the room 8 demo phases while the NPC lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change.
   File 1 only. */
void classify_command_admission_or_tick_room8(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        dispatch_room8_four_demo_phases(n);
        Npc_StepConversationTurn(n, (u8 *)n + 0x10A4);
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

/* Room 8 runs one of four demo phase steps by the phase word at 0x1150; room 11 runs its waypoint cycle step.
   File 1 only. */
void dispatch_room8_four_demo_phases(Npc *n) {
    u16 room = n->room;

    if (room == 8) {
        switch (n->phase) {
        case 0:
            wait_global4_then_resolve_target_enqueue(n);
            return;
        case 1:
            start_motion_six_then_wait_fcc(n);
            return;
        case 2:
            Npc_StepRoom8DemoTalk(n);
            return;
        case 3:
            Npc_StepRoom8DemoExit(n);
            return;
        }
    } else if (room == 11) {
        Npc_StepRoom11Patrol(n);
    }
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change.
   File 1 only. */
void gate_actor_6c_command_adapter(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        admit_actor_6c_command_sequence(n);
        Npc_StepConversationTurn(n, (u8 *)n + 0x10A4);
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
