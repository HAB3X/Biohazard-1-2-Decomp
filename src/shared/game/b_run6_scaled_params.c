/* GAME.BIN: four thousandth scaled script parameters */

#include "common.h"
#include "ver.h"
#include "thing.h"

void construct_type17_effect_for_each_fixed_actor_candidate(void);

/* Script command: sets four scene parameters from thousandths and starts the effect for each fixed actor; returns
   0. */
s32 script_op_set_scaled_parameters(u32 *args) {
    switch (args[0]) {
    case 1:
        *(u16 *)0x48AEAA |= 1;
        *(f32 *)0x48BE14 = (f32)args[1] / 1000.0f;
        *(f32 *)0x48BE18 = (f32)args[2] / 1000.0f;
        *(f32 *)0x48BE1C = (f32)args[3] / 1000.0f;
        *(f32 *)0x48BE20 = (f32)args[4] / 1000.0f;
        construct_type17_effect_for_each_fixed_actor_candidate();
        break;
    default:
        break;
    }
    return 0;
}
