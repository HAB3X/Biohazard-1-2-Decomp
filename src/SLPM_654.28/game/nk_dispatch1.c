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


extern u8 D_00476DD0[];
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
    *(u8 **)(proxy + 0x34) = D_00476DD0 + *(u8 *)0x48BF7D * 0x10E0;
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
