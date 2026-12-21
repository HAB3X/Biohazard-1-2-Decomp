/* FILE 1 ONLY | game > enemies > licker > licker_probe_surfaces_f1.c */
/* Licker (type 0), File 1: looking for a surface to hold on to (Licker_ProbeSurfaces). */

#include "common.h"
#include "vu0.h"

/* The probe segments of the four-way surface check: four start offsets and four end offsets, relative to the actor. */
typedef struct {
    f32 v[4][3];
} ProbeTable;

typedef struct {
    f32 x, y, z;
} ProbeVec;

/* The part of an actor the surface probe reads. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];             /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x92 */
} ProbeActor;


