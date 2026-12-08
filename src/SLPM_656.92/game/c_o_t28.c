#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 id, Thing *t, s32 a, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
extern u8 D_0071A054[];

/* For four motions, requests the sound that goes with each at its animation frame. */
void func_0057A850(Thing *t) {
    switch (FIELD(t, u16, 0x1F2)) {
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 8, 0);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 3, 2);
        break;
    case 0x160:
        break;
    case 0x161:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 5, 0);
        break;
    }
}

/* Ticks the actor's animation and moves it to its next step by the state of its interaction slot. */
void func_00682F30(Thing *t) {
    t->unk54A = 0xE;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 4:
        t->act[2]++;
        break;
    case 5:
        break;
    }
}

/* Sets the actor's flags, ticks its animation and moves it to its next step by the state of its interaction slot. */
void func_005E7CA0(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 4:
        t->act[2]++;
        break;
    case 5:
        break;
    }
}

/* Sets the actor's flags, ticks its animation and moves it to its next step by the state of its interaction slot. */
void func_005E7E80(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 5:
        break;
    case 4:
    default:
        t->act[2] = 0xB;
        break;
    }
}

/* Moves the actor to its next step by the state of its interaction slot. */
void func_00683D20(Thing *t) {
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set * 0x60])) {
    case 1:
    case 6:
        t->act[2] = 0xB;
        break;
    case 4:
        t->act[2] = 5;
        break;
    case 5:
        break;
    }
}
