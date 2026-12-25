// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US ONLY | online > lobby > menus > select_pictures_f1.c */
/* NETWK.BIN, File 1: the lobby's copy of the select screen's picture drawing (title.c's draw_select_pictures), built
   with the select screen's compiler (3.0b38 at -O3), not the rest of the overlay's.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "common.h"
#include "capcom/render_state.h"
#include "demoui.h"
#include "netwk_char_select.h"
#include "sprite2d.h"
#include "menus_title_screen_decls.h"
#include "engine_drawing_decls.h"
#include "title_decls.h"
#include "online_lobby_menus_decls.h"

/* Draws n of the online character select screen's pictures (e, one after another). Runs every frame on the online
   character select (CharSelect_Draw); the player sees the characters' portraits, frames and buttons.
   Each shown picture is drawn with its kind's mix (how its colours combine with what is behind it), mirrored left to
   right or upside down when its flip marks say so, or as a plain coloured box when it has no image. A "texture" is
   a picture held in the graphics chip's memory, ready to draw. Kinds 2 to 4 are drawn at a depth (so nearer things
   cover them) and smoothed: the image is softened when stretched instead of showing blocky dots.
   The same code as the select screen's draw_select_pictures (title.c), for the lobby's own work and its own copy of the
   depth draw (Sprite_DrawScaledAlt). Places are dots of the 640 by 480 screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void NetSelect_DrawPictures(NetSelectWork *s, UiElem *e, s32 n) {
    Sprite2D sp;
    Tri2D tri;
    Rect2D r;
    s32 tex;
    s32 i;

    begin_render_pass_once();
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->visible == 0) {
            continue;
        }
        tex = s->tex[e->page];
        /* The kind: 0 and 1 flat and unsmoothed, with two ways of mixing; 2 a glowing mix (its colour added on top);
           2 to 4 drawn at a depth and smoothed. */
        switch (e->b) {
        case 0:
            flSetRenderState(RS_TEX_FILTER, 0);
            flSetRenderState(RS_ZWRITE, 0);
            set_blend_mode(4, 5);
            break;
        case 1:
            flSetRenderState(RS_TEX_FILTER, 0);
            flSetRenderState(RS_ZWRITE, 0);
            set_blend_mode(4, 1);
            break;
        case 2:
            flSetRenderState(RS_ZWRITE, 1);
            flSetRenderState(RS_TEX_FILTER, 0x10000);
            flSetRenderState(RS_BLEND, 0x12);
            break;
        case 3:
        case 4:
            flSetRenderState(RS_ZWRITE, 1);
            flSetRenderState(RS_TEX_FILTER, 0x10000);
            set_blend_mode(4, 5);
            break;
        }
        /* A picture: put its image in the graphics chip's memory and draw it, unless it is wholly off the screen. */
        if (tex != 0) {
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            sp.color = e->color;
            sp.x = e->bx;
            sp.y = e->by;
            sp.w = e->bw;
            sp.h = e->bh;
            if (sp.x < 0x280 && sp.x + sp.w > 0 && sp.y < 0x1E0 && sp.y + sp.h > 0) {
                /* Mirrored (its left-right flip mark is 1): the image's left and right edges swap. */
                if (e->c == 1) {
                    sp.u1 = e->u0;
                    sp.u0 = sp.u1 + e->u1 - 1;
                    sp.v0 = e->v0;
                    sp.v1 = sp.v0 + e->v1 - 1;
                } else {
                    sp.u0 = e->u0;
                    sp.v0 = e->v0;
                    sp.u1 = sp.u0 + e->u1 - 1;
                    sp.v1 = sp.v0 + e->v1 - 1;
                }
                /* Upright (no upside-down mark): kinds 2 to 4 at their depths (-24, -32, -16), the rest flat. */
                if (e->d == 0) {
                    switch (e->b) {
                    case 2:
                        Sprite_DrawScaledAlt(&sp, -0x18);
                        break;
                    case 3:
                        Sprite_DrawScaledAlt(&sp, -0x20);
                        break;
                    case 4:
                        Sprite_DrawScaledAlt(&sp, -0x10);
                        break;
                    default:
                        Sprite2D_DrawTexRectScreen(&sp);
                        break;
                    }
                } else {
                    /* Upside down: the picture is drawn as two triangles (the graphics chip draws shapes as
                       triangles) with the image's top and bottom swapped. */
                    tri.color = sp.color;
                    tri.x0 = sp.x;
                    tri.y0 = sp.y;
                    tri.u0 = sp.u0;
                    tri.v0 = sp.v1;
                    tri.x1 = sp.x + sp.w;
                    tri.y1 = sp.y;
                    tri.u1 = sp.u1;
                    tri.v1 = sp.v1;
                    tri.x2 = sp.x;
                    tri.y2 = sp.y + sp.h;
                    tri.u2 = sp.u0;
                    tri.v2 = sp.v0;
                    Sprite2D_DrawTexTriScreen(&tri);
                    tri.x0 = sp.x + sp.w;
                    tri.y0 = sp.y + sp.h;
                    tri.u0 = sp.u1;
                    tri.v0 = sp.v0;
                    Sprite2D_DrawTexTriScreen(&tri);
                }
            }
        } else {
            /* No image: a box of the picture's colour. */
            r.x0 = e->bx;
            r.y0 = e->by;
            r.x1 = r.x0 + e->bw;
            r.y1 = r.y0 + e->bh;
            r.color = e->color;
            Sprite2D_DrawRectScreen(&r);
        }
    }
}
