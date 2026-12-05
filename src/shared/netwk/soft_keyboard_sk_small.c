/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, soft keyboard (sk)). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

extern s8 D_0064AFCB[];

void Obj_FreeUnkept(void) {
    D_0064AFCB[0] = 0;
}

extern u8 *D_0023C050;

/* Whether character c may take a mark in the keyboard's first two character sets. */
s32 func_00555EB0(u8 *c) {
    s32 r = 0;
    u8 mode = D_0023C050[0x22];

    if (mode == 0 || mode == 1) {
        switch (*c) {
        case 0x98:
        case 0x99:
        case 0xA8:
        case 0xB5:
        case 0xB6:
        case 0xB7:
        case 0xB8:
        case 0xB9:
        case 0xE0:
        case 0xE1:
        case 0xF3:
            r = 1;
            break;
        }
    }
    return r;
}
