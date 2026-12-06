// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 D_00476DD0[0x8800];

void clear_all_eight_primary_actor_slots_8700_bytes_candidate(void) {
    memset(D_00476DD0, 0, sizeof(D_00476DD0));
}
