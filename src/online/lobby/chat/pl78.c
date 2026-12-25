/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > chat > pl78.c */
/* NETWK.BIN: clearing the game's moving things when the player leaves the online part, and reading the labels the game
   stores as inverted text (every bit flipped, so they cannot be read in the file as they are): the map file's labels
   here, the item labels in item_label.c. File 2 also keeps the network screens' scrolling background strip here. Not
   chat code: the file waits for the one-tree move.

   clr_move_work is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the
   mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/pl/pl78.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "system.h"
#include "ps2mem.h"
#include "capcom/sprite.h"
#include "netwk_lobby_screens.h"
#include "engine_memory_decls.h"
#include "engine_drawing_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_starting_up_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "pl78_decls.h"

/* The start of the map file: where its labels start. */
typedef struct {
    u8 unk0[8];
    s32 labels;                     /* from the start of the file */
} MapFileHead;

/* One of the map file's labels (0x58 bytes). */
typedef struct {
    u8 unk0;
    u8 id;                          /* the number Map_FindLabel looks for */
    u8 unk2[6];
    s8 label[0x50];                 /* stored inverted */
} MapLabel;

#define MAP_LABEL_COUNT 127

/* Clears the game's set work (clr_set_work), its per-frame drawing jobs and its shell work (clr_shell_work), then goes
   to the front end (go_to_front_end). File 2 first gives back its picture buffer. Runs when the player leaves the
   account screens or the connection ends (AccountScreens_Leave, ConnEnded_RunSteps).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00154EE0
void clr_move_work(void) {
#ifdef VERSION_F2
    free_image_buffer();
#endif
    clr_set_work();
    clear_frame_callbacks();
    clr_shell_work();
    go_to_front_end();
}

/* Copies text src, stored with every bit flipped, into dst as readable text, ending it with a 0 byte. Runs for the map
   labels (Map_FindLabel) and the item labels (lookup_item_label).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Text_DecodeInverted(s8 *src, s8 *dst) {
    s32 n = strlen((char *)src);
    s32 i;

    for (i = 0; i < n; i++) {
        if (*src == 0) {
            break;
        }
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
}

/* Finds the map file's label with number id among its 127 labels and answers it as readable text (in D_0068C850).
   Answers 0 when the map file is not loaded or has no such label. Runs when a results record names its place
   (copy_record_label_one_line).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 *Map_FindLabel(u16 id) {
    s32 i;
    MapLabel *r;

    i = 0;
    if (D_00306648[0] == 0) {
        return 0;
    }
    r = (MapLabel *)(D_00306648[0] + ((MapFileHead *)D_00306648[0])->labels);
    id &= 0xFF;
    while (r->id != id) {
        i++;
        r++;
        if (i >= MAP_LABEL_COUNT) {
            return 0;
        }
    }
    Text_DecodeInverted(r->label, D_0068C850);
    return D_0068C850;
}

#ifdef VERSION_F2
/* Draws a strip 512 texture pixels wide of the current picture into the rectangle at s's x, y, w and h, starting u
   texture pixels in, so moving u each frame scrolls it: File 1's Prim_Sprite with a moving left edge. The sprite's own
   u0 and u1 are not read. Runs every frame for the network screens' background (CnfWork_DrawBackground). Places sent to
   the graphics chip are in sixteenths of a pixel, on the chip's 4096-wide drawing area with the screen in its middle.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Prim_ScrollSprite(Sprite *s, f32 u) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 right;
    f32 sx;
    u32 c;
    u64 z;

    if (flPs2State.drawOff != 0) {
        return;
    }
    /* Where the screen sits in the chip's 4096-wide area, in sixteenths of a pixel. */
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    /* The layout is 640 wide: scale x to the real screen width. */
    sx = flPs2State.width / 640.0f;
    x = 16.0f * (s->x * sx);
    y = s->y * 16;
    w = 16.0f * (s->w * sx);
    h = s->h * 16;
    /* Drawing one field (half the lines) at a time: halve y and h. */
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    x += ox;
    y += oy;
    /* Build the drawing packet in the scratchpad (fast memory on the processor): its fixed header, then the colour at
       half strength. */
    flPS2_Mem_move16_16A((u128 *)D_005E5750, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_color_to_half_intensity(s->color, 0);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    /* The top-left corner's texture place (u, v0) and screen place, half a pixel in. */
    *(u64 *)PS2_SPR(0x70000030) = (s64)((s32)(16.0f * u) + 8) | ((s64)(s->v0 * 16 + 8) << 16);
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000038) = z | ((s64)x | ((s64)y << 16));
    /* match: the half texel added in its own statement (in one expression 16.0 and v1 swap registers) */
    /* The bottom-right corner: 511 texture pixels on from u, and the screen place. */
    right = 16.0f * (511.0f + u);
    right += 8;
    *(u64 *)PS2_SPR(0x70000040) = (s64)right | ((s64)(s->v1 * 16 + 8) << 16);
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000048) = z | ((s64)(x + w) | ((s64)(y + h) << 16));
    /* Queue the packet to be sent to the graphics chip. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
}
#endif
