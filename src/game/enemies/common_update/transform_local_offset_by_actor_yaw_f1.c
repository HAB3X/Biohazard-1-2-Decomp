/* FILE 1 ONLY | game > enemies > common update > transform_local_offset_by_actor_yaw_f1.c */
/* Turning an offset by an actor's heading.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "effect_parts.h"

/* Works out a place near an actor: it takes a distance given as so far sideways, up and forward, turns it the way
   the actor faces, and adds it to the actor's position. The answer is a position in the room.
   Runs during two of the File 1 grabs (Char_StepPairedGrab17 and 19), to place a held character beside the enemy.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void transform_local_offset_by_actor_yaw(DrawObjFull *o, f32 *out, f32 *local) {
    f32 v[3];

    *(Vec3 *)v = *(Vec3 *)local;
    flvecRotY(v, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    out[0] = o->pos[0] + v[0];
    out[1] = o->pos[1] + v[1];
    out[2] = o->pos[2] + v[2];
}
