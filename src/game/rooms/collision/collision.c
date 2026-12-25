// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > rooms > collision > collision.c */
/* GAME.BIN: what stops characters walking through walls and keeps their feet on the floor.

   A room's solid shape is a set of collision triangles: flat three-cornered pieces, each with a kind (floor, door,
   and so on), flags, three corners and the direction it faces (its "normal": an arrow standing straight out of its
   front). The room is cut into a grid of squares (include/coll_grid.h); each square lists the triangles over it, so
   a test looks only at the few triangles near a point. Grid 0 is for walls, grid 1 for floors.

   Two jobs live here:
   - Floors: Coll_FindFloor and the small functions after it find the floor under a point (its height, the way it
     faces, its kind), so a character stands on it.
   - Walls: a moving character is treated as a ball (a "sweep": where it was, where it wants to go, its radius).
     Coll_SweepSphereContacts tests the ball against the walls near it; Coll_SphereVsTriangle notes each wall it
     touches; Coll_ResolveHits turns all the touches into one push that moves the ball back out, so the character
     slides along the wall instead of going through it.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "coll_grid.h"
#include "ver.h"
#include "vu0.h"
#include "object.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "dog_f1.h"
#include "engine_maths_decls.h"
#include "game_rooms_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "game_rooms_collision_decls.h"
#include "collision_decls.h"

/* A point in the room (x left-right, y up, z front-back), copied as one piece. */
typedef struct {
    f32 x, y, z;
} Vec3f;

/* A moving character as a ball: it wants to go from "from" to "pos"; r is its radius, len how far apart they are. */
typedef struct {
    f32 pos[3];         /* 0x00 */
    f32 from[3];        /* 0x0C */
    f32 r;              /* 0x18 */
    f32 len;            /* 0x1C */
} CollSweep;

/* A point, copied as one piece. */
typedef struct {
    f32 v[3];
} CollVec;

extern u8 D_004747C0[0x10][0x60];   /* the room's door switches (0x60 bytes each, part of D_00470090); byte 1 is 2
                                       when the door is shut, byte 0x14 is 2 when it is fully open */
#ifdef VERSION_F2   /* File 2's names for the lock state and lock group tables */
#define D_00470928 D_00475078
#define D_00472FB0 D_477700
#endif
extern s16 D_00472FB0[][VER(24, 32)]; /* 2-bit lock groups by room and kind; File 2 has wider rows */
extern u16 D_00470928[];

s32 Coll_TriangleCounts(CollTri *t, u32 want, u32 skip, s32 open);
s16 Coll_ResolveHits(CollSweep *s, f32 *push);
s32 probe_rotated_offset_against_grid(u8 *o, f32 *off, u16 ang, f32 *hit, f32 *normal);

s32 Coll_SweepCrossesPlane(CollSweep *s, const f32 *n, const f32 *p, f32 *out);
void func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out);
s32 Coll_SphereVsTriangle(CollSweep *s, CollTri *t, f32 *hit, f32 *n);
s8 Coll_PushOutVector(CollSweep *s, f32 *out, s8 k);

/* Coll_IsOverGrid1: Coll_ stands for collision.
   Whether point p lies over the floor grid (grid 1), seen from above: 1 yes, 0 no (outside the room's floor plan).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Coll_IsOverGrid1(const f32 *p) {
    s32 r;

    if (p[0] < gCollGrids.g[1].originX || p[2] < gCollGrids.g[1].originZ) {
        r = 0;
    } else if (p[0] < gCollGrids.g[1].originX + gCollGrids.g[1].cellWidth * gCollGrids.g[1].ny &&
               p[2] < gCollGrids.g[1].originZ + gCollGrids.g[1].cellDepth * gCollGrids.g[1].nx) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* Coll_GetGrid0Triangles: Coll_ stands for collision.
   The list of wall triangles in the wall grid's square under point p (the list ends with -1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
CollTri **Coll_GetGrid0Triangles(const f32 *p) {
    s32 cz = (p[2] - gCollGrids.g[0].originZ) / gCollGrids.g[0].cellDepth;
    s32 cx = (p[0] - gCollGrids.g[0].originX) / gCollGrids.g[0].cellWidth;

    return (CollTri **)gCollGrids.g[0].cells[cx * gCollGrids.g[0].nx + cz];
}

/* Coll_GetGrid1Triangles: Coll_ stands for collision.
   The list of floor triangles in the floor grid's square under point p (the list ends with -1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
CollTri **Coll_GetGrid1Triangles(const f32 *p) {
    s32 cz = (p[2] - gCollGrids.g[1].originZ) / gCollGrids.g[1].cellDepth;
    s32 cx = (p[0] - gCollGrids.g[1].originX) / gCollGrids.g[1].cellWidth;

    return (CollTri **)gCollGrids.g[1].cells[cx * gCollGrids.g[1].nx + cz];
}

/* Coll_IsPointInTriangle: Coll_ stands for collision.
   Whether point p, lying on the flat of triangle t, is inside the triangle: 1 yes, 0 no.
   How: stand at p and look at the three corners. From inside, the three angles between them add up to a full turn;
   from outside they add up to less.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Coll_IsPointInTriangle(CollTri *t, const f32 *p) {
    f32 a[4];
    f32 b[4];
    f32 c[4];
    f32 d0;
    f32 d1;
    f32 d2;
    u32 sum;

    /* the direction from p to each corner, made one unit long */
    a[0] = t->v[0][0] - p[0];
    a[1] = t->v[0][1] - p[1];
    a[2] = t->v[0][2] - p[2];
    b[0] = t->v[1][0] - p[0];
    b[1] = t->v[1][1] - p[1];
    b[2] = t->v[1][2] - p[2];
    c[0] = t->v[2][0] - p[0];
    c[1] = t->v[2][1] - p[1];
    c[2] = t->v[2][2] - p[2];
    flvecNormalize(a);
    flvecNormalize(b);
    flvecNormalize(c);
    /* the cosine of each angle between two corners (kept within -1 to 1 against rounding) */
    d0 = flvecInnerProduct(a, b);
    if (d0 > 1.0f) {
        d0 = 1.0f;
    }
    if (d0 < -1.0f) {
        d0 = -1.0f;
    }
    d1 = flvecInnerProduct(b, c);
    if (d1 > 1.0f) {
        d1 = 1.0f;
    }
    if (d1 < -1.0f) {
        d1 = -1.0f;
    }
    d2 = flvecInnerProduct(c, a);
    if (d2 > 1.0f) {
        d2 = 1.0f;
    }
    if (d2 < -1.0f) {
        d2 = -1.0f;
    }
    /* the angles, added up in the game's angle units (0x10000 a full turn); 0xFFF0 or more allows for rounding */
    d0 = flArcCos(d0);
    d1 = flArcCos(d1);
    d2 = flArcCos(d2);
    sum = (u16)flConvertRtoS(d0) + (u16)flConvertRtoS(d1) + (u16)flConvertRtoS(d2);
    if (sum >= 0xFFF0) {
        return 1;
    }
    return 0;
}
/* Coll_TriangleCounts: Coll_ stands for collision.
   Whether wall triangle t counts for this test: 1 yes, 0 no.
   In: want and skip each hold kinds (one bit per kind, low half) and flags (high half); open is 1 when a door that
   is opening should still count as solid.
   A triangle counts when its kind is one want asks for, it has one of want's flags, it has none of skip's kinds or
   flags, and its flags are not switched off (gCollGrids.offFlags[0]). A door triangle (kind 1) is solid while its
   door is shut; with open, also while the door is moving.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   Not matching yet: the registers differ, and the 0xFFFF test's number. */
#ifdef NON_MATCHING
s32 Coll_TriangleCounts(CollTri *t, u32 want, u32 skip, s32 open) {
    s32 ok = 0;
    s32 i;
    u32 k;
    s32 j;
    u32 info;
    u32 hi;

    /* its kind must be one of want's */
    if ((u8)want != 0xFFFF) {
        for (i = 0; i < 16; i++) {
            if (((u16)want & (1 << i)) && *(u8 *)&t->info == i) {
                ok = 1;
            }
        }
    }
    if (ok == 0) {
        return 0;
    }
    /* it must have one of want's flags */
    info = t->info;
    hi = info & 0xFFFF0000;
    if (!(hi & want)) {
        return 0;
    }
    /* none of skip's kinds or flags, and not switched off */
    if ((u8)skip != 0xFFFF) {
        for (j = 0; j < 16; j++) {
            if (((u16)skip & (1 << j)) && (info & 0xFF) == j) {
                return 0;
            }
        }
    }
    if (hi & skip) {
        return 0;
    }
    if (hi & gCollGrids.offFlags[0]) {
        return 0;
    }
    /* a door: its switch number is in bits 24 to 27 */
    if ((info & 0xFF) == 1) {
        k = ((hi >> 16) & 0xF00) >> 8;
        if (open != 0 && D_004747C0[k][0x14] != 2) {
            return 1;
        }
        if (D_004747C0[k][1] == 2) {
            if (!((hi >> 16) & 0x40)) {
                return 0;
            }
        }
    }
    return 1;
}
#endif

/* Turns a triangle's info word into the form the wall tests take: its flags (high half) with its kind (0 to 15) as
   one bit, so it can be compared with a "want" or "skip" word.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Coll_InfoAsWantBits(u32 info) {
    s32 bit = info & 0xF;
    s32 r = info & 0xFFFF0000;

    r = r | (1 << bit);
    return r;
}

/* Coll_FindFloor: Coll_ stands for collision.
   Finds the floor under point p: the game runs it whenever a character, item or effect needs to stand on the floor.
   It takes the highest floor triangle that faces up and is below p's height + 100 game units (so a small step
   up is found).
   In: want, the floor kind to look for (0xFF: any kind without flag 0x80); doMtx, 1 to also fill m.
   Out: the floor's height (p's own height when there is no floor); normal, the way the floor faces (straight up when
   none); kind, sub and id, the floor's kind, sub-kind and number (0xFF, 0xFF, 0 when none); m, a matrix (a table of
   numbers that turns things) that tilts a model to lie on the floor's slope.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 Coll_FindFloor(const f32 *p, f32 *normal, f32 *m, u8 *kind, s32 want, u8 *sub, u16 *id, u8 doMtx) {
    CollTri *hit = NULL;
    s32 i;
    s32 n;
    CollTri **list;
    CollTri *t;
    u32 w;
    f32 best;
    f32 y;

    /* no floor yet: p's own height, facing straight up */
    best = p[1];
    *kind = 0xFF;
    *sub = 0xFF;
    *id = 0;
    normal[2] = 0.0f;
    normal[0] = 0.0f;
    normal[1] = 1.0f;
    if (Coll_IsOverGrid1(p) == 1) {
        n = 0;
        list = Coll_GetGrid1Triangles(p);
        i = 0;
        w = want & 0xFF;
        /* each floor triangle in p's square: skip the wrong kind */
        while ((t = list[i]) != (CollTri *)-1) {
            f32 v[6];
            f32 a[2];

            if (w != 0xFF) {
                if (*(u8 *)&t->info != w) {
                    i++;
                    continue;
                }
            } else if (t->info & 0x80) {
                goto next;
            }
            /* seen from above: is p inside the triangle? (only triangles that face up are floors) */
            a[0] = p[0];
            a[1] = p[2];
            v[0] = t->v[0][0];
            v[1] = t->v[0][2];
            v[2] = t->v[1][0];
            v[3] = t->v[1][2];
            v[4] = t->v[2][0];
            v[5] = t->v[2][2];
            if (t->n[1] <= 0.0f) {
                goto next;
            }
            if (Polygon_ContainsPoint(v, a, 3) == 1) {
                /* the triangle's height at p; keep the highest one not more than 100 game units above p */
                y = -(t->d + (t->n[0] * p[0] + t->n[2] * p[2])) / t->n[1];
                if (y < 100.0f + p[1]) {
                    if (n == 0) {
                        best = y;
                        hit = t;
                        *kind = t->info;
                        *sub = (t->info & 0xFF00) >> 8;
                        *id = (t->info & 0xFFFF0000) >> 16;
                    } else if (best < y) {
                        best = y;
                        hit = t;
                        *kind = t->info;
                        *sub = (t->info & 0xFF00) >> 8;
                        *id = (t->info & 0xFFFF0000) >> 16;
                    }
                    n++;
                }
            }
        next:
            i++;
        }
        /* hand back the floor's facing and, when asked, the tilt matrix */
        if (hit != NULL) {
            *(Vec3f *)normal = *(Vec3f *)hit->n;
        }
        if (doMtx) {
            if (hit != NULL) {
                Mtx_MakeFacing(hit->n, hit->v[0], hit->v[1], m);
            } else {
                flmatInit(m);
            }
        }
    }
    return best;
}

/* Finds the floor under point p for character o and stores it in the character: its height, facing, kind, sub-kind
   and number. want is the floor kind to look for (0xFF any).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_FindFloor(Actor *o, f32 *p, s32 want) {
    f32 m[16];

    o->floorY = Coll_FindFloor(p, o->floorNormal, m, &o->floorKind, want, &o->floorSubKind, &o->floorId, 0);
}

/* Coll_GetFloorHeight: Coll_ stands for collision.
   The height of the floor under point p; kind gets the floor's kind. want is the kind to look for (0xFF any).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want) {
    f32 m[16];
    f32 normal[3];
    u16 id;
    u8 sub;

    return Coll_FindFloor(p, normal, m, kind, want, &sub, &id, 0);
}

/* The height of the floor under point p, like Coll_GetFloorHeight, but sub gets the floor's sub-kind instead.
   Name: from a community label (not checked against the game).
   Games: Both games.
   Versions: Japanese. */
f32 find_floor_with_local_scratch(const f32 *p, u8 *sub, s32 want) {
    f32 m[16];
    f32 normal[3];
    u16 id;
    u8 kind;

    return Coll_FindFloor(p, normal, m, &kind, want, sub, &id, 0);
}

/* Coll_AddObjectTriangle: Coll_ stands for collision.
   Adds a wall triangle for a room object, so characters bump into it.
   In: a, b, c, its corners; n, the way it faces. Out: 1 when added, 0 when all 31 places are taken.
   It gets kind 0 and flags 0x27, goes on the object triangle list (ended by -1), and its plane number d is worked
   out from a corner.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Coll_AddObjectTriangle(f32 *a, f32 *b, f32 *c, f32 *n) {
    CollTri *t;

    if (gObjectTriCount >= 0x1F) {
        return 0;
    }
    t = &gObjectTris[gObjectTriCount];
    gObjectTriList[gObjectTriCount] = (s32)t;
    gObjectTriCount++;
    gObjectTriList[gObjectTriCount] = -1;
    t->info = 0x270000;
    *(Vec3f *)t->v[0] = *(Vec3f *)a;
    *(Vec3f *)t->v[1] = *(Vec3f *)b;
    *(Vec3f *)t->v[2] = *(Vec3f *)c;
    *(Vec3f *)t->n = *(Vec3f *)n;
    t->d = -(a[0] * n[0] + a[1] * n[1] + a[2] * n[2]);
    return 1;
}

/* Looks ahead of an enemy for a locked door: zombies and leech men use it to decide whether a door in front of them
   can be opened.
   In: o, the enemy; off, the place to look at, measured from the enemy; ang, the direction to turn off by.
   Out: the door's lock state (0 to 3, two bits per door in D_00470928) when the line from the enemy (raised by off's
   height) to that place hits a door triangle (flag 0x4000) of a door the room has; 0 otherwise. hit and normal get
   where the line stopped and the way that wall faces.
   Name: from a community label (not checked against the game).
   Games: Both games.
   Versions: Japanese. */
s32 probe_rotated_offset_against_grid(u8 *o, f32 *off, u16 ang, f32 *hit, f32 *normal) {
    f32 m[16];
    f32 from[3];
    f32 to[3];
    u32 kind;

    flmatInit(m);
    flmatRotY33(m, flConvertStoR(ang));
    flvecApplyMat33(to, off, m);
    *(Vec3 *)from = *(Vec3 *)(o + 0x38);
    from[1] += off[1];
    to[0] += FIELD(o, f32, 0x38);
    to[1] += FIELD(o, f32, 0x3C);
    to[2] += FIELD(o, f32, 0x40);
    if (Grid_ShortenSegment(from, to, hit, normal, -1, 0, (s32 *)&kind)) {
        if (kind & 0x4000) {
            kind = ((kind >> 16) & 0xF00) >> 8;
            if (D_00472FB0[gOptionsRoom[0]][kind] > 0) {
                return (D_00470928[0] >> (kind * 2)) & 3;
            }
        }
    }
    return 0;
}
/* Tests a moving character, as a ball of radius r going from "from" to "to", against the walls, and works out the
   push that keeps it out of them. The game runs it each time a character moves.
   In: want, skip and open, which walls count (see Coll_TriangleCounts).
   Out: push, the push back out of the walls; n and q, the point and facing of the last wall touched; the number of
   walls hit (0 when "to" is outside the room's grid).
   Step by step: the walls in the four grid squares round "to" (the quarter of its square it is in picks which
   four, or more squares for a big ball), then the room objects' own triangles; each wall counts once (a short list
   of recent ones and the list of hits); Coll_SphereVsTriangle notes each touch; Coll_ResolveHits turns them into
   the push.
   Games: Both games.
   Versions: Japanese.
   Not matching yet: 141 of the original's 427 instructions differ. */
#ifdef NON_MATCHING
s32 Coll_SweepSphereContacts(f32 r, f32 *from, f32 *to, f32 *n, f32 *push, f32 *q,
                                                           u32 want, u32 skip, s32 open) {
    CollSweep sw;
    CollVec p;
    CollTri *recent[20];
    CollTri **list;
    CollTri *t;
    f32 *off;
    s32 nrecent;
    s32 nhit;
    s32 found;
    s32 cells;
    s32 quad;
    s32 half;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    if (Coll_IsOverGrid0(to) == 0) {
        return 0;
    }
    nrecent = 0;
    nhit = 0;
    found = 0;
    push[0] = 0.0f;
    push[1] = 0.0f;
    push[2] = 0.0f;
    gTouchedWallCount = 0;
    gPushingWallCount = 0;
    *(CollVec *)sw.pos = *(CollVec *)to;
    *(CollVec *)sw.from = *(CollVec *)from;
    sw.r = r;
    sw.len = flvecCalcDistance(sw.pos, sw.from);
    /* how many squares across the ball covers (2 for a small ball: then the quarter of the square picks the four) */
    if (gCollGrids.g[0].cellDepth >= gCollGrids.g[0].cellWidth) {
        cells = (s32)(2.0f * r / (f32)gCollGrids.g[0].cellWidth) + 2;
    } else {
        cells = (s32)(2.0f * r / (f32)gCollGrids.g[0].cellDepth) + 2;
    }
    if (cells == 2) {
        quad = Coll_CellQuarter(to);
    }
    off = D_006DB1C0[quad];
    half = cells / 2;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = *(CollVec *)to;
            if (cells == 2) {
                p.v[0] += (f32)gCollGrids.g[0].cellWidth * off[0];
                p.v[2] += (f32)gCollGrids.g[0].cellDepth * off[1];
            } else {
                p.v[0] -= (f32)half * (f32)gCollGrids.g[0].cellWidth;
                p.v[2] -= (f32)half * (f32)gCollGrids.g[0].cellDepth;
            }
            p.v[0] += (f32)(gCollGrids.g[0].cellWidth * i);
            p.v[2] += (f32)(gCollGrids.g[0].cellDepth * j);
            if (Coll_IsOverGrid0(p.v) != 1) {
                continue;
            }
            /* each wall of this square that counts and was not tried already */
            list = Coll_GetGrid0Triangles(p.v);
            for (k = 0; (t = list[k]) != (CollTri *)-1; k++) {
                if (!Coll_TriangleCounts(t, want, skip, open)) {
                    continue;
                }
                if (nrecent != 0) {
                    found = 0;
                    for (m = 0; m < nrecent; m++) {
                        if (t == recent[m]) {
                            found = 1;
                        }
                    }
                    if (found) {
                        continue;
                    }
                }
                if (nhit != 0) {
                    found = 0;
                    for (m = 0; m < nhit; m++) {
                        if (t == D_0070F120[m]) {
                            found = 1;
                        }
                    }
                }
                if (found) {
                    continue;
                }
                if (Coll_SphereVsTriangle(&sw, t, n, q)) {
                    D_0070F120[nhit++] = t;
                }
                recent[nrecent++] = t;
                if (nrecent >= 20) {
                    nrecent = 0;
                }
            }
        }
    }
    /* then the room objects' triangles, the same way */
    for (k = 0, t = gObjectTris; k < gObjectTriCount; k++, t++) {
        if (!Coll_TriangleCounts(t, want, skip, 0)) {
            continue;
        }
        if (nrecent != 0) {
            found = 0;
            for (m = 0; m < nrecent; m++) {
                if (t == recent[m]) {
                    found = 1;
                }
            }
            if (found) {
                continue;
            }
        }
        if (nhit != 0) {
            found = 0;
            for (m = 0; m < nhit; m++) {
                if (t == D_0070F120[m]) {
                    found = 1;
                }
            }
        }
        if (found) {
            continue;
        }
        if (Coll_SphereVsTriangle(&sw, t, n, q)) {
            D_0070F120[nhit++] = t;
        }
        recent[nrecent++] = t;
        if (nrecent >= 20) {
            nrecent = 0;
        }
    }
    /* all touches into one push */
    Coll_ResolveHits(&sw, push);
    return nhit;
}
#endif
/* Whether moving ball s goes through the flat of a wall (the plane through point p facing n), and where.
   Out: 1 when the ball's goal is in front of the wall and its start behind, 2 the other way round, 0 when both are
   on one side; out gets the point where the move crosses the wall.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   Not matching yet: the registers and the stack differ. */
#ifdef NON_MATCHING
s32 Coll_SweepCrossesPlane(CollSweep *s, const f32 *n, const f32 *p, f32 *out) {
    f32 w[4];
    f32 fwd[3];
    f32 back[3];
    f32 da;
    f32 db;
    f32 k;
    s32 side;

    PointToPoint(back, s->from, s->pos);
    PointToPoint(fwd, s->pos, s->from);
    /* which side of the wall each end is on (bit 1 the goal, bit 2 the start: set when in front) */
    side = 0;
    PointToPoint(w, (f32 *)s->pos, (f32 *)p);
    if (!((da = flvecInnerProduct(w, n)) < 0.0f)) {
        side |= 1;
    }
    PointToPoint(w, (f32 *)s->from, (f32 *)p);
    if (!((db = flvecInnerProduct(w, n)) < 0.0f)) {
        side |= 2;
    }
    switch (side) {
    default:
        return side;
    case 0:
    case 3:
        side = 0;
        break;
    case 1: /* goal in front: go back from the goal along the move to the wall */
        k = flvecInnerProduct(fwd, n);
        if (k == 0.0f || !(k != 0.0f)) {
            Vec3_Scale(w, n, da);
        } else {
            Vec3_Scale(w, fwd, da / k);
        }
        PointToPoint(out, s->pos, w);
        break;
    case 2: /* start in front: go from the start along the move to the wall */
        k = flvecInnerProduct(back, n);
        if (k == 0.0f || !(k != 0.0f)) {
            Vec3_Scale(w, n, db);
        } else {
            Vec3_Scale(w, back, db / k);
            PointToPoint(out, s->from, w);
        }
        break;
    }
    return side;
}
#endif

/* Whether point p, on the flat of the triangle with corners v (nine numbers) facing n, is inside it: 1 yes, 0 no.
   For each edge it checks that p is on the inner side.
   Games: Both games.
   Name: from Monster Hunter 1's decomp (mh1-xbox, hit/f_sphr.c), which has this function under this name.
   Games: Both games.
   Versions: Japanese; File 2 calls its own copy of the edge helper. */
// src: MH1 0x00117BA0
s32 NormalClipFace(const f32 *p, const f32 *v, const f32 *n) {
    f32 c[4];

#ifdef VERSION_F2
    func_343630(v, v + 3, p, c);
#else
    func_00340630(v, v + 3, p, c);
#endif
    if (flvecInnerProduct(c, n) < 0.0f) {
        return 0;
    }
#ifdef VERSION_F2
    func_343630(v + 3, v + 6, p, c);
#else
    func_00340630(v + 3, v + 6, p, c);
#endif
    if (flvecInnerProduct(c, n) < 0.0f) {
        return 0;
    }
#ifdef VERSION_F2
    func_343630(v + 6, v, p, c);
#else
    func_00340630(v + 6, v, p, c);
#endif
    return (flvecInnerProduct(c, n) < 0.0f) ^ 1;
}
/* Whether the caller is told about a touch of a wall's face this far from the ball: File 1 tells only of those
   beyond 10000 game units (the wrong way round, next to what it does for edges), File 2 only of those nearer. */
#ifdef VERSION_F2
#define IS_FACE_HIT_TOLD(distance) (!(10000.0f <= (distance)))
#else
#define IS_FACE_HIT_TOLD(distance) (10000.0f < (distance))
#endif

/* Whether moving ball s touches wall t from the wall's front: 1 yes (the touch is noted), 0 no.
   The game runs it for each wall near a moving character (Coll_SweepSphereContacts).
   Step by step: find the point on the wall's flat nearest the ball (or, when the ball is further off, where its move
   goes through the flat); a ball that started behind the wall is let through. When that point is inside the
   triangle, the ball touches its face. Otherwise the nearest point on the triangle's three edges is found; the ball
   touches that edge when it is closer than the ball's radius. Each touch is noted in the touch lists
   (gTouchedWalls, gWallTouchFrom, gWallTouchSide, gWallTouchPoint, gWallTouchIsEdge; at most six touches), and hit
   and n get the touch point and the wall's facing (a face's by IS_FACE_HIT_TOLD, an edge's within 10000 game units).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Coll_SphereVsTriangle(CollSweep *s, CollTri *t, f32 *hit, f32 *n) {
    Vec3f c;
    f32 w[3];
    f32 v[3];
    Vec3f best;
    s32 side;
    Vec3f near;
    f32 e[4][3];
    f32 *a;
    f32 most;
    f32 d;
    s8 behind;
    s8 how;
    s32 k;
    s32 i;
    Vec3f pc;

    /* behind: the ball started behind the wall. how: bit 1 the goal is not in front, bit 2 the move crosses it */
    PointToPoint(w, s->from, t->v[0]);
    behind = (flvecInnerProduct(w, t->n) > 0.0f) ^ 1;
    PointToPoint(w, s->pos, t->v[0]);
    d = flvecInnerProduct(w, t->n);
    how = 1;
    if (!(d <= 0.0f)) {
        how = 0;
    }
    *(Vec3f *)v = *(Vec3f *)s->pos;
    /* the nearest point on the wall's flat: straight across when the ball reaches it, else where the move crosses */
    if (flAbs(d) < s->r) {
        Vec3_Scale(&c.x, t->n, d);
        PointToPoint(&c.x, s->pos, &c.x);
    } else {
        if (!Coll_SweepCrossesPlane(s, t->n, t->v[0], &c.x)) {
            return 0;
        }
        how |= 2;
    }
    if (behind & 1) {
        return 0;
    }
    /* inside the triangle: a touch of the face */
    if (NormalClipFace(&c.x, t->v[0], t->n)) {
        if (gTouchedWallCount >= 6) {
            return 0;
        }
        gTouchedWalls[gTouchedWallCount] = *t;
        Vec3_ZeroTinyParts((Vec3 *)gTouchedWalls[gTouchedWallCount].n, (Vec3 *)gTouchedWalls[gTouchedWallCount].n);
        k = gTouchedWallCount;
        *(Vec3f *)gWallTouchFrom[k] = *(Vec3f *)v;
        gWallTouchSide[k] = how;
        *(Vec3f *)gWallTouchPoint[k] = c;
        gWallTouchIsEdge[k] = 0;
        if (IS_FACE_HIT_TOLD(flvecCalcDistance(s->pos, &c.x))) {
            *(Vec3f *)hit = c;
            *(Vec3f *)n = *(Vec3f *)t->n;
        }
        gTouchedWallCount++;
        return 1;
    }
    /* outside: find the nearest point on the three edges (from the ball, or from the crossing point) */
    most = 8000.0f; /* game units: the nearest edge so far starts this far off */
    gWallTouchIsEdge[gTouchedWallCount] = 1;
    *(Vec3f *)e[0] = *(Vec3f *)t->v[0];
    *(Vec3f *)e[1] = *(Vec3f *)t->v[1];
    *(Vec3f *)e[2] = *(Vec3f *)t->v[2];
    *(Vec3f *)e[3] = *(Vec3f *)t->v[0];
    pc.x = c.x;
    pc.y = c.y;
    pc.z = c.z;
    if (!(how & 2)) {
        for (i = 0, a = e[0]; i < 3; i++, a += 3) {
            side = 0;
            PointToPoint(w, s->pos, a);
            PointToPoint(v, a + 3, a);
            flvecNormalize(v);
            if (flvecInnerProduct(w, v) < 0.0f) {
                side |= 1;
            }
            PointToPoint(w, s->pos, a + 3);
            d = flvecInnerProduct(w, v);
            if (!(d <= 0.0f)) {
                side |= 2;
            }
            switch (side) {
            case 0:
                Vec3_Scale(&c.x, v, d);
                Vec3_Add(&c.x, &c.x, a + 3);
                break;
            case 1:
                c = *(Vec3f *)a;
                break;
            case 2:
                c = *(Vec3f *)&a[3];
                break;
            case 3:
                return 0;
            }
            d = flvecCalcDistance(s->pos, &c.x);
            if (d < most) {
                most = d;
                best = c;
            }
        }
    } else {
        for (i = 0, a = e[0]; i < 3; i++, a += 3) {
            side = 0;
            PointToPoint(w, &pc.x, a);
            PointToPoint(v, a + 3, a);
            flvecNormalize(v);
            if (flvecInnerProduct(w, v) < 0.0f) {
                side |= 1;
            }
            PointToPoint(w, &pc.x, a + 3);
            d = flvecInnerProduct(w, v);
            if (!(d <= 0.0f)) {
                side |= 2;
            }
            switch (side) {
            case 0:
                Vec3_Scale(&c.x, v, d);
                Vec3_Add(&c.x, &c.x, a + 3);
                break;
            case 1:
                c = *(Vec3f *)a;
                break;
            case 2:
                c = *(Vec3f *)&a[3];
                break;
            case 3:
                return 0;
            }
            d = flvecCalcDistance(&pc.x, &c.x);
            if (d < most) {
                most = d;
                best = c;
            }
        }
    }
    /* an edge within the ball's radius: a touch of the edge */
    if (most < s->r) {
        if (gTouchedWallCount >= 6) {
            return 0;
        }
        gTouchedWalls[gTouchedWallCount] = *t;
        Vec3_ZeroTinyParts((Vec3 *)gTouchedWalls[gTouchedWallCount].n, (Vec3 *)gTouchedWalls[gTouchedWallCount].n);
        k = gTouchedWallCount;
        *(Vec3f *)gWallTouchFrom[k] = *(Vec3f *)s->pos;
        gWallTouchSide[k] = how;
        *(Vec3f *)gWallTouchPoint[k] = best;
        near = pc;
        *(Vec3f *)gWallTouchOnPlane[k] = near;
        if (!(10000.0f <= most)) {
            *(Vec3f *)hit = near;
            *(Vec3f *)n = *(Vec3f *)t->n;
        }
        gTouchedWallCount++;
        return 1;
    }
    return 0;
}

/* Coll_PushOutVector: Coll_ stands for collision.
   The push that moves ball s off wall touch number k: out gets it; 1 when there is one, 0 when not.
   A face pushes straight out from the wall; an edge pushes away from the edge point. Either way the ball's centre
   goes to one radius off the wall.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   Not matching yet: the original keeps k * 12 in one register for the edge tables. */
#ifdef NON_MATCHING
s8 Coll_PushOutVector(CollSweep *s, f32 *out, s8 k) {
    f32 n[3];
    f32 b[3];
    f32 a[3];
    f32 c[3];
    f32 l;
    f32 *p;
    s32 i = k;

    if (gWallTouchIsEdge[i] != 1) {
        n[0] = gTouchedWalls[i].n[0];
        n[1] = gTouchedWalls[i].n[1];
        n[2] = gTouchedWalls[i].n[2];
        Vec3_Scale(b, n, s->r);
        Vec3_Add(a, gWallTouchPoint[i], b);
        PointToPoint(b, a, gWallTouchFrom[i]);
        l = flvecCalcLength(b);
        flvecNormalize(b);
        Vec3_Scale(a, b, l);
    } else {
        switch (gWallTouchSide[i]) {
        case 0:
            p = gWallTouchPoint[i];
            PointToPoint(a, gWallTouchFrom[i], p);
            break;
        case 1:
        default:
            p = gWallTouchPoint[i];
            PointToPoint(a, gWallTouchOnPlane[i], p);
            break;
        }
        flvecNormalize(a);
        Vec3_Scale(b, a, s->r);
        Vec3_Add(a, p, b);
        c[0] = gWallTouchFrom[i][0];
        c[1] = gWallTouchFrom[i][1];
        c[2] = gWallTouchFrom[i][2];
        PointToPoint(b, a, c);
        l = flvecCalcLength(b);
        if (l == 0.0f) {
            return 0;
        }
        flvecNormalize(b);
        Vec3_Scale(a, b, l);
    }
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
    return 1;
}
#endif

/* Takes push v into the push box acc, which keeps the biggest push each way along each axis: acc[0] to [2] the
   biggest forwards (x, y, z), acc[3] to [5] the biggest backwards.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Coll_GrowPushBox(const f32 *v, f32 *acc) {
    if (v[0] >= 0.0f) {
        if (acc[0] < v[0]) {
            acc[0] = v[0];
        }
    } else if (!(acc[3] <= v[0])) {
        acc[3] = v[0];
    }
    if (v[1] >= 0.0f) {
        if (acc[1] < v[1]) {
            acc[1] = v[1];
        }
    } else if (!(acc[4] <= v[1])) {
        acc[4] = v[1];
    }
    if (v[2] >= 0.0f) {
        if (acc[2] < v[2]) {
            acc[2] = v[2];
        }
    } else if (!(acc[5] <= v[2])) {
        acc[5] = v[2];
    }
}
/* Whether two touched walls face exactly the same way, and whether a wall lies flat (faces straight up or down). */
#define SAME_PLANE(a, b)                                                                                    \
    (gTouchedWalls[a].n[0] == gTouchedWalls[b].n[0] && gTouchedWalls[a].n[1] == gTouchedWalls[b].n[1] &&    \
     gTouchedWalls[a].n[2] == gTouchedWalls[b].n[2])
#define IS_LEVEL(a) (1.0f == gTouchedWalls[a].n[1] || -1.0f == gTouchedWalls[a].n[1])

/* Notes that the wall touched at edge k gives no push, and why: 1 it faces the same way as a face touched, 2 it
   meets a face touched at a corner the face already covers, 3 it touches at the same point as another edge. */
#define DROP_EDGE(why)      \
    kind[nres] = why;       \
    res[nres] = edge[k];    \
    nres++

/* Copies corner c of the wall touched at edge k into point at. */
#define TAKE_CORNER(at, c)                              \
    ((f32 *)&at)[0] = gTouchedWalls[edge[k]].v[c][0];   \
    ((f32 *)&at)[1] = gTouchedWalls[edge[k]].v[c][1];   \
    ((f32 *)&at)[2] = gTouchedWalls[edge[k]].v[c][2]

/* When wall a and the wall touched at edge k share an edge and neither lies flat, drops the edge's push if the
   corner it does not share is on or behind face i (the two walls make an outward corner). */
#define DROP_AT_CORNER(a)                                                           \
    {                                                                               \
        u8 shared[2];                                                               \
        f32 w[3];                                                                   \
        Vec3 p;                                                                     \
        f32 *va;                                                                    \
        s8 x;                                                                       \
        s8 y;                                                                       \
        s8 n;                                                                       \
        f32 *vb;                                                                    \
        u8 mask;                                                                    \
        u8 other;                                                                   \
                                                                                    \
        if (IS_LEVEL(a) || IS_LEVEL(edge[k])) {                                     \
            continue;                                                               \
        }                                                                           \
        va = gTouchedWalls[a].v[0];                                                 \
        for (x = 0, n = 0; x < 3; x++, va += 3) {                                   \
            for (y = 0, vb = gTouchedWalls[edge[k]].v[0]; y < 3; y++, vb += 3) {    \
                if (va[0] == vb[0] && va[1] == vb[1] && va[2] == vb[2]) {           \
                    shared[n++] = y;                                                \
                    break;                                                          \
                }                                                                   \
            }                                                                       \
        }                                                                           \
        if (n < 2) {                                                                \
            continue;                                                               \
        }                                                                           \
        other = 0xFF;                                                               \
        mask = (1 << shared[0]) | (1 << shared[1]);                                 \
        for (x = 0; x < 3; x++) {                                                   \
            if (!(mask & (1 << x))) {                                               \
                other = x;                                                          \
                break;                                                              \
            }                                                                       \
        }                                                                           \
        if (other == 0xFF) {                                                        \
            continue;                                                               \
        }                                                                           \
        switch (other) {                                                            \
        case 0:                                                                     \
            TAKE_CORNER(p, 0);                                                      \
            break;                                                                  \
        case 1:                                                                     \
            TAKE_CORNER(p, 1);                                                      \
            break;                                                                  \
        case 2:                                                                     \
            TAKE_CORNER(p, 2);                                                      \
            break;                                                                  \
        }                                                                           \
        PointToPoint(w, &p.x, gTouchedWalls[face[i]].v[0]);                         \
        if ((u8)((flvecInnerProduct(w, gTouchedWalls[face[i]].n) > 0.0f) ^ 1)) {    \
            DROP_EDGE(2);                                                           \
        }                                                                           \
    }

/* Joins the biggest pushes both ways along axis k into out[k]: File 1 takes the middle of the two, File 2 the
   bigger. */
#ifdef VERSION_F2
#define JOIN_PUSHES(k)                  \
    if (acc[k] == 0.0f) {               \
        out[k] = acc[k + 3];            \
    } else if (acc[k + 3] == 0.0f) {    \
        out[k] = acc[k];                \
    } else if (acc[k] == -acc[k + 3]) { \
        out[k] = 0.0f;                  \
    } else if (acc[k] > -acc[k + 3]) {  \
        out[k] = acc[k];                \
    } else {                            \
        out[k] = acc[k + 3];            \
    }
#else
#define JOIN_PUSHES(k)                          \
    if (acc[k] != 0.0f && acc[k + 3] != 0.0f) { \
        out[k] = (acc[k] + acc[k + 3]) / 2.0f;  \
    } else if (acc[k + 3] == 0.0f) {            \
        out[k] = acc[k];                        \
    } else {                                    \
        out[k] = acc[k + 3];                    \
    }
#endif

/* The most walls touched in one move (File 2 allows more). */
#define MOST_HITS VER(8, 64)

/* Turns all of a move's wall touches into one push that moves ball s back out of the walls, and adds it to push.
   This is what makes a character slide along a wall or stop in a corner. Out: how many walls were touched.
   Step map:
   - no touch: nothing.
   - one touch: its push, cut to at most gPushLimitShare of the move's length.
   - more: sort the touches into faces and edges. Drop edge touches a face already covers (same facing, an outward
     corner, or the same point as another edge). Put every remaining push in the push box, join each axis
     (JOIN_PUSHES), and cut the result to at most gPushLimitShare of the move.
   gPushingWalls lists the touches that pushed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 Coll_ResolveHits(CollSweep *s, f32 *push) {
    f32 out[3];
    f32 v[3];
    f32 acc[6];
    s8 face[MOST_HITS];
    s8 edge[MOST_HITS];
    s8 kind[MOST_HITS];
    s8 res[MOST_HITS];
    s8 nface;
    s8 nedge;
    s8 nres;
    s32 i;
    s32 k;
    s32 a;
    s32 b;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: set here though both loops
       set it first. */
    s8 dup = 0;
    s32 found;
    f32 len;
    f32 most;
    s8 no;

    switch (gTouchedWallCount) {
    case 0:
        break;
    case 1: /* one wall: its push, no longer than the limit */
        if (Coll_PushOutVector(s, out, 0) != 0) {
            v[0] = out[0];
            v[1] = out[1];
            v[2] = out[2];
            len = flvecCalcLength(v);
            if (s->len) {
                most = gPushLimitShare * s->len;
                if (!(len <= most)) {
                    len = most;
                }
            }
            flvecNormalize(v);
            Vec3_Scale(out, v, len);
            push[0] += out[0];
            push[1] += out[1];
            push[2] += out[2];
            gPushingWalls[gPushingWallCount] = 0;
            gPushingWallCount++;
        }
        break;
    default:
        /* sort the touches: faces and edges */
        nres = 0;
        for (i = 0, nface = 0, nedge = 0; i < gTouchedWallCount; i++) {
            if (gWallTouchIsEdge[i] == 0) {
                face[nface++] = i;
            } else {
                edge[nedge++] = i;
            }
        }
        /* drop edges that a face covers */
        if (nface && nedge) {
            for (i = 0; i < nface; i++) {
                for (k = 0; k < nedge; k++) {
                    /* @bug: an edge that is dropped already is looked for, but not skipped. */
                    for (a = 0; a < nres; a++) {
                        if (edge[k] == res[a]) {
                            break;
                        }
                    }
                    if (SAME_PLANE(face[i], edge[k])) {
                        DROP_EDGE(1);
                        continue;
                    }
                    DROP_AT_CORNER(face[i]);
                }
            }
        }
        /* drop edges touched at the same point as another edge */
        if (nedge >= 2) {
            for (i = 0; i < nedge - 1; i++) {
                dup = 0;
                for (a = 0; a < nres; a++) {
                    if (edge[i] == res[a]) {
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1) {
                    continue;
                }
                for (k = 1; k < nedge; k++) {
                    dup = 0;
                    for (a = 0; a < nres; a++) {
                        if (edge[k] == res[a]) {
                            dup = 1;
                            break;
                        }
                    }
                    if (dup == 1 || edge[i] == edge[k]) {
                        continue;
                    }
                    if (gWallTouchPoint[edge[i]][0] == gWallTouchPoint[edge[k]][0] &&
                        gWallTouchPoint[edge[i]][1] == gWallTouchPoint[edge[k]][1] &&
                        gWallTouchPoint[edge[i]][2] == gWallTouchPoint[edge[k]][2]) {
                        DROP_EDGE(3);
                    }
                }
            }
        }
        /* the edges dropped for facing like a face also cover their neighbours' corners */
        if (nres > 0 && nres < nedge) {
            for (i = 0; i < nres; i++) {
                if (kind[i] != 1) {
                    continue;
                }
                for (k = 0; k < nedge; k++) {
                    if (edge[k] == res[i]) {
                        continue;
                    }
                    /* @bug: tries the corner against face[i], though i counts res here. */
                    DROP_AT_CORNER(res[i]);
                }
            }
        }
        /* every remaining push into the push box */
        acc[0] = acc[3] = 0.0f;
        acc[1] = acc[4] = 0.0f;
        acc[2] = acc[5] = 0.0f;
        for (i = 0; i < nface; i++) {
            no = face[i];
            if (Coll_PushOutVector(s, out, no) != 0) {
                Coll_GrowPushBox(out, acc);
                gPushingWalls[gPushingWallCount] = no;
                gPushingWallCount++;
            }
        }
        for (i = 0; i < nedge; i++) {
            found = 0;
            no = edge[i];
            for (b = 0; b < nres; b++) {
                if (res[b] == no) {
                    found = 1;
                    break;
                }
            }
            if (found == 0 && Coll_PushOutVector(s, out, no) != 0) {
                Coll_GrowPushBox(out, acc);
                gPushingWalls[gPushingWallCount] = no;
                gPushingWallCount++;
            }
        }
        /* one push, no longer than the limit */
        JOIN_PUSHES(0);
        JOIN_PUSHES(1);
        JOIN_PUSHES(2);
        ((Vec3 *)acc)->x = out[0];
        ((Vec3 *)acc)->y = out[1];
        ((Vec3 *)acc)->z = out[2];
        len = flvecCalcLength(acc);
        if (s->len) {
            most = gPushLimitShare * s->len;
            if (!(len <= most)) {
                len = most;
            }
        }
        flvecNormalize(acc);
        Vec3_Scale(out, acc, len);
        push[0] += out[0];
        push[1] += out[1];
        push[2] += out[2];
        break;
    }
    return gTouchedWallCount;
}

/* Coll_PutOnFloor: Coll_ stands for collision.
   Puts a model on the floor under point p, tilted to the floor's slope. out is the model's matrix (sixteen numbers
   that place and turn it): its turn becomes the floor's tilt, its place p's x and z at the floor's height.
   want is the floor kind to look for (0xFF any).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Coll_PutOnFloor(const f32 *p, f32 *out, s32 want) {
    f32 normal[3];
    u16 id;
    u8 sub;
    u8 kind;

    out[13] = Coll_FindFloor(p, normal, out, &kind, want, &sub, &id, 1);
    out[12] = p[0];
    out[14] = p[2];
}
