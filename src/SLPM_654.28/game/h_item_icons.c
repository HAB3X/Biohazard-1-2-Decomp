// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* GAME.BIN (File 1 only): the item message window's icon upload loop and the file-local functions above it (the
   screen offset setter, two packet setting stubs and the icon pixel address). All five share one unit in the original;
   the callers keep arguments in t registers across the stub calls only because the stubs are static and defined above. */

#include "common.h"
#include "ver.h"

#ifdef NON_MATCHING /* append_consecutive_item_icon_uploads: 10 words differ (the original reads
                       the y step before y; the loop entry has one more branch); 12 attempts. Needs the stubs and
                       flAdjustScreen moved here as statics. */
extern s32 gSysDispAdjX;
extern s32 gSysDispAdjY;
extern s32 D_00720AB8[];
extern s32 D_00720B04[];
extern s32 D_00720B08[];
extern s32 D_00720B44[];

/* The item message window's state (D_00720AA0). */
typedef struct {
    u8 pad0[0x10];
    s32 stride;         /* 0x10 */
    u8 pad14[0x18 - 0x14];
    u8 *pixels;         /* 0x18 */
    u8 pad1C[0x34 - 0x1C];
    u32 *cursor;        /* 0x34 */
    u8 pad38[0x48 - 0x38];
    s32 count;          /* 0x48 */
    u8 pad4C[0x50 - 0x4C];
    s32 yStep;          /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 y;              /* 0x58 */
} ItemMsg;

extern ItemMsg D_00720AA0;

void *append_item_icon_texture_upload_and_textured_sprite_packet_candidate();

/* Sets the screen position adjustment. */
static void flAdjustScreen(s32 x, s32 y) {
    gSysDispAdjX = x;
    gSysDispAdjY = y;
}

/* Sets the palette choice for item message packets. */
static void set_item_message_packet_palette_selection_candidate(s32 v) {
    D_00720B04[0] = v;
}

/* Sets the colour word for item message packets. */
static void set_item_message_packet_rgba_word_candidate(s32 v) {
    D_00720B08[0] = v;
}

/* Returns the address of row y of a texture's pixels. */
static u8 *address_item_icon_pixels_by_texture_stride(u8 *tex, s32 y) {
    return (u8 *)FIELD(tex, u32, 0x18) + FIELD(tex, s32, 0x10) * y;
}

/* Adds the packets for a run of item icons to the item message, one after the other. */
void append_consecutive_item_icon_uploads(s32 first, s32 palette, s32 count, s32 adjX, s32 adjY, s32 flag) {
    s32 i;
    ItemMsg *m = &D_00720AA0;
    u32 *cur;
    u32 *p;
    u8 *src;

    if (D_00720AB8[0] != 0 && *(u8 *)0x3065D5 == 1) {
        set_item_message_packet_palette_selection_candidate(palette);
        flAdjustScreen(adjX, adjY);
        if (flag == 1) {
            set_item_message_packet_rgba_word_candidate(0x80808080);
            i = 0;
        } else {
            set_item_message_packet_rgba_word_candidate(0x40808080);
            i = 0;
        }
        while (i < count) {
            cur = m->cursor;
            src = address_item_icon_pixels_by_texture_stride((u8 *)m, first);
            p = append_item_icon_texture_upload_and_textured_sprite_packet_candidate(m, cur, src, 0);
            first++;
            i++;
            m->count++;
            m->y = m->yStep + m->y;
            m->cursor = p;
        }
    }
}
#endif
