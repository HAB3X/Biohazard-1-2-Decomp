// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > select_hit_response_motion_f2.c */
/* Which motion a character of File 2 plays for a hit. */

#include "common.h"
#include "select_hit_response_motion_f2.h"

#define MOTIONS_PER_HIT 4

/* Picks the motion a character plays when hit, so that it staggers differently each time: one at random of the up to
   four for the hit's strength and direction (`back` 0 from the front, 1 from behind), leaving out those its motion set
   lacks and the one it played last. With none left it plays the last one again. A hit with flag 1 always gives motion
   0x1049, except in step 0x40 of an action, which counts as strength 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u16 select_hit_response_motion(DrawObjFull *o, u8 back) {
    u8 i;
    u8 n;
    u16 found[MOTIONS_PER_HIT];
    u16 *ids;
    u8 strength;

    if (o->act[1] == 0x40) {
        strength = 3;
    } else {
        strength = o->hitStrength;
        if (o->hitFlags & 1) {
            return 0x1049;
        }
    }
    memset(found, 0, sizeof(found));
    ids = D_006F1730[back][strength];
    for (i = n = 0; i < MOTIONS_PER_HIT; i++) {
        if (ids[i] != 0 && Char_LookUpMotionVariantEntry(o, ids[i]) != 0 &&
            o->struckMotion != D_006F1770[back][strength][i]) {
            found[n++] = D_006F1770[back][strength][i];
        }
    }
    if (n == 0) {
        return o->struckMotion;
    }
    return found[random_number(1) % n];
}
