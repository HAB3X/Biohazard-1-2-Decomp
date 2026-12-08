#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 color;
} ScreenRect;

void flSetRenderState(s32 a, s32 b);
void publish_combined_render_mode_from_two_lookup_tables(s32 a, s32 b);
void net_flps0004(ScreenRect *r);

/* Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen. */
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void) {
    ScreenRect r;

    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    publish_combined_render_mode_from_two_lookup_tables(4, 5);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x10;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0;
    r.y0 = 0x1B0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x10;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0x270;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    flSetRenderState(0x6C, 1);
}
