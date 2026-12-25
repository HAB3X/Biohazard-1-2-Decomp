/* FILE 1 ONLY | game > enemies > queen leech > queen_leech_saved_place_f1.c */
/* The Queen Leech (enemy type 19), File 1: whether it can glide back to its saved place.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "vu0.h"

void Vec3_Sub();
s32 QueenLeech_HasSavedPlace(Thing *t);

/* Works out the way back to the Queen Leech's saved place.

   What the player sees: online, a Queen Leech that has drifted from where another player's machine has it slides back
   there (QueenLeech_GlideToSavedSpotStep), if the place is near enough.
   When the game runs it: when a message from another player's machine gives it a place.
   In: t, the Queen Leech. Out: 1 when it has a saved place less than 500 units away; 0 when not. Also kept in its
   record for the glide: the line to the place (slideStep), how far it must turn (slideTurn), and whether the place is
   over 200 units away (slideRun 1: it uses its faster animation) or not (0).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 QueenLeech_CanGlideToSavedPlace(Thing *t) {
    f32 d;

    if (QueenLeech_HasSavedPlace(t) != 0) {
        Vec3_Sub((Vec3 *)t->slideStep, (Vec3 *)t->slideEnd, (Vec3 *)t->pos);
        d = flvecCalcLength((Vec3 *)t->slideStep);
        t->slideTurn = t->slideHeading - t->rot[1];
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            t->slideRun = 0;
        } else {
            t->slideRun = 1;
        }
        return 1;
    }
    return 0;
}
