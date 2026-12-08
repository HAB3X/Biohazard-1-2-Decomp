/* GAME.BIN: the inventory screen's storage cells and the pooled position records. */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* One cell of the extra storage panel (stride 0x98). */
typedef struct {
    u8 flags;           /* 0x00: bit 0 filled, bit 7 marked */
    u8 pad1[0x48 - 1];
    u32 info;           /* 0x48 */
    u8 itemId;          /* 0x4C */
    u8 pad4D;
    s8 unk4E;
    s8 unk4F;
    u8 pad50[0x94 - 0x50];
    u8 *mark;           /* 0x94: bit 0 of its third byte marks the cell */
} StorageCell;

/* The actor whose extra storage the panel shows. */
typedef struct {
    u8 pad0[3];
    u8 player;          /* 0x03 */
    u8 pad4[VER(0xC7C, 0xC8C) - 4];
    u8 selected;        /* the selected item id */
    u8 padNext[11];
    u8 items[32];       /* the item ids of the thirty-two cells */
} StorageOwner;

typedef struct {
    u8 pad0[0x304C];
    u16 cursor[4];      /* 0x304C: the selected item per player */
} StoragePanel;

typedef struct {
    s32 word0;
    u8 pad4[0xC - 4];
    s8 unk0C;
    u8 pad0D[3];
    s8 unk10;
} ItemInfo;

/* One entry of an inventory list: used flag, content id and a flag word. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 pad1;
    u16 id;             /* 0x02 */
    u8 pad4[0x48 - 4];
    u32 flags;          /* 0x48 */
} InvEntry;

/* A record of the 64-entry position pool at D_00724030: the first halfword holds the type (bit 7 set while the record
   is in use) and the id, then three coordinates. */
typedef struct {
    s16 head;
    s16 x;
    s16 y;
    s16 z;
} PosRecord;

/* The same record seen as bytes. */
typedef struct {
    u8 type;
    u8 id;
    u8 pad[6];
} PosRecordBytes;

extern PosRecord D_00724030[];
void deactivate_first_position_record_by_byte_id_candidate(s32 id);

extern u8 D_0048BF7D[];
extern u8 *D_0023BFBC;
extern u8 D_003967D0[];

ItemInfo *ItemSlot_GetInfo(u8 id);
void func_006ADE30(u8 *a, StorageCell *out);

/* Copies the local player's thirty-two storage items into the panel's cells, with their item information. */
void snapshot_local_actor_thirty_two_storage_item_slots_candidate(StorageOwner *owner) {
    StorageCell *cell;
    s32 i;
    ItemInfo *info;
    s32 mark;

    if (owner->player == D_0048BF7D[0]) {
        cell = (StorageCell *)(D_0023BFBC + 0x1D38);
        for (i = 0; i < 32; i++, cell++) {
            cell->flags = owner->items[i] != 0;
            if (cell->flags != 0) {
                cell->itemId = owner->items[i];
                func_006ADE30(D_003967D0 + cell->itemId * 0x3C, cell);
                info = ItemSlot_GetInfo(cell->itemId);
                if (info == NULL) {
                    cell->flags = 0;
                } else {
                    cell->info = info->word0;
                    cell->unk4F = info->unk0C;
                    cell->unk4E = info->unk10;
                    if (cell->mark != NULL) {
                        mark = cell->mark[2];
                    } else {
                        mark = 0;
                    }
                    cell->flags |= (u8)(((u8)mark & 1) << 7);
                    if (cell->itemId == owner->selected) {
                        ((StoragePanel *)D_0023BFBC)->cursor[owner->player] = owner->selected;
                    }
                }
            }
        }
    }
}

/* Tells whether the two inventory entries hold the same content in a way that lets them stack or pair up. */
s32 test_same_content_inventory_pair_for_stack_or_special_admission_candidate(InvEntry *a, InvEntry *b) {
    s32 id;

    if (b->used == 0) {
        return 0;
    }
    if ((a->flags & 2) && b->used != 0 && (b->flags & 2) && a->id == b->id) {
        return 1;
    }
    id = a->id;
    if (id == 0x136 || id == 0x137 || (id >= 0x13A && id < 0x13E)) {
        if (id == b->id) {
            return 1;
        }
    }
    if (id >= VER(0x9C, 0x9B) && id < 0xA0) {
        if (id == b->id) {
            return 1;
        }
    }
    if (id == 0x72) {
        if (id == b->id) {
            return 1;
        }
    }
    return 0;
}

/* Frees every type-four record, then packs the pool so that the used records come first. */
void deactivate_type_four_position_records_and_compact_once_candidate(void) {
    PosRecord *src;
    PosRecord *dst;
    PosRecordBytes *entry;
    s32 j;
    s32 i;
    PosRecord *slot;
    s16 head;
    s16 x;
    s16 y;
    s16 z;

    entry = (PosRecordBytes *)D_00724030;
    for (i = 0; i < 0x40; i++, entry++) {
        if ((entry->type & 0x80) && (entry->type & 0x7F) == 4) {
            deactivate_first_position_record_by_byte_id_candidate(entry->id);
        }
    }
    slot = D_00724030;
    for (i = 0; i < 0x40; i++, slot++) {
        dst = slot;
        if (!(((PosRecordBytes *)slot)->type & 0x80)) {
            src = slot + 1;
            for (j = i; j < 0x3F; j++) {
                head = src->head;
                x = src->x;
                y = src->y;
                z = src->z;
                src++;
                dst->head = head;
                dst->x = x;
                dst->y = y;
                dst->z = z;
                dst++;
            }
            ((PosRecordBytes *)dst)->type = 0;
        }
    }
}
