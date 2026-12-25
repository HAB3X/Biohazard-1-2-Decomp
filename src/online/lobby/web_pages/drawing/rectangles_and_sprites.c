/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > drawing > rectangles_and_sprites.c */
/* NETWK.BIN: fills a rectangle, or draws a part of a picture in it.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ar.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lobby_f.h"
#include "browser_calls.h"
#include "netwk_ver.h"
#include "capcom/sprite.h"
#include "collection_f2.h"
#include "engine_drawing_decls.h"
#include "rectangles_and_sprites_decls.h"

typedef struct BSQUAD {
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 color;
} BSQUAD;

typedef struct BSSPRITE {
    s16 x;              /* 0x00: the top left corner on the screen, in pixels */
    s16 y;
    s16 x2;             /* in fact the width and height, in pixels: Prim_Sprite reads these two as a size */
    s16 y2;
    s32 color;          /* 0x08 */
    s16 u0;             /* 0x0C: the corners in the texture */
    s16 v0;
    s16 u1;
    s16 v1;
    u8 unk14[0xC];
} BSSPRITE;

/* Prim_DrawRect: fills a rectangle on the lobby's web page with one colour (a table cell's background, a rule). In:
   x0, y0 and x1, y1, two opposite corners in screen pixels; color, the colour. The page's box and line drawers in
   shapes.c (Draw_RectClipped, Page_DrawFrame and others) call it every frame they draw.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x005E5E20 (Monster Hunter's BsDrawRectangle; Outbreak has the code but not that function)
void Prim_DrawRect(f32 x0, f32 y0, f32 x1, f32 y1, u32 color) {
    BSQUAD q;
    /* Lighting off, so the box shows its colour as given (lighting would shade it), then fill the box. */
    BsSetRenderState(RS_LIGHTING, 0);
    q.x = (s16)x0;
    q.y = (s16)y0;
    q.x2 = (s16)x1;
    q.y2 = (s16)y1;
    q.color = color;
    Sprite2D_DrawRectScreen(&q);
}

/* Prim_DrawSprite: draws a picture, or a part of one, on the lobby's web page. In: color, a tint; tex, the picture;
   x0, y0, where its top left corner goes on the screen, and x1, y1, its width and height, all in pixels (callers pass
   a place and a size, as DlgBox_Draw's 336, 362, 224, 32); u0, v0 to u1, v1, which part of the picture, in the
   picture's own pixels. Before drawing it makes see-through parts mix with what is behind, keeps the pixels sharp
   when the picture is stretched, stops the picture hiding things drawn after it, and makes sure the picture is loaded
   into the graphics chip's memory. The page's pictures, the marks and the dialog boxes are all drawn through it,
   every frame they show.
   Name: from Monster Hunter 2's decomp.

   How the games differ: File 1 stops one pixel short of u1 and v1; File 2 passes them as given (its Prim_Sprite cuts
   u1 itself).

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void Prim_DrawSprite(s32 color, s32 tex, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s16 u1, s16 v1) {
    BSSPRITE s;

    set_blend_mode(4, 5);
    Render_ApplyState(RS_TEX_FILTER, RF_TEX_NEAREST);
    Render_ApplyState(RS_ZWRITE, 0);
    flReloadTexture(1, &tex);
    Render_ApplyState(RS_TEXTURE, tex);
    s.color = color;
    s.x = x0;
    s.y = y0;
    s.x2 = x1;
    s.y2 = y1;
    s.u1 = BY_GAME(u1 - 1, u1);
    s.v1 = BY_GAME(v1 - 1, v1);
    s.u0 = u0;
    s.v0 = v0;
    Prim_Sprite((Sprite *)&s);
}
