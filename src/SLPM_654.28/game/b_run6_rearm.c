/* GAME.BIN (File 1 only): interaction motion rearm */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 first);

extern u8 D_0071A06E[];
extern s16 D_006E56E0[];
extern u8 D_0071A054[];

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[3];
    s16 timer;
    u8 pad10[0xB98 - 0x10];
    u8 slot;
} SlotTimerView;

/* Steps the animation and counts a wait down; when it ends, moves to step 1 and starts motion 8. */
void advance_actor_wait(Thing *t) {
    SlotTimerView *v = (SlotTimerView *)t;
    s16 n;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = v->timer - 1;
    v->timer = n;
    if (n <= 0) {
        v->step = 1;
        FIELD(t, s8, 0x553) = 1;
        v->timer = D_006E56E0[*(s16 *)(D_0071A06E + v->slot * 0x60)];
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, D_0071A054[v->slot * 0x60]);
    }
}
