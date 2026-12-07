#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 id, Thing *t, s32 a, s32 b, f32 speed);

void func_005DAAA0(Thing *t, f32 speed) {
    switch (FIELD(t, u16, 0x1F2)) {
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        break;
    case 0xF0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0, 2, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, t, 0, 2, speed);
        break;
    }
}

void func_00548E80(Thing *t, f32 speed) {
    switch (FIELD(t, u16, 0x1F2)) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0, 2, speed);
        break;
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        break;
    }
}

void func_006F08A0(Thing *t, f32 speed) {
    switch (FIELD(t, u16, 0x1F2)) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        break;
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        break;
    }
}
