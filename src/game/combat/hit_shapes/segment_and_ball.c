// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > combat > hit shapes > segment_and_ball.c */
/* Where a segment meets a ball. */

#include "common.h"
#include "segment_and_ball.h"

/* Finds the point at which a ball of radius `r` around `mid` is met by the segment from `from` to `to`, when they
   are no more than `more` apart. Returns 0 when they are further apart.
   Both games. */
s32 Hit_FindPointOnBall(f32 r, f32 *from, f32 *to, f32 *mid, f32 *out, f32 more) {
    f32 a[3];
    f32 b[3];
    f32 near[3];
    f32 d0;
    f32 d1;
    f32 d;

    PointToPoint(a, mid, from);
    PointToPoint(b, to, from);
    d0 = flvecInnerProduct(a, b);
    PointToPoint(a, mid, to);
    PointToPoint(b, from, to);
    d1 = flvecInnerProduct(a, b);
    if (d0 >= 0.0f && d1 >= 0.0f) {
        find_nearest_point_on_line_3d(from, to, mid, near);
        d = flvecCalcDistance(mid, near);
        if (d > more + r) {
            return 0;
        }
        if (d < r) {
            d = Math_SafeSqrt(r * r - d * d);
            if (flvecCalcDistance(from, near) < d) {
                out[0] = from[0];
                out[1] = from[1];
                out[2] = from[2];
            } else {
                PointToPoint(a, from, near);
                Vec3_AddScaledDirection(a, near, d, out);
            }
        } else {
            PointToPoint(a, near, mid);
            Vec3_AddScaledDirection(a, mid, r, out);
        }
    } else if (d0 < 0.0f) {
        d = flvecCalcDistance(mid, from);
        if (d > more + r) {
            return 0;
        }
        if (d < r) {
            out[0] = from[0];
            out[1] = from[1];
            out[2] = from[2];
        } else {
            PointToPoint(a, from, mid);
            Vec3_AddScaledDirection(a, mid, r, out);
        }
    } else {
        d = flvecCalcDistance(mid, to);
        if (d > more + r) {
            return 0;
        }
        if (d < r) {
            find_nearest_point_on_line_3d(from, to, mid, near);
            d = flvecCalcDistance(mid, near);
            d = Math_SafeSqrt(r * r - d * d);
            PointToPoint(a, from, to);
            Vec3_AddScaledDirection(a, near, d, out);
        } else {
            PointToPoint(a, to, mid);
            Vec3_AddScaledDirection(a, mid, r, out);
        }
    }
    return 1;
}
