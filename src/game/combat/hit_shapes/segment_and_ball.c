// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > combat > hit shapes > segment_and_ball.c */
/* Where a thick segment, such as the way of a shot or a swing, touches a ball of a target's body. */

#include "common.h"
#include "segment_and_ball.h"

/* Tells whether the segment from `from` to `to`, made `margin` thick all round, touches a ball, and where: returns 1
   and puts the point in `out`, or returns 0. When the segment itself goes into the ball, `out` is where it goes in, or
   its start when that is inside already. When only its thickness touches, `out` is the point of the ball nearest to it.
   Both games. */
s32 Hit_FindPointOnBall(f32 radius, const f32 *from, const f32 *to, const f32 *center, f32 *out, f32 margin) {
    f32 a[3];
    f32 b[3];
    f32 near[3];        /* the point of the segment's line nearest to the centre */
    f32 pastFrom;       /* below 0: the centre lies before the segment */
    f32 pastTo;         /* below 0: the centre lies past its end */
    f32 distance;       /* from the centre; then from `near` to where the line leaves the ball */

    PointToPoint(a, center, from);
    PointToPoint(b, to, from);
    pastFrom = flvecInnerProduct(a, b);
    PointToPoint(a, center, to);
    PointToPoint(b, from, to);
    pastTo = flvecInnerProduct(a, b);
    if (pastFrom >= 0.0f && pastTo >= 0.0f) {
        /* The centre is beside the segment. */
        find_nearest_point_on_line_3d(from, to, center, near);
        distance = flvecCalcDistance(center, near);
        if (distance > margin + radius) {
            return 0;
        }
        if (distance < radius) {
            distance = Math_SafeSqrt(radius * radius - distance * distance);
            if (flvecCalcDistance(from, near) < distance) {
                out[0] = from[0];
                out[1] = from[1];
                out[2] = from[2];
            } else {
                PointToPoint(a, from, near);
                Vec3_AddScaledDirection(a, near, distance, out);
            }
        } else {
            PointToPoint(a, near, center);
            Vec3_AddScaledDirection(a, center, radius, out);
        }
    } else if (pastFrom < 0.0f) {
        /* The centre is before the segment: only its start can touch. */
        distance = flvecCalcDistance(center, from);
        if (distance > margin + radius) {
            return 0;
        }
        if (distance < radius) {
            out[0] = from[0];
            out[1] = from[1];
            out[2] = from[2];
        } else {
            PointToPoint(a, from, center);
            Vec3_AddScaledDirection(a, center, radius, out);
        }
    } else {
        /* The centre is past the segment: only its end can touch. */
        distance = flvecCalcDistance(center, to);
        if (distance > margin + radius) {
            return 0;
        }
        if (distance < radius) {
            find_nearest_point_on_line_3d(from, to, center, near);
            distance = flvecCalcDistance(center, near);
            distance = Math_SafeSqrt(radius * radius - distance * distance);
            PointToPoint(a, from, to);
            Vec3_AddScaledDirection(a, near, distance, out);
        } else {
            PointToPoint(a, to, center);
            Vec3_AddScaledDirection(a, center, radius, out);
        }
    }
    return 1;
}
