// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* GAME.BIN (File 1 only): functions whose switch jump tables use `addi` (the trapping add), so this unit builds with mwcps2-3.0.3-020716 like the other addi units. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"

s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s16 Char_GetHeldWeaponKind(void *o);
extern u8 D_006E5948[];
extern u8 D_006DEC68[];

/* Authority actor's controller vibration: selector 3 by a value of the actor's (0xC8 and 0x2BC thresholds), 4 and 6 to 8 fixed patterns, 5 from the held weapon's table. */
/* match: the three-way pattern is one ternary chain feeding a single call, as the original does. */
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a) {
    s32 v;
    s32 p;
    u16 k;
    u8 t;

    if (is_locally_controlled_actor_candidate(o)) {
        switch ((u8)a) {
        case 3:
            v = FIELD(o, s32, 0x138);
            p = v < 0xC9 ? 1 : v < 0x2BC ? 2 : 3;
            request_port_zero_vibration_pattern_with_saved_option_gate_candidate(p);
            break;
        case 4:
            request_port_zero_vibration_pattern_with_saved_option_gate_candidate(4);
            break;
        case 5:
            k = Char_GetHeldWeaponKind(o);
            t = D_006E5948[k * 0x44];
            if (t != 0) {
                request_port_zero_vibration_pattern_with_saved_option_gate_candidate(D_006DEC68[t]);
            }
            break;
        case 6:
            request_port_zero_vibration_pattern_with_saved_option_gate_candidate(1);
            break;
        case 7:
            request_port_zero_vibration_pattern_with_saved_option_gate_candidate(2);
            break;
        case 8:
            request_port_zero_vibration_pattern_with_saved_option_gate_candidate(3);
            break;
        }
    }
}
