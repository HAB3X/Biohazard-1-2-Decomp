// cc: mwcps2-3.0b52-030722 -O3 -sdatathreshold 0 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_icon_uploads.c */
/* GAME.BIN (File 1 only): the item message window's icon upload loop and the file-local functions above it (the
   screen offset setter, two packet setting stubs and the icon pixel address). All five share one unit in the
   original; the callers keep arguments in t registers across the stub calls only because the stubs are static and
   defined above. */

#include "common.h"
#include "ver.h"
#include "menus_inventory_map_and_files_decls.h"

extern ItemMsg gMapScreen;

void *append_item_icon_sprite();

/* flAdjustScreen: Capcom's low-level library, adjust screen.
   Sets the screen position adjustment.
   Both games. */
// src: MH2 0x00186D10
static void flAdjustScreen(s32 x, s32 y) {
    gSysDispAdjX = x;
    gSysDispAdjY = y;
}

/* Sets the palette choice for item message packets.
   Both games. */
static void set_item_icon_palette(s32 v) {
    D_00720B04[0] = v;
}

/* Sets the colour word for item message packets.
   Both games. */
static void set_item_icon_color(s32 v) {
    D_00720B08[0] = v;
}

/* Returns the address of row y of a texture's pixels.
   Both games. */
static u8 *get_item_icon_row(ItemMsg *tex, s32 y) {
    return tex->pixels + tex->stride * y;
}

/* Returns its argument unchanged.
   Both games. */
static inline s32 Identity(s32 v) {
    return v;
}

/* Adds the packets for a run of item icons to the item message, one after the other.
   Both games. */
void append_consecutive_item_icon_uploads(s32 first, s32 palette, s32 count, s32 adjX, s32 adjY, s32 flag) {
    s32 i;
    ItemMsg *m = &gMapScreen;
    u32 *cur;
    u32 *p;
    u8 *src;

    if (gImagePacketBase[0] != 0 && *(u8 *)VER(0x3065D5, 0x3137F5) == 1) {
        set_item_icon_palette(palette);
        flAdjustScreen(adjX, adjY);
        if (flag == 1) {
            set_item_icon_color(0x80808080);
        } else {
            set_item_icon_color(0x40808080);
        }
        for (i = 0; i < count; i++) {
            cur = m->cursor;
            src = get_item_icon_row(m, first);
            p = append_item_icon_sprite(m, cur, src, 0);
            first++;
            m->count++;
            m->y += Identity(m->yStep); /* match: the helper loads the step before y */
            m->cursor = p;
        }
    }
}
