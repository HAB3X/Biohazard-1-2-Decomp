// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > select_hit_response_motion_f2.c */
/* Which motion File 2 plays for a hit. */

#include "common.h"
#include "select_hit_response_motion_f2.h"

/* Picks a motion for a hit by the side it came from, one of up to four at random but not the last one again.
   File 2 only. */
u16 select_hit_response_motion(HitResponder *o, u8 row) {
    u8 i;
    u8 n;
    u16 found[4];
    u16 *ids;
    u8 side;

    if (o->act1 == 0x40) {
        side = 3;
    } else {
        side = o->side;
        if (o->unk143 & 1) {
            return 0x1049;
        }
    }
    memset(found, 0, 8);
    ids = D_006F1730[row][side];
    for (i = n = 0; i < 4; i++) {
        if (ids[i] != 0 && Char_LookUpMotionVariantEntry(o, ids[i]) != 0 && o->lastHit != D_006F1770[row][side][i]) {
            found[n++] = D_006F1770[row][side][i];
        }
    }
    if (n == 0) {
        return o->lastHit;
    }
    return found[random_number(1) % n];
}
