#include "common.h"
#include "ver.h"
#include "thing.h"
void construct_type17_effect_for_each_fixed_actor_candidate(void);

/* Script command that sets four values given in thousandths and rebuilds the fixed actors' effect. */
s32 script_op_set_four_thousandth_scaled_parameters(u32 *args) {
    switch (args[0]) {
    case 1:
        *(u16 *)0x49010A |= 1;
        *(f32 *)0x491178 = (f32)args[1] / 1000.0f;
        *(f32 *)0x49117C = (f32)args[2] / 1000.0f;
        *(f32 *)0x491180 = (f32)args[3] / 1000.0f;
        *(f32 *)0x491184 = (f32)args[4] / 1000.0f;
        construct_type17_effect_for_each_fixed_actor_candidate();
        break;
    default:
        break;
    }
    return 0;
}
