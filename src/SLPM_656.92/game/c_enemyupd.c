#include "common.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"

extern EnemySet D_0071A030[];
extern u8 D_0023BF7C;
void func_00678E60(Thing *t, s32 motion, s8 mode);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

/* Plays motion 0x16 and waits for the roster trigger, then counts down a wait and moves the actor to action 4,
   substate 5. */
void hold_motion_38_until_roster_trigger(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        func_00678E60(t, 0x16, 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 5);
        }
        break;
    }
}
