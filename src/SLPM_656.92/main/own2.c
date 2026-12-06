/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern s32 *D_00313890[];
extern s32 *D_00313894[];
extern s32 *D_00313898[];
extern s32 D_00324580[];
extern s32 D_0032C580[];
extern s32 D_00334580[];
s32 release_six_motion_store_pairs_and_reset_id_map_candidate();
s32 release_scene_motion_resources_when_special_mode_active_candidate();
s32 func_001B1A60();
s32 release_ten_additional_motion_resource_stores_candidate();
s32 func_001C6C80(s32);
s32 func_001C6CB0(s32);
s32 func_001C7230(s32, s32, s32);

extern s32 D_00292DA8[];        /* bytes in the send buffer */
extern u8 D_00293000[];         /* the sound driver's send buffer (ended by 0xFF) */
extern u8 D_003065CD[];         /* (Options) the language */
extern char **D_0021EC60[];     /* per language */

void func_001B1DF0(void) {
    func_001B1A60();
    release_ten_additional_motion_resource_stores_candidate();
    release_six_motion_store_pairs_and_reset_id_map_candidate();
    release_scene_motion_resources_when_special_mode_active_candidate();
}

void func_001C69D0(void) {
    D_00313890[0] = D_00324580;
    D_00313894[0] = D_0032C580;
    D_00313898[0] = D_00334580;
}

s32 func_001C6DC0(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    if (func_001C7230(base, 0x2030, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    func_001C6C80(base + 0x10);
    func_001C6CB0(base + 0x30);
    return 0;
}

/* Appends the top n (at most 4) bytes of v to the sound driver's send buffer; -1 when it won't fit. */
s32 func_001A7DD0(u32 v, s32 n) {
    s32 sh;

    if (n > 4) {
        return -1;
    }
    if (D_00292DA8[0] + n >= 0x200) {
        return -1;
    }
    for (sh = 24; n > 0; sh -= 8, n--) {
        D_00293000[D_00292DA8[0]] = v >> sh;
        D_00292DA8[0]++;
    }
    D_00293000[D_00292DA8[0]] = 0xFF;
    return 0;
}

/* Sets bit n of a bit array. */
void func_001AFED0(u32 *bits, s32 n) {
    bits[n >> 5] |= 1 << (n & 0x1F);
}

char *func_001C1980(s32 n) {
    return D_0021EC60[D_003065CD[0]][n];
}

extern char *D_0021F0A0[];
void set_active_font_line_and_glyph_advance_size_candidate(s32 a);
void set_active_font_packed_rgba_candidate(u32 color);
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
void func_001B5030(s32 a);
void func_001B43C0(char *s);

/* Draws the list D_0021F0A0 (ends at a NULL) as 20-pixel lines from y = 180 at x = 30. */
void func_001C1F70(void) {
    char **p;
    s32 y;

    set_active_font_line_and_glyph_advance_size_candidate(0x14);
    set_active_font_packed_rgba_candidate(0x80808080);
    func_001B5030(1);
    p = D_0021F0A0;
    y = 0xB4;
    while (*p != NULL) {
        set_active_font_cursor_xy_candidate(0x1E, y);
        func_001B43C0(*p);
        p++;
        y += 0x14;
    }
    func_001B5030(0);
}
