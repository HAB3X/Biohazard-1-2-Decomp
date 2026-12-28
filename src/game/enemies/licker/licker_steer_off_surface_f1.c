/* FILE 1 ONLY | game > enemies > licker > licker_steer_off_surface_f1.c */
/* How File 1's licker squares up to an edge before it steps onto the next surface. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "licker_leap.h"
#include "surface_walker.h"
#include "licker_steer_off_surface_f1_decls.h"


/* Turns the licker square to the edge it is about to cross, by at most its turn speed, so that it steps straight onto
   the next surface. It looks ahead along its movement, 202 units times its size. Returns 1 when it had to turn, else 0:
   - on a wall, with the floor or the ceiling ahead: it turns straight down, or straight up;
   - with a climbable wall ahead: it turns straight at the wall;
   - past an outside corner, where a second look back along a line 20 units behind its surface meets the next wall: it
     turns the way that wall faces.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Licker_SteerOffSurface(Thing *t) {
    SurfaceWalker *w = (SurfaceWalker *)t;
    s32 kind;
    Vec3 to;
    Vec3 hit;
    Vec3 normal;
    Vec3 sideFrom;
    Vec3 sideTo;
    f32 speed;
    f32 reach;
    f32 side = STEER_SIDE; /* match: in a local, as the original multiplies by it second; written in
                            place 4 instructions have their operands the other way round */
    s8 turn = 0;

    speed = flvecCalcLength(t->vel);
    if (speed <= 0.0f) {
        return 0;
    }
    reach = 2.0f * (STEER_LOOK_AHEAD * t->scale[2]);
    Vec3_Scale(&to.x, t->vel, reach / speed);
    Vec3_Add(&to.x, &to.x, t->pos);

    sideFrom.x = t->pos[0] - w->normal[0] * side;
    sideFrom.y = t->pos[1];
    sideFrom.z = t->pos[2] - w->normal[2] * side;
    sideTo.x = to.x - w->normal[0] * side;
    sideTo.y = to.y;
    sideTo.z = to.z - w->normal[2] * side;
    if (t->posture == SURFACE_WALL && to.y < w->floorY) {
        to = *(Vec3 *)t->pos;
        to.y -= reach;
        turn = 1;
    } else if (t->posture == SURFACE_WALL && !(to.y <= w->ceiling)) {
        to = *(Vec3 *)t->pos;
        to.y += reach;
        turn = 1;
    } else if (Grid_ShortenSegment(t->pos, &to.x, &hit.x, &normal.x, -1, 0, &kind) && (kind & 1) &&
               (kind & SURFACE_CLIMBABLE)) {
        Vec3_Scale(&to.x, &normal.x, -reach);
        Vec3_Add(&to.x, &to.x, t->pos);
        turn = 1;
    } else if (Grid_ShortenSegment(&sideTo.x, &sideFrom.x, &hit.x, &normal.x, -1, 0, &kind) && (kind & 1) &&
               (kind & SURFACE_CLIMBABLE)) {
        Vec3_Scale(&to.x, &normal.x, reach);
        Vec3_Add(&to.x, &to.x, t->pos);
        turn = 1;
    }
    if (turn) {
        t->rot[1] += S16_ClampAbs(Licker_GetHeadingToPoint(t, &to.x) - t->rot[1], t->turnSpeed);
    }
    return turn;
}
