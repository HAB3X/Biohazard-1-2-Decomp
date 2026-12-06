#include "common.h"
#include "ver.h"
#include "thing.h"
extern u8 *D_00755928[];
extern u8 D_24A3D4[2];

s32 func_006D57E0(Thing *t);
void func_006E6A20(Thing *t);
s32 func_00708D00(Thing *t);

s32 func_006D57E0(Thing *t) {
    u8 cls = FIELD(t, u8, 0xCDA);

    if (cls == 1) {
        return 1;
    }
    if (FIELD(t, u16, 0xBD2) != 0) {
        if (cls == 6) {
            return 1;
        }
        if (cls == 5) {
            return 1;
        }
    } else {
        if (cls == 6) {
            return 1;
        }
        if (cls == 5) {
            return 1;
        }
    }
    return 0;
}

void func_006E6A20(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;

    tbl = D_00755928[0];
    i = 0;
    do {
        mark = 0x37;
        if (i == FIELD(t, s16, 0x12)) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        base = (u16)(D_24A3D4[0] << 8) | D_24A3D4[1];
        g = base + ((u8 *)t + i * 2)[0x14];
        e[0xA] = g >> 8;
        e[0xB] = g;
        i++;
    } while (i < 3);
}

s32 func_00708D00(Thing *t) {
    u8 cls = FIELD(t, u8, 0xCDA);

    if (cls == 1) {
        return 1;
    }
    if (FIELD(t, u16, 0xBD2) != 0) {
        if (cls == 6) {
            return 1;
        }
        if (cls == 5) {
            return 1;
        }
    } else {
        if (cls == 6) {
            return 1;
        }
        if (cls == 5) {
            return 1;
        }
    }
    return 0;
}
