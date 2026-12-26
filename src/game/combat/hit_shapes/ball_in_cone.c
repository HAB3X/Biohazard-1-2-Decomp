// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > combat > hit shapes > ball_in_cone.c */
/* Whether a ball is touched by a cone: an attack that spreads from a point, such as a spray or a swing.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ball_in_cone.h"

/* Finds where a cone touches a ball. In: the ball (radius and center); the cone's tip (from), the way it points (aim),
   how far it reaches (range) and how wide it is there (width). Out: 1 and the point in out when it touches; 0 when
   not, or when a place is missing or a size is not above 0.
   The point: the side of the ball that faces the tip, when the tip is inside the ball or the ball's centre inside the
   cone; else where the cone's edge meets the ball (match: given from the tip on, not from the room's corner, as the
   original has it).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Hit_FindBallInCone(f32 radius, const f32 *center, const f32 *from, f32 *aim, f32 range, f32 width, f32 *out) {
    f32 sine;
    f32 cosine;
    f32 axis[3];
    f32 toBall[3];
    f32 toBallWide[3];  /* the same from a tip moved back, so that the cone is a radius wider */
    f32 back[3];
    f32 across[3];
    s32 hit = 0;
    f32 along;
    f32 cosSq;
    f32 sinSq;
    f32 dist;
    f32 radiusSq;
    f32 distSq;
    f32 side;
    f32 reach;

    if (center == NULL || from == NULL || aim == NULL) {
        return 0;
    }
    if (radius <= 0.0f || range <= 0.0f || width <= 0.0f) {
        return 0;
    }
    flSinCos(&sine, &cosine, flArcTan2(width, range));
    if (sine == 0.0f || cosine == 0.0f) {
        return 0;
    }
    if (flvecCalcDistance(center, from) > radius + range / cosine) {
        return 0;
    }
    *(Vec3 *)axis = *(Vec3 *)aim;
    flvecNormalize(axis);
    Vec3_Sub(toBall, center, from);
    Vec3_Scale(toBallWide, axis, radius / sine);
    Vec3_Add(toBallWide, toBallWide, toBall);
    along = flvecInnerProduct(toBallWide, axis);
    dist = toBallWide[0] * toBallWide[0] + toBallWide[1] * toBallWide[1] + toBallWide[2] * toBallWide[2];
    cosSq = cosine * cosine;
    if (along > 0.0f && along * along >= dist * cosSq) {
        sinSq = sine * sine;
        dist = toBall[0] * toBall[0] + toBall[1] * toBall[1] + toBall[2] * toBall[2];
        along = -flvecInnerProduct(toBall, axis);
        if (along > 0.0f && along * along >= dist * sinSq) {
            hit = dist <= radius * radius;  /* behind the tip: only when the tip is in the ball */
        } else {
            hit = 1;
        }
    }
    if (hit != 0) {
        radiusSq = radius * radius;
        distSq = toBall[0] * toBall[0] + toBall[1] * toBall[1] + toBall[2] * toBall[2];
        if (distSq <= radiusSq) {
            Vec3_Scale(back, toBall, -(radius / Math_SafeSqrt(dist)));
            Vec3_Add(out, center, back);
        } else {
            along = flvecInnerProduct(toBall, axis);
            if (along * along >= distSq * cosSq && along > 0.0f) {
                Vec3_Scale(back, toBall, -(radius / Math_SafeSqrt(dist)));
                Vec3_Add(out, center, back);
            } else {
                side = Math_SafeSqrt(flAbs(distSq - along * along));
                dist = cosine * along + sine * side;
                reach = dist - Math_SafeSqrt(radiusSq + (dist * dist - distSq));
                side = sine / side;
                Vec3_Scale(across, axis, -along);
                Vec3_Add(across, across, toBall);
                out[0] = reach * (cosine * axis[0] + side * across[0]);
                out[1] = reach * (cosine * axis[1] + side * across[1]);
                out[2] = reach * (cosine * axis[2] + side * across[2]);
            }
        }
        return 1;
    }
    return 0;
}
