/* FILE 1 ONLY | game > other characters > npc_turn_then_act_f1.c */
/* How a character the computer moves turns to a heading before it acts (File 1). File 2 has its own copy in
   npc_turn_then_act_f2.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"
#include "npc_turn_then_act_f1_decls.h"


/* Way 3: the character turns to face the goal heading (in steps of 0x800, then 0x400; 0x10000 is a full turn), takes it
   as its facing, then waits for the local player's action button and plays the closing action (0x34 for motion kind
   0x1A) until it ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Npc_TurnThenAct(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, (s16)o->goal, 0x800);
        o->act[2] = o->act[3] = 0;
        switch (o->act[1]) {
        case 3:
            switch (o->motionKind) {
            case 0x1A:
                o->act[0] = 1;
                o->act[1] = 0x34;
                o->act[2] = o->act[3] = 0;
                o->wayStep = 4;
                break;
            default:
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = o->act[3] = 0;
                o->wayStep = 2;
                break;
            }
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        Char_RunKindStep(o);
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, (s16)o->goal, 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = o->act[3] = 0;
            o->rot[1] = o->goal;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 2;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = o->act[3] = 0;
        }
        break;
    case 4:
        if (check_action_button_for_local_player(o)) {
            o->wayStep++;
        }
        Char_RunKindStep(o);
        break;
    case 5:
        o->wayStep++;
        if (o->atDoor != 0) {
            FIELD(o, s16, 0x115E) = 1;
        }
    case 6:
        Char_RunKindStep(o);
        switch (o->act[1]) {
        case 0:
        case 0x34:
            o->wayStep++;
            o->unkFCC = 0;
            break;
        }
        break;
    case 7:
        Char_RunKindStep(o);
        break;
    }
}
