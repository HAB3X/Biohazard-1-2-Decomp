/* BOTH GAMES | game > enemies > licker > probe_surfaces.c */
/* Licker (type 0): looking for a surface to hold on to (Licker_ProbeSurfaces).

   Games: Both games.
   Versions: Japanese. */

#include "licker.h"
#include "vu0.h"

s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

#ifdef VERSION_F2
extern CardinalPts D_0071D960;
extern CardinalPts D_0071D990;
#else
extern CardinalPts D_006DBCF0;
extern CardinalPts D_006DBD20;
#endif

/* Looks for a wall near the licker to climb, when it turns to a surface (Licker_TurnToSurface calls it). It tests four
   straight lines through the licker, one each way along the room's two flat directions (east-west and north-south,
   x and z): each from 100 game units on one side to 1000 on the other. Of the walls they meet that it may climb, it
   keeps the nearest. It returns how far the licker must turn (0x10000 a full turn) to face it, and when asked writes
   the wall's out direction (normal: the direction straight out of its face) and the point met. The scissortail's wall
   probe is the same code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 Licker_ProbeSurfaces(Thing *t, Vec3 *outNormal, Vec3 *outHit) {
    Vec3 normal;
    Vec3 bestNormal;
    /* The ends of the four lines, around the licker: 1000 game units out each way (toPts) and 100 the other way
       (fromPts). */
#ifdef VERSION_F2
    CardinalPts toPts = D_0071D960;
    CardinalPts fromPts = D_0071D990;
#else
    CardinalPts toPts = D_006DBCF0;
    CardinalPts fromPts = D_006DBD20;
#endif
    f32 hitPts[4][3];
    f32 zeroVec[3] = { 0.0f, 0.0f, 0.0f };
    s32 hitFlags;
    f32 bestDist;
    f32 dist;
    s8 bestIdx;
    s16 yawDiff;
    f32 *bestHit;
    s8 i;

    (void)zeroVec;
    bestDist = (f32)10000; /* nothing found yet: farther than any line reaches (10,000 game units) */
    bestIdx = -1;
    yawDiff = 0;
    for (i = 0; i < 4; i++) {
        Vec3_Add(toPts.p[i], toPts.p[i], t->pos);
        Vec3_Add(fromPts.p[i], fromPts.p[i], t->pos);
        if (Grid_ShortenSegment(
                fromPts.p[i], toPts.p[i], hitPts[i], &normal.x, -1, 0, &hitFlags) != 0 &&
            (hitFlags & 1) && (hitFlags & 0x100000)) { /* marks of the surface met: solid (1), climbable (0x100000) */
            dist = flvecCalcDistance(t->pos, hitPts[i]);
            if (dist < bestDist) {
                bestIdx = i;
                bestDist = dist;
                bestNormal = normal;
            }
        }
    }
    if (bestIdx >= 0) {
        bestHit = hitPts[bestIdx];
        yawDiff = Geom_HeadingTo(t->pos, bestHit) - t->rot[1];
        if (outNormal != NULL) {
            *outNormal = bestNormal;
        }
        if (outHit != NULL) {
            *outHit = *(Vec3 *)bestHit;
        }
    }
    return yawDiff;
}
