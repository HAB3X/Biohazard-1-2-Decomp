/* FILE 1 ONLY | game > enemies > neptune shark > hit_shapes_f1.c */
/* The mutant shark Neptune (enemy type 26), File 1: its shadow, the ball shapes a hit is tested against, and its two
   body spheres.

   Games: File 1 only.
   Versions: Japanese. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

/* Its shadow: a pill shape 80 wide from bone 0 to bone 19 of its skeleton. Found through D_0023B0B8. */
ShadowDef D_006FC4F0 = {
    HIT_SHAPE_CAPSULE, 80, { 0, NO_BONE }, { 19, NO_BONE },
};

/* The balls a hit is tested against: a place, a radius and the bone each rides on; radius -1 ends the list. Found
   through D_0023B0C0. */
ActorHitSphere D_006FC530[] = {
    { { 0.0f, -10.0f,   0.0f },  60.0f, 27 },
    { { 0.0f,   0.0f, -40.0f }, 100.0f,  4 },
    { { 0.0f,   0.0f,   0.0f },  60.0f, 17 },
    { { 0.0f,   0.0f,   0.0f },  -1.0f,  0 },
};

/* An empty list of balls. */
ActorHitSphere D_006FC580[] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

/* The sphere that stands for the shark's body, one per kind of shark (place x, y, z, then radius). D_006F4CE8 picks by
   kind. */
Vec4f D_006FC5B0 = { { 0.0f, 0.0f, 200.0f,  50.0f } };
Vec4f D_006FC5C0 = { { 0.0f, 0.0f, 110.0f, 120.0f } };
