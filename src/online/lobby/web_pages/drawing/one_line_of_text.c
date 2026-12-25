/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > one_line_of_text.c */
/* NETWK.BIN: two drawing helpers of the lobby's web browser: one line of text (dialog boxes and the status bar use it),
   and a rectangle filled with part of a picture (the browser draws its pictures with it).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/types_4.h"
#include "common.h"
#include "libc/string_3.h"
#include "system.h"
#include "ps2mem.h"
#include "capcom/sprite.h"
#include "engine_memory_decls.h"
#include "engine_drawing_decls.h"
#include "one_line_of_text_decls.h"

/* Draws one line of text at (x, y) on the 640 by 448 screen, every frame its box or bar is up (dialog boxes, the status
   bar). size is the letters' height in dots. The colour comes as 0xAARRGGBB; its red, green and blue are halved to the
   GS's scale (the drawing chip's, where 0x80 is full brightness) and its alpha set to 0x80. Nothing is drawn for an
   empty text, for the empty string D_005F35B8, or for a line off the screen. The first and third values are not used.
   Name: worked out from what it does.

   @bug: every '%' of the text is turned into a space so the text cannot act as a print format, but in the caller's own
   string, not a copy: the status bar passes the page's address, so an address with a '%' is changed in the browser's
   memory.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Page_DrawTextLine(u8 unused, u32 color, u8 bold, u8 size, f32 x, f32 y, char *text) {
    char *p;
    s32 r, g, b;

    if (*(u8 *)text == 0 || text == D_005F35B8) {
        return;
    }
    /* The font: half-width letters at size by size dots. */
    Font_DoNothing();
    Font_SetHalfType(1);
    set_font_glyph_sizes((u8)size, (u8)size);
    set_second_font_clut(0);
    /* Halve red, green and blue and put them in the GS's order (red lowest), alpha 0x80. */
    g = (u8)((color & 0xFF00) >> 8);
    b = color & 0xFF;
    r = (u8)((color & 0xFF0000) >> 16);
    color = (u8)(r >> 1) | (((u8)(g >> 1) << 8) | (((u8)(b >> 1) << 16) | 0x80000000));
    set_second_font_color(color);
    /* Only a line on the screen: spaces for the '%' signs (see the @bug), then draw. */
    if (y + size > 0.0f && y < 448.0f) {
        set_active_font_cursor_xy_second_entry((s16)x, (s16)y);
        for (;;) {
            p = strchr(text, '%');
            if (p == NULL) {
                break;
            }
            *p = ' ';
        }
        strlen(text);     /* the original calls strlen and drops the result */
        draw_formatted_default_font_text(text);
        Font_EndText();
    }
}

/* Draws part of the current picture (from texel u0, v0 to u1, v1; a texel is one pixel of the picture) into the screen
   rectangle at x, y of size w, h, behind everything else (at zMax, the farthest depth); Prim_DrawSprite calls it for
   the browser's pictures. x and w are scaled from 640 to the screen's real width. Always returns 1; nothing is drawn
   while drawing is off.
   Name: from Monster Hunter 2's decomp.

   How the games differ: File 2 stops one texel before u1 here; File 1's caller does that itself, for v1 too.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Prim_Sprite(Sprite *s) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;
    u64 z;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
#ifdef VERSION_F2
    s->u1--;
#endif
    /* The GS counts positions in sixteenths of a dot from a corner 4,096 dots away: centre the screen in that space,
       and scale x and w to its width. */
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    sx = flPs2State.width / 640.0f;
    x = 16.0f * (s->x * sx);
    y = s->y * 16;
    w = 16.0f * (s->w * sx);
    h = s->h * 16;
    /* In frame mode each picture holds half the lines, so y and h are halved. */
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    x += ox;
    y += oy;
    /* Build the drawing command (a packet) in the scratchpad (fast memory at 0x70000000): the colour at the GS's half
       brightness, then each corner's texel and position, then queue it. */
    flPS2_Mem_move16_16A((u128 *)gPrimSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_color_to_half_intensity(s->color, 0);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16) | ((s64)(s->v0 * 16) << 16);
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000038) = z | ((s64)x | ((s64)y << 16));
    *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16) | ((s64)(s->v1 * 16) << 16);
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000048) = z | ((s64)(x + w) | ((s64)(y + h) << 16));
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}
