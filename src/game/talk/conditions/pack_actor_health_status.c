/* BOTH GAMES | game > talk > conditions > pack_actor_health_status.c */
/* GAME.BIN: the first health code, which talk condition 0x27 compares (a counter's range, a health step and bleeding
   or poison in one number).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The member of an actor that object.h does not name yet: the number at 0xD14 (what it is in the game is not known). */
typedef struct {
    u8 pad0[VER(0xD14, 0xD18)];   /* the counter is at 0xD18 in File 2 */
    u16 counter;
} CounterView;

/* Adds a health step to a health code: nothing below 2% of full health, 3 below 20%, 6 below 50%, 9 above. The
   packers below use it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 AddHealthBand(s32 result, s32 percent) {
    if (percent < 2) {
        return result;
    } else if (percent < 20) {
        return result + 3;
    } else if (percent < 50) {
        return result + 6;
    }
    return result + 9;
}

/* Makes the first health code for talk condition 0x27: 0, 1 or 2 for the number the character keeps at 0xD14
   (below 300, below 700, above; no code we have sets it yet, so what it is in the game is not known), plus 3, 6 or 9
   for its health (from 2%, 20% and 50% of full health; nothing below 2%), plus 0x10 when it is bleeding (the value 1 in
   its status) or else 0x20 when poisoned (the value 2).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the counter sits at 0xD14 in File 1 and 0xD18 in File 2.
   Games: Both games.
   Versions: Japanese. */
s32 pack_health_band_by_counter_300_700(DrawObjFull *o) {
    CounterView *v = (CounterView *)o;
    s32 result;
    s32 percent = 100.0f * ((f32)o->hp / (f32)o->maxHp);

    if (v->counter < 300) {
        result = 0;
    } else if (v->counter < 700) {
        result = 1;
    } else {
        result = 2;
    }
    result = AddHealthBand(result, percent);
    if (o->status & 1) {
        return result | 0x10;
    }
    if (o->status & 2) {
        result |= 0x20;
    }
    return result;
}
