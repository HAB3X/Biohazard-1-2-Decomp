#include "common.h"
#include "thing.h"
#include "object.h"

extern u8 *D_0070E2A4[];
extern u8 D_24A388[2];
extern u8 D_24A38C[2];
extern u8 D_24A414[2];
extern u8 D_24A418[2];
extern u8 D_24A618[2];
extern u8 D_24A61C[2];
void func_006DFF00(Thing *t);
void func_006FA8A0(Thing *t);
void func_00711910(Thing *t);

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit. */
void func_006DFF00(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    i = 0;
    do {
        mark = 0x37;
        if (i == t->unk12) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = *(s16 *)((u8 *)t + i * 2 + 0x14);
        if (v < 10) {
            base = (u16)(D_24A388[0] << 8) | D_24A388[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A38C[0] << 8) | D_24A38C[1];
            g = base + (u8)(v - 10);
        }
        e[0xA] = (u16)g >> 8; /* match: the original masks the 16-bit sum again for each store */
        e[0xB] = (u16)g;
        i++;
    } while (i < 4);
}

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit. */
void func_006FA8A0(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    i = 0;
    do {
        mark = 0x37;
        if (i == t->unk12) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = *(s16 *)((u8 *)t + i * 2 + 0x14);
        if (v < 10) {
            base = (u16)(D_24A414[0] << 8) | D_24A414[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A418[0] << 8) | D_24A418[1];
            g = base + (u8)(v - 10);
        }
        e[0xA] = (u16)g >> 8; /* match: the original masks the 16-bit sum again for each store */
        e[0xB] = (u16)g;
        i++;
    } while (i < 4);
}

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit. */
void func_00711910(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    i = 0;
    do {
        mark = 0x37;
        if (i == t->unk12) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = *(s16 *)((u8 *)t + i * 2 + 0x14);
        if (v < 10) {
            base = (u16)(D_24A618[0] << 8) | D_24A618[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A61C[0] << 8) | D_24A61C[1];
            g = base + (u8)(v - 10);
        }
        e[0xA] = (u16)g >> 8; /* match: the original masks the 16-bit sum again for each store */
        e[0xB] = (u16)g;
        i++;
    } while (i < 4);
}
