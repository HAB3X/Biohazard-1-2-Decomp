// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > interpolate_position_smooth.c */
/* Easing a point from one place to another, for characters that slide into position. On its own because it is built
   with another compiler build (3.0b38) than the player files around it.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "vu0.h"
#include "gamedecl.h"
#include "actor_step.h"

#pragma push
#pragma opt_propagation off /* match: the fraction keeps its own register through the curve call, as the original */

/* Gives the point a fraction of the way from one place to another, eased so the move starts and ends gently (a
   Hermite curve: slow, fast, slow).
   When it runs: every frame of a move that slides a character into place over a set time (walking to a door spot,
   paired grabs, being carried); the player sees the character glide to the spot.
   In: from and to, the two places (x, y, z in game units); elapsed and total, the time so far and the whole time
   (frames; a total of 0 gives the end place). Out: out, the place for this frame.
   Code note (match): the second and third parts of the two vectors are reached through pointers taken before the
   subtraction, as the original does; indexing them directly builds other code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total) {
    f32 delta[3];
    f32 progress;
    f32 dist;
    f32 *dy;
    f32 *dz;
    f32 *fy;
    f32 *fz;

    /* How far along, 0 to 1, then eased. */
    if (total == 0.0f) {
        progress = 1.0f;
    } else {
        progress = elapsed / total;
    }
    progress = plFCVFcurveInterpolateHermite(progress, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    dy = &delta[1];
    dz = &delta[2];
    fy = &from[1];
    fz = &from[2];
    /* The line between the two places, cut to the eased length. */
    delta[0] = to[0] - from[0];
    *dy = to[1] - from[1];
    *dz = to[2] - from[2];
    dist = progress * flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= dist;
    *dy *= dist;
    *dz *= dist;
    /* The place for this frame. */
    out[0] = from[0] + delta[0];
    out[1] = *fy + *dy;
    out[2] = *fz + *dz;
}
#pragma pop
