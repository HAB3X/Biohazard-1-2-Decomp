// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > rooms > objects > grid_constrain_move_f1.c */
/* GAME.BIN (File 1 only): Grid_ConstrainMove, which stops a player walking through the room objects (boxes,
   cabinets) that stand on the room's grid.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "vu0.h"
#include "gamedecl.h"
#include "engine_maths_decls.h"
#include "grid_constrain_move_f1.h"

/* PROBE asks what stands at point q on the floor level being walked (Grid_ProbeGridFor: 0 outside the grid on the
   floor's level, 1 a free square, 2 a blocked one, 3 outside the grid over a drop; 2 or more is in the way).
   PROBE_AGAIN moves q and asks again, but only while nothing was in the way yet. */
#define PROBE() hit = Grid_ProbeGridFor(&cell, q, floor)
#define PROBE_AGAIN(move) \
    if (hit < 2) {        \
        move;             \
        PROBE();          \
    }

/* Holds a player's move this frame against the room objects, so the player cannot walk through a box. Runs every
   frame a player moves (player.c), with where it stood (from) and where it would go (to). Out: out, where the move
   really ends.

   Steps:
   1. No room objects placed: the move goes as asked.
   2. Is the player up on an object (more than 50 game units over the grid's floor, on a taken square)? Then its body
      counts as 20 game units round, else 49.5.
   3. A point one body width ahead hits an object: the player stops at the nearest of the object's four sides.
   4. On the floor (not up on an object) and nothing ahead: the move goes as asked.
   5. Up on an object: walk the move from grid line to grid line (squares of 50 game units), at most 4 times. At each
      line, probe the squares just past it; where the way is blocked the player slides along the line instead (so it
      does not walk off the edge or into a taller object).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_ConstrainMove(f32 *to, f32 *from, f32 *out) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the disc's code needs this order of the locals */
    s8 i;
    MoveGridCell cell;
    MoveDir dir;
    f32 p[3];
    f32 q[3];
    f32 e[3];
    MoveDir d0;
    f32 lim[4];
    s8 tries;
    s8 lift;
    s8 side;
    s8 floor;
    s8 k;
    RoomExtraSlot *o;
    f32 dd;
    f32 bx;
    f32 bz;
    f32 r;
    f32 sz;
    f32 sx;
    f32 best;
    f32 dz;
    f32 tx;
    f32 tz;
    f32 x1;
    f32 x0;
    f32 z1;
    f32 z0;
    f32 right;
    f32 back;
    s32 n;
    s8 zfirst;
    s8 hit;
#else
    s8 floor;
    MoveGridCell cell;
    MoveDir dir;
    f32 p[3];
    f32 q[3];
    f32 e[3];
    MoveDir d0;
    f32 lim[4];
    s8 tries;
    s8 lift;
    s8 side;
    s8 i;
    s8 k;
    RoomExtraSlot *o;
    f32 dd;
    f32 bx;
    f32 bz;
    f32 r;
    f32 sz;
    f32 sx;
    f32 best;
    f32 dz;
    f32 tx;
    f32 tz;
    f32 x1;
    f32 x0;
    f32 z1;
    f32 z0;
    f32 right;
    f32 back;
    s32 n;
    s8 zfirst;
    s8 hit;
#endif

    tries = 0;
    lift = 0;
    floor = -1;
    r = 49.5f; /* the body's half-width, in game units */
    /* 1. nothing placed */
    if (gRoomObjectsPlaced == 0) {
        *(MovePoint *)out = *(MovePoint *)to;
        return;
    }
    /* 2. up on an object */
    if (gGridHasFloors != 0 && from[1] - gRoomGrid.y > 50.0f && (s8)Grid_GetCell(&cell, from) == 1) {
        lift = 1;
        r = 20.0f;
    }
    /* the direction of the move, flat (no height); no move at all goes as asked */
    PointToPoint(dir.v, to, from);
    dir.v[1] = 0.0f;
    if (flvecCalcLength(dir.v) == 0.0f) {
        *(MovePoint *)out = *(MovePoint *)to;
        return;
    }
    flvecNormalize(dir.v);
    /* 3. the point one body width ahead */
    e[0] = from[0] + dir.v[0] * r;
    e[1] = from[1];
    e[2] = from[2] + dir.v[2] * r;
    if (Grid_ProbeGrid(&cell, e) >= 2) {
        best = 10000;
        side = -1;
        *(MovePoint *)out = *(MovePoint *)to;
        k = Grid_AtCell(cell.x, cell.z);
        if (k < 0) {
            return;
        }
        /* the object's four sides, moved out by the body width: low z, high z, low x, high x */
        o = &gRoomObjects[k];
        lim[0] = gRoomGrid.z + 50.0f * o->y - (1.0f + r);
        lim[1] = (1.0f + r) + (gRoomGrid.z + 50.0f * (o->y + o->h));
        lim[2] = gRoomGrid.x + 50.0f * o->x - (1.0f + r);
        lim[3] = (1.0f + r) + (gRoomGrid.x + 50.0f * (o->x + o->w));
        /* the side nearest where the player stood */
        for (i = 0; i < 4; i++) {
            if (i < 2) {
                dd = flAbs(lim[i] - from[2]);
            } else {
                dd = flAbs(lim[i] - from[0]);
            }
            if (best > dd) {
                best = dd;
                side = i;
            }
        }
        /* stop on that side: only x or z is held, the other goes as asked */
        if (side < 2) {
            out[2] = lim[side];
        } else if (side < 4) {
            out[0] = lim[side];
        }
        return;
    }
    /* 4. on the floor */
    if (lift == 0) {
        *(MovePoint *)out = *(MovePoint *)to;
        return;
    }
    /* 5. Up on an object. A move that leaves the grid goes as asked, unless the end point is outside the grid over a
       drop (Grid_ProbeGrid's answer 3): then the player stays where it was. */
    right = gRoomGrid.x + 50.0f * gRoomGrid.w;
    back = gRoomGrid.z + 50.0f * gRoomGrid.d;
    if (to[0] + r < gRoomGrid.x || to[0] - r >= right || to[2] + r < gRoomGrid.z || to[2] - r >= back) {
        if (lift && Grid_ProbeGrid(&cell, to) == 3) {
            *(MovePoint *)out = *(MovePoint *)from;
        } else {
            *(MovePoint *)out = *(MovePoint *)to;
        }
        return;
    }
    /* p: where the walk has got to; sx, sz: the body width signed the way the move goes along x and z */
    *(MovePoint *)p = *(MovePoint *)from;
    d0.s = dir.s;
    sx = sz = 0.0f;
    if (dir.v[0] > 0.0f) {
        sx = r;
    }
    if (dir.v[0] < 0.0f) {
        sx = -r;
    }
    if (dir.v[2] > 0.0f) {
        sz = r;
    }
    if (dir.v[2] < 0.0f) {
        sz = -r;
    }
    e[0] = e[2] = q[0] = q[2] = 0.0f;
    q[1] = e[1] = from[1];
    Grid_FindUnder(&floor, from); /* the level of the object the player stands on */
    /* match: (kept this way to rebuild the original exactly) the number is read once here and once again from d0, for
       the sides along z, as the original does. */
    dz = d0.v[2];
    /* each pass: from p to the next grid line along x or z, whichever comes first (tx, tz: how far along the move;
       1000 is none) */
    do {
        bx = bz = 0.0f;
        tx = tz = 1000.0f;
        x1 = p[0] + r;
        x0 = p[0] - r;
        z1 = p[2] + r;
        z0 = p[2] - r;
        if (dir.v[0] > 0.0f) {
            n = (s32)((x1 - gRoomGrid.x) / 50.0f) + 1;
            if (x1 < gRoomGrid.x) {
                n--;
            }
            bx = gRoomGrid.x + 50.0f * n;
            tx = (bx - x1) / dir.v[0];
        } else if (dir.v[0] < 0.0f) {
            n = (s32)((x0 - gRoomGrid.x) / 50.0f);
            if (x0 < gRoomGrid.x) {
                n--;
            }
            bx = gRoomGrid.x + 50.0f * n;
            tx = (bx - x0) / dir.v[0];
        }
        if (dir.v[2] > 0.0f) {
            n = (s32)((z1 - gRoomGrid.z) / 50.0f) + 1;
            if (z1 < gRoomGrid.z) {
                n--;
            }
            bz = gRoomGrid.z + 50.0f * n;
            tz = (bz - z1) / dir.v[2];
        } else if (dir.v[2] < 0.0f) {
            n = (s32)((z0 - gRoomGrid.z) / 50.0f);
            if (z0 < gRoomGrid.z) {
                n--;
            }
            bz = gRoomGrid.z + 50.0f * n;
            tz = (bz - z0) / dir.v[2];
        }
        if (tx >= 0.0f && tz >= 0.0f) {
            if (tx < tz) {
                zfirst = 0;
            } else {
                zfirst = 1;
            }
        } else if (tx < 0.0f) {
            tx = 1000.0f;
            zfirst = 1;
        } else if (tz < 0.0f) {
            zfirst = 0;
            tz = 1000.0f;
        }
        if (tx == 1000.0f && tz == 1000.0f) { /* no grid line ahead */
            break;
        }
        if (!(zfirst & 1)) {
            /* the side along x comes first */
            e[0] = bx - sx;
            e[2] = p[2] + dir.v[2] * ((e[0] - p[0]) / dir.v[0]);
            /* the move ends before the line: it goes as asked */
            if ((dir.v[0] > 0.0f && e[0] >= to[0]) || (dir.v[0] < 0.0f && e[0] <= to[0])) {
                *(MovePoint *)out = *(MovePoint *)to;
                return;
            }
            /* probe five points just past the line (the body's corners and middle) */
            q[0] = bx + d0.v[0];
            q[2] = sz + (e[2] + dz);
            PROBE();
            PROBE_AGAIN(q[2] = e[2] + dz);
            PROBE_AGAIN(q[2] = e[2] + dz - sz);
            PROBE_AGAIN((q[2] = sz + (e[2] + dz), q[0] -= sx));
            PROBE_AGAIN(q[0] -= sx);
            if (hit >= 2) {
                /* blocked: stop at the line and slide along it in z, as far as the way along it is free */
                p[0] = e[0] - d0.v[0];
                q[0] = bx - d0.v[0];
                q[2] = to[2] + sz;
                PROBE();
                PROBE_AGAIN(q[0] -= sx);
                PROBE_AGAIN(q[0] -= sx);
                if (hit >= 2) {
                    if ((dir.v[2] > 0.0f && bz < to[2]) || (dir.v[2] < 0.0f && bz > to[2])) {
                        p[2] = bz;
                    } else {
                        p[2] = e[2];
                    }
                } else {
                    p[2] = to[2];
                }
                break;
            }
            *(MovePoint *)p = *(MovePoint *)to; /* free: on to the end point */
        } else {
            /* the side along z comes first */
            e[2] = bz - sz;
            e[0] = p[0] + dir.v[0] * ((e[2] - p[2]) / dir.v[2]);
            if ((dir.v[2] > 0.0f && e[2] >= to[2]) || (dir.v[2] < 0.0f && e[2] <= to[2])) {
                *(MovePoint *)out = *(MovePoint *)to;
                return;
            }
            /* the same five probes past the line, then the slide along it in x */
            q[2] = bz + d0.v[2];
            q[0] = sx + (e[0] + d0.v[0]);
            PROBE();
            PROBE_AGAIN(q[0] = e[0] + d0.v[0]);
            PROBE_AGAIN(q[0] = e[0] + d0.v[0] - sx);
            PROBE_AGAIN((q[0] = sx + (e[0] + d0.v[0]), q[2] -= sz));
            PROBE_AGAIN(q[2] -= sz);
            if (hit >= 2) {
                p[2] = e[2] - d0.v[2];
                q[2] = bz - d0.v[2];
                q[0] = to[0] + sx;
                PROBE();
                PROBE_AGAIN(q[2] -= sz);
                PROBE_AGAIN(q[2] -= sz);
                if (hit >= 2) {
                    if ((dir.v[0] > 0.0f && bx < to[0]) || (dir.v[0] < 0.0f && bx > to[0])) {
                        p[0] = bx;
                    } else {
                        p[0] = e[0];
                    }
                } else {
                    p[0] = to[0];
                }
                break;
            }
            *(MovePoint *)p = *(MovePoint *)to;
        }
        /* a slide that ends up behind where the player stood: it stays where it was */
        if ((dir.v[0] > 0.0f && p[0] <= from[0]) || (dir.v[0] < 0.0f && p[0] >= from[0])) {
            *(MovePoint *)p = *(MovePoint *)from;
            break;
        }
        if ((dir.v[2] > 0.0f && p[2] <= from[2]) || (dir.v[2] < 0.0f && p[2] >= from[2])) {
            *(MovePoint *)p = *(MovePoint *)from;
            break;
        }
        tries++;
    } while (tries <= 3);
    *(MovePoint *)out = *(MovePoint *)p;
}
