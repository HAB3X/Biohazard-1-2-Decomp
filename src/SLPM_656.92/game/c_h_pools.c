// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[0xCB0];
    s32 flags;          /* 0xCB0 */
} ThingFlags;
s8 test_actor_c94_bit8_clear_candidate(ThingFlags *t);

s8 test_actor_c94_bit8_clear_candidate(ThingFlags *t) {
    return !((t->flags & 8) != 0);
}
