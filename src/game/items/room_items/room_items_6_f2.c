/* FILE 2 ONLY | game > items > room items > room_items_6_f2.c */
/* Items lying in the room: setting them up, placing and drawing them. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "collection_f2.h"
#include "game_items_room_items_decls.h"
#include "enums/item_id.h"
#include "enums/scenario.h"

extern char D_007514B0[];
extern char D_007514D0[];
extern char D_007514F0[];

void RoomItem_SendRemove(u8 index);

/* Loads the room's random placement file for a random variant and, for each group of three {id, count, weight}, rolls
   once and creates the one entry its weight range covers.
   File 2 only. */
s32 RoomItems_PlaceRandom(u16 room) {
    s32 table;
    s32 left;
    s32 i;
    s32 n;
    u8 *pick;
    u8 *spot;
    s32 *buf;
    s32 k;
    s32 r;
    ItemSlot *e;
    char name[64];

    table = *(u8 *)0x49135A * 4 + (random_number(2) & 3);
    r = random_number(0) % 100;
    buf = *(s32 **)0x3137FC;

    if (*(s8 *)0x3137B7 == 0) {
        sprintf(name, D_007514B0, D_007514D0, room, table);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_007514F0, room, table);
        if (read_room_file(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 0xC) {
        pick = spot;
        left = r;
        for (k = 0; k < 3; k++, pick += 4) {
            left -= pick[3];
            if (left < 0) {
                if (*(u16 *)pick != 0xFFFF) {
                    e = ItemSlot_New(0, i + 1, 0);
                    if (e != NULL) {
                        e->itemId = *(u16 *)pick;
                        e->count = pick[2];
                        e->flags = 0x800;
                        if (e->itemId == ITEM_TIME_BOMB) {
                            *(s16 *)e->unk26 = *(u8 *)0x3137AC != 0 ? 0x12C : 0x258;
                        }
                    }
                }
                break;
            }
        }
    }
    return 1;
}

/* Loads the room's fixed placement file and creates an item slot for every entry that names an item; stops when the
   slots run out.
   File 2 only. */
s32 RoomItems_PlaceFixed(u16 room) {
    char name[64];
    ItemSlot *e;
    s32 lang = *(u8 *)0x49135A + 0x10;
    s32 i;
    s32 n;
    u8 *spot;
    s32 *buf = *(s32 **)0x3137FC;

    if (*(s8 *)0x3137B7 == 0) {
        sprintf(name, D_007514B0, D_007514D0, room, lang);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_007514F0, room, lang);
        if (read_room_file(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 4) {
        if (*(u16 *)spot != 0xFFFF) {
            e = ItemSlot_New(0, i + 1, 0);
            if (e == NULL) {
                break;
            }
            e->itemId = *(u16 *)spot;
            e->count = spot[2];
            e->flags = 0x800;
            if (e->itemId == ITEM_TIME_BOMB) {
                *(s16 *)e->unk26 = *(u8 *)0x3137AC != 0 ? 0x12C : 0x258;
            }
        }
    }
    return 1;
}

/* In scene 0xF, counts down each item 0x2CF7 that lies in a room and runs RoomItem_SendRemove on it at 0 while the
   session is up.
   File 2 only. */
void func_00566DA0(void) {
    s32 i;
    ItemSlot *a;

    if (gOptions.scenario == SCENARIO_DESPERATE_TIMES) {
        a = gRoomItems;
        for (i = 0; i < 256; i++, a++) {
            if (a->active != 0 && (a->flags & 1) && a->itemId == 0x2CF7) {
                if (a->count > 0) {
                    a->count--;
                }
                if (is_session_up() != 0 && a->count == 0) {
                    RoomItem_SendRemove(i);
                }
            }
        }
    }
}
