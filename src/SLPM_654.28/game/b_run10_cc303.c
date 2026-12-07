// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* GAME.BIN (File 1 only): functions whose switch jump tables use `addi`, so this unit builds with the older compiler. */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* An action request (kind 1) for action 0xA2 or 0xAD: 3 when the actor's byte 0x54F is not 0x16 (0x3B) or it already runs that action, else 1; 0 for every other request. */
s32 classify_actor_action_A2_or_AD_exceptions_from_request_pair(Thing *t, u8 *req) {
    s32 r = 1;

    switch (req[0]) {
    case 1:
        switch (req[1]) {
        case 0xA2:
            if (FIELD(t, u8, 0x54F) != 0x16 || t->act[1] == 0xA2) {
                return 3;
            }
            return r;
        case 0xAD:
            if (FIELD(t, u8, 0x54F) != 0x3B || t->act[1] == 0xAD) {
                return 3;
            }
            return r;
        /* match: the unused table values are listed so the compiler emits the jump table */
        case 0x98: case 0x99: case 0x9A: case 0x9B: case 0x9C: case 0x9D: case 0x9E: case 0x9F:
        case 0xA0: case 0xA1: case 0xA3: case 0xA4: case 0xA5: case 0xA6: case 0xA7: case 0xA8:
        case 0xA9: case 0xAA: case 0xAB: case 0xAC:
        default:
            return 0;
        }
    }
    return 0;
}
