/* FILE 1 ONLY | game > enemies > type 58 > hit_shapes_f1.c */
/* Enemy type 58, File 1: its shadow, the three ball shapes a hit is tested against, and where its effects start.

   Games: File 1 only.
   Versions: Japanese. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"

/* Its shadow: a ball of radius 30, 30 units above its centre. (It is the second entry of the shadow list at 0x23B1A4.)
   */
ShadowDef D_006FE3D0 = {
    HIT_SHAPE_SPHERE, 30, { 0, NO_BONE }, { NO_BONE, NO_BONE },
    { { 0.0f, 30.0f, 0.0f } },
};

/* The three ball shapes for hits: a centre, a radius, and a last row with radius -1 to end the list. */
ActorHitSphere D_006FE410[] = {
    { { 0.0f, -50.0f, 0.0f }, 50.0f, 0 },
    { { 0.0f,   0.0f, 0.0f }, -1.0f, 0 },
};

ActorHitSphere D_006FE440[] = {
    { { 0.0f, 0.0f, 0.0f }, 100.0f, 0 },
    { { 0.0f, 0.0f, 0.0f },  -1.0f, 0 },
};

ActorHitSphere D_006FE470[] = {
    { { 0.0f, 75.0f, 0.0f }, 50.0f, 0 },
    { { 0.0f,  0.0f, 0.0f }, -1.0f, 0 },
};

void *gEnemy58HitShapes[] = { D_006FE410, D_006FE440, D_006FE470 }; /* the three shapes; params[2] picks one */

/* Where the effects start, from the object's centre: variant 0's burst, variant 1's and variant 2's. */
Vec3 gEnemy58BurstOffset = { 0.0f, -35.0f, 0.0f };
Vec3 gEnemy58BurstOffsetV1 = { 200.0f, 50.0f, -50.0f };
Vec3 gEnemy58BurstOffsetV2 = { 0.0f, 100.0f, -150.0f };
