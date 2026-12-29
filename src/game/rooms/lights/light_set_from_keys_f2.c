// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > lights > light_set_from_keys_f2.c */
/* How File 2 moves a light by its keys. */

#include "common.h"
#include "light_set_from_keys_f2.h"
#include "room_lights.h"

/* Sets a light for this frame: between two keys its place follows a bent way, and its colours, reach and falloff change
   evenly.
   File 2 only. */
void LightKey_Interpolate(s8 n) {
    f32 t;
    f32 span;
    f32 g;
    f32 b;
    LightDef *d;
    RoomLight **row;
    LightKey *k;

    k = D_0035FE60[n][0];
    if (k == NULL) {
        return;
    }
    row = &D_007122A0[n & 0x1F];
    if (*row == NULL) {
        return;
    }
    d = (LightDef *)(*row)->color;
    if (k[1].time == 0xFFFF) {
        *(Vec3 *)d->pos = k->pos;
        Coll_GetFloorSubKind(d->pos, &(*row)->group, 0xFF);
        d->reach = k->reach;
        d->color[0] = ((f32)(u32)(k->colorA[0])) / 255.0f;
        d->color[1] = ((f32)(u32)(k->colorA[1])) / 255.0f;
        d->color[2] = ((f32)(u32)(k->colorA[2])) / 255.0f;
        d->colorB[0] = ((f32)(u32)(k->colorB[0])) / 255.0f;
        d->colorB[1] = ((f32)(u32)(k->colorB[1])) / 255.0f;
        d->colorB[2] = ((f32)(u32)(k->colorB[2])) / 255.0f;
        d->falloff = k->falloff;
        if (k->lit == 0) {
            d->falloff = 0.0f;
        }
    } else {
        span = k[1].time - k->time;
        if (span == 0.0f) {
            t = 1.0f;
        } else {
            t = (f32)(D_3617E8[0] - k->time) / span;
        }
        bezier_point_xyz(t, (f32 *)&k->pos, (f32 *)&k->bend, (f32 *)&k[1].pos, d->pos);
        Coll_GetFloorSubKind(d->pos, &(*row)->group, 0xFF);
        if (D_3137AC[0] != 0) {
            span /= 2.0f;
        }
        if (!(span <= 1.0f)) {
            d->reach += (k[1].reach - k->reach) / span;
            g = (((f32)(u32)(k[1].colorA[1])) - ((f32)(u32)(k->colorA[1]))) / 255.0f / span;
            b = (((f32)(u32)(k[1].colorA[2])) - ((f32)(u32)(k->colorA[2]))) / 255.0f / span;
            d->color[0] += (((f32)(u32)(k[1].colorA[0])) - ((f32)(u32)(k->colorA[0]))) / 255.0f / span;
            d->color[1] += g;
            d->color[2] += b;
            g = (((f32)(u32)(k[1].colorB[1])) - ((f32)(u32)(k->colorB[1]))) / 255.0f / span;
            b = (((f32)(u32)(k[1].colorB[2])) - ((f32)(u32)(k->colorB[2]))) / 255.0f / span;
            d->colorB[0] += (((f32)(u32)(k[1].colorB[0])) - ((f32)(u32)(k->colorB[0]))) / 255.0f / span;
            d->colorB[1] += g;
            d->colorB[2] += b;
            d->falloff += (k[1].falloff - k->falloff) / span;
            if (k->lit == 0) {
                d->falloff = 0.0f;
            }
        }
    }
    if ((*row)->kind == 2) {
        D_0023BF58->group = (*row)->group;
        memcpy(D_0023BF58->color, d, sizeof(LightDef));
    }
}
