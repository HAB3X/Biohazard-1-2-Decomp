/* BOTH GAMES | game > enemies > giant spider > surface.c */
/* The giant spider on walls and ceilings: dropping off, climbing onto another surface, and moving by its animation
   along the surface it clings to.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "giant_spider.h"
#include "surface_decls.h"

#ifdef VERSION_F2
#define D_006FD178 D_0073E0E8
#endif
extern Vec3 D_006FD178;

typedef struct {
    u8 pad0[0xC];
    s16 turnTimer;
    u8 padE[0xA8 - 0xE];
    f32 velocity[3];
    u8 padB4[0xC0 - 0xB4];
    f32 delta[3];
    u8 padCC[4];
    f32 gravity;
    u8 padD4[4];
    f32 local[3];
    f32 world[3];
    u8 padF0[VER(0xBBC, 0xBD4) - 0xF0];
    f32 chaseDistance;
    u8 padBC0[VER(0xC40, 0xC5C) - VER(0xBC0, 0xBD8)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    Vec3 contact;
    f32 alignQuat[4];
    f32 upperHeight;
    f32 surfaceOfs;
    s16 savedMotion;
} SurfaceView;



/* Starts a drop from a wall or ceiling: no floor holds the spider now, and it turns to face along the surface it left.
   unkC40 is the height it falls, in game units.
   Called when a drop starts.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void prepare_drop(Enemy *t) {
    SurfaceView *v = (SurfaceView *)t;
    f32 height;

    t->act[2]++; /* on to the next piece */
    t->noFloor = 1; /* it is not put on the floor */
    height = t->pos[1] - (D_00239E58 + v->surfaceOfs);
    v->dropHeight = height;
    if (height == 0.0f) {
        v->dropHeight = D_00239E14;
    }
    t->posture = 0;
    Char_BounceHeadingOffWall(&t->actor, v->refVec);
}

/* The fall of a drop: the falling animation runs until the timer runs out, then the landing animation (landingMotion)
   starts. The two drops (GiantSpider_DropToFloor, GiantSpider_Drop) start differently and share this.
   Runs every frame of a drop; you see the spider fall.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void tick_drop(Enemy *t, s32 landingMotion) {
    SurfaceView *v = (SurfaceView *)t;

    t->noFloor = 1; /* it is not put on the floor */
    v->velocity[1] -= v->gravity;
    t->pos[1] += v->velocity[1];
    if (--t->timer1 < 0) {
        t->act[2]++; /* on to the next piece */
        t->noFloor = 0;
        t->pos[1] = v->surfaceOfs;
        GiantSpider_PlayMotion(t, landingMotion, 0.0f);
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* The end of a drop: when the landing animation ends, a living spider gets up (action 4, step 1); a dead one dies
   (step 2).
   Runs every frame at the end of a drop; you see it land.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void finish_drop(Enemy *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        if (t->hp > 0) {
            GiantSpider_StartAction(t, 4, 1);
        } else {
            GiantSpider_StartAction(t, 4, 2);
        }
    }
}

#ifdef VERSION_F1
extern u16 gOptionsRoom[];
#endif


/* Puts the spider back into the step it was in before it climbed onto another surface, with the animation for the new
   surface.
   Called at the end of a turn onto another surface.
   Name: worked out from what it does.

   How the games differ: File 1 also shortens the step's timer in one scenario.

   Games: Both games.
   Versions: Japanese. */
static inline void restore_surface_action(Enemy *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[1] = t->act[3];
    t->act[2] = 1;
    t->act[3] = 0;
#ifdef VERSION_F1
    if (gOptionsScenario[0] == 0x29 && gOptionsRoom[0] == 0x25) {
        t->timer1 &= 0xF;
    }
#endif
    GiantSpider_PlayWalkOrStandMotion(t, (s8)t->act[1]);
}


/* Works out how the spider is turned this frame: first by its heading, then tilted to lie flat on the surface it
   clings to. The answer goes in m, a turn table (docs/GLOSSARY.md, "matrix").
   Called every frame by the spider's movement.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void surface_rotation(Enemy *t, f32 *m, f32 *q) {
    SurfaceView *v = (SurfaceView *)t;

    flmatInit(m);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    flQuatCnv(v->alignQuat, q);
    flmatMul33_2(m, q);
}

/* Gives position plus *delta: one coordinate moved by one step.
   Called every frame by the spider's movement.
   Name: worked out from what it does.

   Written this way so it rebuilds the original exactly; the game plays the same. match: written as a call, the Y and Z
   steps load the position before the move.

   Games: Both games.
   Versions: Japanese. */
static inline f32 move_axis(f32 position, const f32 *delta) {
    return position + *delta;
}

/* Moves the spider by what its animation moves it this frame (root motion), turned by m to lie along its surface and
   scaled by its size.
   Called every frame by the spider's movement.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void apply_root_motion(Enemy *t, f32 *m, f32 *scale) {
    SurfaceView *v = (SurfaceView *)t;

    if (!(t->moveFlags & 8)) {
        flmatMakeScale(t->scale[0], 1.0f, t->scale[2], scale);
        flmatMul33_2(m, scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(v->delta, t->unk4E4, m);
    v->delta[0] *= t->unkF0;
    v->delta[1] *= t->unkF0;
    v->delta[2] *= t->unkF0;
    t->pos[0] += v->delta[0];
    t->pos[1] = move_axis(t->pos[1], &v->delta[1]);
    t->pos[2] = move_axis(t->pos[2], &v->delta[2]);
}

/* Adds this frame's two moves to the spider's place (the one along its surface, turned by m, and the one in the room),
   clears both, and puts the new place into m.
   Called every frame by the spider's movement.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void apply_surface_deltas(Enemy *t, f32 *m, f32 *w) {
    SurfaceView *d = (SurfaceView *)t;

    flvecApplyMat33(w, d->local, m);
    t->pos[0] = t->pos[0] + (w[0] + d->world[0]);
    t->pos[1] = t->pos[1] + (w[1] + d->world[1]);
    t->pos[2] = t->pos[2] + (w[2] + d->world[2]);
    d->local[2] = 0.0f;
    d->local[1] = 0.0f;
    d->local[0] = 0.0f;
    d->world[2] = 0.0f;
    d->world[1] = 0.0f;
    d->world[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}


/* Puts the spider on the surface it met: it turns to face along it (half round when it hangs from a ceiling and the
   surface runs across it), stands off it by its own radius, and takes the surface's facing direction (its "normal") as
   its own up.
   Called when the spider meets a new surface; you see it stick to it.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void turn_onto_surface(Enemy *t, const Vec3 *hit, const Vec3 *normal, const Vec3 *origin) {
    SurfaceView *v = (SurfaceView *)t;
    s32 reverse;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->unk520;
    t->act[3] = t->act[1];
    t->act[1] = 7;
    reverse = 0;
    if (!t->posture) {
        t->act[2] = 2;
    } else {
        t->act[2] = 3;
    }
    if (t->posture == 2) {
        if (flvecInnerProduct(v->refVec, &normal->x) == 0.0f) {
            t->rot[1] = Geom_HeadingTo(&normal->x, &origin->x);
            reverse = 1;
        } else {
            t->rot[1] = Geom_HeadingTo(&origin->x, &normal->x);
        }
    } else {
        t->rot[1] = Geom_HeadingTo(&normal->x, &origin->x);
    }
    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->pos[0] = hit->x + 131.0f * normal->x;
    t->pos[1] = hit->y + 131.0f * normal->y;
    t->pos[2] = hit->z + 131.0f * normal->z;
    GiantSpider_ApplyMovement(t);
    if (reverse) {
        t->rot[1] += 0x8000;
    }
    t->tellOthers = 7;
    v->contact = *hit;
    *(Vec3 *)v->refVec = *normal;
}





/* Remembers what the spider was doing and starts the climb onto another surface (action 1, step 7) at the given piece.
   Called when the spider finds a surface to climb onto.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void start_surface_turn(Enemy *t, s32 step) {
    SurfaceView *v = (SurfaceView *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->unk520;
    t->act[3] = t->act[1];
    t->act[1] = 7;
    t->act[2] = step;
}

/* Looks along four level lines round the spider for the nearest wall it can climb (collision kinds with bits 0 and
   20). When asked it gives the wall's facing direction and the point hit. It answers the turn to that wall (0x10000 is
   a full turn).
   Called when the spider looks for a wall to climb.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 Spider_TraceNearestWall(Enemy *t, Vec3 *outNormal, Vec3 *outHit) {
    s32 kind;
    Vec3 normal;
    Vec3 bestNormal;
    SpiderTraces ends = D_006FD190;
    SpiderTraces starts = D_006FD1C0;
    Vec3 zero = { 0.0f };
    Vec3 hits[4];
    s8 best = -1;
    f32 bestDist = 10000;
    s16 delta = 0;
    s8 i;

    for (i = 0; i < 4; i++) {
        Vec3_Add(&ends.v[i].x, &ends.v[i].x, t->pos);
        Vec3_Add(&starts.v[i].x, &starts.v[i].x, t->pos);
        if (Grid_ShortenSegment(
                &starts.v[i].x, &ends.v[i].x, &hits[i].x, &normal.x, -1, 0, &kind) != 0 &&
            (kind & 1) && (kind & 0x100000)) {
            f32 dist = flvecCalcDistance(t->pos, &hits[i].x);

            if (dist < bestDist) {
                bestDist = dist;
                best = i;
                bestNormal = normal;
            }
        }
    }
    if (best >= 0) {
        Vec3 *hit = &hits[best];

        delta = (s16)Geom_HeadingTo(t->pos, &hit->x) - t->rot[1];
        if (outNormal != NULL) {
            *outNormal = bestNormal;
        }
        if (outHit != NULL) {
            *outHit = *hit;
        }
    }
    return delta;
}
