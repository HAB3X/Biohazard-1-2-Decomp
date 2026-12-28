/* FILE 1 ONLY | game > other characters > command steps > room8_command_steps_f1.c */
/* File 1: the life states of NPC models 0x0C and 0x26 (which people they are is not known yet) and the choice of the
   scenes in rooms 8 and 11. Words used here (state, way, request, held) are explained in command_steps.c.
   Games: File 1 only.
   Versions: Japanese. */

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
    u8 pad[CHR(0xBA0)];
    s32 bits;        /* 0xBA0 */
    u8 padBA4[0xBB4 - 0xBA4];
    u16 unkBB4;
    u8 padBB6[CHR(0xFB7) - CHR(0xBB6)];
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


/* State 2 of Npc0C_Update (NPC model 0x0C), every frame: while the character lives it runs its room 8 or room 11 scene
   (dispatch_room8_four_demo_phases) and its conversation turn. When it is hurt it goes to state 3; when it dies, to
   state 4 with no health left, and the other players are told. The name was a fan's guess; the code shows a life check.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void classify_command_admission_or_tick_room8(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        dispatch_room8_four_demo_phases(n);
        Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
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

/* Every frame while the character lives: in room 8 runs the step of its scene for its phase (0 wait hidden for event
   flag 2, 1 its first way and camera, 2 the talk, 3 the exit); in room 11 its patrol.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* State 2 of Npc26_Update (NPC models 0x26, 0x79, 0x7C, 0x84), every frame: while the character lives it runs its scene
   (admit_actor_6c_command_sequence: a scripted motion played over and over) and its conversation turn. When it is hurt
   it goes to state 3; when it dies, to state 4 with no health left, and the other players are told. The name was a
   fan's guess; the code shows a life check.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void gate_actor_6c_command_adapter(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        admit_actor_6c_command_sequence(n);
        Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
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
