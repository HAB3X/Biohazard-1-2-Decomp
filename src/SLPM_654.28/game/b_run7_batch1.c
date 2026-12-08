/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"

extern GameState D_0048BF60;
void func_00678E60(Thing *t, s32 motion, s8 mode);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern u8 D_00720BE4[];
extern s32 D_00477970[];
void func_006AB4E0(s32);
void func_006AA980(void);
void DemoCameraRequest(s32, s32);
void register_unique_render_callback_up(void *);
void func_006B7020(void);
/* Starts the stat notification for the local player or extends its time to 300 frames. */
void start_or_extend_actor_stat_notification_candidate(void) {
    GameState *g = &D_0048BF60;

    if (*(u8 *)0x3065A2 == 0 && g->unkBD == 0 && D_00720BE4[0] == 0) {
        func_006AB4E0(0);
        if (g->unkB0 != 0) {
            g->unkB2 = 0x12C;
        } else {
            g->unkB0 = 1;
            g->unkB1 = 1;
            g->unkB2 = 0x12C;
            if (!(*(s32 *)((u8 *)D_00477970 + g->unk1D * 0x10E0) & 8)) {
                DemoCameraRequest(9, 0);
            }
        }
        func_006AA980();
        register_unique_render_callback_up(&func_006B7020);
    }
}

s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
/* Ticks the actor's animation and routes it on when its partner leaves the paired state. */
void approach_paired_route_goal_and_turn(Thing *t) {
    Thing *p;

    p = (Thing *)t->target;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (p == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(FIELD(p, s32, 0xBA0) & 0x20000000)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    step_actor_five_units_toward_horizontal(t, (f32 *)((u8 *)t + 0xC44), 10.0f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x9A) - t->rot[1]), 0x400) != 0) {
        t->act[2] = t->act[2] + 1;
        func_00678E60(t, 0x57, 0);
    }
}
