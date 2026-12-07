#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 *D_0074BF30[];
extern s16 D_00740E90[];
extern s16 D_0074C710[];

s16 func_0057CE40(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult) {
    f32 f;
    f32 dist;
    s16 band;
    s32 v;
    s16 d;
    s16 r;
    u8 *tbl;
    s16 *e;
    s16 t;

    if (rec[0x13] >= 0xC8) {
        *out = rec[0x11];
        return (f32)*(s16 *)(rec + 2) * FIELD(b, f32, 0xBDC);
    }
    if (rec[0x13] > 0x8F) {
        *out = 0;
        return 0;
    }
    dist = flvecCalcDistance(a->pos, (f32 *)((u8 *)b + 0x38));
    if (dist < 140.0f) {
        band = 0;
    } else if (dist < 600.0f) {
        band = 1;
    } else {
        band = 2;
    }
    tbl = D_0074BF30[a->kind];
    if (tbl != NULL) {
        e = (s16 *)(tbl + (band + rec[0x13] * 3) * 4);
        v = e[0];
        *out = e[1];
    } else {
        *out = 0;
        v = 0x64;
    }
    t = D_00740E90[rec[0x13]];
    d = t * (s16)v / 100;
    f = (f32)d * FIELD(b, f32, 0xBDC);
    f = f * mult;
    f = f < -32767.0f ? -32767.0f : (f > 32767.0f ? 32767.0f : f);
    r = f;
    if (!(mult <= 1.0f)) {
        if (*out < 2) {
            (*out)++;
        }
    }
    if (FIELD(a, s16, 0xC52) < D_0074C710[rec[0x13]]) {
        (*(s16 *)((s32)a + 0xC52)) = D_0074C710[rec[0x13]];
    }
    return r;
}
