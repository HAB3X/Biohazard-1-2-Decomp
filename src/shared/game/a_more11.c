/* GAME.BIN: item content lookups, resource instance and operation routing, talk-condition counts, variant E and effect helpers. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"

extern DrawObjFull D_00476DD0[];
DrawObjFull *func_00651300(s32 i);
void ItemSlot_RemoveObj(u8 i);
ItemObj *ItemObj_New(s32 id, s32 a);
void ItemSlot_UseOne(DrawObjFull *o, s32 slot);
s32 is_session_submode_1_or_2(void);
s32 consume_or_transform_resource_by_template_flags_candidate(DrawObjFull *o, s32 slot);
s32 remove_compact_and_destroy_actor_resource_candidate(DrawObjFull *o, s32 slot);
void convert_type3201_to_unowned_type3200_at_position_candidate(DrawObjFull *o, s32 slot, f32 *pos);
void release_and_destroy_resource_when_content3200_candidate(s32 slot);
s32 transform_resource_to_template_half_a_when_flag80000_candidate(DrawObjFull *o, s32 slot);
extern u8 D_004747C0[][0x60];
extern u8 D_00476DC5[];
extern u8 D_0048BF7D[];
extern u16 D_003065AC[];
void clear_room_flag_slot_three_and_notify(u8 row, u8 bit);
void *Zone_FindDoor(u8 id);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
extern u8 D_0048C026[];
s32 is_idle(void);
void configure_resource_instance_use_vectors_and_flags_candidate(s32 slot, void *a, void *b);
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg);
s8 Combine_MergeStacks(ItemSlot *a, ItemSlot *b);
s8 Combine_ChangeRemove(ItemSlot *a, ItemSlot *b, s16 arg);
extern u8 *D_0023BDF4;
extern u16 D_3844F4[][200];
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void ItemSlot_UseUp(u8 i);
extern u16 D_0048AFB0[][6];

typedef struct ContentProps {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} ContentProps;

extern u8 D_00716510[600];
extern ContentProps D_00716100[];
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckUseHandItem(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
extern u8 D_0071A075[];
extern s16 D_0023A7E8;
extern s16 D_0023A7EC;
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
extern u16 D_003065AA[];
extern void *D_006DA3A0[];
extern void *D_006D4F20[];
extern void *D_006FD7C0[];
extern void *D_006FD720[];
extern void *D_00707F30[];
extern u8 D_007177A0[0x300];
extern u8 D_003E8230[][0x1170];
extern u32 D_0023BE14;
extern u8 D_0023BF7C;
extern u8 D_00386310[];
extern u8 D_0048C01A[];
extern u8 D_006F75E0[4][8][8];
extern u8 D_006F76E0[][8];
u16 func_001ADEF0(s32 n);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, void *t, s8 mode, s32 sound);

void mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(u8 *e) {
    u8 *owner = *(u8 **)(e + 0x24);
    u8 id = owner[VER(0xB98, 0xBB0)];
    s32 flags = D_0071A075[id * 0x60] & 8;

    if (e[0x32] == 0 && e[4] != 3) {
        if (flags == 0 || owner == NULL || (s8)owner[0] == 0 || e[0x33] != id) {
            e[0x32] = 1;
            e[9] = 1;
            *(s16 *)(e + 0x12) = 0x1E;
        }
    }
}

void fade_linked_sequence_rgba_until_hidden_terminal_state_four(u8 *o) {
    s32 step = (D_0023A7EC - D_0023A7E8) / 2;
    s32 v = 0xFF / step;

    if (o[0xCCF] < v) {
        o[1] = 0;
        o[8] = 4;
    } else {
        o[0xCCF] = o[0xCCF] - (u8)v;
        o[0xCCC] = o[0xCCD] = o[0xCCE] = o[0xCCF];
    }
}

u16 get_content_property_unsigned_half_two_candidate(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = D_00716510[key];
        r = D_00716100[type].unk2;
    }
    return r;
}

u16 get_content_property_unsigned_half_four_candidate(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = D_00716510[key];
        r = D_00716100[type].unk4;
    }
    return r;
}

u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(u8 group, u16 content) {
    s32 i;
    u8 r = 0;
    ItemSlot *it = D_003967D0;

    for (i = 0; i < 0x100; i++, it++) {
        if (it->active != 0 && (u16)it->owner == 0 && (it->flags & 1) != 0 && (u8)it->unk1 == group && it->unk6 == content &&
            (u16)it->owner == 0) {
            r = i;
            break;
        }
    }
    return r;
}

void *recreate_resource_instance_with_flag_refresh_candidate(u8 slot) {
    ItemSlot *it = &D_003967D0[slot];
    ItemObj *obj;

    if (it->active == 0) {
        return NULL;
    }
    ItemSlot_RemoveObj(slot);
    it->flags &= ~0x20000;
    if (it->obj == NULL) {
        it->flags |= 0x20000;
        it->obj = ItemObj_New(it->unk6, 0);
        obj = it->obj;
        if (obj != NULL) {
            obj->flags = it->flags;
            ((ItemObj *)it->obj)->index = it->index;
        }
    }
    return it->obj;
}

void dispatch_routed_resource_operation_to_actor_candidate(s32 slot, u8 who, u8 op, f32 *pos) {
    DrawObjFull *o;

    if (is_session_submode_1_or_2()) {
        if (who < 4) {
            o = &D_00476DD0[who];
        } else {
            o = func_00651300(who - 4);
        }
        switch (op) {
        case 0:
            ItemSlot_UseOne(o, slot);
            break;
        case 1:
            consume_or_transform_resource_by_template_flags_candidate(o, slot);
            break;
        case 2:
            remove_compact_and_destroy_actor_resource_candidate(o, slot);
            break;
        case 3:
            convert_type3201_to_unowned_type3200_at_position_candidate(o, slot, pos);
            break;
        case 4:
            release_and_destroy_resource_when_content3200_candidate(slot);
            break;
        case 5:
            transform_resource_to_template_half_a_when_flag80000_candidate(o, slot);
            break;
        }
    }
}

s32 condition_compare_active_other_actor_count_without_room_or_enable_gate_candidate(TalkCond *c) {
    u8 mine = D_0048BF7D[0];
    u8 n = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (FIELD(&D_00476DD0[i], s8, 0) != 0 && FIELD(&D_00476DD0[i], u8, 3) != mine) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        return n == c->val;
    case 1:
        return n != c->val;
    case 2:
        return n < c->val;
    case 3:
        return n > c->val;
    case 4:
        return n <= c->val;
    case 5:
        return n >= c->val;
    default:
        return 0;
    }
}

s32 condition_compare_active_enabled_linked_count_with_nonstandard_operation_one_candidate(TalkCond *c) {
    u8 *p;
    s32 n = 0;

    for (p = D_0023BDF4; p != NULL; p = *(u8 **)(p + 0x1C)) {
        if ((s8)p[0] != 0 && (s8)p[1] != 0 && (FIELD(p, s16, 0x548) & 1) == 0) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        if (n == c->val) {
            return 1;
        }
        break;
    case 1:
        if (n > c->val) {
            return 1;
        }
        break;
    case 2:
        if (n < c->val) {
            return 1;
        }
        break;
    case 3:
        if (n > c->val) {
            return 1;
        }
        break;
    case 4:
        if (n <= c->val) {
            return 1;
        }
        break;
    case 5:
        if (n >= c->val) {
            return 1;
        }
        break;
    }
    return 0;
}

u8 count_other_visual_state8_actors_sharing_room_object_id_candidate(u8 *o) {
    u8 n = 0;
    u8 i;
    u8 *p;

    for (i = 0; i < D_0023BE14; i++) {
        if (o[3] != i) {
            p = (u8 *)&D_00476DD0[i];
            if (p[0x54F] == 8 && o[0xCB0] == p[0xCB0]) {
                n++;
            }
        }
    }
    return n;
}

/* match: the difficulty byte is read as D_0048C01A[0] (the same address as D_0048BF60.unkBA, which gives other registers). */
void draw_difficulty_bucket_value_into_explicit_owner_control_slot_candidate(u8 owner, u8 kind) {
    u8 r = func_001ADEF0(1) & 7;

    D_00386310[owner] = D_006F75E0[D_0048C01A[0] & 3][kind][r];
}

s16 mark_actor_contact_flag_and_draw_clock_scaled_duration_candidate(u8 *o) {
    s16 a;
    s16 b;

    FIELD(o, u32, VER(0xC94, 0xCB0)) |= 0x20;
    a = D_006F76E0[func_001ADEF0(2) & 3][func_001ADEF0(0) & 7];
    b = 60 / D_0023BF7C;
    return a * b;
}

s32 resolve_variant_e_contact_actor_and_publish_related_pointer_candidate(u8 *o) {
    u8 *p;

    switch (o[0x117]) {
    case 0:
        p = (u8 *)&D_00476DD0[o[0x118]];
        break;
    case 1:
        p = D_003E8230[o[0x118]];
        break;
    default:
        p = NULL;
        break;
    }
    if (p == NULL) {
        o[0xB1E] = 0;
        return 0;
    }
    o[0xC26] = o[0xB1D];
    *(u8 **)(o + 0xB24) = p;
    *(u8 **)(o + 0x24) = p;
    return 1;
}

void route_variant_e_motion_specific_callback_parameters_candidate(u8 *o) {
    switch (*(u16 *)(o + 0x1F2)) {
    case 0xC8:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x36, o, 0, 0x2A);
        break;
    case 0x82:
        if (o[8] == 7 || o[8] == 8) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, o, 0, 0x3D);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, o, 0, 0x2B);
        }
        break;
    }
}

void *resolve_scenario_callback_pointer(u8 idx) {
    switch (D_003065AA[0]) {
    case 1:
        return D_006DA3A0[idx];
    case 2:
        return D_006D4F20[idx];
    case 0x1C:
        return D_006FD7C0[idx];
    case 0x23:
        return D_006FD720[idx];
    case 0x29:
        return D_00707F30[idx];
    }
    return NULL;
}

s32 fill_first_quantity_using_first_template_capacity_candidate(ItemSlot *dst, ItemSlot *src) {
    s32 r = 0;
    s16 max = ItemSlot_TypeInfo(dst)->max;
    s16 space;

    if (src->unk24 <= 0) {
        return 0;
    }
    if (dst->unk24 < max) {
        space = max - dst->unk24;
        if (space < src->unk24) {
            dst->unk24 = max;
            src->unk24 -= space;
        } else {
            dst->unk24 += src->unk24;
            src->unk24 = 0;
        }
        r = 1;
        if (src->unk24 <= 0) {
            ItemSlot_UseUp(src->index);
            r = 3;
        }
    }
    return r;
}

s32 leave_resource_action_for_primary_idle_on_extended_control_mask(u8 *o) {
    u8 f;

    if (o[2] == 0 && Char_CheckZonesAndIdle((DrawObjFull *)o) != 0) {
        return 1;
    }
    if (o[2] == 0 && Char_CheckUseHandItem((DrawObjFull *)o) != 0) {
        return 1;
    }
    f = o[0xCE2];
    if ((f & 0x80) != 0) {
        if ((FIELD(o, u32, 0xF80) & 0xF3F) != 0) {
            o[0xCE2] = f | 0x20;
            o[8] = 1;
            o[9] = 0;
            o[0xA] = 0;
            o[0xB] = 0;
            Char_SaveStart((DrawObjFull *)o);
            Char_RunAction((DrawObjFull *)o);
            return 1;
        }
    }
    return 0;
}

void finish_actor_interaction_and_clear_room_flags_candidate(u8 *o) {
    u8 *d;

    if (D_004747C0[o[0xAD0]][1] != 0) {
        if (o[3] == D_0048BF7D[0]) {
            clear_room_flag_slot_three_and_notify(FIELD(D_003065AC, u8, 0), o[0xAD0]);
        }
        D_00476DC5[D_0048BF7D[0]] = 0;
        d = Zone_FindDoor(o[0xAD0]);
        if (d != NULL) {
            if (d[0x30] == 0 && o[3] == D_0048BF7D[0]) {
                clear_room_flag_slot_three_and_notify(d[0x44], d[0x48]);
            }
        }
        publish_actor_pending_interaction_code_candidate(o, 0x12);
    }
}

void actor_interaction_completion_dispatch_candidate(u8 *o) {
    if (o[0xAB9] != 0x2B && o[0xAB9] != 0x2C && o[0xAB9] != 0x2A) {
        if (D_004747C0[o[0xAD0]][1] != 0) {
            publish_actor_pending_interaction_code_candidate(o, 0x12);
        } else {
            u16 t = D_0048AFB0[D_003065AC[0]][0];

            if ((t & (1 << o[0xAD0])) == 0) {
                publish_actor_pending_interaction_code_candidate(o, 0x27);
            }
        }
    }
}

u16 read_secondary_relative_bearing_or_actor_override_candidate(u8 *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if ((FIELD(o, u32, VER(0xC94, 0xCB0)) & 0x80) != 0) {
        return FIELD(o, u16, VER(0xBD8, 0xBF4));
    }
    return D_3844F4[k][o[6] * 4] + 0x8000 - FIELD(o, s16, 0x92);
}

s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(ItemSlot *it, s16 id, s16 *out) {
    s32 r = 0;
    s32 first;
    s32 i;
    s32 n;
    s16 *p;

    if (it == NULL) {
        return 0;
    }
    first = ItemSlot_TypeInfo(it)->combo;
    n = ItemSlot_TypeInfo(it)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    p = (s16 *)D_007177A0 + first;
    for (i = 0; i < n; i++, p += 3) {
        if (id == p[2]) {
            r = p[0];
            *out = p[1];
            break;
        }
    }
    return r;
}

s32 transfer_resource_quantity_to_capacity_variant_d_candidate(ItemSlot *dst, ItemSlot *src, s16 amount) {
    s32 r = 0;
    s16 amt = amount;
    s32 cur;
    s32 max;
    s32 space;

    max = ItemSlot_TypeInfo(dst)->max;
    cur = dst->unk24;
    space = max - cur;
    if (space < amt) {
        amt = space;
    }
    if (cur < max) {
        if (amt > 0 && src != NULL && src->unk24 > 0) {
            if (amt <= src->unk24) {
                dst->unk24 += amt;
                src->unk24 -= amt;
            } else {
                dst->unk24 += src->unk24;
                src->unk24 = 0;
            }
            r = 1;
            if (src->unk24 <= 0) {
                ItemSlot_UseUp(src->index);
                r = 3;
            }
        }
    }
    return r;
}

s32 transfer_resource_quantity_to_capacity_variant_one_candidate(ItemSlot *dst, ItemSlot *src, s16 amount) {
    s32 r = 0;
    s16 amt = amount;
    s32 cur;
    s32 max;
    s32 space;

    max = ItemSlot_TypeInfo(dst)->max;
    cur = dst->unk24;
    space = max - cur;
    if (space < amt) {
        amt = space;
    }
    if (cur < max) {
        if (amt > 0 && src != NULL && src->unk24 > 0) {
            if (amt <= src->unk24) {
                dst->unk24 += amt;
                src->unk24 -= amt;
            } else {
                dst->unk24 += src->unk24;
                src->unk24 = 0;
            }
            r = 1;
            if (src->unk24 <= 0) {
                ItemSlot_UseUp(src->index);
                r = 3;
            }
        }
    }
    return r;
}

s32 use_resource_instance_and_decrement_quantity_unless_mode_override_candidate(s32 slot, void *a, void *b) {
    ItemSlot *it = &D_003967D0[(u8)slot];

    if (it->active == 0) {
        return 0;
    }
    if (is_idle() == 1 && (D_0048C026[0] & 1) != 0) {
        configure_resource_instance_use_vectors_and_flags_candidate(slot, a, b);
        return 2;
    }
    it->unk24--;
    configure_resource_instance_use_vectors_and_flags_candidate(slot, a, b);
    return it->unk24 <= 0 ? 1 : 2;
}

s32 apply_active_resource_pair_recipe_types_three_four_candidate(u8 first, u8 second) {
    s32 r = 0;
    ItemSlot *x = &D_003967D0[first];
    ItemSlot *y = &D_003967D0[second];
    s16 arg;
    s16 kind;

    if (x->active == 0 || y->active == 0) {
        return 0;
    }
    x->flags |= 1;
    y->flags |= 1;
    kind = Item_FindCombine(x, y, &arg);
    switch ((u8)kind) {
    case 3:
        r = Combine_MergeStacks(x, y);
        break;
    case 4:
        r = Combine_ChangeRemove(x, y, arg);
        break;
    }
    return r;
}

void configure_resource_instance_use_vectors_and_flags_candidate(s32 slot, void *vecA, void *vecB) {
    ItemSlot *it = &D_003967D0[(u8)slot];
    ItemObj *o;

    if (it->active == 0) {
        return;
    }
    it->flags &= ~0x20000;
    o = it->obj;
    if (o == NULL) {
        return;
    }
    o->flags &= ~0x20800;
    o->flags |= 0x180000;
    FIELD(o, s16, 0xC) = 0;
    if (vecA != NULL) {
        memcpy((u8 *)o + 0x20C, vecA, 0xC);
    } else {
        memset((u8 *)o + 0x20C, 0, 0xC);
    }
    if (vecB != NULL) {
        memcpy((u8 *)o + 0x224, vecB, 8);
    } else {
        memset((u8 *)o + 0x224, 0, 8);
    }
}
