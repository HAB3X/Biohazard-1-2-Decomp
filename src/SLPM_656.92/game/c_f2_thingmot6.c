// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* File 2 versions of two shared opponent behaviour functions: the response to a target and the admission test for related actors. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

extern u8 D_0071A069[][0x60];
void reroll_actor_step(Thing *t);
s32 choose_response_action(Thing *t);
void func_0062E560(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
u8 read_cached_target_auxiliary_byte_unless_actor_flag10_candidate(Thing *t, s8 p);
f32 Thing_MeasurePlayerDistance(Thing *t, s8 p);
f32 Thing_MeasureNpcDistance(Thing *t, s8 n);
u8 func_0057B240(Thing *t, DrawObjFull *o, s32 range);

/* Reacts to the character's target: an idle or roaming step while the set is quiet or its score for the target is low, else the chosen response, then the approach turn and the restored phase. */
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    if (D_0071A069[t->set][0] != 0) {
        reroll_actor_step(t);
        return;
    }
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] <= 249) {
        reroll_actor_step(t);
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if ((s8)choose_response_action(t) < 0) {
        return;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && !(t->unkBE8[0] == 1 && t->unkBE8[1] == 5)) {
        t->act[0] = 1;
        t->act[1] = 5;
        t->act[2] = 5;
    } else if (t->act[0] == 1 && t->act[1] == 5) {
        if (t->unkBD8 < -0x800 || t->unkBD8 > 0x800) {
            t->act[0] = 1;
            t->act[3] = t->act[1];
            t->act[1] = 8;
            t->act[2] = 0;
        }
    } else if (t->unkBE8[0] == 1 && t->unkBE8[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[2] = 10;
    }
    func_0062E560(t);
    t->unkC36 = 7;
}

/* Tells whether a related actor may start interacting with character p: it must be in range and view, not blocked, and either close and flagged or not hidden by the cached target check. */
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, DrawObjFull *p, u32 range, s32 a, f32 far) {
    f32 d;

    if (t == NULL || p == NULL) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (p->unkBA0 & 0x8DC8) {
        return 0;
    }
    switch (p->unk54F) {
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
    if (test_actor_category_two_substate_forty_one_candidate(p)) {
        return 0;
    }
    if (range == 0) {
        return 0;
    }
    switch (p->type) {
    case 0:
        d = Thing_MeasurePlayerDistance(t, p->kind);
        break;
    case 1:
        d = Thing_MeasureNpcDistance(t, p->kind);
        break;
    default:
        d = flvecCalcDistance(t->pos, p->unk38);
        break;
    }
    if (far < d) {
        return 0;
    }
    if (func_0057B240(t, p, range) == 0) {
        if (!(300.0f < d) && (p->unkBA0 & 0x800)) {
            return 1;
        }
        if (read_cached_target_auxiliary_byte_unless_actor_flag10_candidate(t, p->kind) == 0) {
            return 1;
        }
    }
    return 0;
}
