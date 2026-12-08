/* GAME.BIN, File 2 only: functions that File 1 has once, in src/shared/game/charsync.c, and File 2 has again at other addresses
   under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
extern DrawObjFull *D_0023BE04;     /* the NPCs in use */
extern u8 (*D_006D8B30[])(DrawObjFull *o, u8 *p);
s16 condition_compare_actor_unsigned_d14(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_unsigned_d16(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d18(u8 *c, DrawObjFull *p);
s16 condition_compare_enabled_other_actor_count_in_local_actor_room_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_active_other_actor(u8 *c, DrawObjFull *p);
s16 condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(u8 *c, DrawObjFull *p);
s16 func_005C7210(u8 *c, DrawObjFull *p);
s16 condition_compare_nonnegative_fixed(u8 *c, DrawObjFull *p);
s16 condition_find_nonnegative_linked_target(u8 *c, DrawObjFull *p);
s16 condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_motion_action(u8 *c, DrawObjFull *p);
s16 condition_compare_global_byte_four_b_ae(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_d32_to_selector(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_unsigned_d30(u8 *c, DrawObjFull *p);
s16 condition_compare_any_other_enabled_same_room_actor_distance_against_eight_hundred_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_any_other_enabled_same_room_actor_distance_against_two_hundred_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_active_enabled_linked(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_fb0_byte(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d34(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d54(u8 *c, DrawObjFull *p);
s16 condition_compare_inventory_selector(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_d33_to_word(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_bit(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_bit(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status_variant_three_with_inventory_bit_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_signed_dcc_word(u8 *c, DrawObjFull *p);
s16 condition_compare_unbounded_byte_bank(u8 *c, DrawObjFull *p);

s32 func_005CBB00(TalkCond *c, DrawObjFull *p);
s32 func_005CBBB0(TalkCond *c, DrawObjFull *p);

/* Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not). */
s32 func_005CBB00(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->unkDC7 < 0) {
        return 0;
    }
    m = p->unkDC2;
    if (m < 0) {
        return 0;
    }
    q = D_0023BE04;
    while (q != NULL) {
        /* (an inactive one in the list keeps it here, as in the original) */
        if (q->active != 0) {
            if (q->unkBB4 == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not== 0) {
        return c->val == q->unkBB4;
    }
    if (c->not== 1) {
        return c->val != q->unkBB4;
    }
    return 0;
}

/* Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not). */
s32 func_005CBBB0(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->unkDC7 < 0) {
        return 0;
    }
    m = p->unkDC2;
    if (m < 0) {
        return 0;
    }
    q = D_0023BE04;
    while (q != NULL) {
        /* (an inactive one in the list keeps it here, as in the original) */
        if (q->active != 0) {
            if (q->unkBB4 == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not== 0) {
        return c->val == q->unkBB4;
    }
    if (c->not== 1) {
        return c->val != q->unkBB4;
    }
    return 0;
}
