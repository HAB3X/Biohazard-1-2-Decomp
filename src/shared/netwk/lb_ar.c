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

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 color;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    u8 unk_0x14[0xC];
} BSSPRITE;
void publish_combined_render_mode_from_two_lookup_tables(s32 a, s32 b);
void func_00195970(s32 state, s32 value);
void tail_alias_texture_palette_residency_list_admission_candidate(s32 stage, s32 *tex);
#ifdef VERSION_F2
#define func_00574550 func_00575600     /* File 2's sprite call keeps its own address name */
#endif
void func_00574550(BSSPRITE *s);

/* Draws a textured rectangle with the texture tex; the second corner's texels end one before u1 and v1. */
#ifdef VERSION_F2
/* File 2 takes the texture's far corner as it is. */
void Prim_DrawSprite(s32 color, s32 tex, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s16 u1, s16 v1) {
    BSSPRITE s;


    publish_combined_render_mode_from_two_lookup_tables(4, 5);
    func_00195970(0x63, 0x10000);
    func_00195970(0x6C, 0);
    tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
    func_00195970(4, tex);
    s.color = color;
    s.x = x;
    s.y = y;
    s.w = w;
    s.h = h;
    s.u1 = u1;
    s.v1 = v1;
    s.u0 = u;
    s.v0 = v;
    func_00574550(&s);
}
#else
void Prim_DrawSprite(s32 color, s32 tex, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 u1, s32 v1) {
    BSSPRITE s;


    publish_combined_render_mode_from_two_lookup_tables(4, 5);
    func_00195970(0x63, 0x10000);
    func_00195970(0x6C, 0);
    tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
    func_00195970(4, tex);
    s.color = color;
    s.x = x;
    s.y = y;
    s.w = w;
    s.h = h;
    s.u1 = (s16)u1 - 1;
    s.v1 = (s16)v1 - 1;
    s.u0 = u;
    s.v0 = v;
    func_00574550(&s);
}
#endif

// src: MH1 0x005D93A0
void BsParseInitialize(void) {
    ParseReq = 0;
    memset(ParseCk_ret, 0, 4);
}
