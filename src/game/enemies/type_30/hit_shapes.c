/* BOTH GAMES | game > enemies > type 30 > hit_shapes.c */
/* Enemy type 30's shapes: its shadow, the ball that takes hits (radius 20, on bone 3 of its model) and its
   collision sphere. D_0023AC38, D_0023AC3C and D_0023AC40 point at them.

   Games: Both games.
   Versions: Japanese. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

/* Its shadow: a round one of size 30 under bone 3. */
ShadowDef gEnemy30Shadow = {
    HIT_SHAPE_SPHERE, 30, { 3, NO_BONE }, { NO_BONE, NO_BONE },
};

/* The balls hits are tested against; the row with radius -1 ends the list. */
ActorHitSphere gEnemy30HitSpheres[] = {
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

/* Its collision sphere: offset (0, 0, 10) and radius 30. */
Vec4f gEnemy30Sphere = { { 0.0f, 0.0f, 10.0f, 30.0f } };
