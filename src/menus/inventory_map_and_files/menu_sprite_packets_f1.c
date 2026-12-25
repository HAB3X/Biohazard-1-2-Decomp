// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | menus > inventory map and files > menu_sprite_packets_f1.c */
/* File 1's item menu: the drawing of the files page's backdrop sprites (a draft that does not match yet, kept with its
   four packet builders), the "pick this item up?" question and the item model shown in the menu. A packet is a list of
   commands for the graphics chip; a sprite is a flat picture drawn as a box. The matching copies of the four builders
   are in files_and_map_f1.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "model.h"
#include "uiscreen.h"
#include "vu0.h"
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

#ifdef NON_MATCHING /* append_background_sprite: 1 word (the two operands of the add that forms the texture base are
                       swapped). To link it
                       the four builders must move here as statics. */
/* What the sprite drawn before it left behind. */
typedef struct {
    u8 pad0[0x1E];
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
} FileBgPrev;

/* The files screen background as the sprite drawer sees it (the files screen background block). */
typedef struct {
    u8 pad0[0x30];
    s32 uvSlot;         /* 0x30 */
    u64 *cursor;        /* 0x34: the next free packet position */
    s32 tbp;            /* 0x38 */
    s32 cbp;            /* 0x3C */
    u8 pad40[0x84 - 0x40];
    s32 frame;          /* 0x84 */
    FileBgPrev prev;    /* 0x88 */
} FileBgDraw;

extern FileBgDraw *gFilesBackground;

static void write_dma_tag(u32 *p, u32 n);

/* Writes the start of a backdrop picture's list of drawing commands: the heading for the console's copier and the
   graphics chip's test settings (which dots it draws at all) for mode (0 the first
   sprite of a frame; 1 the same kind as the last sprite; 2 and 3 a change of kind), then blend (0 to 5), the way the
   picture mixes with what is behind it. Answers where the next command goes. Name: worked
   out from what it does (first given by a fan's label list).
   Runs when the menu's background picture is drawn (append_background_sprite).
   Games: File 1 only.
   Versions: Japanese. */
static u64 *append_sprite_blend_state(u64 *p, u32 blend, s32 mode) {
    switch (mode) {
    case 0:
        ((u32 *)p)[0] = 0x10000004;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000004;
        p[2] = 3 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    case 1:
        ((u32 *)p)[0] = 0x10000002;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000002;
        p[2] = 1 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p += 4;
        break;
    case 2:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3400F;
        p[5] = 0x47;
        p += 6;
        break;
    case 3:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    }
    switch (blend) {
    case 0:
        p[0] = 0xA1 | ((u64)0x80 << 32);
        p++;
        break;
    case 1:
        p[0] = 0x68 | ((u64)0x80 << 32);
        p++;
        break;
    case 2:
        p[0] = 0x58;
        p++;
        break;
    case 3:
        p[0] = 0x44;
        p++;
        break;
    case 4:
        p[0] = 0x54;
        p++;
        break;
    case 5:
        p[0] = 0x54;
        p++;
        break;
    }
    p[0] = 0x42;
    p++;
    if (mode == 0) {
        p[0] = 0;
        p[1] = 8;
        p += 2;
    }
    return p;
}

/* Writes the graphics chip's picture settings for a w by h dot picture: where it is in the chip's memory (tbp) and
   where its colour list is (cbp); first, when flush is 1, an order to forget the last picture, then the picture's size
   as powers of two and filter (0 sharp, 1 smooth). Answers the packet's next free place. Name: worked out from what it
   does (first given by a fan's label list).
   Runs when the menu's background picture is drawn (append_background_sprite).
   Games: File 1 only.
   Versions: Japanese. */
static u64 *append_sprite_texture_setup(u64 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 flush, s32 filter) {
    s32 tw;
    s32 th;
    s32 tbw;

    th = 0;
    tw = 0;
    /* The width and height as powers of two (up to 2 to the 10th, 1,024, across). */
    if (w > 0x200) {
        tw = 10;
    } else {
        s32 t = w;
        for (;;) {
            t = t >> 1;
            if (t <= 1) {
                break;
            }
            tw++;
        }
        tw++;
    }
    for (;;) {
        h = h >> 1;
        if (h <= 1) {
            break;
        }
        th++;
    }
    if (flush == 1) {
        p[0] = 3 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p[2] = 0;
        p[3] = 0x3F;
        p += 4;
    } else {
        p[0] = 2 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p += 2;
    }
    tbw = w / 64;
    p[0] = ((u64)cbp << 37) | (((u64)(th
            + 1) << 30) | (((u64)tw << 26) | (((u64)tbp | ((u64)tbw << 14)) | 0x1400000)) | ((u64)4 << 32))
                    | ((u64)0x20000000 << 32);
    p[1] = 6;
    p[2] = ((u64)filter << 5) | ((u64)filter << 6);
    p[3] = 0x14;
    return p + 4;
}

/* Writes the box of one picture: its corners on screen and on the picture sheet (the first eight numbers, in
   sixteenths of a dot), then its colour and its depth (the tenth and ninth numbers; append_background_sprite fills
   the ninth from the colour and the tenth from the depth, so one of the two sides has them swapped, which is not
   settled yet). When uv is given it gets where the picture corners were written, so they
   can be moved later (the scrolling). Answers the packet's next free place. Name: worked out from what it does (first
   given by a fan's label list).
   Runs when the menu's background picture is drawn (append_background_sprite).
   Games: File 1 only.
   Versions: Japanese. */
static u64 *append_sprite_geometry(u64 *p, s32 *s, void **uv) {
    p[0] = 0x8001 | ((u64)0x64000000 << 32);
    p[1] = 0x535310;
    p[2] = 0x156;
    p[3] = (u32)s[9];
    if (uv != NULL) {
        *uv = p + 4;
    }
    p[4] = (s64)(s[4] + 8) | ((s64)(s[5] + 8) << 16);
    p[5] = ((u64)(u32)s[8] << 32) | (s[0] | ((s64)s[1] << 16));
    p[6] = (s64)(s[6] + 8) | ((s64)(s[7] + 8) << 16);
    p[7] = ((u64)(u32)s[8] << 32) | (s[2] | ((s64)s[3] << 16));
    return p + 8;
}

/* Writes the 16-byte heading of a block of n 16-byte pieces for the graphics chip: an order to the console's copier
   (DMA: it moves data without the main processor) to copy n pieces, and an order to pass them straight to the chip.
   Name: worked out from what it does.
   Runs when the menu's background picture is drawn (append_background_sprite).
   Games: File 1 only.
   Versions: Japanese. */
static void write_dma_tag(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}

/* Adds one sprite of the files page's backdrop to its packet: the blend and test settings (only what changed since the
   last sprite), the picture settings and the box, scaled to the screen's width over 640. The backdrop's draw calls it
   for each sprite, every frame. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void append_background_sprite(FileBgSprite *spr) {
    FileBgDraw *bg;
    FileBgPart *part;
    FileBgPrev *prev;
    u64 *body;
    u64 *tag;
    u64 *end;
    s32 tbp;
    s32 cbp;
    s32 w;
    s32 h;
    u64 *p;
    s32 mode;
    s32 box[10];
    f32 scale;
    s32 offX;
    s32 offY;
    void **uv;

    bg = gFilesBackground;
    p = bg->cursor;
    part = &D_006FF7C0[spr->part];
    prev = &bg->prev;
    tbp = part->tbp + bg->tbp;
    w = part->w;
    h = part->h;
    cbp = bg->cbp + spr->clut;
    /* The first sprite: full settings, sharp picture. Later ones: only what changed from the last sprite, smooth
       picture. */
    if (bg->frame == 0) {
        prev->blend = spr->blend;
        prev->mode = 0;
        body = (tag = append_sprite_blend_state(p, spr->blend, 0)) + 2;
        end = append_sprite_texture_setup(body, tbp, cbp, w, h, spr->flush, 0);
    } else {
        if (prev->mode == spr->mode) {
            mode = 1;
        } else if (spr->mode == 0) {
            mode = 3;
        } else {
            mode = 2;
        }
        prev->blend = spr->blend;
        prev->mode = spr->mode;
        body = (tag = append_sprite_blend_state(p, spr->blend, mode)) + 2;
        end = append_sprite_texture_setup(body, tbp, cbp, w, h, spr->flush, 1);
    }
    /* The box: its place on screen (the graphics chip measures in sixteenths of a dot, with the screen in the middle of
       its 4096-dot drawing area), its picture corners (swapped across when flipped), colour and depth. */
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (0x1000 - D_00281DBC[0]) / 2;
    offY = (0x1000 - D_00281DC0[0]) / 2;
    box[0] = offX * 16 + (s32)(16.0f * ((f32)spr->x * scale));
    box[1] = (offY + spr->y) * 16;
    box[2] = box[0] + (s32)(16.0f * ((f32)spr->w * scale));
    box[3] = box[1] + spr->h * 16;
    box[4] = spr->u * 16;
    box[5] = spr->v * 16;
    box[6] = box[4] + (spr->tw - 1) * 16;
    box[7] = box[5] + spr->th * 16;
    box[8] = spr->depth;
    box[9] = spr->color;
    if (spr->flipU != 0) {
        s32 t = box[4];
        box[4] = box[6];
        box[6] = t;
    }
    uv = spr->uvSlots;
    if (uv != NULL) {
        uv += bg->uvSlot;
    }
    end = append_sprite_geometry(end, box, uv);
    /* Close the packet with its size and move the cursor on. */
    write_dma_tag((u32 *)tag, (u32)((u8 *)end - (u8 *)body) >> 4);
    bg->cursor = end;
    bg->frame++;
}
#endif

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
