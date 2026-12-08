/* GAME.BIN: first phase bodies that test the tick result against zero */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern f32 D_006F4DC0[][3];

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);
void func_0068DF20(Thing *t, s32 a, s32 b, s32 c, f32 d);
void func_0068DF90(Thing *t, s32 a);

/* Starts motion 0xC on the actor and plays it with its profile's speed. */
void func_0068D840(Thing *t) {
    u8 profile;

    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        func_0068DF20(t, 0xC, 0xA, 0, 0.0f);
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        profile = t->unkBA1;
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) != 0) {
            func_0068DF90(t, 0);
        }
        break;
    }
}
