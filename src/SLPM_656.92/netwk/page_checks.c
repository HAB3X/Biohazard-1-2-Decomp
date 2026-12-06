/* NETWK.BIN, File 2: two checks of the browser pages. */
#include "common.h"
#include "mh1/types.h"

typedef struct {
    u8 unk0[0x38];
    f32 unk38;                      /* 0x38 */
} F2PageObj;

typedef struct {
    u8 unk0[0x4F8A0];
    u16 unk4F8A0;                   /* 0x4F8A0 */
    u8 unk4F8A2[2];
    u16 unk4F8A4;                   /* 0x4F8A4 */
    u8 unk4F8A6[2];
    u8 unk4F8A8;                    /* 0x4F8A8 */
    u8 unk4F8A9[0x5FFC0 - 0x4F8A9];
    F2PageObj *obj[0x40];           /* 0x5FFC0 */
} F2Browser;

typedef struct {
    u8 unk0[8];
    s32 unk8;                       /* 0x8 */
} F2BrowserView;

typedef struct {
    u8 unk0[4];
    u8 unk4;                        /* 0x4 */
    u8 unk5[0xD];
    s16 unk12;                      /* 0x12 */
    u8 unk14[0xC];
    s32 unk20;                      /* 0x20 */
} F2BrowserState;

typedef struct {
    u8 unk0[0x660];
    u8 unk660;                      /* 0x660 */
    u8 unk661;                      /* 0x661 */
} F2Keys;

extern F2Browser *D_0023C08C;
extern F2BrowserView *D_0023C090;
extern F2BrowserState *D_0023C094;
extern F2Keys *D_0023C050;
void func_0058D450(void);

#pragma push
#pragma optimization_level 4

/* Sets D_0023C094's unk12 from the chosen object's unk38 in view, 10 down. */
void func_00567D60(void) {
    D_0023C094->unk12 = 10.0f + (D_0023C08C->obj[D_0023C094->unk20]->unk38 - (f32)D_0023C090->unk8);
    D_0023C094->unk4 = 0;
    D_0023C094->unk20 = 0;
    func_0058D450();
}

#pragma pop

/* -1 while D_0023C050's byte 0x661 holds 0x28 or 0x4F-0x52 or its byte 0x660 0x4F-0x52, while either flag word of
   the browser has one of bits 0 to 3, or while its byte 0x4F8A8 is set; else 1. */
s32 func_0056A1D0(void) {
    F2Keys *k = D_0023C050;
    F2Browser *b;
    u16 f;
    u32 c;

    c = k->unk661;
    if (c == 0x28) {
        return -1;
    }
    if (c == 0x52 || c == 0x4F || c == 0x50 || c == 0x51) {
        return -1;
    }
    c = k->unk660;
    if (c == 0x52 || c == 0x4F || c == 0x50 || c == 0x51) {
        return -1;
    }
    b = D_0023C08C;
    f = b->unk4F8A0;
    if (f & 4 || f & 1 || f & 8 || f & 2) {
        return -1;
    }
    f = b->unk4F8A4;
    if (f & 4 || f & 1 || f & 8 || f & 2) {
        return -1;
    }
    return b->unk4F8A8 != 0 ? -1 : 1;
}
