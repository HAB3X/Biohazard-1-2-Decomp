/* BOTH GAMES | game > not sorted yet > bounce_heading_off_wall.c */
/* Turning an enemy that lands against a wall.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "g_mutant_actions.h"
#include "bounce_heading_off_wall_decls.h"

/* Bounces a character's heading off a wall, like a ball off a cushion. vec is the wall's facing direction (the
   direction pointing straight out of the wall); from it and "up" the code works out the line the wall runs along on
   the floor, and reflects the character's forward direction across that line to give its new heading. Does nothing
   when vec points straight up (a floor, not a wall). Angles are 0x10000 a full turn. The drop and jump steps of the
   giant spider, the licker and the giant bee call it when they land against a wall (GiantSpider_Drop,
   Licker_FallFromSurfaceStep, GiantBee_FallFromCeilingStep and others). Name: worked out from what it does. Games: Both
   games. Versions: Japanese.
   Games: Both games.
   Versions: Japanese. */
void Char_BounceHeadingOffWall(Actor *t, f32 *vec) {
    Vec3 fwd = D_006D6210;
    f32 spare[3] = {0};
    Vec3 up = D_006D6220;
    f32 m[16];
    f32 side[3];
    f32 out[3];
    /* Code note: kept this way to rebuild the original exactly: one declaration a line, in this order, makes the
       compiler keep each number in the same working place as the original. */
    f32 a;
    f32 c;
    f32 d;
    f32 n;
    f32 k;
    f32 fx;
    f32 aa;
    f32 cc;
    f32 fz;
    f32 ac;

    Mtx_SetAngles(0, t->rot[1], 0, (Mat44 *)m);
    flvecApplyMat33_2(&fwd.x, m);
    flvecOuterProduct(side, &up.x, vec);
    if (side[0] == 0.0f && side[1] == 0.0f && side[2] == 0.0f) {
        return;
    }
    flvecNormalize(side);
    out[1] = 0.0f;
    a = side[0];
    c = side[2];
    fz = fwd.z;
    fx = fwd.x;
    cc = c * c;
    ac = a * c;
    aa = a * a;
    n = aa + cc;
    k = ac * -2.0f;
    d = aa - cc;
    out[0] = (k * fz - d * fx) / n;
    out[2] = (k * fx + d * fz) / n;
    t->rot[1] = Geom_HeadingTo(out, spare);
}
