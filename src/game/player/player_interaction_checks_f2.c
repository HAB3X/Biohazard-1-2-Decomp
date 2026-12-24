// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_interaction_checks_f2.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect.h"
#include "options.h"
#include "item.h"
#include "batch_gameplay_step.h"
#include "enemy_ai.h"
#include "player_movement.h"
#include "game_player_f2_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "player_interaction_checks_f2_decls.h"
#include "enums/actor_type.h"

void reroll_actor_step(Thing *t);
s32 choose_response_action(Thing *t);
void func_0062E560(Thing *t);
u8 Enemy_IsHiddenFromPlayer(Actor *t, s8 p);

/* Tells whether a related actor may start interacting with character p: it must be in range and view, not blocked, and
   either close and flagged or not hidden by the cached target check.
   File 2 only. */
s32 Npc_MayInteractWith(Thing *t, DrawObjFull *p, u32 range, s32 a, f32 far) {
    f32 d;

    if (t == NULL || p == NULL) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (p->status & 0x8DC8) {
        return 0;
    }
    switch (p->motionKind) {
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xD:
    case 0x2B:
        return 0;
    }
    if (Char_IsOutOfGame(p, 0)) {
        return 0;
    }
    if (Char2_IsInMotion41(p)) {
        return 0;
    }
    if (range == 0) {
        return 0;
    }
    switch (p->type) {
    case ACTOR_TYPE_PLAYER:
        d = Enemy_MeasurePlayerDistance(t, p->kind);
        break;
    case ACTOR_TYPE_NPC:
        d = Enemy_MeasureNpcDistance(t, p->kind);
        break;
    default:
        d = flvecCalcDistance(t->pos, p->pos);
        break;
    }
    if (far < d) {
        return 0;
    }
    if (func_0057B240(t, p, range) == 0) {
        if (!(300.0f < d) && (p->status & 0x800)) {
            return 1;
        }
        if (Enemy_IsHiddenFromPlayer(&t->actor, p->kind) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Tells whether the character cannot start the resource action `what` now: a busy status, a wrong action step, or a
   step that blocks it.
   File 2 only. */
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what) {
    s32 f = o->status;

    if (f & 0x1C0) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x20) {
        return 1;
    }
    if ((f & 0x8) && what != 2) {
        return 1;
    }
    if (o->act[1] == 0xBA) {
        return 1;
    }
    switch (what) {
    case 9:
        if (o->act[0] == 1 && o->act[1] == 0x98) {
            break;
        }
    case 1:
    case 3:
    case 6:
        if (Char_IsBusyForItem(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (Char_IsBusyForItem(o, what) != 0) {
            return 1;
        }
        if (o->floorKind == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Reacts to the character's target: an idle or roaming step while the set is quiet or its score for the target is low,
   else the chosen response, then the approach turn and the restored phase.
   File 2 only. */
void Scissortail_ReactToTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    if (D_0071A069[t->set][0] != 0) {
        reroll_actor_step(t);
        return;
    }
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        reroll_actor_step(t);
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if ((s8)choose_response_action(t) < 0) {
        return;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && !(t->prevAct[0] == 1 && t->prevAct[1] == 5)) {
        t->act[0] = 1;
        t->act[1] = 5;
        t->act[2] = 5;
    } else if (t->act[0] == 1 && t->act[1] == 5) {
        if (t->targetAngle < -0x800 || t->targetAngle > 0x800) {
            t->act[0] = 1;
            t->act[3] = t->act[1];
            t->act[1] = 8;
            t->act[2] = 0;
        }
    } else if (t->prevAct[0] == 1 && t->prevAct[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[2] = 10;
    }
    func_0062E560(t);
    t->tellOthers = 7;
}

/* Sets the state bit for mode 1, 2 or 4 of the character's status; mode 2 also seeds its two random countdowns (halved
   in the second room variant) and starts the effect.
   Written this way so it rebuilds the original exactly; the game plays the same. match: default first keeps the
   compare chain's delay slots open; the countdown is one ternary. File 2 only.
   Games: File 2 only.
   Versions: Japanese. */
void set_status_bit_or_start_poison(DrawObjFull *o, s32 mode) {
    switch (mode) {
    default:
        return;
    case 1:
        o->status |= 1;
        break;
    case 2:
        if (!(o->status & 2)) {
            o->status |= 2;
            o->poisonTick = gOptions.halfRate ? 0x1E : 0x3C;
            o->poisonTime = gOptions.halfRate ? ((u16)random_number(1) % 0x19C8 + 0x960) / 2
                    : (u16)random_number(1) % 0x19C8 + 0x960;
            Effect_NewPoisonEffect(o);
            Char_SendUpdate(o, 0xE); /* (online) tell the other players' machines (update kind 0xE) */
        }
        break;
    case 4:
        o->status |= 4;
        break;
    }
}
