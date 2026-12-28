// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > rooms > collision > coll_find_ball_hit.c */
/* A moving ball against the room's walls.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "coll_find_ball_hit.h"

/* Finds the first wall a ball of radius r hits on its way from prev to cur: tries the walls of the grid squares on the
   way, then those of four squares, two by two, round cur (for a small ball the quarter of its square cur is in picks
   which four), then the room objects' own. In: want and skip, which walls count (see Coll_TriangleCounts).
   Out: the point in hit, the way the wall faces in nrm, the kind in flags; returns 1 at the first square with a hit,
   0 when there is none.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Coll_FindBallHit(f32 r, f32 *prev, f32 *cur, f32 *hit, f32 *nrm, u32 want, u32 skip, s32 *flags) {
    s32 *lists[256];
    Vec3 p;
    s32 n;
    s32 cells;
    s32 i;
    s32 j;
    s32 quad;
    s32 found;
    u32 width;

    found = 0;
    n = Coll_Grid0CellsOnSegment(prev, cur, lists);
    /* How many squares across the ball covers: 2 for a ball no wider than a square.
       match: the width is stored inside the test; stored before it, 9 registers differ. */
    if ((width = gCollGrids.g[0].cellWidth) <= gCollGrids.g[0].cellDepth) {
        cells = (s32)(2.0f * r / (f32)width) + 2;
    } else {
        cells = (s32)(2.0f * r / (f32)gCollGrids.g[0].cellDepth) + 2;
    }
    if (cells == 2) {
        quad = Coll_CellQuarter(cur);
    }
    /* D_006DB1C0: for each quarter of a square, which way (in squares, x and z) the four squares to test lie.
       @bug: a ball wider than a square starts the four squares one or more back, but still tests only two by two, so
       it can miss a wall on its far side. */
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = *(Vec3 *)cur;
            if (cells == 2) {
                p.x += (f32)gCollGrids.g[0].cellWidth * D_006DB1C0[quad][0];
                p.z += (f32)gCollGrids.g[0].cellDepth * D_006DB1C0[quad][1];
            } else {
                p.x -= (f32)(cells / 2) * (f32)gCollGrids.g[0].cellWidth;
                p.z -= (f32)(cells / 2) * (f32)gCollGrids.g[0].cellDepth;
            }
            p.x += (f32)(gCollGrids.g[0].cellWidth * i);
            p.z += (f32)(gCollGrids.g[0].cellDepth * j);
            if (Coll_IsOverGrid0(&p.x) == 1) {
                lists[n++] = (s32 *)Coll_GetGrid0Triangles(&p.x);
            }
        }
    }
    lists[n] = gObjectTriList;
    for (i = 0; i < n + 1; i++) {
        if (Coll_NearestTriangleHitWithRadius((CollTri **)lists[i], prev, cur, r, hit, nrm, want, skip, flags)) {
            /* match: the hit ends the loop by its counter. With a return here, 1 instruction fewer; with break, 36
               differ. */
            i = n + 1;
            found++;
        }
    }
    return found;
}
