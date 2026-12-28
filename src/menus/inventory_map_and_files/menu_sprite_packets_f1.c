// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | menus > inventory map and files > menu_sprite_packets_f1.c */
/* File 1's item menu: the "pick this item up?" question and the item model shown in the menu.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "model.h"
#include "uiscreen.h"
#include "vu0.h"
#include "files_background.h"
#include "item_msg_bg.h"
#include "effect_parts.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_items_inventory_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "shared_decls.h"
#include "player_movement.h"
#include "game_items_room_items_decls.h"


/* The model slot that shows an item: its place, scale and turn, and a matrix per bone. */
typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    u8 pad3;
    s8 mode;
    u8 pad5[0x18 - 5];
    s32 unk18;
    u8 pad1C[0x30 - 0x1C];
    s8 on[6];
    u16 id;
    u8 pad38[0x40 - 0x38];
    Mat44 bone[6];
    Mat44 base;
    f32 unk200;
    f32 unk204;
    f32 unk208;
    u8 pad20C[0x21C - 0x20C];
    s16 unk21C;
    s16 unk21E;
    s16 unk220;
    u8 pad222[0x22C - 0x222];
    f32 unk22C;
    f32 unk230;
    f32 unk234;
    s16 unk238;
    u8 pad23A[0x23C - 0x23A];
    s32 unk23C;
    u8 pad240[2];
    s16 root;
} ModelSlotActor;

/* An item to show: its content id. */
typedef struct {
    u8 pad0[2];
    u16 id;
} ItemRef;

extern u16 D_00723EA0[];

void func_005C3950(DrawObjFull *o, s32 a);

/* The question "pick this item up?" that comes up when the player's bag is open on an item lying in the room.
   Name: worked out from what it does.

   What the player sees: the item screen with the found item waiting. The player either takes it into a slot or
   backs out, and the item stays on the floor.
   When the game runs it: the item screen calls it with mode 0 every frame while the question is up, and with mode 1
   once, when the player has chosen to take the item.
   In: o, the player's character; mode, 0 or 1 as above.
   Out, mode 0: 1 when the player backed out (the question is over), 0 while it is still up.
   Out, mode 1: always 1; the item has been taken.

   Games: File 1 only.
   Versions: Japanese. File 2's copy is in item_pickup_prompt_f2.c; it differs only in where the two stage bytes
   are kept. */
s32 update_item_prompt(DrawObjFull *o, s32 mode) {
    s32 item;
    u8 picked;
    s32 flags;

    switch (mode) {
    case 0:
        /* A call to an empty function (it has no name yet); the game still makes it. */
        func_005C3950(o, 0);
        /* D_0048C014 is the question's stage. While it is under 2, the player's own buttons count: the cancel
           button (the same button as "run"), pressed without the confirm button, backs out. Backing out tells the
           other players, by network message 2, that this item is free again. */
        if (D_0048C014[0] < 2) {
            flags = o->ctrl.pressed;
            if (!(flags & CTRL_CONFIRM)) {
                if (flags & CTRL_RUN) {
                    clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                    return 1;
                }
                return 0;
            }
        }
        /* The menu's own reading of the buttons (D_00723EA0 is gMenu.pressed under its older name) also has the
           cancel button: back out the same way. */
        if (D_00723EA0[0] & CTRL_MENU_CANCEL) {
            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            return 1;
        }
        break;
    case 1:
        /* A sound for the take: sound 5 when D_0048C015 is 1, else sound 8 (which sound each is has not been
           checked by ear). */
        if (D_0048C015[0] == 1) {
            play_bank_sound_default(5, 0);
        } else {
            play_bank_sound_default(8, 0);
        }
        /* Take the item into the slot the cursor is on. If that slot held another item and still holds it afterwards
           (the swap did not happen), tell the others that item is free. Then free the found item's claim too, and
           put the question's stage back to 0: the question is over. */
        picked = o->items[gItemCursor[0]];
        item = picked;
        Item_TakeConfirmed(o, picked);
        if (item != 0 && item == o->items[gItemCursor[0]]) {
            clear_answer_and_send_item_message(o, 2, item);
        }
        clear_answer_and_send_item_message(o, 2, o->pickUpItem);
        D_0048C014[0] = 0;
        return 1;
    }
    return 0;
}

/* Sets up the model slot that shows an item in the menu: its bones' positions and turns (each kept as a matrix, a
   4 by 4 table of numbers) from the room model, its scale, its tilt
   and the spin you turn it by (itemSpin; angles are in 0x10000 a full turn), all from the item's own settings, and its
   place (raised by the item's height, 100 game units back). The menu calls it when it shows an item. Name: worked out
   from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void setup_item_preview_model(ModelSlotActor *o, ItemRef *item, s8 mode) {
    Mat44 m;
    u16 id;
    s32 rx;
    s32 rz;
    f32 scale;
    f32 yoff;
    s16 i;

    id = item->id;
    scale = ItemType_GetScale(id);
    rx = ItemType_GetMenuTurnX(id);
    rz = ItemType_GetMenuTurnZ(id);
    yoff = ItemType_GetMenuRaise(id);
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk2 = 8;
    o->id = id;
    o->mode = mode;
    o->unk18 = 0;
    o->unk238 = 0xFF;
    flmatInit((f32 *)&o->base);
    o->root = RoomModel_FindRoot(id);
    o->unk23C = 0;
    for (i = 0; i < D_0039A3D0.count[o->root]; i++) {
        o->on[i] = 1;
        o->bone[i] = D_0039A3D0.world[o->root][i];
    }
    Mat_ScaleAll((f32 *)&o->base, scale);
    flmatRotXZY33((f32 *)&o->base, (D_00239D30 * (f32)(s32)(u16)rx) / 65536.0f, 0.0f,
                  (D_00239D30 * (f32)(s32)(u16)rz) / 65536.0f);
    flmatInit((f32 *)&m);
    flmatRotY33(&m, (D_00239D30 * (f32)(s32)gUiScreen->itemSpin) / 65536.0f);
    flmatMul33_2((f32 *)&o->base, (f32 *)&m);
    o->unk200 = D_00239D3C;
    o->unk204 = -27.0f + yoff;
    o->unk208 = -100.0f;
    o->unk220 = 0;
    o->unk21E = 0;
    o->unk21C = 0;
    o->unk234 = 1.0f;
    o->unk230 = 1.0f;
    o->unk22C = 1.0f;
}
