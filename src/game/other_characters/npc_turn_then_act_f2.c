// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > other characters > npc_turn_then_act_f2.c */
/* How an NPC of File 2 turns before it acts. */

#include "common.h"
#include "npc_turn_then_act_f2.h"

/* Starts a step of an action.
   File 2 only. */
static inline void set_step(ActorF2 *o, u8 a, u8 b) {
    o->act[0] = a;
    o->act[1] = b;
    o->act[2] = o->act[3] = 0;
}

/* Turns an NPC to a heading, waits for the action button, then lets it do its action.
   File 2 only. */
void Npc_TurnThenAct(ActorF2 *o) {
    switch (o->unkFD4) {
    case 0:
        o->unkFD4++;
    case 1:
        o->unkFD4++;
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw((DrawObjFull *)o, (s16)(*(u16 *)&o->unk1014), 0x800);
        o->act[2] = o->act[3] = 0;
        switch (o->act[1]) {
        case 3:
            switch (o->motionKind) {
            case 0x1A:
                set_step(o, 1, 0x34);
                o->unkFD4 = 4;
                break;
            default:
                set_step(o, 1, 0);
                o->unkFD4 = 2;
            }
            break;
        case 1:
            o->unkFD4 = 2;
            break;
        case 2:
            o->unkFD4 = 2;
            break;
        case 0x15:
            o->unkFD4 = 3;
            break;
        }
        Char_RunKindStep((DrawObjFull *)o);
        break;
    case 2:
        Char_RunKindStep((DrawObjFull *)o);
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw((DrawObjFull *)o, (s16)(*(u16 *)&o->unk1014), 0x400);
        if (o->act[1] == 3) {
            o->unkFD4 = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
            o->rot[1] = (*(u16 *)&o->unk1014);
        }
        break;
    case 3:
        Char_RunKindStep((DrawObjFull *)o);
        if (o->act[1] != 0x15) {
            o->unkFD4 = 2;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (check_action_button_for_local_player((DrawObjFull *)o)) {
            o->unkFD4++;
        }
        Char_RunKindStep((DrawObjFull *)o);
        break;
    case 5:
        o->unkFD4++;
        if (o->atDoor) {
            ((NpcTurnView *)o)->pressed = 1;
        }
    case 6:
        Char_RunKindStep((DrawObjFull *)o);
        switch (o->act[1]) {
        case 0:
        case 0x34:
            o->unkFD4++;
            ((NpcTurnView *)o)->scriptKind = 0;
            break;
        }
        break;
    case 7:
        Char_RunKindStep((DrawObjFull *)o);
        break;
    }
}
