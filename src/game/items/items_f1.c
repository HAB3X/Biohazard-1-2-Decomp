/* FILE 1 ONLY | game > items > items_f1.c */
/* Items, File 1: reading a value off an animation curve.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game_items_types.h"


/* Reads a value off a curve made of points (value, time), joined by straight lines.

   In: k, the points; t, the time, in the curve's own frame count (Item_StepWeaponParts moves it on by 2 each frame,
   so there it counts 60ths of a second in normal play); n, how many points; end, the caller's "finished" mark. Out:
   the value at time t. Before the first point: the first value. Past the last point: the last value, and the
   caller's "finished" mark is set to 1.
   Used by a carried weapon's moving parts (Item_StepWeaponParts) and by other curve-driven motions.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
f32 interpolate_key_pairs_and_mark_end(KeyPair *k, s32 t, s32 n, s32 *end) {
    s32 i;
    s32 j;
    KeyPair *p;
    KeyPair *q;
    f32 r;

    for (i = 0; i < n; i++) {
        if (k[i].t > t) {
            break;
        }
    }
    if (i == n) {
        *end = 1;
        return k[i - 1].v;
    }
    if (i == 0) {
        return k[0].v;
    }
    j = i - 1;
    q = &k[j];
    p = &k[i];
    r = (f32)(t - q->t) / (f32)(p->t - q->t);
    return q->v + r * (p->v - q->v);
}
