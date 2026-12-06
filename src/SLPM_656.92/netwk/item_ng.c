/* NETWK.BIN, File 2: whether an entry of a list is one that may not be chosen. */
#include "common.h"
#include "mh1/types.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    union {
        u16 both;
        struct {
            u8 unk2;
            u8 unk3;
        } b;
    } u;                            /* 0x2 */
} F2NgEntry;

extern u8 *D_0023C050;

s32 palette_ng_sub2(u8, s32, s32);
s32 sk_yn_check(void);
s32 func_005556C0(F2NgEntry *);
s32 func_005558D0(F2NgEntry *);

/* 1 when e is empty or refused: kind 1 by palette_ng_sub2, then by sk_yn_check's answer, else by D_0023C050's
   byte 0x21. */
s32 func_005557B0(F2NgEntry *e) {
    s32 r = 0;

    if (e->u.both == 0) {
        r = 1;
    } else if (e->u.b.unk2 == 1) {
        if (palette_ng_sub2(e->u.b.unk3, 0, 0) != 0) {
            r = 1;
        }
    } else if (sk_yn_check() == 1) {
        if (e->u.b.unk2 == 2 && e->u.b.unk3 == 1) {
            r = 1;
        } else if (func_005556C0(e) != 0) {
            r = 1;
        }
    } else {
        switch (D_0023C050[0x21]) {
        case 15:
            if (func_005558D0(e) != 0) {
                r = 1;
            }
            break;
        case 1:
        case 5:
        case 2:
            if (e->unk0 == 0xE3) {
                r = 1;
            }
            break;
        }
    }
    return r;
}
