/* FILE 2 ONLY | game > enemies > queen leech > queen_leech_players_and_glide_f2.c */
/* The Queen Leech (enemy type 19), File 2: finding a player within a distance, and whether it can glide back to its
   saved place.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "savedtarget.h"
#include "thing.h"
#include "vu0.h"
#include "enemy_ai.h"

s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
void Vec3_Sub();
s32 QueenLeech_HasSavedPlace(Thing *t);

/* Finds a player nearer than a given distance.

   When the game runs it: from its waiting steps, to see whether someone has come close.
   In: t, the Queen Leech; limit, the distance in game units. Out: the first such player's number plus 1 (1 to 4); 0
   when there is
   none; 0xFF when another player's machine runs this enemy. A player counts when in the game, without status mark 8,
   and not in motion kind 0x41 (what 8 and 0x41 are is not known yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 QueenLeech_FindPlayerWithin(Thing *t, f32 limit) {
    s16 i;
    DrawObjFull *o;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0xFF;
    }
    for (i = 0; i < 4; i++) {
        o = &gPlayers[i];
        if (Char_IsOutOfGame(o, 0) == 0 && !(o->status & 8) &&
            Char2_IsInMotion41(o) == 0 &&
            Enemy_GetPlayerDistance(t, (s8)i) < limit) {
            return (i + 1) & 0xFF;
        }
    }
    return 0;
}

/* Works out the way back to the Queen Leech's saved place.

   What the player sees: online, a Queen Leech that has drifted from where another player's machine has it slides back
   there (QueenLeech_GlideToSavedSpotStep), if the place is near enough.
   When the game runs it: when a message from another player's machine gives it a place.
   In: t, the Queen Leech. Out: 1 when it has a saved place less than 500 units away; 0 when not. Also kept in its
   record for the glide: the line to the place, how far it must turn, and whether the place is over 200 units away
   (farBand 1: it uses its faster animation) or not (0).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 QueenLeech_CanGlideToSavedPlace(Thing *t) {
    SavedTargetThing *v = (SavedTargetThing *)t;
    f32 d;

    if (QueenLeech_HasSavedPlace(t) != 0) {
        Vec3_Sub((Vec3 *)v->toTarget, (Vec3 *)v->savedPos, (Vec3 *)t->pos);
        d = flvecCalcLength((Vec3 *)v->toTarget);
        v->turnError = v->savedYaw - t->rot[1];
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}
