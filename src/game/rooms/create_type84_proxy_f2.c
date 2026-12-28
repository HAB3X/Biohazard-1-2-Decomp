// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > create_type84_proxy_f2.c */
/* How File 2 sets up the zone of a model that can be hit. */

#include "common.h"
#include "create_type84_proxy_f2.h"

/* Turns the corners of the zone with its model, and works out the lines between them.
   File 2 only. */
ModelZone *create_type84_proxy(ModelZone *a) {
    ZonePoint loc[4];
    RoomMatrix r;
    ZonePoint t;
    ZonePoint v;
    ZonePoint p;
    f32 best;
    u8 i1;
    ModelZone *c;
    u32 i;
    f32 depth;
    u8 i0;

    c = (ModelZone *)Zone_Alloc(0);
    if (c == NULL) {
        return c;
    }
    c->type = 0x84;
    c->unk31 = 1;
    c->unk3D = 0;
    c->unk32 = a->unk32;
    flmatGetTrans(&t, &D_00470090.mats[a->p.w[3]]);
    flmatInvert(&r, &D_00470090.mats[a->p.w[3]]);
    for (i = 0; i < 4; i++) {
        v.x = a->corner[i][0];
        v.y = 0.0f;
        v.z = a->corner[i][1];
        Vec3_Sub((f32 *)&v, (f32 *)&v, (f32 *)&t);
        flvecApplyMat33((f32 *)&p, (f32 *)&v, (f32 *)&r);
        loc[i] = p;
    }
    i1 = 0xFF;
    i0 = i1;
    best = 10000;
    for (i = 0; i < 4; i++) {
        if (i0 != i) {
            f32 d = flAbs(loc[i].z);

            if (!(best <= d)) {
                best = d;
                i0 = i;
            }
        }
    }
    best = 10000;
    for (i = 0; i < 4; i++) {
        if (i0 != i && i1 != i) {
            f32 d = flAbs(loc[i].z);

            if (!(best <= d)) {
                best = d;
                i1 = i;
            }
        }
    }
    depth = 40.0f;
    for (i = 0; i < 4; i++) {
        p = loc[i];
        if (i0 != i && i1 != i) {
            depth = p.z - loc[i0].z;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        p = loc[i];
        if (i0 != i && i1 != i) {
            p.z = -4.0f * depth + loc[i0].z;
        } else {
            p.z = 0.5f * depth + loc[i0].z;
        }
        flvecApplyMat33((f32 *)&v, (f32 *)&p, (f32 *)&D_00470090.mats[a->p.w[3]]);
        Vec3_Add((f32 *)&p, (f32 *)&t, (f32 *)&v);
        c->corner[i][0] = p.x;
        c->corner[i][1] = p.z;
    }
    c->unk20[0] = a->unk20[0];
    c->unk20[1] = a->unk20[1];
    memset(&c->p, 0, sizeof(c->p));
    c->p.owner = a;
    c->on = 1;
    return c;
}
