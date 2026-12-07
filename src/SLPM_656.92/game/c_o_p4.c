#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern f32 D_00726F9C[];
s32 get_session_mode_byte(void);
u8 func_0063C250(DrawObjFull *o, f32 v);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);

f32 func_0063C390(DrawObjFull *o, u8 *item) {
    f32 f;
    u8 b;
    u32 bit;

    if (get_session_mode_byte() == 1) {
        b = FIELD(o, u8, 0xBD3);
        bit = b & 1;
        if (bit != 0) {
            f = 2.0f;
        } else {
            f = 1.0f;
        }
        FIELD(o, u8, 0xBD3) = b >> 1;
        FIELD(o, u8, 0xBD3) |= (u8)((bit & 0xFF) << 7);
        if (*(f32 *)((u8 *)D_00726F9C + item[0xD] * 0x44) < 1.0f) {
            f = 1.0f;
        }
    } else {
        f32 v;

        if (item[0xD] >= 100) {
            v = 0.0f;
        } else {
            v = *(f32 *)((u8 *)D_00726F9C + item[0xD] * 0x44);
        }
        f = (func_0063C250(o, v) & 1) ? 2.0f : 1.0f;
    }
    if (is_locally_controlled_actor_candidate(o) == 1) {
        if (!(f <= 1.0f)) {
            request_port_zero_vibration_pattern_with_saved_option_gate_candidate(8);
        }
    }
    return f;
}
