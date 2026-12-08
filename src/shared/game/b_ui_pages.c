/* GAME.BIN: the UI page draw, its render callback removal and the position record table. */

#include "common.h"

/* A record of D_00724030 (8 bytes): its top bit marks it in use, then an id and three halfwords. */
typedef struct {
    u8 flags;
    u8 id;
    s16 a;
    s16 b;
    s16 c;
} PositionRecord;

extern u8 D_00723F95[];
extern u8 D_00723F9E[];
extern u8 D_006FF560[];
extern PositionRecord D_00724030[];

void registered_ui_render_callback_acquire(void);
void unregister_render_callback(void *fn);
s32 count_cbyte_ui_descriptors(u8 *d);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(u8 *d, s32 n, s32 x);
void flSetRenderState(s32 a, s32 b);
void publish_combined_render_mode(s32 a, s32 b);
void func_006B60E0(void);
void func_006B8670(void);
void func_006B66F0(void);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);

/* Removes the interface page's draw callback when it is registered and clears the flag. */
void disable_shared_ui_render_callback_when_registered_flag_one_candidate(void) {
    if (D_00723F95[0] == 1) {
        D_00723F95[0] = 0;
        unregister_render_callback(registered_ui_render_callback_acquire);
    }
}

/* Draws the interface's sprites and solid rectangles from a table and sets the render mode for what follows. */
void func_006B92B0(void) {
    s32 n = count_cbyte_ui_descriptors(D_006FF560);

    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_006FF560, n, -1);
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}

/* Draws the inventory page the screen is on and its border rectangles. */
void func_006B9300(void) {
    switch (D_00723F9E[0]) {
    case 0:
        func_006B60E0();
        break;
    case 1:
        func_006B8670();
        break;
    case 2:
        func_006B66F0();
        break;
    }
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}

/* Removes the first position record with the given id from the list of 64 and shifts the rest up. */
void remove_first_position_record_id(s32 id) {
    PositionRecord *dst;
    PositionRecord *src;
    s32 i;

    for (i = 0, dst = D_00724030; i < 0x40; i++, dst++) {
        if ((dst->flags & 0x80) && dst->id == id) {
            dst->flags &= 0x7F;
            break;
        }
    }
    for (src = dst + 1; i < 0x3F; i++, src++, dst++) {
        *dst = *src;
    }
}
