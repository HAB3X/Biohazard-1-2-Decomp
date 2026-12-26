// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > licker > licker_follow_surface.c */
/* The licker going round the edges of the surface it clings to.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "game_enemies_licker_decls.h"
#include "licker_follow_surface.h"

#define MOTION_CRAWL_RIGHT 10
#define MOTION_CRAWL_LEFT 11
#define TURN_STEP VER(15, 12)

/* Remembers what the licker was doing (its step and motion) and starts turning onto another surface (action 1, step 15
   in File 1, 12 in File 2: TURN_STEP), at the given piece (the input is called step, but it is the piece: which
   corner).
   Called by Licker_FollowSurfaceEdge when the licker meets a corner.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void start_surface_turn(Thing *t, s32 step) {
    SpiderTail *v = (SpiderTail *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = TURN_STEP;
    t->act[2] = step;
}

/* Turns the licker to face along the line between two points; when it crawls sideways it faces a quarter turn off that
   line (0x4000), so it keeps crawling sideways: a quarter turn one way in its right crawl (motion 10), the other way in
   its left crawl (motion 11).
   Called by Licker_FollowSurfaceEdge when the licker turns onto another surface.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void face_along(Thing *t, f32 *from, f32 *to) {
    if (t->motion == MOTION_CRAWL_RIGHT) {
        t->rot[1] = Geom_HeadingTo(from, to) + 0x4000;
    } else if (t->motion == MOTION_CRAWL_LEFT) {
        t->rot[1] = Geom_HeadingTo(from, to) - 0x4000;
    } else {
        t->rot[1] = Geom_HeadingTo(from, to);
    }
}

/* Keeps a clinging licker on its surface as it crawls: it follows the surface round a corner, or, with nothing to hold
   on to, goes back to where it was and idles.
   Step map: 1 skip it (not moving; in File 2 also when pickup bit 1 is set); 2 a point ahead on its surface's face, 60
   game units ahead when it crawls sideways (radius 51), else 100 (radius 101); 3 past the floor or ceiling: turn onto
   it; 4 three line tests round the edge: along the face (an inside corner ahead), down into the surface (the same
   surface bending), back along the inner line (an outside corner); 5 nothing found: go back, forget its targets, idle;
   6 line up with what it found.
   Called every frame from the licker's update (Licker_Update in File 1, Licker_UpdateF2 in File 2, both still in
   assembly) while it crawls; you see it go round corners.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_FollowSurfaceEdge(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 innerEnd;
    Vec3 start;
    Vec3 innerStart;
    Vec3 step;
    Vec3 origin = {0};
    f32 matrix[16];
    f32 q[4];
    f32 length;
    f32 radius;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

#ifdef VERSION_F2
    /* 1: File 2 skips this while bit 1 of its pickup byte is set (not known yet). */
    if (t->pickup & 1) {
        return;
    }
#endif
    /* 1: not moving: skip. */
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    /* 2: the point ahead along its move, on its surface's face: 60 game units when it crawls sideways, else 100; its
       radius (how far it stands off a surface) 51 or 101. */
    end = *(Vec3 *)t->vel;
    if (t->motion == MOTION_CRAWL_RIGHT || t->motion == MOTION_CRAWL_LEFT) {
        Vec3_Scale(&step.x, &end.x, 60.0f / length);
        radius = 51.0f;
    } else {
        Vec3_Scale(&step.x, &end.x, 100.0f / length);
        radius = 101.0f;
    }
    end.x += step.x + (t->pos[0] + v->refVec.x);
    end.y += step.y + (t->pos[1] + v->refVec.y);
    end.z += step.z + (t->pos[2] + v->refVec.z);
    /* 3: past the floor: turn down onto it (piece 2), standing its radius above it. */
    if (end.y < v->lowerHeight) {
        start_surface_turn(t, 2);
        face_along(t, &origin.x, &v->refVec.x);
        t->pos[1] = v->lowerHeight + radius;
        Licker_BuildMatrixAndMove(t);
        t->tellOthers = 7;
        return;
    }
    /* 3: past the ceiling: turn up onto it (piece 3), its radius below it. */
    if (!(end.y <= v->upperHeight)) {
        start_surface_turn(t, 3);
        face_along(t, &v->refVec.x, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        Licker_BuildMatrixAndMove(t);
        t->tellOthers = 7;
        return;
    }
    /* The same points pushed 20 game units into the surface, from where it was last frame. */
    innerEnd.x = end.x - v->refVec.x * inset;
    innerEnd.y = end.y - v->refVec.y * inset;
    innerEnd.z = end.z - v->refVec.z * inset;
    Vec3_Add(&start.x, t->prevPos, &v->refVec.x);
    innerStart.x = start.x - v->refVec.x * inset;
    innerStart.y = start.y - v->refVec.y * inset;
    innerStart.z = start.z - v->refVec.z * inset;

    /* 4a: along the face ahead: a climbable surface there is an inside corner (piece 0, side 2). */
    if (Grid_ShortenSegment(&start.x, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    /* 4b: down into the surface ahead: the same surface bending (side 1). */
    if (Grid_ShortenSegment(&end.x, &innerEnd.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            side = 1;
            goto align;
        }
    }
    /* 4c: back along the inner line: an outside corner (piece 1, side 3). */
    if (Grid_ShortenSegment(&innerEnd.x, &innerStart.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    /* 5: nothing to hold on to: back to last frame's place, forget its targets, against its surface, idle (action 1,
       step 0). */
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    Licker_SnapToSurface(t);
    LICKER_CHANGE_ACTION(t, 1, 0);
    return;

align:
    /* 6, side 1: the same surface: take its new normal (the direction it faces) and line the body up with it. */
    if (side == 1) {
        Vec3_Sub(&v->contact.x, &hit.x, &step.x);
        v->refVec = normal;
        Quat_AlignToAxis(v->alignQuat, &v->refVec.x, (s8)t->posture);
        return;
    }
    /* 6, sides 2 and 3: a corner: stand its radius off the new surface and face along it. */
    if (side == 2) {
        face_along(t, &normal.x, &origin.x);
        t->pos[0] = hit.x + normal.x * radius;
        t->pos[1] = hit.y + normal.y * radius;
        t->pos[2] = hit.z + normal.z * radius;
    } else if (side == 3) {
        face_along(t, &origin.x, &normal.x);
        t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
        t->pos[1] = hit.y - (innerEnd.y - end.y) - normal.y * radius;
        t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
    }
    Licker_BuildMatrixAndMove(t);
    /* Turn its heading by the angle between the old and new surfaces: the turn as a matrix, whose item 8 is that
       angle's sine (kept just under 1 so it can be turned back into an angle); 65536 / two pi turns the angle into the
       game's units. */
    Quat_FromDirections(&v->refVec.x, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = kAlmostOne;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / kTwoPi);
    t->rot[1] += (s16)(angle & 0xFFFF);
    v->contact = hit;
    v->refVec = normal;
    t->tellOthers = 7;
}
