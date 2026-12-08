/* GAME.BIN (File 1): actor state routines whose File 2 versions live in their own files. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"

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
