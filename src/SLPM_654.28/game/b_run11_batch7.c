/* GAME.BIN (File 1 only): script phase dispatchers, destination steering and small actor helpers from 0x68B720 to 0x6A4D90 (run 11) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u8 pad0[0x22];
    u16 flags;
    u8 pad24[0x78 - 0x24];
} Actor78F;

typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
} HeldView;

typedef struct {
    u8 pad[0x1124];
    Vec3 goal;
} GoalView;

typedef struct {
    u8 pad[0x66];
    u8 a;
    u8 b;
    u8 c;
} Key3;

extern Actor78F D_003614F0[];
extern Vec3 D_006FB840;
extern DrawObjFull D_00476DD0[];
extern s16 D_0023BF94;
extern u8 D_0023BF7C;
extern u8 D_0048BF60[];
extern u8 D_0048BF9B[];
extern u8 D_0070D868[];
extern u8 D_0070D878[];
extern u8 D_0070D888[];

void Npc_WalkTo(Thing *t, f32 *pos);
f32 Char_GetDistance(void *a, void *b);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Thing *t, u8 kind);
void advance_class64_script_phase_and_clear_local_subphase_state_candidate(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
f32 Thing_MeasurePlayerDistance(s32 who, s8 p);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void idle_until_global_4b9c04_bit_one_then_advance_room_route_phase_candidate(Thing *t);
void approach_fixed_exit_then_deactivate_and_relocate_actor_to_room_two_candidate(Thing *t);
void place_room_two_actor_then_approach_wait_point_or_skip_on_global400_candidate(Thing *t);
void wait_global400_then_advance_and_save_room_route_phase_candidate(Thing *t);
void tick_six_substate_room_two_two_waypoint_and_motion_d_sequence_candidate(Thing *t);
f32 func_00341860(f32 x);
void tick_actor_6d6de0_scenario16_wait_for_flag_candidate(Thing *t);
void tick_actor_6d6de0_approach_fixed_scenario_position_candidate(Thing *t);
void finish_actor_6d6de0_scenario_sequence_after_fcc_clear_candidate(Thing *t);
s32 sprintf(char *dst, const char *fmt, ...);
char *lookup_scene_adx_basename_by_scenario_and_scene_key_candidate(char *key);
void select_stream_backend_afs_entry_by_name_candidate(s32 slot, const char *name);
void restart_retained_stream_backend_and_restore_level_candidate(s32 n);
void pause_ADXT_channel_and_set_engine_pause_flag_candidate(s32 n);

/* Marks the actor's record (D_003614F0) with flags 9, clears the action bytes and the held state, and selects the
   script start from the byte-0x1040 word: 0x28 for 9, 0x14 for 6, 0 otherwise. */
void initialize_command_state_one_and_select_script_start_from_1040_candidate(Thing *t) {
    HeldView *v = (HeldView *)t;
    Actor78F *a;

    a = &D_003614F0[FIELD(t, u8, 0xFB5)];
    a->flags |= 9;
    FIELD(t, s8, 0xFD3) = 0;
    FIELD(t, s8, 0xFD2) = 0;
    FIELD(t, s8, 0xFD1) = 0;
    FIELD(t, s8, 0xFD0) = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    v->heldB = 0;
    v->held = 0;
    FIELD(t, s8, 0xFCF) = 1;
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->held != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->heldB = 0;
        }
        v->held = 0;
        t->visible = 1;
    }
    switch (FIELD(t, s32, 0x1040)) {
    case 3:
    default:
        FIELD(t, s32, 0x1150) = 0;
        break;
    case 6:
        FIELD(t, s32, 0x1150) = 0x14;
        break;
    case 9:
        FIELD(t, s32, 0x1150) = 0x28;
        break;
    }
}

/* Walks to the fixed script position (D_006FB840); within 100 units it publishes the transition message and advances the
   class 64 script phase. */
void steer_motion_two_to_fixed_script_position_and_advance_candidate(Thing *t) {
    Vec3 p = D_006FB840;
    HeldView *v = (HeldView *)t;
    GoalView *g = (GoalView *)t;

    t->visible |= 1;
    g->goal.x = p.x;
    g->goal.y = p.y;
    g->goal.z = p.z;
    Npc_WalkTo(t, (f32 *)&p);
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->held != 2) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->heldB = 0;
        }
        v->held = 2;
        t->visible = 1;
    }
    if (100.0f > Char_GetDistance(t, &g->goal)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
        advance_class64_script_phase_and_clear_local_subphase_state_candidate(t);
        return;
    }
}

/* Of the four players, the index of the closest one that is in the game and passes the substate test (0xFF: none);
   the 0xBA0 bit test reads the best index so far, as in the original. */
u8 func_0068E0F0(s32 who) {
    u8 best;
    f32 bestd;
    f32 d;

    best = 0xFF;
    bestd = (f32)999999;
    for (D_0023BF94 = 0; D_0023BF94 < 4; D_0023BF94++) {
        if (Char_IsOutOfGame(&D_00476DD0[D_0023BF94], 0) == 0 && !(FIELD(&D_00476DD0[best], u32, 0xBA0) & 8) &&
            test_actor_category_two_substate_forty_one_candidate(&D_00476DD0[D_0023BF94]) == 0) {
            d = Thing_MeasurePlayerDistance(who, (s8)D_0023BF94);
            if (d < bestd) {
                best = D_0023BF94;
                bestd = d;
            }
        }
    }
    return best;
}

/* Returns 0xFF when the room owner test fails, otherwise the 1-based index of the first player in the game, passing the
   substate test, whose distance to the actor is under limit (0: none). */
s32 func_0068E5C0(Thing *t, f32 limit) {
    s16 i;
    DrawObjFull *o;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0xFF;
    }
    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (Char_IsOutOfGame(o, 0) == 0 && !(FIELD(o, u32, 0xBA0) & 8) && test_actor_category_two_substate_forty_one_candidate(o) == 0 &&
            Thing_GetPlayerDistance(t, (s8)i) < limit) {
            return (i + 1) & 0xFF;
        }
    }
    return 0;
}

/* Runs the room 1 or room 2 script routine selected by the actor's id (0x1E2) and phase (0x1150). */
void dispatch_room_one_two_script_by_phase_1150_candidate(Thing *t) {
    HeldView *v = (HeldView *)t;

    if (FIELD(t, u16, 0x1E2) == 1) {
        switch (FIELD(t, s32, 0x1150)) {
        case 0:
            idle_until_global_4b9c04_bit_one_then_advance_room_route_phase_candidate(t);
            break;
        case 1:
            approach_fixed_exit_then_deactivate_and_relocate_actor_to_room_two_candidate(t);
            break;
        case 2:
            if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
                if (v->held != 0) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->heldB = 0;
                }
                v->held = 0;
                t->visible = 1;
            }
            break;
        }
    } else if (FIELD(t, u16, 0x1E2) == 2) {
        switch (FIELD(t, s32, 0x1150)) {
        case 0:
            place_room_two_actor_then_approach_wait_point_or_skip_on_global400_candidate(t);
            break;
        case 1:
            wait_global400_then_advance_and_save_room_route_phase_candidate(t);
            break;
        case 2:
            tick_six_substate_room_two_two_waypoint_and_motion_d_sequence_candidate(t);
            break;
        }
    }
}

/* Stores the launch speed and the gravity step and sets the frame count of the arc: (v + sqrt(v*v + 2*g*h)) / g, at least 1. */
void derive_actor_6d_ballistic_timer_from_height_and_velocity_candidate_006A15A0(Thing *t, f32 h, f32 v) {
    f32 g;

    g = (f32)(u32)D_0023BF7C;
    FIELD(t, f32, 0xAC) = v;
    FIELD(t, f32, 0xD0) = g;
    t->unkE = (v + func_00341860(v * v + 2.0f * g * h)) / g;
    if (t->unkE == 0) {
        t->unkE = 1;
    }
}

/* Runs the scenario 0x16 sequence step selected by the actor's phase (0x1150); other scenarios just restart the held state. */
void dispatch_actor_6d6de0_scenario16_sequence_candidate(Thing *t) {
    HeldView *v = (HeldView *)t;

    if (FIELD(t, u16, 0x1E2) == 0x16) {
        switch (FIELD(t, s32, 0x1150)) {
        case 0:
            tick_actor_6d6de0_scenario16_wait_for_flag_candidate(t);
            break;
        case 1:
            tick_actor_6d6de0_approach_fixed_scenario_position_candidate(t);
            break;
        case 2:
            finish_actor_6d6de0_scenario_sequence_after_fcc_clear_candidate(t);
            break;
        case 3:
            if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
                if (v->held != 0) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->heldB = 0;
                }
                v->held = 0;
                t->visible = 1;
            }
            break;
        }
    } else if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->held != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->heldB = 0;
        }
        v->held = 0;
        t->visible = 1;
    }
}

/* Selects the stream entry for each scene key in the list (D_0048BF60), then restarts the retained stream and pauses it. */
void select_scene_list_adx_entries_and_restart_stream_candidate(void) {
    char buf2[0x80];
    char buf1[0x80];
    char *name;
    s32 i;

    for (i = 0; i < D_0048BF9B[0]; i++) {
        sprintf(buf1, (char *)D_0070D868, ((Key3 *)(D_0048BF60 + i * 3))->a, ((Key3 *)(D_0048BF60 + i * 3))->b, ((Key3 *)(D_0048BF60 + i * 3))->c);
        name = lookup_scene_adx_basename_by_scenario_and_scene_key_candidate(buf1);
        if (name != NULL) {
            sprintf(buf2, (char *)D_0070D878, D_0070D888, name);
            select_stream_backend_afs_entry_by_name_candidate(1, buf2);
        }
    }
    restart_retained_stream_backend_and_restore_level_candidate(1);
    pause_ADXT_channel_and_set_engine_pause_flag_candidate(1);
}
