/* GAME.BIN (File 1): actor state routines whose File 2 versions live in their own files. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "thing.h"

extern u8 D_0035FFFF[];
extern u8 D_00360000[];
extern u8 D_00360001[];
extern u32 D_00360004[];
extern u32 D_0023BE14;
extern u8 D_0048BF9E[];
extern u8 D_0071A000[][0x60];
void ItemSlot_PutAway(u8 slot);
s32 is_idle(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);
s32 get_first_room_owner(u16 slot);
s8 remap_active_resource_content_zero_one_b(s8 slot);
s32 test_registry_entity_owned_by_current_local_actor(s32 type, s32 id);

/* Publishes the shared message record 0 once the owner is admitted; the message mode depends on the actor's kind, and the record's type 0x32 is always sent in mode 4. */
void publish_shared_record_message(DrawObjFull *o) {
    s32 mode;

    switch (o->kind) {
    case 0x13:
    case 0x14:
    case 0x1D:
    case 0x2B:
    case 0x34:
        mode = 3;
        break;
    default:
        mode = 2;
        break;
    }
    if (o->unkB9A != 0) {
        if (test_registry_entity_owned_by_current_local_actor(2, o->unkB98) == 0) {
            return;
        }
    } else if (D_0048BF60.unk1D != get_first_room_owner(o->unk1E2)) {
        return;
    }
    if (D_0071A000[0][0] == 0x32) {
        func_001AF000(8, &D_0071A000[0], 0, 4);
        return;
    }
    func_001AF000(8, &D_0071A000[0], 0, mode);
}

/* Marks a player slot as acknowledged: slot 0 for the local player, otherwise the first free bit; does nothing unless the acknowledgement matches the current room code. */
void mark_player_has_item(u8 slot, u16 *ack) {
    u32 i;

    if (is_idle() == 1) {
        D_0048BF9E[0] = 1;
        return;
    }
    if (D_0035FFFF[0] == ack[0] && D_00360000[0] == ack[1] && D_00360001[0] == ack[2] && D_00360004[0] == ack[4]) {
        if (slot == D_0048BF60.unk1D) {
            D_0048BF9E[0] |= 1;
            return;
        }
        for (i = 1; i < D_0023BE14; i++) {
            if (!(D_0048BF9E[0] & (1 << i))) {
                D_0048BF9E[0] |= (1 << i);
                return;
            }
        }
    }
}

/* Remaps a special item's content and puts it away if it is the item in hand. Mode 0 acts only for the player's own actor and mode 1 only for others; logs the change in the actor's item-action word. */
s32 remap_item_content(DrawObjFull *o, s32 mode, s8 slot) {
    s32 result;

    if (o->type != 1) {
        switch ((u8)mode) {
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF60.unk1D) {
                return -1;
            }
            break;
        }
    }
    result = remap_active_resource_content_zero_one_b(slot);
    switch (result) {
    case 1:
        if (o->unkC7C == (u8)slot) {
            ItemSlot_PutAway(o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        break;
    }
    if ((u8)mode == 1) {
        return result;
    }
    o->unkD92 |= 0x8000;
    o->unkDA2 = slot;
    return result;
}

typedef struct {
    u8 pad0[2];
    u16 id;
    u8 pad4[2];
    s16 value;
    s32 extra;
    u8 padC[0x18];
} ListEntry;

typedef struct {
    u8 pad0[0x140];
    s32 count;
    s32 value[15];
    s32 extra[15];
} ListOut;

extern struct { ListEntry *list; u8 pad[0x1C]; } D_360E8C[];
extern u8 D_35FFD0[];
extern u8 D_360110[];

/* Copies the entries of a slot's list into its output arrays until the 0xFFFF terminator or 15 entries, counting them. */
void func_005BFE90(s32 slot);
#ifdef NON_MATCHING   /* register allocation and pointer scheduling differ: 20 of 42 words (the entry pointer, the output base and the count address use other registers, and the extra[] store uses a pre-incremented base) */
void func_005BFE90(s32 slot) {
    s32 i;
    s32 *cnt;
    ListOut *out;
    ListEntry *e;

    e = D_360E8C[slot].list;
    *(s32 *)(D_360110 + slot * 0x8C) = 0;
    if (e->id != 0xFFFF) {
        out = (ListOut *)(D_35FFD0 + slot * 0x8C);
        cnt = &out->count;
        for (i = 0; i < 15; i++, e++) {
            if (e->id == 0xFFFF) {
                break;
            }
            *cnt = *cnt + 1;
            out->value[i] = e->value;
            out->extra[i] = e->extra;
        }
    }
}
#endif
extern u8 D_003E8230[10][0x1170];
extern f32 D_0023BEE0;
extern f32 D_0023BEE4;
extern f32 D_0023BEE8;
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;
s32 Char_IsOutOfGame(void *o, s32 a);
f32 Thing_MeasureNpcDistance(Thing *t, s8 n);

/* Looks through the ten NPCs for the nearest one within t's range and records it as the best target. */
void func_00604520(Thing *t, s16 range) {
    u8 *npc;
    s16 i;

    for (i = 0; i < 10; i++) {
        npc = D_003E8230[i];
        if (Char_IsOutOfGame(npc, 0) != 0) {
            continue;
        }
        if (range < t->unkBF8[1][i]) {
            D_0023BEE4 = Thing_MeasureNpcDistance(t, i);
            if (D_0023BEF0 == 0x7F) {
                D_0023BEF0 = i;
                D_0023BEEC = 1;
                D_0023BEE0 = D_0023BEE4;
            } else if (D_0023BEE0 > D_0023BEE4) {
                D_0023BEE8 = *(f32 *)(npc + 0x3C) - t->pos[1];
                if (D_0023BEE8 < 0.0f) {
                    D_0023BEE8 = D_0023BEE8 * -1.0f;
                }
                if ((t->unkC94 & 0x40) || D_0023BEE8 < 170.0f) {
                    D_0023BEF0 = i;
                    D_0023BEE0 = D_0023BEE4;
                    D_0023BEEC = 1;
                }
            }
        }
    }
}
extern u32 D_006FB4C0[];

#ifdef NON_MATCHING /* same 34 words, 25 differ: the original masks the divisor index first and adds the group and slot offsets in another order, folding 0xBF8 into the load and store */
/* Lowers a group slot's score by a step that shrinks as the divisor grows, and resets it when it leaves 0..0x1FFF. */
void decay_group_slot_score_by_divisor_selected_step_candidate(Thing *t, s32 unused, u8 divisorIdx, u8 group, u8 slot) {
    t->unkBF8[group][slot] = t->unkBF8[group][slot] - (s16)(0x9C4 / D_006FB4C0[divisorIdx] + 1);
    if (t->unkBF8[group][slot] < 0 || t->unkBF8[group][slot] >= 0x2000) {
        t->unkBF8[group][slot] = 0;
    }
}
#endif
