/* FILE 1 ONLY | game > player > hurt > action_three_dispatch_f1.c */
/* Runs a character's action 3 (hurt or knocked about) by its step; at its first frame our own player stops keeping
   its old walking direction. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "hurt_terminal_step.h"
#include "action_three_dispatch_f1_decls.h"


/* Runs a character's action 3 (hurt or knocked about) by its step; at its first frame our own player stops keeping
   its old walking direction. Unknown steps go back to standing (action 1).
   File 1 only. */
void Char_RunActionThree(DrawObjFull *o) {
    o->unkBD0 = 0;
    o->status |= 0x20000;
    o->status |= 0x200;
    o->moveFlags |= 0x4000;
    if (o->act[2] == 0) {
        o->flags |= 0x200000;
        if (is_locally_controlled_actor(o) == 1) {
            o->keepDirection = 0;
        }
    }
    switch (o->act[1]) {
    case 0x0:
        func_00596850(o);
        break;
    case 0x1:
        func_00596850(o);
        break;
    case 0x2:
        func_00596850(o);
        break;
    case 0x3:
        func_00596850(o);
        break;
    case 0x4:
        func_00596850(o);
        break;
    case 0x5:
        func_00596850(o);
        break;
    case 0x6:
        func_00596850(o);
        break;
    case 0x7:
        func_00596850(o);
        break;
    case 0x8:
        func_00596850(o);
        break;
    case 0x9:
        Actor_StartDead(o);
        break;
    case 0xA:
        Char_RestoreBaseMotion(o);
        break;
    case 0xB:
        func_00596850(o);
        break;
    case 0xC:
        func_00596850(o);
        break;
    case 0xD:
        func_00596850(o);
        break;
    case 0xE:
        func_00596850(o);
        break;
    case 0xF:
        func_00596850(o);
        break;
    case 0x10:
        Char_StepGetUp(o);
        break;
    case 0x11:
        Char_StepGetUp(o);
        break;
    case 0x12:
        Char_StepFallAndKnockDown(o);
        break;
    case 0x13:
        Char_StepDoorHit(o);
        break;
    case 0x14:
        tick_secondary_three_motion_30C(o);
        break;
    case 0x15:
        Actor_StepFall(o);
        break;
    case 0x40:
        func_00596850(o);
        break;
    case 0x41:
        Char_StepShoved(o);
        break;
    case 0x42:
        Char_StepBlownAway(o);
        break;
    case 0x43:
        Actor_StepHitTurnAway(o);
        break;
    case 0x44:
        Actor_StepHitByOwner(o);
        break;
    case 0x45:
        Actor_StepHitThenDie(o);
        break;
    case 0x46:
        hurt_three_second_forwards_to_ballistic(o);
        break;
    case 0x47:
        Char_StepSideDrop(o);
        break;
    case 0x48:
        Actor_StepHitThenDieB(o);
        break;
    case 0x49:
        Actor_StepKnockdownByHitter(o);
        break;
    case 0x4A:
        hurt_three_forwards_to_ballistic(o);
        break;
    default:
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}
