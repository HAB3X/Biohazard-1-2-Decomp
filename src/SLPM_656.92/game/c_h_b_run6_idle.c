#include "common.h"
#include "ver.h"
#include "thing.h"

u16 func_001ADEF0(s32 n);
void func_006BBF30(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void func_006BB450(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        FIELD(t, u8, 0xA)++;
        FIELD(t, s8, 0xB36) = 0;
        FIELD(t, u8, 0x115) &= 0xFE;
        FIELD(t, s16, 0xE) = 0;
        func_006BBF30(t, func_001ADEF0(1) % 3);
        activate_actor_animation_track_banks(t);
    }
}
