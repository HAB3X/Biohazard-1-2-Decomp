/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_dr.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_f.h"
void BsDrawRectangle(f32, f32, f32, f32, u32);
void BsDrawTriangle();
int chopLine(f32 *, f32 *, f32 *, f32 *);
extern BSSYS *bsSys;
extern s16 BsOuterTexWidth[20];
extern s16 BsOuterTexHeight[20];
extern s32 BsOuterTexHdl[20];
extern char lit_615_00665F40[];
void BsDrawSprite(int, int, int, int, int, int, int, int, s16, s16);
void SetFilterMode();
void flfntStackReset();
void flfntSetHalftype();
void flfntSetSize();
void flfntSetPalette();
void flfntLocate();
void flfntPrintf();
void flfntDrawAll();
char *strchr(const char *, int);

void fillRect(f32 x0, f32 y0, f32 x1, f32 y1, u32 color);

void fillTrgl(f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2);

void drawHLine(int color, f32 x0, f32 y0, f32 x1, f32 y1);

void drawVLine(int color, f32 x0, f32 y0, f32 x1, f32 y1);

void drawRect(int color, f32 x0, f32 y0, f32 x1, f32 y1);

void drawString(int pal, int a1, int a2, f32 x, f32 y, int size, u8 *s);

void drawOuterImage(u16 idx, f32 x, f32 y, f32 w, f32 h);

int atoi();
void load_file_mdl();
int afs_file_length();
void http_test_18(u8 *p);

typedef struct BSQUAD { s16 x, y, x2, y2; s32 color; } BSQUAD;
void BsSetRenderState();
void net_flps0004();


/* filled rectangle through the GS packet helper (coordinates are truncated to s16) */
// src: MH1 0x005E5E20
void BsDrawRectangle(f32 x0, f32 y0, f32 x1, f32 y1, u32 color) {
    BSQUAD q;
    BsSetRenderState(1, 0);
    q.x = (s16)x0;
    q.y = (s16)y0;
    q.x2 = (s16)x1;
    q.y2 = (s16)y1;
    q.color = color;
    net_flps0004(&q);
}

typedef struct BSSPR { s16 x, y, w, h; s32 color; s16 u0, v0, u1, v1; } BSSPR;
void nb_flps0009();
void net_flps0008();
void flSetRenderState();

void BsDrawSprite(int color, int tex, int x, int y, int w, int h, int u0, int v0, s16 u1, s16 v1);
