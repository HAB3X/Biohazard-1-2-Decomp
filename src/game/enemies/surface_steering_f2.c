// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > surface_steering_f2.c */
/* How File 2's scissortail and licker square up to an edge before they step onto the next surface. */

#include "common.h"
#include "surface_steering_f2.h"

/* match: the product with the first number read first; with a plain * 4 instructions of each function below have their
   operands the other way round. */
/* The product of two numbers.
   File 2 only. */
static inline f32 F32_Times(f32 a, f32 b) {
    return a * b;
}

/* Turns the scissortail square to the edge it is about to cross, by at most its turn speed. The same as File 1's
   Scissortail_SteerOffSurface, which lists the cases; it does nothing while switch 2 of its own (unkC56) is on or while
   its enemy set's byte 0x39 is not 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_SteerOffSurface(ActorF2 *o) {
    f32 len;
    f32 reach;
    Vec3 to;
    Vec3 out;
    Vec3 norm;
    Vec3 a;
    Vec3 b;
    s32 what;
    s16 hit = 0;
    s16 turn;

    if (o->unkC56 & 2) {
        return;
    }
    if (D_0071A069[o->set].v != 0) {
        return;
    }
    len = flvecCalcLength(o->velocity);
    if (len <= 0.0f) {
        return;
    }
    reach = 2.0f * (101.0f * o->scaleZ);
    Vec3_Scale((f32 *)&to, o->velocity, reach / len);
    Vec3_Add(&to, &to, o->pos);
    a.x = o->pos[0] - F32_Times(o->unkD18, 20.0f);
    a.y = o->pos[1];
    a.z = o->pos[2] - F32_Times(o->unkD20[0], 20.0f);
    b.x = to.x - F32_Times(o->unkD18, 20.0f);
    b.y = to.y;
    b.z = to.z - F32_Times(o->unkD20[0], 20.0f);
    if (o->unkBBB == 1 && to.y < o->unkD40) {
        hit = 1;
        to = *(Vec3 *)o->pos;
        to.y -= reach;
    } else if (Grid_ShortenSegment(o->pos, &to, &out, &norm, -1, 0, &what) != 0 && (what & 1) && (what & 0x100000)) {
        Vec3_Scale((f32 *)&to, (f32 *)&norm, -reach);
        Vec3_Add(&to, &to, o->pos);
        hit = 1;
    } else if (Grid_ShortenSegment(&b, &a, &out, &norm, -1, 0, &what) != 0 && (what & 1) && (what & 0x100000)) {
        Vec3_Scale((f32 *)&to, (f32 *)&norm, reach);
        Vec3_Add(&to, &to, o->pos);
        hit = 1;
    }
    if (hit) {
        turn = heading_to_target_aligned(o, &to) - o->rot[1];
        if (turn >= -0x1000 && turn <= 0x1000) {
            o->rot[1] += S16_ClampAbs(turn, o->unkBF6);
        } else if (turn > -0x4000 && turn < -0x1000) {
            o->rot[1] += S16_ClampAbs(turn + 0x2000, o->unkBF6);
        } else if (turn > 0x1000 && turn < 0x4000) {
            o->rot[1] += S16_ClampAbs(turn - 0x2000, o->unkBF6);
        }
    }
}

/* Turns the licker square to the edge it is about to cross, by at most its turn speed, so that it steps straight onto
   the next surface. The same as File 1's Licker_SteerOffSurface, which lists the cases, except that it does nothing
   while switch 1 of its own (ownFlags) is on. Returns 1 when it had to turn, else 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Licker_SteerOffSurface(Thing *t) {
    SurfaceWalker *w = (SurfaceWalker *)t;
    f32 to[3];
    f32 hit[3];
    f32 normal[3];
    f32 sideFrom[3];
    f32 sideTo[3];
    s32 kind;
    s8 turn = 0;
    f32 speed;
    f32 reach;

    if (t->ownFlags & 1) {
        return 0;
    }
    speed = flvecCalcLength(t->vel);
    if (speed <= 0.0f) {
        return 0;
    }
    reach = 2.0f * (STEER_LOOK_AHEAD * t->scale[2]);
    Vec3_Scale(to, t->vel, reach / speed);
    Vec3_Add(to, to, t->pos);
    sideFrom[0] = t->pos[0] - F32_Times(w->normal[0], STEER_SIDE);
    sideFrom[1] = t->pos[1];
    sideFrom[2] = t->pos[2] - F32_Times(w->normal[2], STEER_SIDE);
    sideTo[0] = to[0] - F32_Times(w->normal[0], STEER_SIDE);
    sideTo[1] = to[1];
    sideTo[2] = to[2] - F32_Times(w->normal[2], STEER_SIDE);
    if (t->posture == SURFACE_WALL && to[1] < w->floorY) {
        turn = 1;
        *(Vec3 *)to = *(Vec3 *)t->pos;
        to[1] -= reach;
    } else if (t->posture == SURFACE_WALL && to[1] > w->ceiling) {
        turn = 1;
        *(Vec3 *)to = *(Vec3 *)t->pos;
        to[1] += reach;
    } else if (Grid_ShortenSegment(t->pos, to, hit, normal, -1, 0, &kind) && (kind & 1) &&
               (kind & SURFACE_CLIMBABLE)) {
        Vec3_Scale(to, normal, -reach);
        Vec3_Add(to, to, t->pos);
        turn = 1;
    } else if (Grid_ShortenSegment(sideTo, sideFrom, hit, normal, -1, 0, &kind) && (kind & 1) &&
               (kind & SURFACE_CLIMBABLE)) {
        Vec3_Scale(to, normal, reach);
        Vec3_Add(to, to, t->pos);
        turn = 1;
    }
    if (turn) {
        t->rot[1] += S16_ClampAbs((s16)Licker_GetHeadingToPoint(t, to) - t->rot[1], t->turnSpeed);
    }
    return turn;
}
