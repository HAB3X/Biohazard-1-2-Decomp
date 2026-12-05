/* NETWK.BIN: the browser's rectangle drawing and parser set-up.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_ar.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define ParseCk_ret D_0023C084
#define ParseReq D_0023C088
#include "common.h"
#include "mh1/lobby_f.h"
extern u8 ParseCk_ret[4];
extern s8 ParseReq;

void BsSetRenderState();
void net_flps0004();
typedef struct BSQUAD { s16 x, y, x2, y2; s32 color; } BSQUAD;

// src: MH1 0x005B46E0 (the code of BsDrawRectangle)
void Prim_DrawRect(f32 x0, f32 y0, f32 x1, f32 y1, u32 color) {
    BSQUAD q;
    BsSetRenderState(1, 0);
    q.x = (s16)x0;
    q.y = (s16)y0;
    q.x2 = (s16)x1;
    q.y2 = (s16)y1;
    q.color = color;
    net_flps0004(&q);
}

// src: MH1 0x005D93A0
void BsParseInitialize(void) {
    ParseReq = 0;
    memset(ParseCk_ret, 0, 4);
}
