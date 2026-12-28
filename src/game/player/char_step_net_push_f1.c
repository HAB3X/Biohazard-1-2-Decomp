// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > char_step_net_push_f1.c */
/* How another machine's player character glides to where that machine says it is, in File 1. File 2's copy is
   Player_StepBeingMoved in char_pushed_and_progress_f2.c. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "char_step_net_push_f1_decls.h"
#include "enums/actor_type.h"

/* (Online) Moves another machine's player character smoothly to the place and heading it is to reach (pushEnd,
   pushEndHeading), by pushStep and pushTurn a frame for pushTime frames (set by Char_SetUpPush).
   When the game runs it: once a frame for each player character (Players_Update), only in an online session and not
   for this machine's own character.
   In: o. Out: 2 while the move lasts, 1 on its last frame, 0 when there is none. A character that cannot be moved now
   (its movement flag 0x4000 is set; Char_IsStandingStep decides) drops the move; one outside the standing and walking
   steps (the same list as in Char_IsStandingStep) is put at the end at once. The player sees the other players'
   characters glide to where their machines say they are.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_StepNetPush(DrawObjFull *o) {
    f32 *vy;
    f32 *vz;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    if (is_session_offline() == 1) {
        return 0;
    }
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (o->kind == gGamePlayerNo[0]) {
        return 0;
    }
    if (!(o->moveFlags & 0x4000)) {
        if (Char_IsStandingStep(o)) {
            o->moveFlags &= ~0x4000; /* already clear; the original clears it all the same */
        } else {
            o->moveFlags |= 0x4000;
        }
    }
    if (o->moveFlags & 0x4000) {
        o->pushTime = 0;
        o->pushStep[0] = 0.0f;
        o->pushStep[1] = 0.0f;
        o->pushStep[2] = 0.0f;
        o->pushTurn = 0;
        return 0;
    }
    switch (o->act[0]) {
    case 1:
        /* match: the steps stay in the original's order; sorted, 39 instructions differ. */
        switch (o->act[1]) {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x31:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            break;
        default:
            if (o->pushTime != 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
                o->rot[1] = o->pushEndHeading;
                o->pushTime = 0;
                o->pushStep[0] = 0.0f;
                o->pushStep[1] = 0.0f;
                o->pushStep[2] = 0.0f;
                o->pushTurn = 0;
            }
            return 0;
        }
        break;
    default:
        if (o->pushTime != 0) {
            *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
            o->rot[1] = o->pushEndHeading;
            o->pushTime = 0;
            o->pushStep[0] = 0.0f;
            o->pushStep[1] = 0.0f;
            o->pushStep[2] = 0.0f;
            o->pushTurn = 0;
        }
        return 0;
    }
    Char_SetUpPush(o);
    /* match: two parts of the step are reached through pointers; without them the function is six instructions
       shorter. */
    vy = &o->pushStep[1];
    vz = &o->pushStep[2];
    o->pos[0] += o->pushStep[0];
    o->pos[1] += *vy;
    o->pos[2] += *vz;
    o->rot[1] += o->pushTurn;
    Char_ChoosePushStep(o);
    if (o->pushTime == 0) {
        return 0;
    }
    if (--o->pushTime != 0) {
        o->moveFlags |= 1;
        return 2;
    }
    *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
    o->rot[1] = o->pushEndHeading;
    if (o->pushTime == 0) { /* always so here; the original tests it again */
        o->pushStep[0] = 0.0f;
        *vy = 0.0f;
        *vz = 0.0f;
        o->pushTurn = 0;
    }
    return 1;
}
