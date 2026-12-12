/* GAME.BIN (File 1): motion crossing dispatchers. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 padB[0x1E4 - 0xB];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0xBCD - 0x264];
    u8 unkBCD;                  /* 0xBCD */
    u8 padBCE[0xCE2 - 0xBCE];
    u8 unkCE2;                  /* 0xCE2 */
    u8 padCE3[0xF78 - 0xCE3];
    s32 unkF78;                 /* 0xF78 */
    u8 padF7C[0xF80 - 0xF7C];
    s32 unkF80;                 /* 0xF80 */
} MotionActor;

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
s32 crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(s32 frame, MotionActor *t, s32 sound, s32 vary, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, MotionActor *t, s8 mode, s32 sound, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 unused, s32 se, f32 speed);
void func_00578FA0(s32 frame, MotionActor *t, s32 kind, s32 unused, s32 part, f32 speed);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

/* Requests the footsteps, sounds, effects and attack and collision events of the actor's motions as their listed frames pass. */
void dispatch_ce_six_primary(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 0x65:
        MotEvent_Footstep(0x2E, t, 0, speed);
        MotEvent_Footstep(0x66, t, 0, speed);
        MotEvent_Effect(0x2E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x66, t, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x72, t, 0, speed);
        MotEvent_Footstep(0xA0, t, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x14, t, 1, speed);
        MotEvent_Footstep(0x2A, t, 1, speed);
        MotEvent_Sound(0x2E, t, 2, 8, speed);
        MotEvent_Effect(0x14, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x2A, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x14, t, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x10, t, 0, speed);
        break;
    case 0x12C:
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        break;
    case 0x12D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xA, t, 2, 0, speed);
        MotEvent_Attack(0x12, t, 3, 0, speed);
        break;
    case 0x12E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 1, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x12F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 1, speed);
        MotEvent_Sound(0xA, t, 2, 3, speed);
        MotEvent_Attack(6, t, 2, 0, speed);
        MotEvent_Attack(0xE, t, 3, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    }
    switch ((u16)t->layers[0].frame) {
    case 0x17A:
        MotEvent_Footstep(4, t, 0, speed);
        MotEvent_Footstep(0x1A, t, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x14, t, 0, speed);
        MotEvent_Footstep(0x24, t, 0, speed);
        break;
    }
}

/* Requests the footsteps, sounds and effects of the actor's motions as their listed frames pass. */
void dispatch_ce_eight_motion_surface(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 0x65:
        MotEvent_Footstep(0x24, t, 0, speed);
        MotEvent_Footstep(0x4C, t, 0, speed);
        MotEvent_Effect(0x24, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, t, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Footstep(0x84, t, 0, speed);
        MotEvent_Footstep(0xB4, t, 0, speed);
        MotEvent_Effect(0x16, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x84, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB4, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1A, t, 1, speed);
        MotEvent_Footstep(0x32, t, 1, speed);
        MotEvent_Footstep(0x4A, t, 1, speed);
        MotEvent_Sound(0x34, t, 2, 8, speed);
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x4A, t, 6, 0x81, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x173:
    case 0x177:
    case 0x179:
        break;
    case 0x12C:
        MotEvent_Sound(0xA, t, 0, 0x10, speed);
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Footstep(0x10, t, 0, speed);
        MotEvent_Footstep(0x20, t, 4, speed);
        break;
    case 0x12D:
        MotEvent_Footstep(4, t, 4, speed);
        MotEvent_Footstep(8, t, 4, speed);
        MotEvent_Footstep(0x16, t, 4, speed);
        MotEvent_Footstep(0x24, t, 4, speed);
        MotEvent_Footstep(0x30, t, 4, speed);
        MotEvent_Footstep(0x3E, t, 4, speed);
        break;
    case 0x12E:
        MotEvent_Footstep(0xC, t, 0, speed);
        MotEvent_Footstep(0x1E, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        break;
    }
}

/* Requests the footsteps, sounds, effects and attack and collision events of the actor's motions as their listed frames pass. */
void dispatch_ce_five_motion_events(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 0x65:
        MotEvent_Footstep(0x18, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x74, t, 0, speed);
        MotEvent_Effect(0x18, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x72, t, 0, speed);
        MotEvent_Footstep(0xA0, t, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1E, t, 1, speed);
        MotEvent_Footstep(0x36, t, 1, speed);
        MotEvent_Sound(0x2A, t, 2, 8, speed);
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x126:
        break;
    case 0x12D:
        MotEvent_Footstep(0x18, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        if (t->unk9 == 0xF) {
            MotEvent_Attack(0xA, t, 0, 0x79, speed);
        } else {
            MotEvent_Attack(0xA, t, 0, 0x7D, speed);
        }
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    }
}

/* Requests the footsteps, sounds and effects of the actor's motions as their listed frames pass. */
void emit_motion212_specific_frame_events_set(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 0x65:
        MotEvent_Footstep(0x2E, t, 0, speed);
        MotEvent_Footstep(0x56, t, 0, speed);
        MotEvent_Footstep(0x7E, t, 0, speed);
        MotEvent_Effect(0x2E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x56, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7E, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Footstep(0x84, t, 0, speed);
        MotEvent_Footstep(0xB4, t, 0, speed);
        MotEvent_Effect(0x16, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x84, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB4, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, t, 1, speed);
        MotEvent_Footstep(0x34, t, 1, speed);
        MotEvent_Sound(0x3A, t, 2, 8, speed);
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x12C:
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        MotEvent_Footstep(0x34, t, 0, speed);
        break;
    }
}


extern DrawObjFull D_00476DD0[];
extern f32 D_0023A878;
u8 *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(u8 *proxy);
void Job_Clear(void *j);

/* Links the linked proxy to the local player's actor slot, then clears the job. */
void func_00588680(void *job);
#ifdef NON_MATCHING   /* 1 word: the local's address (addiu v0,sp,0x2C) is kept in a register before the float store; the compiler folds it into the store */
void func_00588680(void *job) {
    f32 v[1];
    u8 *proxy;

    v[0] = D_0023A878;
    proxy = find_linked_interaction_proxy_kind_one_by_id_candidate(0);
    *(s32 *)(proxy + 0x48) = ((u8 *)v)[*(u8 *)0x48BF7D];
    *(u8 **)(proxy + 0x34) = (u8 *)D_00476DD0 + *(u8 *)0x48BF7D * 0x10E0;
    proxy[0x3E] = proxy[0x31];
    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(proxy);
    Job_Clear(job);
}
#endif
typedef struct {
    u8 pad0[0x12];
    s16 cursor;                 /* 0x12 */
    s16 digit[4];               /* 0x14 */
} CodeEntry;

typedef struct {
    u8 style;                   /* 0x31 selected, 0x37 not */
    u8 unk1;
    u8 hi;
    u8 lo;
    u8 unk4[2];
} CodeCell;

typedef struct {
    u8 unk0[8];
    CodeCell cell[4];           /* 0x8 */
} CodeLine;

extern CodeLine *D_0070E2A4[];
extern u8 D_0023A860[2];
extern u8 D_0023A864[2];

/* Fills the four cells of the code line: the selected one in the highlight style, each with the glyph code of its digit. */
void func_00586E40(CodeEntry *e);
#ifdef NON_MATCHING   /* 46 words differ: the loop counter is in v1 instead of a2 and the cell address and code arithmetic are scheduled differently; same loads, stores and branches */
void func_00586E40(CodeEntry *e) {
    CodeLine *line = D_0070E2A4[0];
    s32 i;

    for (i = 0; i < 4; i++) {
        s16 d;
        u16 code;

        line->cell[i].style = i == e->cursor ? 0x31 : 0x37;
        d = e->digit[i];
        if (d < 10) {
            code = (u16)((D_0023A860[0] << 8) | D_0023A860[1]) + (u8)d;
        } else {
            code = (u16)((D_0023A864[0] << 8) | D_0023A864[1]) + (u8)(d - 10);
        }
        line->cell[i].hi = (u16)code >> 8;
        line->cell[i].lo = (u16)code;
    }
}
#endif


extern u8 D_0048C026[];
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s32 is_idle(void);
void replace_depleted_owned_resource(u8 slot, DrawObjFull *o);

/* Takes the use cost off an item's count (more for some characters) and classifies the result: 3 when it ran out, 1 when its type is used up, else 2. */
s32 update_resource_quantity_cost_and_classify_use_result_candidate(ItemSlot *it, DrawObjFull *user);
#ifdef NON_MATCHING   /* the last two tests compile to a conditional move for the return value; the original keeps two separate branches that each load 1 and jump to the epilogue (about 8 words differ, plus the call target) */
s32 update_resource_quantity_cost_and_classify_use_result_candidate(ItemSlot *it, DrawObjFull *user) {
    u32 flags = ItemSlot_TypeInfo(it)->flags;

    if (is_idle() == 1 && (D_0048C026[0] & 1)) {
        return 2;
    }
    if (flags & 0x02000000) {
        switch (user->unkB98) {
        case 1:
            it->unk24 -= 6;
            break;
        case 4:
            it->unk24 -= 2;
            break;
        default:
            it->unk24 -= 4;
            break;
        }
        if (it->unk24 <= 0) {
            it->unk24 = 1;
        }
    }
    if (it->unk24 < 2 && (flags & 0x80000)) {
        it->unk24 = 0;
        replace_depleted_owned_resource(it->index, user);
        return 3;
    }
    if (flags & 0x01000000) {
        return 1;
    }
    if (flags & 0x700000) {
        return 1;
    }
    return 2;
}
#endif

extern u8 D_48AC10[];
extern ItemSlot D_3967D0[];
void *memset(void *, s32, u32);

/* Regroups a character's 8 listed item slots by item kind (kinds 3 down to 0) and returns how many were kept. */
s32 regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 who);
#ifdef NON_MATCHING   /* about 25 words differ: the original keeps the loop counter and slot in a1/a2 across the ItemSlot_TypeInfo call (frame 0x50, no s1/s2 saves); here they land in s registers (frame 0x70) */
s32 regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 who) {
    s32 count[4] = {0};
    u8 kept[4][8];
    u8 *list;
    s32 i, k, j, n;
    u8 slot;

    list = D_48AC10 + who * 8;
    for (i = 0; i < 8; i++) {
        slot = list[i + 0x11D2];
        if (slot != 0 && D_3967D0[slot].type != 0) {
            k = ItemSlot_TypeInfo(&D_3967D0[slot])->unk15[0];
            kept[k][count[k]] = slot;
            count[k]++;
        }
    }
    memset(list + 0x11D2, 0, 8);
    n = 0;
    for (k = 3; k >= 0; k--) {
        for (j = 0; j < count[k] && n < 12; j++) {
            list[n + 0x11D2] = kept[k][j];
            n++;
        }
    }
    return n;
}
#endif

void ItemSlot_SetItem(void *slot, s32 item);
void ItemSlot_UseUp(u8 i);
s32 replace_first_content_and_redistribute_pair_quantities_candidate(ItemSlot *a, ItemSlot *b, s32 item);

/* Gives a the item and as much of b's count as a full stack holds; a's old count goes to b as the item matching a's old id (0x17-0x1B), or the overflow stays in b, or b is used up. */
s32 replace_first_content_and_redistribute_pair_quantities_candidate(ItemSlot *a, ItemSlot *b, s32 item) {
    s16 other;
    s16 old;
    s32 id;
    s16 max;
    s32 r;

    if (b->unk24 < 0) {
        return 0;
    }
    switch (a->unk6) {
    case 0x17:
        id = 0x101;
        break;
    case 0x18:
        id = 0x102;
        break;
    case 0x19:
        id = 0x103;
        break;
    case 0x1A:
        id = 0x104;
        break;
    case 0x1B:
        id = 0x105;
        break;
    default:
        id = -1;
        break;
    }
    if ((s16)id < 0) {
        return 0;
    }
    old = a->unk24;
    a->unk24 = 0;
    ItemSlot_SetItem(a, item);
    other = b->unk24;
    max = ItemSlot_TypeInfo(a)->max;
    if (max < other) {
        a->unk24 = max;
        other -= max;
    } else {
        a->unk24 = other;
        other = 0;
    }
    r = 1;
    if (old > 0) {
        ItemSlot_SetItem(b, id);
        b->unk24 = old;
    } else if (other > 0) {
        b->unk24 = other;
    } else {
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}
s32 is_locally_controlled_actor(void *o);
void func_34B330(u16 id);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s16 ItemSlot_GetFullCount(u8 slot);
void Char_TidyItems(void *o);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(void *o, s32 id);

/* Uses up one of the item in the slot, or turns the item into the one its type names. */
s32 consume_or_transform_resource_by_template_flags_candidate(void *o, s32 slot);
#ifdef NON_MATCHING   /* the result flag lands in s0 and the slot pointer in s1 (swapped), and the two early returns of 0 are laid out differently (about 41 of 83 words differ) */
s32 consume_or_transform_resource_by_template_flags_candidate(void *o, s32 slot) {
    ItemSlot *item;
    s32 result;

    result = 0;
    if (o == 0) {
        return 0;
    }
    item = &D_003967D0[(u16)slot];
    if (item->active == 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        func_34B330(item->unk6);
    }
    if (ItemSlot_TypeInfo(item)->flags & 0x40000) {
        item->unk24 = item->unk24 - 1;
        result = 1;
        if (item->unk24 <= 0) {
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, (u8)slot);
            Char_TidyItems(o);
            ItemSlot_UseUp((u8)slot);
            result = 1;
        }
        return result;
    } else if (ItemSlot_TypeInfo(item)->flags & 0x80000) {
        ItemSlot_SetItem(item, ItemSlot_TypeInfo(item)->becomes);
        result = 1;
        if (item->unk6 == 0x3717) {
            item->unk24 = ItemSlot_GetFullCount((u8)slot);
            result = 1;
        }
    }
    return result;
}
#endif

s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, void *out);
s8 swap_positive_resource_quantity(ItemSlot *a, ItemSlot *b);
s8 transfer_resource_quantity(ItemSlot *a, ItemSlot *b, s16 n);
s8 transfer_resource_quantity_to_capacity(ItemSlot *a, ItemSlot *b, s16 n);

/* Moves quantity between two owned items according to how they combine; returns what the transfer returned. */
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 item, u8 other, s16 n);
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 item, u8 other, s16 n) {
    s32 result = 0;
    ItemSlot *a;
    ItemSlot *b;
    s16 out;
    s32 flags;

    if (n <= 0) {
        return 0;
    }
    a = &D_003967D0[item];
    if (a->active == 0) {
        return 0;
    }
    if (a->owner != 0) {
        flags = ItemSlot_TypeInfo(a)->flags;
        if ((flags & 0xC01) && (flags & 0x100000)) {
            b = &D_003967D0[other];
            if (b->active != 0 && b->owner != 0) {
                s16 k = Item_FindCombine(a, b, &out);

                if (k == 13) {
                    result = transfer_resource_quantity(a, b, n);
                } else if (k == 11) {
                    result = swap_positive_resource_quantity(b, a);
                } else if (k == 12) {
                    result = swap_positive_resource_quantity(a, b);
                } else if (k == 1) {
                    result = transfer_resource_quantity_to_capacity(a, b, n);
                }
            }
        }
    }
    return result;
}
#include "room.h"
#include "job.h"
#include "message.h"

/* The actor a door or pickup contact proxy acts on. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2: the contact's group */
    u8 player;                  /* 0x3 */
    u8 pad4[0x34 - 0x4];
    struct ContactOwner *owner; /* 0x34 */
    u8 pad38[0xAB8 - 0x38];
    s8 unkAB8;                  /* 0xAB8 */
    u8 unkAB9;                  /* 0xAB9: the message */
    s8 unkABA;                  /* 0xABA */
    s8 unkABB;                  /* 0xABB: the model */
    f32 stand[3];               /* 0xABC */
    s32 unkAC8;                 /* 0xAC8 */
    f32 unkACC;                 /* 0xACC */
    s8 unkAD0;                  /* 0xAD0 */
    s8 unkAD1;                  /* 0xAD1 */
    u8 padAD2[0xC82 - 0xAD2];
    u8 unkC82;                  /* 0xC82: the item slot in hand */
} ContactActor;

struct ContactOwner {
    u8 pad0[0x85C];
    s32 unk85C;                 /* 0x85C */
};

/* A contact proxy: its door, its answer and what the touch costs or sets. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    ContactActor *actor;        /* 0x34 */
    u8 pad38[0x3E - 0x38];
    u8 kind;                    /* 0x3E */
    u8 pad3F;
    s32 slot;                   /* 0x40 */
    u8 part;                    /* 0x44 */
    u8 pad45[0x48 - 0x45];
    s32 door;                   /* 0x48 */
    s32 heading;                /* 0x4C */
    s32 id;                     /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 mode;                   /* 0x58 */
    u8 pad5C[0x64 - 0x5C];
    s16 hp;                     /* 0x64 */
    s16 power;                  /* 0x66 */
    u16 text;                   /* 0x68 */
    s32 item;                   /* 0x6C */
    u8 pad70[0x72 - 0x70];
    s8 unk72;                   /* 0x72 */
    u8 pad73;
    u16 unk74;                  /* 0x74 */
} ContactProxy;

extern u8 D_004747C1[][0x60];
extern u16 D_003967D6[][0x1E];
extern u16 D_003065AC[];
extern Vec3 D_006D7600[];
extern Vec3 D_006D7630[];
extern Vec3 D_006D7660[];
extern Vec3 D_006D7690[];

void func_00590B40(s32 a);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flmatGetTrans(f32 *out, const f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
s32 is_locally_controlled_actor(void *o);
void request_mode2_spk_text(s32 a, s32 b, s32 c);
void request_mode0_spk_text_with_explicit_delay_lifetime_and_priority(u16 text, s32 a, s32 b, s32 c);
void request_bank1_sound_no_owner(s32 pos, s32 id);
void consume_matching_primary_inventory(void *o, u16 item);
s16 random_content_value_by_difficulty(s16 power, u8 slot, s32 a);
s32 select_object_scene_program_code(u8 part, s32 a);
void route_eight_byte_type_seven_three(u8 room, u8 slot, s32 a, s32 b);
void set_room_flag_channel_two(u8 room, u8 slot, s32 a);
void set_missing_session_flag(s32 kind, s32 number);

#define CONTACT_MTX(p) ((f32 *)&D_00470090.partMtx[(p)->part])

#ifdef NON_MATCHING /* 953 against 974 instructions: the original lays its branches and the repeated pose and direction blocks out differently, so the words diverge from the first branch */
/* Works out what a touched contact proxy makes its actor say and where it stands to answer, by group, door state and mode. */
void collision_proxy_classify_kind_two_room_mask_contact_and_publish_target_candidate(ContactProxy *p) {
    f32 pos[3];
    f32 dir[3];
    ContactActor *a = p->actor;
    s32 told = 0;
    s32 st;

    switch (a->unk2) {
    case 0:
        if (p->mode == 2) {
            if (D_004747C1[p->slot][0] == 1) {
                return;
            }
            goto enter;
        }
        if (D_004747C1[p->slot][0] == 0 && !((1 << p->slot) & D_0048AFB0[D_003065AC[0]][2])) {
        enter:
        a->unkAD0 = p->slot;
        if (p->kind == 5) {
            if (a->player == D_0048BF7D[0] && p->mode == 0 && D_004747C1[p->slot][0] == 0
                && !(D_0048AFB0[D_003065AC[0]][3] & (1 << p->slot))) {
                a->unkAB8 = 1;
                a->unkAD0 = p->slot;
                a->unkAD1 = p->id;
                a->unkAB9 = D_0023A8F0[p->door] + 0x18;
                if (!(D_0048AFB0[D_003065AC[0]][5] & (1 << p->slot))) {
                    FlagWord_SetTold(D_003065AC[0], p->slot, 3);
                }
                D_00476DC5[D_0048BF7D[0]] = 1;
                if (is_locally_controlled_actor(a) != 0) {
                    D_0048AFB0[D_003065AC[0]][1] |= (u16)(1 << p->slot);
                }
                goto place;
            }
            return;
        }
        if (D_0048AFB0[D_003065AC[0]][0] & (1 << p->slot)) {
            if (p->mode != 0) {
                a->unkAB9 = 0;
            } else {
                switch (p->kind) {
                case 2: {
                    u16 held = D_003967D6[a->unkC82][0];

                    if (held >= 0x19E && held < 0x1A2) {
                        a->unkAB9 = D_0023A8F0[p->door] + 0x21;
                        a->unkAB8 = 1;
                        p->hp = 0xC8;
                        if (is_locally_controlled_actor(a) != 0) {
                            D_0048AFB0[D_003065AC[0]][1] |= (u16)(1 << p->slot);
                        }
                        clear_gameplay_ui_owner_gate_and_close_candidate();
                    } else if (p->item == held) {
                        if (is_locally_controlled_actor(a) != 0) {
                            func_00590B40(1);
                            request_mode2_spk_text(2, 0x28, 0x3C);
                            D_0048AFB0[D_003065AC[0]][1] |= (u16)(1 << p->slot);
                        }
                        a->unkAB9 = D_0023A8F0[p->door] + 3;
                        a->unkAB8 = 1;
                        FlagWord_ClearTold(D_003065AC[0], p->slot, 0);
                        consume_matching_primary_inventory(a, p->item);
                        clear_gameplay_ui_owner_gate_and_close_candidate();
                    } else {
                        a->unkAB9 = 0;
                    }
                    break;
                }
                case 6:
                    if (p->hp != 0) {
                        if (!(D_0048AFB0[D_003065AC[0]][5] & (1 << p->slot))) {
                            p->hp -= random_content_value_by_difficulty(p->power, a->unkC82, 1);
                        }
                        if (p->hp <= 0) {
                            a->unkAB9 = D_0023A8F0[p->door] + 0x25;
                            if (is_locally_controlled_actor(a) != 0) {
                                request_mode2_spk_text(2, 0x1E, 0x28);
                            }
                            FlagWord_ClearTold(D_003065AC[0], p->slot, 0);
                            a->unkAB8 = 1;
                        } else {
                            a->unkAB9 = D_0023A8F0[p->door] + 0x23;
                            a->unkAB8 = 0;
                            request_bank1_sound_no_owner(a->owner->unk85C + 0x30, select_object_scene_program_code(p->part, 1));
                        }
                    }
                    break;
                default:
                    if (is_locally_controlled_actor(a) != 0) {
                        func_00590B40(1);
                        D_0048AFB0[D_003065AC[0]][1] |= (u16)(1 << p->slot);
                    }
                    if (p->item == -2) {
                        if (is_locally_controlled_actor(a) != 0) {
                            request_mode2_spk_text(2, 0x28, 0x3C);
                        }
                        a->unkAB9 = D_0023A8F0[p->door] + 9;
                        FlagWord_ClearTold(D_003065AC[0], p->slot, 0);
                    } else {
                        a->unkAB9 = D_0023A8F0[p->door] + 5;
                        if (is_locally_controlled_actor(a) != 0) {
                            if (p->text != 0xFFFF) {
                                request_mode0_spk_text_with_explicit_delay_lifetime_and_priority(p->text, 0x14, 0x28, 3);
                            }
                            func_00590B40(1);
                            D_0048AFB0[D_003065AC[0]][1] |= (u16)(1 << p->slot);
                        }
                    }
                    a->unkAB8 = 1;
                    break;
                }
            }
            a->unkABA = 0;
            goto place;
        }
        if (p->kind == 2) {
            return;
        }
        if (p->kind == 6) {
            return;
        }
        switch (p->mode) {
        case 0:
            if (is_locally_controlled_actor(a) != 0) {
                func_00590B40(1);
                D_0048AFB0[D_003065AC[0]][1] |= (u16)(1 << p->slot);
            }
            if (D_0048AFB0[D_003065AC[0]][3] & (1 << p->slot)) {
                a->unkAB9 = D_0023A8F0[p->door] + 0x27;
                told = 1;
                if (is_locally_controlled_actor(a) != 0) {
                    request_mode2_spk_text(1, 0x28, 0x3C);
                }
            } else {
                a->unkAB9 = D_0023A8F0[p->door] + 1;
                FlagWord_ClearTold(D_003065AC[0], p->slot, 3);
                told = 1;
            }
            goto answer;
        case 1:
            if (is_locally_controlled_actor(a) != 0) {
                func_00590B40(1);
                D_0048AFB0[D_003065AC[0]][1] |= (u16)(1 << p->slot);
            }
            a->unkACC = 168.0f;
            told = 1;
            a->unkAB9 = 0x1A;
            goto answer;
        case 2:
            if (D_004747C1[p->slot][0] == 0) {
                route_eight_byte_type_seven_three(D_003065AC[0], p->slot, 1, 2);
                set_room_flag_channel_two(D_003065AC[0], p->slot, 1);
                a->unkAB9 = 0x1D;
            } else {
                route_eight_byte_type_seven_three(D_003065AC[0], p->slot, 0, 2);
                set_room_flag_channel_two(D_003065AC[0], p->slot, 0);
                a->unkAB9 = 0x1E;
            }
            goto answer;
        case 3:
            if (is_locally_controlled_actor(a) != 0) {
                func_00590B40(1);
                D_0048AFB0[D_003065AC[0]][1] |= (u16)(1 << p->slot);
            }
            a->unkACC = 168.0f;
            told = 1;
            a->unkAB9 = 0x29;
        answer:
            a->unkAB8 = 1;
            a->unkABA = 0;
            a->unkAD0 = p->slot;
            a->unkAD1 = p->id;
        place:
            flmatGetTrans(pos, CONTACT_MTX(p));
            if (a->unkAB9 == 0x1A || a->unkAB9 == 0x29) {
                flvecApplyMat33(dir, &D_006D7630[p->door].x, CONTACT_MTX(p));
            } else {
                flvecApplyMat33(dir, &D_006D7600[p->door].x, CONTACT_MTX(p));
            }
            if (told != 0 && p->unk72 == 1) {
                p->unk72 = -1;
                set_missing_session_flag((s32)(p->unk74 & 0xF000) >> 12, p->unk74 & 0x1FF);
            }
            break;
        }
        goto tail;
        } else {
            return;
        }
    case 1:
        a->unkABA = 0;
        a->unkAD0 = p->slot;
        a->unkAD1 = p->id;
        if (D_0048AFB0[D_003065AC[0]][0] & (1 << p->slot)) {
            a->unkAB9 = D_0023A8F0[p->door] + 5;
        } else {
            a->unkAB9 = D_0023A8F0[p->door] + 1;
        }
        flmatGetTrans(pos, CONTACT_MTX(p));
        if (a->unkAB9 == 0x1A || a->unkAB9 == 0x29) {
            flvecApplyMat33(dir, &D_006D7630[p->door].x, CONTACT_MTX(p));
        } else {
            flvecApplyMat33(dir, &D_006D7600[p->door].x, CONTACT_MTX(p));
        }
        goto tail;
    case 2:
        st = D_004747C1[p->slot][0];
        if (st == 2) {
            a->unkAB9 = 7;
            a->unkAB8 = 1;
            flmatGetTrans(pos, CONTACT_MTX(p));
            if (a->player == 0x29 || a->player == 0x1B || a->player == 0x16 || a->player == 1) {
                flvecApplyMat33(dir, &D_006D7660[p->door].x, CONTACT_MTX(p));
            }
            goto tail;
        } else if (st == 0) {
            if (D_0048AFB0[D_003065AC[0]][0] & (1 << p->slot)) {
                a->unkAB9 = D_0023A8F0[p->door] + 0x27;
            } else {
                switch (p->mode) {
                case 0:
                    if (D_0048AFB0[D_003065AC[0]][2] & (1 << p->slot)) {
                        a->unkAB9 = 7;
                    } else if (D_0048AFB0[D_003065AC[0]][3] & (1 << p->slot)) {
                        a->unkAB9 = D_0023A8F0[p->door] + 0x27;
                    } else {
                        a->unkAB9 = D_0023A8F0[p->door] + 1;
                    }
                    break;
                case 1:
                    a->unkACC = 168.0f;
                    a->unkAB9 = 0x1A;
                    break;
                case 2:
                    break;
                case 3:
                    a->unkACC = 168.0f;
                    a->unkAB9 = 0x29;
                    break;
                default:
                    return;
                }
            }
            flmatGetTrans(pos, CONTACT_MTX(p));
            if (a->player == 0x29 || a->player == 0x1B || a->player == 0x16 || a->player == 1) {
                if (a->unkAB9 == 0x27 || a->unkAB9 == 0x28) {
                    flvecApplyMat33(dir, &D_006D7690[p->door].x, CONTACT_MTX(p));
                } else {
                    flvecApplyMat33(dir, &D_006D7660[p->door].x, CONTACT_MTX(p));
                }
            }
            a->unkAB8 = 1;
            goto tail;
        } else if (st != 1) {
            goto tail;
        }
        break;
    default:
    tail:
        func_003404F0(a->stand, pos, dir);
        a->unkAC8 = p->heading;
        a->unkAB8 = 1;
        a->unkABB = p->part;
        break;
    }
}
#endif

typedef struct {
    u8 unk0[0x34];
    struct GridHolder *owner;   /* 0x34 */
    u8 unk38[0x44 - 0x38];
    u8 mode;                    /* 0x44 */
} GridUser;

typedef struct GridHolder {
    u8 pad0[0x38];
    f32 pos[3];                 /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                    /* 0x92 */
    u8 pad94[0xAC8 - 0x94];
    s32 savedYaw;               /* 0xAC8 */
    u8 padACC[0xBA0 - 0xACC];
    u32 flags;                  /* 0xBA0 */
    u8 padBA4[0xC74 - 0xBA4];
    s8 unkC74;                  /* 0xC74 */
    s8 unkC75;                  /* 0xC75 */
    u8 padC76[0xCB0 - 0xC76];
    u8 mode;                    /* 0xCB0 */
} GridHolder;

s32 choose_forward_xz_rectangle_exit_side_and_inset_target_candidate(void *pos, s16 yaw, void *user, f32 *out);
s32 test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(u8 id, s32 dir);
void collision_proxy_publish_grid_object_interaction_mode_two_and_yaw_candidate(GridUser *u);
#ifdef NON_MATCHING   /* same instruction count (58); the owner and the user pointer swap saved registers (s0/s1), which shifts the constant registers and the order of the switch tests */
void collision_proxy_publish_grid_object_interaction_mode_two_and_yaw_candidate(GridUser *u) {
    GridHolder *o = u->owner;
    f32 out[4];
    s32 side;

    if ((o->flags & 0x4000) || o->mode != u->mode) {
        side = choose_forward_xz_rectangle_exit_side_and_inset_target_candidate(o->pos, o->yaw, u, out) & 0xFF;
        if ((s8)test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(u->mode, side)) {
            o->unkC74 = 1;
            o->unkC75 = 2;
            o->mode = u->mode;
            switch (side & 0xFF) {
            case 4:
                o->savedYaw = 0x8000;
                break;
            case 1:
                o->savedYaw = 0;
                break;
            case 8:
                o->savedYaw = 0xC000;
                break;
            case 2:
                o->savedYaw = 0x4000;
                break;
            }
        }
    }
}
#endif

void ItemSlot_ChangeItem(u8 item, s64 result);
s32 apply_owner_bank199_recipe_and_destroy_second_candidate(ItemSlot *a, ItemSlot *b, s64 result);
#ifdef NON_MATCHING   /* same 94 instructions and control flow; saved registers are assigned in a shifted order (s0-s5), and the loop address and owner compare use other registers */
s32 apply_owner_bank199_recipe_and_destroy_second_candidate(ItemSlot *a, ItemSlot *b, s64 result) {
    u8 *p;
    s64 k;
    s16 count = 1;
    s32 r = 0;
    s32 i;
    ItemSlot *s;
    DrawObjFull *o;
    u16 own = a->owner;

    if (own >= 5) {
        return 0;
    }
    k = (s16)result;
    if (k >= 0) {
        o = &((u8 *)D_00476DD0)[own - 1];
        for (i = 0; i < 0x20; i++) {
            p = &o->unkC88[i];
            if (*p != 0) {
                s = &D_003967D0[*p];
                if (s->active != 0 && s->unk6 == 0x199 && s->unk24 > 0) {
                    s->unk24--;
                    if (s->unk24 <= 0) {
                        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, *p);
                        ItemSlot_UseUp(*p);
                    }
                    break;
                }
            }
        }
        if (k == 0x1D) {
            if (a->unk6 == 0x1C) {
                count = a->unk24;
            } else {
                count = b->unk24;
            }
        }
        ItemSlot_ChangeItem(a->index, result);
        if (k == 0x1D) {
            a->unk24 = count;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}
#endif

extern u8 D_0023A880[5];        /* the rooms where a player counts as present */
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];        /* the event flags */
extern u8 D_00477969[];         /* the actors' byte at 0xB99, 0x10E0 apart */
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
/* Picks which player an event belongs to (a random one in the 0x18 branch, else the first partner in one of the five
   rooms), sets the event and player flags for it, and sets the dead partner's flags in the room 0x14. */
void choose_flag_owner_from_random_branch_or_admitted_actor_rooms_candidate(Job *j) {
    s32 who = 0;
    s32 i;
    s32 k;
    u32 bit;
    DrawObjFull *p;

    if (D_0048AD90[2] & 0x8000) {
        Job_Clear(j);
        return;
    }
    if (j->args[0] == 0x18) {
        if (func_001ADEF0(1) & 3) {
            EvFlag_PutAsOurs(j->args[3], 1);
            PlayerFlag_Put(j->args[4], 1, 0);
            PlayerFlag_Put(0x85, 1, 0);
            bit = j->args[2];
            who = 1;
            D_0048ACD0[bit >> 5] |= 1 << (bit & 0x1F);
        }
    } else {
        for (i = 1; i < 3; i++) {
            p = &D_00476DD0[i];
            if ((u8)Char_IsOutOfGame(p, 0) || (p->unkBA0 & 8)) {
                continue;
            }
            for (k = 0; k < 5; k++) {
                if (D_0023A880[k] == D_00476DD0[i].unk1E2) {
                    EvFlag_PutAsOurs(j->args[3], 1);
                    ((u8 *)&D_0048AC10)[j->args[3] + 0xFD0] = i + 1;   /* per event flag: who set it + 1 */
                    PlayerFlag_Put(j->args[4], 1, i);
                    PlayerFlag_Put(i + 0x85, 1, 0);
                    who = i + 1;
                    k = 100;
                    i = 100;
                }
            }
        }
    }
    if (who != 0) {
        for (i = 0; i < 3; i++) {
            p = &D_00476DD0[i];
            if (!(u8)Char_IsOutOfGame(p, 0) && p->unk1E2 == 0x14 && i != who - 1) {
                if (who != 1) {
                    PlayerFlag_Put(0x54, 1, 0);
                }
                PlayerFlag_Put(0x8B, 1, 0);
                PlayerFlag_Put(D_00477969[i * 0x10E0] + 0x88, 1, 0);
                PlayerFlag_Put(j->args[4], 0, who - 1);
                break;
            }
        }
    }
    Job_Clear(j);
}

extern s8 D_0048BF88[];
extern s8 D_0048C02A[];
extern s8 D_0048BF9E[];
extern u8 D_0048AE90[];
extern u8 D_0048AE91[];
extern u32 D_0023BE14;          /* how many players */
void func_005BC7D0(void);
void start_letterbox_alpha_ramp(s32 a, s32 b);
void release_actor_model_resource_slot_candidate(s32 slot, void *obj);
/* Ends the message scene: releases its characters, hands the room back to the scenario and marks every player's actor. */
void func_005BCBF0(void) {
    s32 i;
    u32 n;

    D_0048BF88[0] = 0;
    D_0048C02A[0] = 0;
    D_0048BF9E[0] = 0;
    func_005BC7D0();
    start_letterbox_alpha_ramp(1, 1);
    for (i = 0; i < 16; i++) {
        if (D_0035FFD0.sets[i].type == 0 && D_0035FFD0.sets[i].loaded != 0) {
            void *o = (void *)D_0035FFD0.sets[i].id;
            release_actor_model_resource_slot_candidate(((u8 *)o)[3], o);
        }
    }
    release_motion_family0();
    D_003065AA[0] = D_0035FFD0.room[0];
    D_003065AA[2] = D_0035FFD0.room[2];
    if (D_0048AE90[D_0048BF7D[0] * 3] != 0) {
        D_003065AA[1] = D_0035FFD0.room[1];
    } else {
        D_003065AA[1] = D_0048AE91[D_0048BF7D[0] * 3];
    }
    for (n = 0; n < D_0023BE14; n++) {
        D_00476DD0[n].unkBA4 |= 0x80;
    }
    D_0035FFD0.objs = 0;
    D_0035FFD0.things = 0;
    clear_text_queue_and_unregister();
    flCompact();
    stop_port_zero_controller_vibration();
    init_cutscene_fullscreen_color(0);
}
