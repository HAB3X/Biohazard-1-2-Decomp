/* FILE 2 ONLY | game > items > room items > room_items_6_f2.c */
/* File 2's item placement when a scenario starts: the fixed list (offline) or a random roll from one of four lists
   (online), both read from the scenario's item files; and Desperate times' items that run out.

   Names used: gGameDifficulty (the difficulty), gOptions.workMemory (the work area the file is read into),
   gOptions.useArchives (0: loose files) and gOptions.halfRate (1: the game runs at 30 frames a second).

   Games: File 2 only.
   Versions: Japanese. */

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

/* Puts the scenario's items in their places for an online game, by chance.

   What the player sees: online, the same spot can hold a different item each time the scenario is played.
   When the game runs it: as the scenario loads (Item_ReloadRoom), when the game is not offline.
   In: room, the scenario's number. Out: 1 when placed, 0 when the file is missing or not a placement file.

   Pieces: pick one of four lists for this difficulty (difficulty x 4 + a random 0-3) and roll one number 0-99 for the
   whole scenario; read the list file; each spot holds three choices, each an item number, a count and a chance in
   percent: the roll picks the choice whose share of the 100 it falls in (item number 0xFFFF: the spot stays empty).
   A time bomb gets a fuse of 300
   frames at 30 frames a second or 600 at 60 (10 seconds either way).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

    /* Which of this difficulty's four lists, and the one roll (0-99) for every spot. */
    table = gGameDifficulty[0] * 4 + (random_number(2) & 3);
    r = random_number(0) % 100;
    buf = (s32 *)gOptions.workMemory;

    if (gOptions.useArchives == 0) {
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
    /* The file: word 0 is 4 for a placement file, word 1 the number of spots, then 12 bytes a spot. */
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 0xC) {
        /* Take each choice's chance off the roll; the choice that takes it below 0 wins. */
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
                        /* A time bomb's 10-second fuse, in frames at the game's rate. */
                        if (e->itemId == ITEM_TIME_BOMB) {
                            *(s16 *)e->unk26 = gOptions.halfRate != 0 ? 0x12C : 0x258;
                        }
                    }
                }
                break;
            }
        }
    }
    return 1;
}

/* Puts the scenario's items in their places for an offline game, from the fixed list for this difficulty (file number
   difficulty + 16, 0x10). Each spot names an item and its count (item number 0xFFFF: empty); a time bomb gets a
   10-second fuse
   (300 frames at 30 frames a second, 600 at 60). It stops when the item slots run out.
   Runs as the scenario loads (Item_ReloadRoom), offline.
   Out: 1 when placed, 0 when the file is missing or not a placement file.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 RoomItems_PlaceFixed(u16 room) {
    char name[64];
    ItemSlot *e;
    s32 lang = gGameDifficulty[0] + 0x10;
    s32 i;
    s32 n;
    u8 *spot;
    s32 *buf = (s32 *)gOptions.workMemory;

    if (gOptions.useArchives == 0) {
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
                *(s16 *)e->unk26 = gOptions.halfRate != 0 ? 0x12C : 0x258;
            }
        }
    }
    return 1;
}

/* In Desperate times, counts down the placed item 0x2CF7 (that scenario's own item, put down from 0x2CF4; the item
   list gives it no name) wherever it lies in use, by one a frame (30 a second; Item_PutDownPlaced starts it at about
   one minute, 1800 plus a small table number), and has it taken out of the game (RoomItem_SendRemove) when its count
   reaches 0 while the game is online; the players see it vanish.
   When it runs: once a frame, from the items' update (Items_UpdateAll).

   Games: File 2 only.
   Versions: Japanese. */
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
