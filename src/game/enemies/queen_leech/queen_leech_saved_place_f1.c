/* FILE 1 ONLY | game > enemies > queen leech > queen_leech_saved_place_f1.c */
/* The Queen Leech (enemy type 19), File 1: whether it can glide back to its saved place.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "vu0.h"

void Vec3_Sub();
s32 QueenLeech_HasSavedPlace(Thing *t);

/* The Queen Leech as this file reads it: which way it faces, the saved place, and what is worked out from them. */
typedef struct {
    u8 pad0[0x92];
    s16 yaw; /* which way it faces */
    u8 pad1[0xCA4 - 0x94];
    Vec3 target; /* the saved place */
    Vec3 delta; /* the line from here to the saved place */
    u8 pad2[0xCBE - 0xCBC];
    s16 targetYaw; /* which way it faced at the saved place */
    s16 turn; /* how far it must turn */
    u8 pad3[0xCCA - 0xCC2];
    u8 band; /* 1 when the place is over 200 units away */
} NearView;

/* Works out the way back to the Queen Leech's saved place.

   In: t, the Queen Leech. Out: 1 when it has a saved place less than 500 units away; 0 when not. Also kept in its work
   area: the line to the place, how far it must turn, and whether the place is over 200 units away (band 1) or not (0).

   Games: File 1 only.
   Versions: Japanese. */
s32 QueenLeech_CanGlideToSavedPlace(Thing *t) {
    NearView *v = (NearView *)t;
    f32 d;

    if (QueenLeech_HasSavedPlace(t) != 0) {
        Vec3_Sub(&v->delta, &v->target, (Vec3 *)t->pos);
        d = flvecCalcLength(&v->delta);
        v->turn = v->targetYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->band = 0;
        } else {
            v->band = 1;
        }
        return 1;
    }
    return 0;
}
