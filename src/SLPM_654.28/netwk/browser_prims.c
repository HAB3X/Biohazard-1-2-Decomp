/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_prims.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Browser_SetRenderState BsSetRenderState
#define Prim_DrawTri BsDrawTriangle

#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/render_state.h"
#include "mh2/text.h"

void Browser_SetRenderState(s32 state, u32 value);


/* Draws a flat triangle in color, untextured. */
// src: MH2 0x00730030
// src: MH1 0x005E5D50
void Prim_DrawTri(u32 color, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2) {
    PrimTri tri;

    Browser_SetRenderState(1, 0);
    tri.color = color;
    tri.x0 = x0;
    tri.y0 = y0;
    tri.x1 = x1;
    tri.y1 = y1;
    tri.x2 = x2;
    tri.y2 = y2;
    Prim_Tri(&tri);
}

void Prim_DrawRect(s32 color, f32 x1, f32 y1, f32 x2, f32 y2);

void Prim_DrawSprite(u32 color, u32 tex, s16 x, s16 y, s16 w, s16 h, s16 u1, s16 v1, s16 u2, s16 v2);
