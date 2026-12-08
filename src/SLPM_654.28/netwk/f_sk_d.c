// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* NETWK.BIN, File 1: the soft keyboard's palette cursor box (the optimiser setting is the one that reproduces the bytes). */
#define lpSKey D_0023C050
#include "mh1/types.h"
#include "mh1/g_alias.h"
#include "mh1/sk_g.h"
extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
extern u8 palette_set_tbl[];

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 color;
} SkQuad;
typedef struct {
    f32 width;
    s16 y;
    u16 kind;
} SkKey;
extern f32 D_005DF490[][2];
extern s16 D_005DF494[][4];
void emit_scaled_browser_solid_rectangle_packet_with_caller_depth(SkQuad *q, s32 z);

/* Draws the box of the key the palette's cursor is on, unless the cursor is there already. */
void disp_keybase2(s16 y, s32 color, f32 x) {
    SkQuad q;
    u8 *kbd;
    u8 col = palette_set_tbl[SKB(0x1F) * 2];
    u8 row = palette_set_tbl[SKB(0x1F) * 2 + 1];
    SkKey *key;
    s8 idx;
    s32 colBase;

    if (SKS8(0x30) == 1 && SKB(0x26) == 0 && col == SKB(0x24) && row == SKB(0x25)) {
        return;
    }
    kbd = lpSKey;
    colBase = col * 4;
    idx = *(s8 *)(*(u8 **)(*(u8 **)kbd + 8) + (colBase + row));
    key = (SkKey *)(*(u8 **)(*(u8 **)kbd + 4) + idx * 8);
    q.color = color;
    q.x0 = (s32)(x + key->width * *(f32 *)(kbd + 0x14));
    q.x1 = (s32)(x + *(f32 *)(kbd + 0x14) * (key->width + D_005DF490[key->kind][0]));
    q.y0 = y + key->y;
    q.y1 = y + key->y + D_005DF494[key->kind][0];
    emit_scaled_browser_solid_rectangle_packet_with_caller_depth(&q, -0x1C);
}
