/* GAME.BIN: telling the others (online the other players, offline the partners' code) about a
   character's state: one message kind per call, not the same kind twice in a row. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    u8 kind;            /* 0x00 */
    u8 len;             /* 0x01 */
    u8 unk2;
    u8 unk3;
    u8 data[0x3C];      /* 0x04 */
} CharMsg;

typedef struct {
    s8 used;
    u8 room;
    u8 unk2[0x16];
    s8 x;               /* 0x18 */
    s8 y;               /* 0x19 */
    u8 unk1A[0x3C - 0x1A];
} PlacedSlot;

/* An item message to the server (8 bytes). */
typedef struct {
    u8 kind;            /* 1 ask to pick up, 2 give up ... */
    u8 len;
    u8 unk2;
    u8 unk3;
    u8 item;
    u8 who;             /* the player's id */
    u8 req;             /* the request's number */
    s8 dir;             /* the heading's high byte (3, 5) */
} ItemMsg;

/* The message's bytes by their place in the original's stack frame (the message is at 0x50). */
#define M8(off) (*(u8 *)&m.data[(off) - 0x54])

#define M16(off) (*(s16 *)&m.data[(off) - 0x54])
#define M32(off) (*(s32 *)&m.data[(off) - 0x54])
#define MF(off) (*(f32 *)&m.data[(off) - 0x54])

/* A talk condition: its kind (TalkCond_Check), whether it's negated, and a value. */
typedef struct {
    u8 kind;
    u8 not;             /* 0x1: (or the comparison) */
    u16 arg;            /* 0x2 */
    s32 val;            /* 0x4 */
} TalkCond;

extern s8 D_0048BF88;
extern u16 D_0023BF0C;          /* the last kind sent */
extern DrawObjFull D_00476DD0[];
extern PlacedSlot D_00395720[32];
extern s32 D_00719668[];        /* the timers (frames) */
extern DrawObjFull *D_0023BE04;     /* the NPCs in use */
extern DrawObjFull *D_0023BDF4;     /* the things */
extern u8 D_006D8AB0[][8];
extern u8 (*D_006D8B30[])(DrawObjFull *o, u8 *p);

s32 is_session_submode_1_or_2(void);
s32 get_first_room_owner_with_local_room_fallback_candidate(u16 room);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
DrawObjFull *func_00634C00(s32 i);
void flMemcpy(void *dst, void *src, s32 size);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
f32 Virus_ToPercent(u32 n);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
DrawObjFull *func_00651300(s16 id);
s32 ItemSlot_TestFlags(u8 slot, s32 mask);
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o, u8 item);
s8 test_actor_c94_bit8_clear_candidate(DrawObjFull *t);
s16 condition_compare_actor_unsigned_d14_with_signed_ordering_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_unsigned_d16_with_signed_ordering_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d18_halfword_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_enabled_other_actor_count_in_local_actor_room_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_active_other_actor_count_without_room_or_enable_gate_candidate(u8 *c, DrawObjFull *p);
s16 condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(u8 *c, DrawObjFull *p);
s16 func_005C7210(u8 *c, DrawObjFull *p);
s16 condition_compare_nonnegative_fixed_target_identifier_when_target_kind_negative_candidate(u8 *c, DrawObjFull *p);
s16 condition_find_nonnegative_linked_target_identifier_and_compare_candidate(u8 *c, DrawObjFull *p);
s16 condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_motion_action_byte_to_literal_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_global_byte_four_b_ae_a_zero_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_d32_to_selector_with_operation_polarity_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_unsigned_d30_with_signed_ordering_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_any_other_enabled_same_room_actor_distance_against_eight_hundred_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_any_other_enabled_same_room_actor_distance_against_two_hundred_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_active_enabled_linked_count_with_nonstandard_operation_one_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_fb0_byte_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d34_unsigned_word_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_indexed_actor_d54_unsigned_word_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_inventory_selector_predicate_to_word_boolean_with_polarity_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_d33_to_word_with_operation_polarity_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status_variant_zero_with_inventory_bit_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status_variant_one_with_inventory_bit_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status_variant_two_with_inventory_bit_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_packed_status_variant_three_with_inventory_bit_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_actor_signed_dcc_word_candidate(u8 *c, DrawObjFull *p);
s16 condition_compare_unbounded_byte_bank_flag_with_optional_inequality_candidate(u8 *c, DrawObjFull *p);
ItemInfo *ItemSlot_GetInfo(u8 i);
s32 ItemSlot_GetClass(s32 i);       /* items.c takes a u8; the caller here passes the slot as it is */
void remove_first_position_record_id_and_shift_suffix_candidate(u8 slot);

/* Whether o (action 1) is in one of the steps that count as standing for the others. */
s32 test_actor_action_one_substate_admission_set_candidate(DrawObjFull *o) {
    switch (o->act[0]) {
    case 1:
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
            return 1;
        }
        break;
    }
    return 0;
}

/* Player i's health in four steps: 0 from 75%, 1 from 50%, 2 from 25%, 3 below. */
/* likely: Player_GetHealthLevel (high; a player's health in four steps;
   not applied: another overlay has its own function at this address) */
s32 Player_GetHealthLevel(s32 i) {
    DrawObjFull *p = &D_00476DD0[i];
    f32 v;

    if (p->unk546 != 0) {
        v = (f32)p->unk544 / (f32)p->unk546;
    } else {
        v = 1.0f;
    }
    if (v >= 0.75f) {
        return 0;
    }
    if (v >= 0.5f) {
        return 1;
    }
    if (v >= 0.25f) {
        return 2;
    }
    return 3;
}

/* Player i's virus gauge in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3. */
s32 Player_GetVirusLevel(s32 i) {
    DrawObjFull *p = &D_00476DD0[i];
    s32 v = 100.0f * ((f32)(u32)p->unkBAC / (f32)D_006E6C70[p->unkB98]);

    if (v >= 90) {
        return 3;
    }
    if (v >= 80) {
        return 2;
    }
    return v >= 50;
}

/* (Online) the message for our virus passing 50, 70 or 90% (0x21-0x23) going from to to. */
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to) {
    f32 a;
    f32 b;

    if (is_locally_controlled_actor_candidate(o)) {
        a = Virus_ToPercent(from);
        b = Virus_ToPercent(to);
        if (a < 50.0f && !(b < 50.0f)) {
            func_0034B7D0(0x21, 0, 0);
            return;
        }
        if (a < 70.0f && !(b < 70.0f)) {
            func_0034B7D0(0x22, 0, 0);
            return;
        }
        if (a < 90.0f && !(b < 90.0f)) {
            func_0034B7D0(0x23, 0, 0);
            return;
        }
    }
}

/* Our player's virus gauge, in % (o isn't used). */
f32 Player_GetVirusPercent(DrawObjFull *o) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];

    return 100.0f * ((f32)(u32)p->unkBAC / (f32)D_006E6C70[p->unkB98]);
}

/* A virus count n as our player's %. */
f32 Virus_ToPercent(u32 n) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];

    return 100.0f * ((f32)n / (f32)D_006E6C70[p->unkB98]);
}

/* That in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3. */
u8 classify_selected_actor_stat_percent(DrawObjFull *o) {
    f32 v = Player_GetVirusPercent(o);
    u8 r;

    if (!(v < 90.0f)) {
        r = 3;
    } else if (!(v < 80.0f)) {
        r = 2;
    } else if (!(v < 50.0f)) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* About item: online, our player tells the server (kinds 1, 3, 5 are new requests, answered in
   unkB34); offline those are granted at once. */
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item) {
    ItemMsg m;

    memset(&o->unkB34, 0, 4);
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == 0 && o->kind == D_0048BF60.unk1D && item != 0) {
            m.unk3 = 0;
            m.unk2 = 0;
            switch (kind) {
            case 1:
                o->unkDA7 = ++o->unkDA6;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 2:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 3:
                o->unkDA7 = ++o->unkDA6;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->unk92 >> 8;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 4:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 5:
                o->unkDA7 = ++o->unkDA6;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->unk92 >> 8;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 6:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            }
            func_001AF000(o->kind + 1, &m, 1, 4);
        }
    } else {
        switch (kind) {
        case 1:
            o->unkB34 = 1;
            break;
        case 3:
            o->unkB34 = 1;
            break;
        case 5:
            o->unkB34 = 1;
            break;
        }
    }
}

/* The server's answer r (1 yes, 2 no) to player to's (1-based) item request req. */
void set_actor_room_object_reply_code_and_request_token_when_session_admitted(s32 to, s32 r, s32 req) {
    DrawObjFull *p;

    if (is_session_submode_1_or_2() != 0) {
        p = &D_00476DD0[to - 1];
        p->unkB34 = r;
        p->unkB35 = req;
    }
}

#ifdef NON_MATCHING /* first draft; File 1: 553 instructions differ (original: 585), File 2: 722 instructions differ (original: 646) */
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind) {
    CharMsg m;
    s32 pri = 4;
    DrawObjFull *p;
    s32 i;
    u16 v;

    if (!is_session_submode_1_or_2() || D_0048BF88 != 0) {
        return;
    }
    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return;
        }
        break;
    case 1:
        if (!(o->unkBA0 & 0x10000000)) {
            return;
        }
        break;
    default:
        return;
    }
    if (o->unkBA0 & 4) {
        return;
    }
    if (D_0023BF0C == kind) {
        return;
    }
    m.unk3 = 0;
    m.unk2 = 0;
    switch (kind) {
    case 0:
        return;
    case 1:
        pri = 4;
        if (test_actor_action_one_substate_admission_set_candidate(o)) {
            o->unkBA0 |= 0x8000000;
        } else {
            o->unkBA0 &= ~0x8000000;
        }
        m.kind = kind;
        m.len = 0x2C;
        M8(0x54) = o->act[0];
        M8(0x55) = o->act[1];
        M8(0x56) = o->act[2];
        M8(0x57) = o->act[3];
        M8(0x74) = o->unk1E2;
        MF(0x58) = o->unk38[0];
        MF(0x5C) = o->unk38[1];
        MF(0x60) = o->unk38[2];
        M16(0x64) = o->unk92;
        M16(0x66) = o->unk544;
        M32(0x68) = o->unkBA0;
        M8(0x6C) = o->unkC7C;
        M8(0x6D) = FIELD(o, u8, 0xC7F);
        M8(0x6E) = FIELD(o, u8, 0xC80);
        M8(0x6F) = FIELD(o, u8, 0xCB0);
        M16(0x70) = FIELD(o, s16, 0xBC8);
        M16(0x72) = FIELD(o, s16, 0xCD4);
        M8(0x75) = FIELD(o, u8, 0xCDC);
        M8(0x77) = classify_selected_actor_stat_percent(o);
        M8(0x78) = FIELD(o, u8, 0xCAA);
        M8(0x79) = FIELD(o, u8, 0xCAB);
        if (o->unkBA4 & 0x20000000) {
            M8(0x7A) = 1;
        } else {
            M8(0x7A) = 0;
        }
        if (o->type == 1) {
            M8(0x76) = o->unkBB4;
        }
        D_0023BF0C = kind;
        break;
    case 2:
        pri = 2;
        if (test_actor_action_one_substate_admission_set_candidate(o)) {
            o->unkBA0 |= 0x8000000;
        } else {
            o->unkBA0 &= ~0x8000000;
        }
        m.kind = kind;
        m.len = 0x18;
        MF(0x54) = o->unk38[0];
        MF(0x58) = o->unk38[1];
        MF(0x5C) = o->unk38[2];
        M16(0x64) = o->unk92;
        M32(0x60) = o->unkBA0;
        M8(0x66) = classify_selected_actor_stat_percent(o);
        break;
    case 3:
        m.kind = kind;
        pri = 4;
        m.len = 0x20;
        for (i = 0; i < 7; i++) {
            M32(0x54 + i * 4) = FIELD(o, s32, 0xAB8 + i * 4);
        }
        break;
    case 4:
        m.kind = kind;
        m.len = 8;
        pri = 4;
        M8(0x54) = FIELD(o, u8, 0xC78);
        M8(0x55) = FIELD(o, u8, 0xC79);
        M8(0x56) = FIELD(o, u8, 0xC7A);
        M8(0x57) = FIELD(o, u8, 0xC7B);
        break;
    case 5:
        m.kind = kind;
        m.len = 0x34;
        pri = 4;
        M8(0x54) = o->act[0];
        M8(0x55) = o->act[1];
        M8(0x56) = o->act[2];
        M8(0x57) = o->act[3];
        M16(0x58) = o->unk38[0];
        M16(0x5A) = o->unk38[1];
        M16(0x5C) = o->unk38[2];
        M16(0x5E) = o->unk92;
        M16(0x60) = o->unk544;
        M8(0x62) = o->unk1E2;
        M32(0x64) = o->unkBA0;
        M8(0x68) = FIELD(o, u8, 0x148);
        M8(0x69) = FIELD(o, u8, 0x149);
        M8(0x6A) = FIELD(o, u8, 0x14A);
        M8(0x6B) = FIELD(o, u8, 0x14B);
        M8(0x6C) = FIELD(o, u8, 0x140);
        M8(0x6D) = FIELD(o, u8, 0x13E);
        M8(0x6E) = FIELD(o, u8, 0x14C);
        M8(0x6F) = FIELD(o, u8, 0x141);
        M8(0x70) = FIELD(o, u8, 0x143);
        M8(0x71) = classify_selected_actor_stat_percent(o);
        *(Vec3 *)&MF(0x74) = FIELD(o, Vec3, 0x12C);
        M32(0x80) = FIELD(o, s32, 0x11C);
        if (o->type == 1) {
            M8(0x63) = o->unkBB4;
        }
        D_0023BF0C = kind;
        break;
    case 6:
        m.kind = kind;
        m.len = 0x14;
        pri = 4;
        MF(0x54) = FIELD(o, f32, 0xC34);
        MF(0x58) = FIELD(o, f32, 0xC38);
        MF(0x5C) = FIELD(o, f32, 0xC3C);
        M16(0x60) = FIELD(o, s16, 0xC4C);
        break;
    case 7:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M16(0x54) = FIELD(o, u16, 0xD92);
        M8(0x56) = FIELD(o, u8, 0xDA2);
        M8(0x57) = FIELD(o, u8, 0xDA3);
        M8(0x58) = FIELD(o, u8, 0xDA4);
        M8(0x59) = FIELD(o, u8, 0xDA5);
        M8(0x5A) = FIELD(o, u8, 0xC7F);
        if (is_idle() == 1) {
            if ((FIELD(o, u16, 0xD92) & 1) && FIELD(o, u8, 0xDA3) != 0) {
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA3) - 1], u8, 0xC78) = 2;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA3) - 1], u8, 0xC79) = 0;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA3) - 1], u8, 0xC7A) = FIELD(o, u8, 0xC7A);
            }
            if ((FIELD(o, u16, 0xD92) & 4) && FIELD(o, u8, 0xDA4) != 0) {
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC78) = 2;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC79) = 1;
            }
            if ((FIELD(o, u16, 0xD92) & 0x100) && FIELD(o, u8, 0xDA4) != 0) {
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC78) = 2;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC79) = 0;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC7A) = FIELD(o, u8, 0xC7A);
            }
        }
        break;
    case 8:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M16(0x54) = FIELD(o, s16, 0xC64);
        M16(0x56) = FIELD(o, s16, 0xC66);
        M16(0x58) = FIELD(o, s16, 0xC68);
        M16(0x5A) = FIELD(o, s16, 0xC6A);
        if (is_idle() == 1) {
            v = M16(0x56);
            switch ((v & 0x8000) >> 15) {
            case 0:
                p = &D_00476DD0[v & 0x7FFF];
                break;
            case 1:
                p = func_00634C00(v & 0x7FFF);
                break;
            }
            if (p == NULL) {
                return;
            }
            FIELD(p, s16, 0xC64) = M16(0x54);
            FIELD(p, s16, 0xC66) = M16(0x56);
            FIELD(p, s16, 0xC68) = M16(0x58);
            FIELD(p, s16, 0xC6A) = M16(0x5A);
            FIELD(p, u16, 0xC66) = o->kind;
        }
        break;
    case 9:
        m.len = 8;
        m.kind = kind;
        pri = 4;
        M8(0x54) = FIELD(o, u8, 0xCB0);
        M8(0x55) = D_00395720[FIELD(o, u8, 0xCB0)].x;
        M8(0x56) = D_00395720[FIELD(o, u8, 0xCB0)].y;
        break;
    case 10:
        pri = 4;
        m.kind = kind;
        m.len = 0x10;
        M8(0x54) = FIELD(o, u8, 0xCAA);
        M8(0x55) = FIELD(o, u8, 0xCAB);
        flMemcpy(&M8(0x56), (u8 *)o + 0xC84, pri);
        break;
    case 11:
        m.kind = kind;
        m.len = 0x14;
        pri = 4;
        M32(0x54) = FIELD(o, s32, 0xDB4);
        M16(0x58) = FIELD(o, s16, 0xDC2);
        M16(0x5A) = FIELD(o, s8, 0xDC7);
        M32(0x60) = FIELD(o, s8, 0xDC1);
        M8(0x5C) = FIELD(o, s8, 0xDC0);
        M8(0x5E) = FIELD(o, s8, 0xDA9);
        M8(0x5D) = !(Player_GetVirusPercent(o) < 90.0f);
        FIELD(o, s32, 0xDB8) = (s8)M8(0x5D);
        break;
    case 12:
        pri = 4;
        m.len = 8;
        m.kind = kind;
        flMemcpy(&M8(0x54), (u8 *)o + 0xC84, pri);
        break;
    case 13:
        return;
    case 14:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M32(0x54) = o->unkBA0;
        M16(0x58) = o->unk544;
        break;
    case 15:
        pri = 4;
        m.len = 8;
        m.kind = kind;
        flMemcpy(&M8(0x54), (u8 *)o + 0xC89, pri);
        break;
    }
    switch (o->type) {
    case 0:
        func_001AF000(o->kind + 1, &m, 0, pri);
        break;
    case 1:
        func_001AF000(get_first_room_owner_with_local_room_fallback_candidate(D_00306590.unk1C) + 1, &m, 0, pri);
        break;
    }
}
#endif

/* Kind 0xE: a random 0-9 against val (op c->not: ==, !=, <, >, <=, >=). */
s32 TalkCond_Random(TalkCond *c, DrawObjFull *p) {
    u8 r = (func_001ADEF0(1) & 0xFFFF) % 10;

    switch (c->not) {
    case 0:
        return r == c->val;
    case 1:
        return r != c->val;
    case 2:
        return r < c->val;
    case 3:
        return r > c->val;
    case 4:
        return r <= c->val;
    case 5:
        return r >= c->val;
    default:
        return 0;
    }
}

/* Kind 0x16: the state (0xBA0) of the one p talks to (0xDC2: a player, or an NPC by id). */
s32 TalkCond_PartnerState(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s32 f;

    if (p->unkDC7 < 0) {
        if (p->unkDC2 < 0) {
            return 0;
        }
        q = &D_00476DD0[p->unkDC2];
    } else {
        q = func_00651300(p->unkDC2);
        if (q == NULL) {
            return 0;
        }
    }
    f = q->unkBA0;
    if (c->not== 0) {
        switch (c->val) {
        case 0:
            return !((f & 0x33) != 0);
        case 1:
            return (f & 1) != 0;
        case 2:
            return (f & 2) != 0;
        case 3:
            return 0;
        case 4:
            return (f & 0x10) != 0;
        case 5:
            return (f & 0x20) != 0;
        default:
            return 0;
        }
    } else if (c->not== 1) {
        switch (c->val) {
        case 0:
            return (f & 0x33) != 0;
        case 1:
            return !((f & 1) != 0);
        case 2:
            return !((f & 2) != 0);
        case 3:
            return 0;
        case 4:
            return !((f & 0x10) != 0);
        case 5:
            return !((f & 0x20) != 0);
        default:
            return 0;
        }
    }
    return 0;
}

/* Kind 0x13: p's health against val (op c->not: ==, !=, <, >, <=, >=). */
s32 TalkCond_Health(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return p->unk544 == c->val;
    case 1:
        return p->unk544 != c->val;
    case 2:
        return p->unk544 < c->val;
    case 3:
        return p->unk544 > c->val;
    case 4:
        return p->unk544 <= c->val;
    case 5:
        return p->unk544 >= c->val;
    default:
        return 0;
    }
}

/* Kind 0: timer arg is running (or not, as val says). */
s32 TalkCond_TimerRunning(TalkCond *c, DrawObjFull *p) {
    s32 t = c->arg;
    s32 on = 0;
    u32 w;

    w = D_00719628[(u32)t >> 5];
    if (w & (1 << (t % 32))) {
        on = 1;
    }
    if (c->not== 0) {
        return on == c->val;
    }
    if (c->not== 1) {
        return on != c->val;
    }
    return 0;
}

/* Kind 1: timer arg (in seconds) against val, while it runs. */
s32 TalkCond_TimerValue(TalkCond *c, DrawObjFull *p) {
    s32 fps = D_30659C[0] != 0 ? 0x1E : 0x3C;
    s32 t = c->arg;
    u32 w;

    w = D_00719628[(u32)t >> 5];
    if (w & (1 << (t % 32))) {
        switch (c->not) {
        case 0:
            return c->val == D_00719668[t] / fps;
        case 1:
            return c->val != D_00719668[t] / fps;
        case 2:
            return D_00719668[t] / fps < c->val;
        case 3:
            return D_00719668[t] / fps > c->val;
        case 4:
            return D_00719668[t] / fps <= c->val;
        case 5:
            return D_00719668[t] / fps >= c->val;
        default:
            return 0;
        }
    }
    return 0;
}

/* Kind 0x17: p's 0xD28 in seconds against val (op c->not: ==, !=, <, >, <=, >=). */
s32 condition_compare_actor_unsigned_d28_divided_by_sixty_candidate(TalkCond *c, DrawObjFull *p) {
    u32 t = (u32)p->unkD28 / 60;

    switch (c->not) {
    case 0:
        return t == (u32)c->val;
    case 1:
        return t != (u32)c->val;
    case 2:
        return t < (u32)c->val;
    case 3:
        return t > (u32)c->val;
    case 4:
        return t <= (u32)c->val;
    case 5:
        return t >= (u32)c->val;
    default:
        return 0;
    }
}

/* Kind 0x18: p's 0xD2C in seconds against val (op c->not: ==, !=, <, >, <=, >=). */
s32 condition_compare_actor_unsigned_d2c_divided_by_sixty_candidate(TalkCond *c, DrawObjFull *p) {
    u32 t = (u32)p->unkD2C / 60;

    switch (c->not) {
    case 0:
        return t == (u32)c->val;
    case 1:
        return t != (u32)c->val;
    case 2:
        return t < (u32)c->val;
    case 3:
        return t > (u32)c->val;
    case 4:
        return t <= (u32)c->val;
    case 5:
        return t >= (u32)c->val;
    default:
        return 0;
    }
}

/* Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not). */
s32 TalkCond_TalksToNpc(TalkCond *c, DrawObjFull *p) {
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

/* Kind 0xA: p talks to the player numbered val (or not). */
s32 TalkCond_TalksToPlayer(TalkCond *c, DrawObjFull *p) {
    if (p->unkDC7 >= 0) {
        return 0;
    }
    if (p->unkDC2 < 0) {
        return 0;
    }
    if (c->not== 0) {
        return c->val == p->unkDC2;
    }
    if (c->not== 1) {
        return c->val != p->unkDC2;
    }
    return 0;
}

/* Kind 0x1A: the one p talks to stands on floor kind val (0x54F). */
s32 TalkCond_PartnerFloor(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;

    if (p->unkDC7 < 0) {
        if (p->unkDC2 < 0) {
            return 0;
        }
        q = &D_00476DD0[p->unkDC2];
    } else {
        q = func_00651300(p->unkDC2);
        if (q == NULL) {
            return 0;
        }
    }
    if (c->val == q->unk54F) {
        return 1;
    }
    return 0;
}

/* Kind 0x14: the health of the one p talks to (read as a player's even for an NPC) against val. */
s32 TalkCond_PartnerHealth(TalkCond *c, DrawObjFull *p) {
    s16 *who;
    DrawObjFull *q;

    if (p->unkDC7 < 0) {
        if (*(who = &p->unkDC2) < 0) {
            return 0;
        }
    } else if (func_00651300(*(who = &p->unkDC2)) == NULL) {
        return 0;
    }
    q = &D_00476DD0[*who];
    switch (c->not) {
    case 0:
        return q->unk544 == c->val;
    case 1:
        return q->unk544 != c->val;
    case 2:
        return q->unk544 < c->val;
    case 3:
        return q->unk544 > c->val;
    case 4:
        return q->unk544 <= c->val;
    case 5:
        return q->unk544 >= c->val;
    default:
        return 0;
    }
}

/* The slot holding item id: the character's four (0xC84), then the 0x20 extra ones (0xC88). */
u8 Char_FindItemSlot(DrawObjFull *o, u16 id) {
    u32 i;
    u8 k;

    for (i = 0; i < 4; i++) {
        k = o->unkC84[i];
        if (k != 0 && id == D_003967D0[k].unk6) {
            return k;
        }
    }
    for (i = 0; i < 0x20; i++) {
        k = o->unkC88[i];
        if (k != 0 && id == D_003967D0[k].unk6) {
            return k;
        }
    }
    return 0;
}

/* Whether o is busy (not standing, or in an action that can't be cut) for picking up item: a
   partner offline is free in actions 0-11, anyone in all but nine. */
#ifdef NON_MATCHING /* delay slots of the action compares filled differently */
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o, u8 item) {
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->type == 0 && is_idle() == 1 && o->isNpc != 0) {
        switch (o->act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            return 0;
        default:
            return 1;
        }
    }
    switch (o->act[1]) {
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
    case 0xA3:
    case 0xC5:
        return 1;
    case 0xCD:
        return 1;
    }
    return 0;
}
#endif

/* Whether o can't do what now (1 pick up, 3 / 9 / 6 / 7 ...): its status, not standing, or
   test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate busy (7 also on floor kind 1). */
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what) {
    s32 f = o->unkBA0;

    if (f & 0x160) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x80) {
        return 1;
    }
    if ((f & 0x18) && what != 2) {
        return 1;
    }
    switch (what) {
    case 9:
    case 1:
    case 3:
    case 6:
        if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, what) != 0) {
            return 1;
        }
        if (o->unk174 == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The weapon kind of item slot i. */
/* likely: net_CheckScreenFade (low; automodellista exact match, but the code returns a weapon kind) */
s16 get_resource_action_class_as_signed_byte_adapter_candidate(u8 i) {
    return func_00584800(i);
}

/* The weapon kind of the item in o's hand (0 none). */
s16 Char_GetHeldWeaponKind(DrawObjFull *o) {
    s16 r = 0;

    if (o->unkC7C != 0) {
        r = func_00584800(o->unkC7C);
    }
    return r;
}

/* Where o keeps item slot: 0-3 its four, 0x80 + n the extra ones; 0xFF nowhere. */
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->unkC84[i] == slot) {
            return i;
        }
    }
    for (i = 0; i < 0x20; i++) {
        if (o->unkC88[i] == slot) {
            return i | 0x80;
        }
    }
    return 0xFF;
}

/* Takes item slot out of o's slots (Char_GetItemPlace: its place, bit 0x80 the extra ones); 1 if it
   wasn't there. */
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot) {
    u8 k = Char_GetItemPlace(o, slot);

    if (k == 0xFF) {
        return 1;
    }
    if (k & 0x80) {
        o->unkC88[k & 0x7F] = 0;
    } else {
        o->unkC84[k] = 0;
    }
    return 0;
}

/* o lets go of item slot (out of its hand too); 1 if it didn't have it. */
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot) {
    if (Char_TakeOutItem(o, slot) != 0) {
        return 1;
    }
    if (o->unkC7D == slot) {
        ItemSlot_PutAway(slot);
        o->unkC7D = 0;
        o->unkCA8 = 0;
    }
    if (o->unkC7C == slot) {
        ItemSlot_PutAway(slot);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    return 0;
}

/* Room left in the character's four slots (an item with flag 0x20000 takes two). */
s32 Char_GetItemRoom(DrawObjFull *o) {
    u32 i = 0;
    s32 n = 0;

    do {
        if (o->unkC84[i] != 0) {
            n += ItemSlot_TestFlags(o->unkC84[i], 0x20000) != 0 ? 2U : 1U;
        }
        i++;
    } while (i < 4);
    return 4 - n;
}

/* Room for item (slot) in character 6's extra four, or character 7's three for each of the
   items 0x12C-0x12E. */
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *o, s32 item) {
    u8 c = o->unkB98;
    s32 n = 0;
    u32 i;
    u16 id;

    if (c == 6) {
        for (i = 0; i < 4; i++) {
            if (o->unkC88[1 + i] == 0) {
                n++;
            }
        }
    }
    if (D_003967D0[item].active == 0) {
        return n;
    }
    id = D_003967D0[item].unk6;
    if (c == 7 && id >= 0x12C && id < 0x12F) {
        switch (id) {
        case 0x12C:
            for (i = 0; i < 3; i++) {
                if (o->unkC88[1 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12D:
            for (i = 0; i < 3; i++) {
                if (o->unkC88[10 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12E:
            for (i = 0; i < 3; i++) {
                if (o->unkC88[0x13 + i] == 0) {
                    n++;
                }
            }
            break;
        }
    }
    return n;
}

/* Kind 2: p has item arg (or not, val 0). */
s32 TalkCond_HasItem(TalkCond *c, DrawObjFull *p) {
    if (Char_FindItemSlot(p, c->arg)) {
        return c->val != 0;
    }
    return !(c->val != 0);
}

/* Kind 0x10: p's room is val (or not). */
s32 TalkCond_InRoom(TalkCond *c, DrawObjFull *p) {
    if (c->not== 0) {
        return c->val == p->unk1E2;
    }
    if (c->not== 1) {
        return c->val != p->unk1E2;
    }
    return 0;
}

/* Kind 0x15: p's state (0xBA0): 0 fine (none of 0xB3), 1, 2, 4 0x10, 5 0x20, 6 0x80 (or not). */
s32 TalkCond_State(TalkCond *c, DrawObjFull *p) {
    if (c->not== 0) {
        switch (c->val) {
        case 0:
            return !((p->unkBA0 & 0xB3) != 0);
        case 1:
            return (p->unkBA0 & 1) != 0;
        case 2:
            return (p->unkBA0 & 2) != 0;
        case 3:
            return 0;
        case 4:
            return (p->unkBA0 & 0x10) != 0;
        case 5:
            return (p->unkBA0 & 0x20) != 0;
        case 6:
            return (p->unkBA0 & 0x80) != 0;
        default:
            return 0;
        }
    } else if (c->not== 1) {
        switch (c->val) {
        case 0:
            return (p->unkBA0 & 0xB3) != 0;
        case 1:
            return !((p->unkBA0 & 1) != 0);
        case 2:
            return !((p->unkBA0 & 2) != 0);
        case 3:
            return 0;
        case 4:
            return !((p->unkBA0 & 0x10) != 0);
        case 5:
            return !((p->unkBA0 & 0x20) != 0);
        case 6:
            return !((p->unkBA0 & 0x80) != 0);
        default:
            return 0;
        }
    }
    return 0;
}

/* Kind 0x30: the character of the other player p's 0x80 talk command names is val (or not). */
s16 TalkCond_CommandTarget(TalkCond *c, DrawObjFull *p) {
    s32 k = p->talkCmd;

    if (k == 0) {
        return 0;
    }
    if (!((s8)k & 0x80)) {
        return 0;
    }
    if (c->not== 0) {
        return p->others[(s8)k & 0x7F] == c->val;
    }
    return p->others[(s8)k & 0x7F] != c->val;
}

/* Kind 0x2C: whether another character in p's room is within (op c->not) arg across the floor;
   val 0 asks for none. */
s32 TalkCond_CharacterNear(TalkCond *c, DrawObjFull *p) {
    f32 r = c->arg;
    DrawObjFull *q;
    s32 i;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    f = 0;
    q = D_00476DD0;
    for (i = 0; i < 8; i++, q++) {
        if ((q->active & q->visible) && (p->type != 0 || q != p) && p->unk1E2 == q->unk1E2) {
            dx = q->unk38[0] - p->unk38[0];
            dz = q->unk38[2] - p->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < r) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < r)) {
                    f = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !(f != 0);
    }
    return f != 0;
}

/* Kind 0x11: whether a (shown, test_actor_c94_bit8_clear_candidate) thing is within (op c->not) 800 of p across the
   floor, as val says. */
s32 TalkCond_ThingWithin800(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q = D_0023BDF4;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    for (f = 0; q != NULL; q = q->next) {
        if (q->active && q->visible && !(q->unk548 & 1) && test_actor_c94_bit8_clear_candidate(q)) {
            dx = q->unk38[0] - p->unk38[0];
            dz = q->unk38[2] - p->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 800.0f) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= 800.0f)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < 800.0f) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= 800.0f)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= 800.0f) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < 800.0f)) {
                    f = 1;
                }
                break;
            }
        }
    }
    return c->val == f;
}

/* Kind 0x12: whether a (shown, test_actor_c94_bit8_clear_candidate) thing is within (op c->not) arg of p across the
   floor, as val says. */
s32 TalkCond_ThingWithin(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q = D_0023BDF4;
    f32 r = c->arg;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    for (f = 0; q != NULL; q = q->next) {
        if (q->active && q->visible && !(q->unk548 & 1) && test_actor_c94_bit8_clear_candidate(q)) {
            dx = q->unk38[0] - p->unk38[0];
            dz = q->unk38[2] - p->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < r) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < r)) {
                    f = 1;
                }
                break;
            }
        }
    }
    return c->val == f;
}

/* Kind 0x2E: p's talk command (0xDA9) is val (or not); none, or 0x80 ones, never. */
s16 TalkCond_TalkCommand(TalkCond *c, DrawObjFull *p) {
    s32 k = p->talkCmd;

    if (k == 0) {
        return 0;
    }
    if ((s8)k & 0x80) {
        return 0;
    }
    if (c->not== 0) {
        return (s8)k == c->val;
    }
    return (s8)k != c->val;
}

/* A talk (or event) condition (8 bytes: its kind first) for p: each kind's check; 0xFF is
   always true. */
s16 TalkCond_Check(u8 *c, DrawObjFull *p) {
    s16 r;

    switch (c[0]) {
    case 0x0:
        r = TalkCond_TimerRunning((TalkCond *)c, p);
        break;
    case 0x1:
        r = TalkCond_TimerValue((TalkCond *)c, p);
        break;
    case 0x2:
        r = TalkCond_HasItem((TalkCond *)c, p);
        break;
    case 0x3:
        r = condition_compare_actor_unsigned_d14_with_signed_ordering_candidate(c, p);
        break;
    case 0x4:
        r = condition_compare_actor_unsigned_d16_with_signed_ordering_candidate(c, p);
        break;
    case 0x5:
        r = condition_compare_indexed_actor_d18_halfword_candidate(c, p);
        break;
    case 0x6:
        r = condition_compare_enabled_other_actor_count_in_local_actor_room_candidate(c, p);
        break;
    case 0x7:
        r = condition_compare_active_other_actor_count_without_room_or_enable_gate_candidate(c, p);
        break;
    case 0x8:
        r = condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(c, p);
        break;
    case 0x9:
        r = func_005C7210(c, p);
        break;
    case 0xA:
        r = TalkCond_TalksToPlayer((TalkCond *)c, p);
        break;
    case 0xB:
        r = condition_compare_nonnegative_fixed_target_identifier_when_target_kind_negative_candidate(c, p);
        break;
    case 0xC:
        r = TalkCond_TalksToNpc((TalkCond *)c, p);
        break;
    case 0xD:
        r = condition_find_nonnegative_linked_target_identifier_and_compare_candidate(c, p);
        break;
    case 0xE:
        r = TalkCond_Random((TalkCond *)c, p);
        break;
    case 0xF:
        r = condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate(c, p);
        break;
    case 0x10:
        r = TalkCond_InRoom((TalkCond *)c, p);
        break;
    case 0x11:
        r = TalkCond_ThingWithin800((TalkCond *)c, p);
        break;
    case 0x12:
        r = TalkCond_ThingWithin((TalkCond *)c, p);
        break;
    case 0x13:
        r = TalkCond_Health((TalkCond *)c, p);
        break;
    case 0x14:
        r = TalkCond_PartnerHealth((TalkCond *)c, p);
        break;
    case 0x15:
        r = TalkCond_State((TalkCond *)c, p);
        break;
    case 0x16:
        r = TalkCond_PartnerState((TalkCond *)c, p);
        break;
    case 0x17:
        r = condition_compare_actor_unsigned_d28_divided_by_sixty_candidate((TalkCond *)c, p);
        break;
    case 0x18:
        r = condition_compare_actor_unsigned_d2c_divided_by_sixty_candidate((TalkCond *)c, p);
        break;
    case 0x19:
        r = condition_compare_actor_motion_action_byte_to_literal_candidate(c, p);
        break;
    case 0x1A:
        r = TalkCond_PartnerFloor((TalkCond *)c, p);
        break;
    case 0x1B:
        r = condition_compare_global_byte_four_b_ae_a_zero_candidate(c, p);
        break;
    case 0x1D:
        r = condition_compare_actor_d32_to_selector_with_operation_polarity_candidate(c, p);
        break;
    case 0x1E:
        r = condition_compare_actor_unsigned_d30_with_signed_ordering_candidate(c, p);
        break;
    case 0x1F:
        r = condition_compare_any_other_enabled_same_room_actor_distance_against_eight_hundred_candidate(c, p);
        break;
    case 0x20:
        r = condition_compare_any_other_enabled_same_room_actor_distance_against_two_hundred_candidate(c, p);
        break;
    case 0x21:
        r = condition_compare_active_enabled_linked_count_with_nonstandard_operation_one_candidate(c, p);
        break;
    case 0x22:
        r = condition_compare_indexed_actor_fb0_byte_candidate(c, p);
        break;
    case 0x23:
        r = condition_compare_inventory_selector_predicate_to_word_boolean_with_polarity_candidate(c, p);
        break;
    case 0x24:
        r = condition_compare_indexed_actor_d34_unsigned_word_candidate(c, p);
        break;
    case 0x25:
        r = condition_compare_actor_d33_to_word_with_operation_polarity_candidate(c, p);
        break;
    case 0x26:
        r = condition_compare_indexed_actor_d54_unsigned_word_candidate(c, p);
        break;
    case 0x27:
        r = condition_compare_actor_packed_status_variant_zero_with_inventory_bit_candidate(c, p);
        break;
    case 0x28:
        r = condition_compare_actor_packed_status_variant_one_with_inventory_bit_candidate(c, p);
        break;
    case 0x29:
        r = condition_compare_actor_packed_status_variant_two_with_inventory_bit_candidate(c, p);
        break;
    case 0x2A:
        r = condition_compare_actor_packed_status_variant_three_with_inventory_bit_candidate(c, p);
        break;
    case 0x2B:
        r = condition_compare_actor_signed_dcc_word_candidate(c, p);
        break;
    case 0x2C:
        r = TalkCond_CharacterNear((TalkCond *)c, p);
        break;
    case 0x2E:
        r = TalkCond_TalkCommand((TalkCond *)c, p);
        break;
    case 0x2F:
        r = condition_compare_unbounded_byte_bank_flag_with_optional_inequality_candidate(c, p);
        break;
    case 0x30:
        r = TalkCond_CommandTarget((TalkCond *)c, p);
        break;
    case 0xFF:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return (s16)(s32)r;
}

/* Copies the 8 bytes that o's current item slot's kind (its info's unk10) has in D_006D8AB0 to
   D_00389748; 0 when the item has none. */
s32 build_selected_resource_eight_byte_inventory_action_menu_candidate(DrawObjFull *o) {
    s8 k = FIELD(ItemSlot_GetInfo(o->unkC84[D_00389740[0]]), s8, 0x10);
    u32 i;

    if (k == -1) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        D_00389740[8 + i] = D_006D8AB0[k][i];
    }
    return 1;
}

/* Does nothing. */
void func_005C3950(void) {
}

/* Runs o's current effect (unkC84's entry D_00389740[0]) through its handler in D_006D8B30 and
   tells the others when o's unkD92 got set; 1 when there is no effect. */
u8 dispatch_selected_inventory_command_and_flush_pending_actor_state_notification_candidate(DrawObjFull *o) {
    u8 r;

    if (o->unkC84[D_00389740[0]] == 0) {
        return 1;
    }
    r = D_006D8B30[D_00389740[8 + D_00389740[1]]](o, &o->unkC84[D_00389740[0]]);
    if (o->unkD92 != 0) {
        serialize_actor_state_message_candidate(o, 7);
        o->unkD92 = 0;
    }
    return r;
}

/* remove_first_position_record_id_and_shift_suffix_candidate for item slot when it has no owner or o is its owner (a player's number + 1,
   an NPC's model + 5). */
void remove_resource_position_marker_when_unowned_or_owned_by_actor_candidate(DrawObjFull *o, s32 slot) {
    s32 owner;

    ItemSlot_GetClass(slot);
    owner = (u16)D_003967D0[(u8)slot].owner;
    if (owner != 0) {
        if ((u16)owner != (o->type == 0 ? o->kind + 1 : o->unkBB4 + 5)) {
            return;
        }
    }
    remove_first_position_record_id_and_shift_suffix_candidate(slot);
}
