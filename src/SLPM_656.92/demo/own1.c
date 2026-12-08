/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "collection.h"

extern s32 D_0024B080;
extern u8 D_00312758[];
extern s32 D_0024B084;
extern s32 D_0024B08C;
extern s32 D_00565540[];
extern s32 D_005658CE[];
extern s32 D_00568480[];
extern s32 D_00568AB0[];
extern s32 D_00568AC4[];
s32 f2_func_00549AC0();
s32 flSetRenderState(s32, s32);
s32 admit_texture_palette_residency(s32, s32 *);
s32 emit_textured_sprite_from_desc(s32 *);
s32 stop_stream_channel(s32);
s32 stop_three_stream_channels();
s32 stop_stream_channel_after_backend_noop(s32);
s32 initialize_render_state_if_flag_clear();
s32 publish_combined_render_mode(s32, s32);
s32 set_palette_entry_opaque(s32);
s32 unregister_render_callback(s32 *);
s32 load_font_and_start_text_list(s32);
s32 set_font_line_and_advance_size(s32);
s32 set_active_font_cursor_xy(s32, s32);
s32 set_active_font_draw_order_word78(s32);
s32 set_active_font_palette_index_word(s32);
s32 set_active_font_packed_rgba(s32);
s32 disabled_feature_query_zero(s32);
s32 func_001B9140(s32);
s32 cancel_profile_fade_clear_fullscreen();
s32 func_00349E20();
s32 func_005403B0(s32);
s32 func_00542F70(s32);
extern s32 func_00543C40[];
extern s32 func_005442B0[];
s32 func_00549A70();
void func_0054BDB0();
s32 func_0054D8C0(s32);
s32 func_0054D8F0(s32);
s32 func_0054D910(s32);
extern s32 func_00553420[];
extern s32 func_00554870[];
extern s32 func_00557110[];
extern s32 func_00557DC0[];
s32 func_1B5090(s32);
s32 func_1DAC60();
s32 func_34E0C0();
s32 measure_text_width(s32);
s32 memset(s32, s32, s32);
s32 rescache_lookup_current(s32);

void func_00544250(s32 arg0);
void func_00544650(void *arg0);
void func_00544670(void *arg0);
void func_005447C0(void *arg0);
void func_00549B70(s32 arg0, s32 arg1, s32 arg2);
void func_0054B0A0(void);
void func_0054D970(u32 arg0);
void func_0054F1C0(void *arg0);
void func_0054F1E0(void *arg0);
void func_0054F210(void *arg0);
void func_0054F3D0(void);
void func_0054FAA0(void);
s32 func_005516E0(s32 arg0);
s32 func_00551810(void);
s32 func_00551830(void);
void func_00552B50(void *arg0);
void func_00552B70(void *arg0);
void func_00552B90(void *arg0);
void func_00552BB0(void *arg0);
void func_00552BD0(void *arg0);
void func_00552C60(void *arg0);
void func_00552C80(s32 arg0);
void func_0055ADA0(void *arg0);
void func_0055ADB0(void *arg0);
void func_0055ADC0(u8 *arg0);
void func_0055AF40(void *arg0);
void func_0055BAE0(void);
void func_0055C2F0(void);
void func_0055F720(void);

/* Loads font 6, removes two draw callbacks, ends the profile fade and runs the exit step. */
void func_00544250(s32 arg0) {
    load_font_and_start_text_list(6);
    func_1DAC60();
    unregister_render_callback(func_005442B0);
    unregister_render_callback(func_00543C40);
    cancel_profile_fade_clear_fullscreen();
    func_005403B0(arg0);
}

/* Sets a menu entry's mode to 4 and clears its two counters. */
void func_00544650(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 4;
    *(s32 *)((u8 *)arg0 + 8) = 0;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

/* Sets a menu entry's mode to 5 and clears its two counters. */
void func_00544670(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 5;
    *(s32 *)((u8 *)arg0 + 8) = 0;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

/* Sets a menu entry's mode to 2, its sub-mode to 2 and clears its counter. */
void func_005447C0(void *arg0) {
    *(s32 *)((u8 *)arg0 + 4) = 2;
    *(s32 *)((u8 *)arg0 + 8) = 2;
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
}

/* Sets or clears a flag depending on whether arg2 is 1. */
void func_00549B70(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 1) {
        func_00549A70();
        return;
    }
    f2_func_00549AC0();
}

/* Draws the first line of the collection screen's title text centred at the top. */
void func_0054B0A0(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_v1;

    func_0054BDB0(D_005658CE, D_00565540, 5, -1);
    set_active_font_draw_order_word78(-2);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_font_line_and_advance_size(0x18);
    temp_v0 = measure_text_width(D_00568480[0]) * 0x18;
    var_v1 = temp_v0 >> 1;
    if (temp_v0 < 0) {
        var_v1 = (s32) (temp_v0 + 1) >> 1;
    }
    temp_v0_2 = 0x280 - var_v1;
    var_a0 = temp_v0_2 >> 1;
    if (temp_v0_2 < 0) {
        var_a0 = (s32) (temp_v0_2 + 1) >> 1;
    }
    set_active_font_cursor_xy(var_a0, 0x2A);
    func_1B5090(D_00568480[0]);
}

void func_0054D970(u32 arg0) {
    switch (arg0) {
    case 0:
        func_0054D8C0(2);
        return;
    case 1:
        func_0054D8C0(3);
        return;
    case 2:
        func_0054D8F0(4);
        return;
    case 3:
        func_0054D8F0(1);
        return;
    case 4:
        func_0054D8F0(8);
        return;
    case 5:
        func_0054D910(6);
        return;
    case 6:
        func_0054D910(7);
        return;
    case 7:
        func_0054D910(8);
        return;
    case 8:
        func_0054D910(9);
        return;
    case 9:
        func_0054D910(0xA);
        return;
    case 10:
        func_0054D910(0xB);
        /* fallthrough */
    default:
        return;
    }
}

/* Sets a menu entry's state to 3 and clears its counters. */
void func_0054F1C0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 3;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
}

/* Sets a menu entry's state to 1 and clears its counters. */
void func_0054F1E0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 1;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
    *(s32 *)((u8 *)arg0 + 0x5C) = 0;
}

/* Sets a menu entry's state to 2 and clears its counters. */
void func_0054F210(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 2;
    *(s8 *)((u8 *)arg0 + 2) = 0;
    *(s8 *)((u8 *)arg0 + 3) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
}

/* Draws two sprites of the picture loaded under key 0xB. */
void func_0054F3D0(void) {
    s32 sp1C;

    sp1C = rescache_lookup_current(0xB);
    if (sp1C != 0) {
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &sp1C);
        flSetRenderState(4, sp1C);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(D_00568AB0);
        emit_textured_sprite_from_desc(D_00568AC4);
    }
}

/* Runs a step unless the feature is disabled. */
void func_0054FAA0(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        func_34E0C0();
    }
}

/* Bit `bit` of row `row` of a bit table (0x964 bytes a row). */
s32 func_00551690(s32 row, s32 bit) {
    u32 w = ((u32 *)(D_00312758 + row * 0x964))[bit >> 5];

    return w & (1 << (bit % 32));
}

/* Returns bit n of the second unlock byte. */
s32 func_005516E0(s32 arg0) {
    return *(u8 *)0x311D55 & (1 << arg0);
}

/* Returns bit 0 of the first unlock byte. */
s32 func_00551810(void) {
    return *(u8 *)0x311D53 & 1;
}

/* Returns bit 2 of the first unlock byte. */
s32 func_00551830(void) {
    return *(u8 *)0x311D53 & 4;
}

/* Sets a menu entry's step to 8 and clears its two counters. */
void func_00552B50(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 8;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

/* Sets a menu entry's step to 9 and clears its two counters. */
void func_00552B70(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 9;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

/* Sets a menu entry's step to 10 and clears its two counters. */
void func_00552B90(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xA;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

/* Sets a menu entry's step to 11 and clears its two counters. */
void func_00552BB0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xB;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

/* Sets a menu entry's step to 12 and clears its two counters. */
void func_00552BD0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xC;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

/* Sets a menu entry's step to 15 and clears its two counters. */
void func_00552C60(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xF;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

/* Removes four draw callbacks, runs three system frames, cancels the profile fade and runs the exit step. */
void func_00552C80(s32 arg0) {
    unregister_render_callback(func_00553420);
    unregister_render_callback(func_00554870);
    unregister_render_callback(func_00557110);
    unregister_render_callback(func_00557DC0);
    func_001B9140(3);
    cancel_profile_fade_clear_fullscreen();
    func_00542F70(arg0);
}

/* Clears a menu flag. */
void func_0055ADA0(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x22A2) = 0;
}

/* Sets a menu flag. */
void func_0055ADB0(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x22A2) = 1;
}

/* Clears a halfword in each of 36 records of the work area and one more field. */
void func_0055ADC0(u8 *arg0) {
    s32 var_a2;
    u8 *var_a1;

    var_a1 = arg0 + 0x3DA0;
    var_a2 = 0x39;
    do {
        var_a2 += 1;
        *(s16 *)((u8 *)var_a1 + 2) = 0;
        var_a1 += 0x48;
    } while (var_a2 < 0x5E);
    *(s16 *)((u8 *)arg0 + 0x4B6A) = 0;
}

/* Clears a menu flag. */
void func_0055AF40(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x453A) = 0;
}

/* Clears the palette entry and a 0xAD00-byte work area. */
void func_0055BAE0(void) {
    s32 temp_s0;

    set_palette_entry_opaque(0);
    temp_s0 = *(s32 *)0x31381C;
    memset(temp_s0, 0, 0xAD00);
    D_0024B080 = temp_s0;
}

/* Stops stream channel 0 according to the music state, resets the state and runs a closing step. */
void func_0055C2F0(void) {
    s32 temp_v1;

    temp_v1 = D_0024B084;
    if (temp_v1 == 2) {
        stop_stream_channel(0);
    } else if (temp_v1 != 0) {
        D_0024B084 = 0;
        stop_stream_channel_after_backend_noop(0);
    }
    func_00349E20();
}

/* Clears a counter, stops the three stream channels and loads font 6. */
void func_0055F720(void) {
    D_0024B08C = 0;
    stop_three_stream_channels();
    load_font_and_start_text_list(6);
}

typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[4];
} Box4;
void emit_four_color_screen_rectangle_as_gouraud_triangle_strip(Box4 *b);

/* Draws n boxes (the items' places) shaded with four corner colours. */
void func_00557AF0(MenuText2 *t, s32 unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
    Box4 b;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *p3;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], p0 = &b.c[0], p1 = &b.c[1], p2 = &b.c[2], p3 = &b.c[3];
         i < n; i++, t++) {
        b.r[0] = t->x;
        *y0 = t->y;
        *x1 = b.r[0] + t->w;
        *y1 = *y0 + t->h;
        *p0 = c0;
        *p1 = c1;
        *p2 = c2;
        *p3 = c3;
        emit_four_color_screen_rectangle_as_gouraud_triangle_strip(&b);
    }
}

/* File 2's take on File 1's title menu drawing (demo_menu.c func_0054BFF0): fonts D_0056A160, textures from
   the demo work's list at 0x20, entry 0x3B left out, and bilinear filtering (state 0x63) only for pictures
   drawn at their own width (the id ranges the test names can never all hold). */
typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;

typedef struct {
    s32 tex;            /* 0x0 */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s16 r[4];
    u32 c[1];
} Box2D;

typedef struct {
    u8 unk0[0x20];
    s32 tex[1];         /* 0x20 */
} MenuWork2;

extern MenuFont D_0056A160[];
void net_flps0004(Box2D *b);

void func_0054BFF0(MenuText *t, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            f = &D_0056A160[t->id];
            sp = &s;
            if (t->id == 0x3B) {
                continue;
            }
            tex = ((MenuWork2 *)D_0024B08C)->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            publish_combined_render_mode(4, 5);
            if (t->w != f->w && t->id < 3 && t->id > 5 && t->id < 0x17 && t->id > 0x1D) {
                flSetRenderState(0x63, 0);
            } else {
                flSetRenderState(0x63, 0x10000);
            }
            flSetRenderState(0x6C, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            emit_textured_sprite_from_desc((s32 *)sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
        }
    }
}

void func_0054E4B0(Box2D *b, s32 d);

/* File 2's draw_collection_layout_sprites: n items of 0xE bytes, pictures from font, plain boxes (kind 1) or boxes drawn by
   func_0054E4B0 (kind 2), then bilinear filtering back on. */
void func_0054BDB0(MenuText2 *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        switch (t->kind) {
        case 0:
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex + 0x2600);
            if (tex == 0) {
                break;
            }
            publish_combined_render_mode(4, 5);
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            emit_textured_sprite_from_desc((s32 *)sp);
            break;
        case 1:
            publish_combined_render_mode(4, 5);
            flSetRenderState(0x6C, 0);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
            break;
        case 2:
            publish_combined_render_mode(4, 1);
            flSetRenderState(0x6C, 1);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            func_0054E4B0(&b, -16);
            break;
        }
    }
    flSetRenderState(0x63, 0x10000);
}

/* func_0054BDB0 with the font's texture ids as given (not from 0x2600). */
void func_0054C050(MenuText2 *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        switch (t->kind) {
        case 0:
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex);
            if (tex == 0) {
                break;
            }
            publish_combined_render_mode(4, 5);
            flSetRenderState(0x6C, 0);
            flSetRenderState(0x63, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            emit_textured_sprite_from_desc((s32 *)sp);
            break;
        case 1:
            publish_combined_render_mode(4, 5);
            flSetRenderState(0x6C, 0);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
            break;
        case 2:
            publish_combined_render_mode(4, 1);
            flSetRenderState(0x6C, 1);
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            func_0054E4B0(&b, -16);
            break;
        }
    }
    flSetRenderState(0x63, 0x10000);
}
