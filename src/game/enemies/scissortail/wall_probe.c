/* BOTH GAMES | game > enemies > scissortail > wall_probe.c */
/* Scissortail (type 36): finding the nearest wall to climb.

   Games: Both games.
   Versions: Japanese. */

#include "scissortail.h"

/* Looks for the nearest wall the scissortail may climb, when it is set up on a wall (Scissortail_Init) or grabs one
   as it appears (Scissortail_SnapToSurfaceAndPlayMotion8). It tests four straight lines through it, one each way along
   the room's two flat directions (east-west and north-south): the ends are D_006DE730 and D_006DE760 (probes.c),
   around its place. Of the walls they meet that it may climb (the surface's marks 1 and 0x100000), it keeps the
   nearest. It returns how far it must turn (0x10000 a full turn; minus one way, plus the other) to face it, and when
   asked writes the wall's out direction (normal) and the point met. The licker's surface probe is the same code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 Scissortail_ProbeNearestWall(Actor *t, Vec3 *outNormal, Vec3 *outHit) {
    Vec3 normal;
    Vec3 bestNormal;
    CardinalPts toPts = D_006DE730;
    CardinalPts fromPts = D_006DE760;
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
            (hitFlags & 1) && (hitFlags & 0x100000)) {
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
