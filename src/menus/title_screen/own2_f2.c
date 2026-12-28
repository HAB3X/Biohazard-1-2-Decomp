/* FILE 2 ONLY | menus > title screen > own2_f2.c */
/* DEMO.BIN (the program for the title and menus), File 2: the scrolling background behind the menus (the options,
   install, COLLECTION shop and records screens), and two ways the 2D code draws a rectangle on the screen.

   The graphics chip (the GS) takes screen places in sixteenths of a pixel, inside a 4096 x 4096 drawing area with the
   TV picture in its middle; the drawing functions here turn the menus' 640-wide places into that.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "system.h"
#include "ps2mem.h"
#include "sprite2d.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "engine_memory_decls.h"
#include "menus_decls.h"
#include "menus_title_screen_decls.h"
#include "menus_title_screen_types.h"
#include "menus_title_screen_f2_decls.h"
#include "countdown_and_sprites_decls.h"
#include "cnf_work_f2_externs.h"
s32 flReloadTexture(s32 n, s32 *handles);

s32 D_00568710[8] = { 0, 29360768, -1, 0, 29360640, 0, 0, 0 };

/* Draws the scrolling menu background: the picture stored under number 9, as two strips at their scroll offsets, which
   each frame's step moves on and wraps at 512 picture dots. Runs every frame on the COLLECTION's screens and the other
   File 2 menus.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_scrolling_menu_background(void) {
    s32 tex;

    tex = rescache_lookup_current(9);
    if (tex != 0) {
        begin_render_pass_once();
        /* The drawing settings: the usual blending, see-through dots skipped (alpha test 5 with level 0), smooth
           sampling, and nothing noted for depth (so later drawing covers it); then the picture and the blend mode. */
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite_DrawScrollStrip(gMenuBgScrollX, (Sprite2D *)D_00568710);
        Sprite_DrawScrollStrip(gMenuBgScrollY, (Sprite2D *)D_00568710);
    }
}

/* The same as draw_scrolling_menu_background, except while the options menu's work (D_0023BE40) is on page 5 (its
   unk1) at step 2 or 3 (its unk4): then it draws nothing and that page's own picture shows alone. step_options_menu
   puts it on the drawing list, so it runs every frame of the options menu.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_scrolling_menu_background_part(void) {
    s32 tex;

    if (D_0023BE40->unk1 == 5) {
        if (D_0023BE40->unk4 == 2 || D_0023BE40->unk4 == 3) {
            return;
        }
    }
    tex = rescache_lookup_current(9);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite_DrawScrollStrip(gMenuBgScrollX, (Sprite2D *)D_00568710);
        Sprite_DrawScrollStrip(gMenuBgScrollY, (Sprite2D *)D_00568710);
    }
}

u32 D_005688C0[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U,
    0x00005510U, 0x00000000U, 0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#ifdef VERSION_F2_PAL
#define PACKET_WORD(at) *p++
#else
#define PACKET_WORD(at) *(u64 *)PS2_SPR(at)
#endif

/* Draws a rectangle filled with one colour (r->color, at half brightness, as the graphics chip counts colour) at depth
   z (0 is the far end; a negative z wraps to the near end), its x stretched from 640 to the screen's width. Like
   Sprite2D_DrawTexRectAtDepth without a picture. The layout drawers (draw_collection_layout_spritesF2,
   Layout_DrawSpritesOwnTex) call it for their kind-2 boxes, every frame on File 2's menus.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_filled_rectangle(Rect2D *r, s32 z) {
#ifdef VERSION_F2_PAL
    u64 *p;
#endif
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        /* Turn the rectangle's corners into the graphics chip's places: centre the screen in its 4096-wide drawing
           area, stretch x, and halve y when flPs2State.field is 0. The chip counts places in 16ths of a dot, so
           every place is multiplied by 16. */
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x0 = 16.0f * (r->x0 * sx);
        y0 = r->y0 * 16;
        x1 = 16.0f * (r->x1 * sx);
        y1 = r->y1 * 16;
        if (flPs2State.field == 0) {
            y0 >>= 1;
            y1 >>= 1;
        }
        x0 += ox;
        x1 += ox;
        y0 += oy;
        y1 += oy;
        /* Build the drawing order for the chip (a packet: a short list of numbers it reads) in the processor's small
           quick memory: its opening words (D_005688C0), the colour (red, green, blue, see-through) and the two
           corners, then add it to the list the chip draws from. */
        flPS2_Mem_move16_16A((u128 *)D_005688C0, (u128 *)PS2_SPR(0x70000000), 3);
#ifdef VERSION_F2_PAL
        p = (u64 *)PS2_SPR(0x70000028);
#endif
        c = convert_color_to_half_intensity(r->color, 1);
        PACKET_WORD(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        PACKET_WORD(0x70000030) = ((u64)(u32)z << 32) | ((s64)x0 | ((s64)y0 << 16));
        PACKET_WORD(0x70000038) = ((u64)(u32)z << 32) | ((s64)x1 | ((s64)y1 << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

/* Draws a strip 512 texels (dots of the picture) wide from the current picture into the screen box s describes,
   starting u texels in: one of the scrolling menu background's two strips. s's own left and right picture places (u0
   and u1) are not read. NETWK.BIN (the online program) has the same code as Prim_ScrollSprite. Runs twice a frame
   for the scrolling background.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Sprite_DrawScrollStrip(f32 u, Sprite2D *s) {
#ifdef VERSION_F2_PAL
    u64 *p;     /* match: PAL steps through the packet's words */
#endif
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 right;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        /* Turn the rectangle into the chip's places, as in draw_filled_rectangle. */
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x = 16.0f * (s->x * sx);
        y = s->y * 16;
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox;
        y += oy;
        /* Build the drawing order for the chip (as in draw_filled_rectangle): its opening words, the colour, then for
           each corner the picture's place (half a texel in) and the screen's place at the nearest depth. */
        flPS2_Mem_move16_16A((u128 *)D_00568900, (u128 *)PS2_SPR(0x70000000), 3);
#ifdef VERSION_F2_PAL
        p = (u64 *)PS2_SPR(0x70000028);
#endif
        c = convert_color_to_half_intensity(s->color, 0);
#ifdef VERSION_F2_PAL
        p[0] = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        p[1] = (s64)((s32)(16.0f * u) + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((s64)(u32)flPs2State.zMax << 32) | ((s64)x | ((s64)y << 16));
        right = 16.0f * (0x1FF + u);
        right += 8;
        p[1] = (s64)right | ((s64)(s->v1 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((s64)(u32)flPs2State.zMax << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
#else
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)((s32)(16.0f * u) + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((s64)(u32)flPs2State.zMax << 32) | ((s64)x | ((s64)y << 16));
        /* The strip's right edge: 511 texels on from u, plus half a texel. */
        /* Code note: the half texel is added in its own line, as the original does it. */
        right = 16.0f * (511.0f + u);
        right += 8;
        *(u64 *)PS2_SPR(0x70000040) = (s64)right | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((s64)(u32)flPs2State.zMax << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
#endif
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}
