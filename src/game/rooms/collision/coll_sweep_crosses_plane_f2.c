// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > collision > coll_sweep_crosses_plane_f2.c */
/* Whether a way crosses a plane in File 2. */

#include "common.h"
#include "coll_sweep_crosses_plane_f2.h"

/* Whether the way from one point to another goes through a plane, and where. A way that stays on one side does not.
   File 2 only. */
s32 Coll_SweepCrossesPlane(SweptPoint *line, f32 *normal, f32 *on, f32 *hit) {
    SweptPoint ray[2];
    f32 d[3];
    s32 r;
    f32 *w;
    f32 a;
    f32 b;
    f32 c;

    PointToPoint(ray[0].v, line[1].v, line[0].v);
    w = ray[1].v;
    PointToPoint(w, line[0].v, line[1].v);
    r = 0;
    PointToPoint(d, line[0].v, on);
    if (!((a = flvecInnerProduct(d, normal)) < 0.0f)) {
        r |= 1;
    }
    PointToPoint(d, line[1].v, on);
    if (!((b = flvecInnerProduct(d, normal)) < 0.0f)) {
        r |= 2;
    }
    switch (r) {
    case 0:
    case 3:
        r = 0;
        break;
    case 1:
        c = flvecInnerProduct(w, normal);
        if (c == 0.0f || c == 0.0f) {
            Vec3_Scale(d, normal, a);
        } else {
            Vec3_Scale(d, w, a / c);
        }
        PointToPoint(hit, line[0].v, d);
        break;
    case 2:
        c = flvecInnerProduct(ray[0].v, normal);
        if (c == 0.0f || c == 0.0f) {
            Vec3_Scale(d, normal, b);
            break;
        }
        Vec3_Scale(d, ray[0].v, b / c);
        PointToPoint(hit, line[1].v, d);
        break;
    }
    return r;
}
