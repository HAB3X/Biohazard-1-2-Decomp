#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "gamedecl.h"

typedef struct {
    s16 v[4];
} MotRef;
typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;
extern WeaponMot D_006E5944[];
extern MotRef D_006F2780[];
extern u16 D_006F26D0[];
extern u16 *D_006F1980[];
extern u16 D_006F2250[][4];
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id);

MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id) {
    u16 n;
    u8 cond = o->unkB9B;
    u16 *tbl;
    u16 x;

    if (o->unkBA0 & 0x8) {
        cond = 3;
    }
    if (o->unkBA0 & 0x40) {
        cond = 0;
    }
    x = id;
    n = x & 0xFFF;
    switch ((u16)((x & 0xF000) >> 12)) {
    default:
        return D_006F2780;
    case 1:
        return &D_006F2780[D_006F26D0[n]];
    case 2:
        if ((u16)o->unkCA8 != 0) {
            tbl = D_006F1980[D_006E5944[(u16)o->unkCA8].heavy];
        } else {
            tbl = D_006F1980[0];
        }
        return &D_006F2780[tbl[n * 4 + cond]];
    case 3:
        return &D_006F2780[D_006F2250[n][cond]];
    }
}
