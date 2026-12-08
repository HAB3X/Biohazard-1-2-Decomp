#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern f32 D_00726F9C[];
s32 get_session_mode_byte(void);
u8 roll_eight_chances(DrawObjFull *o, f32 v);
s32 is_locally_controlled_actor(DrawObjFull *o);

f32 func_0063C390(DrawObjFull *o, u8 *item) {
    f32 f;
    u8 b;
    u32 bit;

    if (get_session_mode_byte() == 1) {
        b = o->unkBBF;
        bit = b & 1;
        if (bit != 0) {
            f = 2.0f;
        } else {
            f = 1.0f;
        }
        o->unkBBF = b >> 1;
        o->unkBBF |= (u8)((bit & 0xFF) << 7);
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
        f = (roll_eight_chances(o, v) & 1) ? 2.0f : 1.0f;
    }
    if (is_locally_controlled_actor(o) == 1) {
        if (!(f <= 1.0f)) {
            request_port0_vibration_gated(8);
        }
    }
    return f;
}
