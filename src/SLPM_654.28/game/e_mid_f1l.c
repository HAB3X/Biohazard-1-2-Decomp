/* GAME.BIN (File 1): one actor routine that calls a two-argument function with one. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The members of an actor that object.h does not name yet: its alignment mode, the head-look bytes at 0xBE9 and the idle variant at 0xC38. */
typedef struct {
    u8 pad0[0xBA3];
    u8 alignMode;
    u8 padBA4[0xBE9 - 0xBA4];
    u8 unkBE9;
    u8 padBEA[0xC38 - 0xBEA];
    u8 variant;
} IdleView;

/* match: passing the table word through a parameter keeps the compiler's operand order of the bit test. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

extern u32 D_48AD90[];
extern u8 D_0023BF7C;

void activate_actor_animation_track_banks(DrawObjFull *o);
u16 func_001ADEF0(s32 n);
s32 get_first_room_owner(u16 room);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion, f32 start);
/* match: the original leaves a1 stale at this call, so the callee is declared with its object argument only. */
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(DrawObjFull *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 a, s32 b);

/* The idle state of a wandering actor: starts its idle motion, then every few seconds either enters action 1 step 0x14 or waits again, and reseeds the idle variant when the current one is not in the allowed set. */
void tick_idle_wander(DrawObjFull *o) {
    IdleView *v = (IdleView *)o;
    f32 start;
    s32 word;
    s32 idx;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (v->unkBE9 == 0x14) {
            start = 22.0f;
        } else {
            start = 0.0f;
        }
        switch (v->alignMode) {
        case 0:
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 4, start);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 5, start);
            break;
        }
        activate_actor_animation_track_banks(o);
        v->variant = o->act[3];
        return;
    case 1:
        if (--o->unkE < 0) {
            if (D_0048BF60.unk1D == get_first_room_owner(o->unk1E2) && (func_001ADEF0(1) & 1)) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x14);
                o->act[3] = v->variant;
            } else {
                o->unkE = 0xB4 / D_0023BF7C;
            }
            idx = v->variant;
            word = idx >> 5;
            if (!BitSet(D_48AD90[word], idx & 0x1F)) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o);
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        return;
    case 10:
        o->act[2] = 0;
        break;
    }
}
