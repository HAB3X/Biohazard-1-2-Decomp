/* GAME.BIN (File 1): guarded drafts of large functions that behave like the original but are not byte-matched. Each sits
   under NON_MATCHING with one line on what differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"

extern DrawObjFull D_00476DD0[];
extern u32 D_0048AC10[];        /* the scene data: its first words hold the game's mode bits */
extern u8 D_006D5CC0[][4];      /* the codes of the second code menu, one per mode */
extern u8 *D_0070E2A4[];
extern u8 D_003AEF55[];

#define OUR_ACTOR (&D_00476DD0[D_0048BF60.unk1D])

/* Offline task of the job list: the state and its parameters. */
typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0xC - 5];
    s16 time;           /* 0x0C: frames left after success */
    u8 unkE[0x12 - 0xE];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14: the four characters */
    u8 unk1C[0x60 - 0x1C];
    s32 args[5];        /* 0x60 */
    u8 unk74[0x100 - 0x74];
    u8 player;          /* 0x100 */
} DigitJob;

void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
u16 func_001ADEF0(s32 n);
void clear_current_notification_and_refresh_camera_view_dispatch_candidate(void);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *j, s8 side);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *j, s8 yes, s8 no);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void request_mode0_spk_text_with_explicit_lifetime_priority_one(s32 a, s32 d);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
s32 compare_four_task_digit_bytes_against_code(void *j, void *code);
void edit_four_digit_task_values_and_cursor_from_input_candidate(void *j, s32 a, s32 b, s32 msg);
void rewrite_four_digit_resource_codes_and_selection_style_candidate(void *j);
void close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0(void *j);

/* Runs the second four-digit code menu: confirm, edit the digits, compare with the code for the game mode, then
   clean up. */
#ifdef NON_MATCHING /* draft, same behaviour: the switch layout and register choice differ (191 against 189 instructions) */
void advance_four_digit_input_sequence_task_candidate(DigitJob *j) {
    s32 modes;
    s32 mode;
    s16 t;

    if ((OUR_ACTOR->unkBA0 & 0x20000) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        j->step = 6;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        j->args[3] = 0x17;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        j->digit[3] = 0;
        j->digit[2] = 0;
        j->digit[1] = 0;
        j->digit[0] = 0;
        j->cursor = 0;
        rewrite_four_digit_resource_codes_and_selection_style_candidate(j);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        return;
    case 1:
        if (tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 6) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[4] + 1, 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
            return;
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        return;
    case 2:
        edit_four_digit_task_values_and_cursor_from_input_candidate(j, 9, 6, j->args[4] + 1);
        return;
    case 3:
        D_0048BF60.unkB9 = 3;
        modes = D_0048AC10[1];
        mode = 0;
        if (modes & 2) {
            mode = 1;
        }
        if (modes & 4) {
            mode = 2;
        }
        if (modes & 8) {
            mode = 3;
        }
        if (compare_four_task_digit_bytes_against_code(j, D_006D5CC0[mode]) == 1) {
            EvFlag_PutAsOurs(j->args[1], 1);
            clear_current_notification_and_refresh_camera_view_dispatch_candidate();
            j->step = 4;
            j->time = 0x78;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x4F);
            j->args[4] = 1;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0xB9);
            request_mode0_spk_text_with_explicit_lifetime_priority_one((u16)j->args[4], 0x3C);
            return;
        }
        j->step = 5;
        j->args[4] = 0;
        request_mode0_spk_text_with_explicit_lifetime_priority_one((u16)j->args[4], 0x3C);
        return;
    case 4:
        D_0048BF60.unkB9 = 3;
        t = j->time - 1;
        j->time = t;
        if (t < 0) {
            close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0(j);
        }
        return;
    case 5:
    case 6:
        if (D_003AEF55[0] == 0x17) {
            clear_current_notification_and_refresh_camera_view_dispatch_candidate();
        }
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        return;
    }
}
#endif

/* The four-child handshake task: the job and one of the child tasks it starts. */
typedef struct {
    u8 unk0[4];
    u8 start;           /* 0x04: the child's first state */
    u8 unk5;
    s8 resource;        /* 0x06 */
    u8 unk7[0x12 - 7];
    s16 delay;          /* 0x12: frames before it acts */
} HandshakeChild;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[9 - 5];
    s8 timer;           /* 0x09 */
    u8 unkA[0x60 - 0xA];
    s32 args[6];        /* 0x60: [0] the event flag, [2] the first resource id */
    HandshakeChild *child[4]; /* 0x78 */
    u8 started;         /* 0x88: children created */
    u8 answered;        /* 0x89: acknowledgements counted (a child that was not created counts at once) */
} HandshakeJob;

extern u8 D_0030659C[];
void *create_callback_task(void *owner, void *fn);
s8 resolve_resource_byte_id_table32(s32 id);
void animate_z_translation_child_through_three_parent_acknowledgements_candidate(void *t);

#ifdef NON_MATCHING /* draft, same behaviour: the original writes the missing-child count out in both steps (132 against 161 instructions) */
/* Counts every child that was never created as answered, so the step it ends can be reached. */
static void CountMissingChildren(HandshakeJob *j) {
    s16 i;

    for (i = 0; i < 4; i++) {
        if (j->child[i] == NULL) {
            j->answered++;
        }
    }
}

/* Starts four children, then waits for each to answer three times before the final countdown and the event flag. */
void advance_four_child_handshake_without_global_session_mask_candidate(HandshakeJob *j) {
    u8 firstState[4] = { 0, 1, 1, 0 };
    HandshakeChild *c;
    s16 delay;
    s16 i;

    switch (j->step) {
    case 0:
        j->step++;
        j->started = 0;
        j->answered = 0;
        delay = D_0030659C[0] == 0 ? 0xF0 : 0x78;
        for (i = 0; i < 4; i++) {
            c = create_callback_task(j, animate_z_translation_child_through_three_parent_acknowledgements_candidate);
            if (c != NULL) {
                c->resource = resolve_resource_byte_id_table32((j->args[2] + i) & 0xFF);
                c->start = firstState[i];
                c->delay = delay;
                j->child[i] = c;
                j->started++;
            }
        }
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x19);
        return;
    case 1:
        if (j->answered == j->started) {
            j->step++;
            CountMissingChildren(j);
        }
        return;
    case 2:
        if (j->answered == j->started * 2) {
            j->step++;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x1A);
            CountMissingChildren(j);
        }
        return;
    case 3:
        if (j->answered >= j->started * 3) {
            j->step++;
            j->timer = D_0030659C[0] == 0 ? 0x4B0 : 0x258;
        }
        return;
    case 4:
        if (j->timer == 0) {
            j->step++;
            j->args[0] = 0x78;
            EvFlag_PutAsOurs(j->args[0], 1);
        }
        j->timer--;
        return;
    case 5:
        Job_Clear(j);
        return;
    }
}
#endif

/* The room-halfword tracker: the job and its one child task (the child's matrix is its model slot's pose). */
typedef struct {
    u8 unk0[4];
    u8 state;           /* 0x04 */
    u8 unk5;
    s8 slot;            /* 0x06: model slot */
    u8 unk7;
    s8 unk8;
    u8 unk9[2];
    u8 acked;           /* 0x0B */
    s16 unkC;           /* 0x0C */
    s16 unkE;           /* 0x0E */
    u8 unk10[0x30 - 0x10];
    Mat44 pose;         /* 0x30 */
} HalfwordChild;

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 count;           /* 0x06: frames until the flag is set */
    u8 unk7[0x60 - 7];
    s32 args[0x18 / 4]; /* 0x60: [0] the event flag, [1] the value last seen, [2] resource id, [3] row, [4] column */
    HalfwordChild *child; /* 0x78 */
    u8 unk7C[0x88 - 0x7C];
    s8 unk88;
    s8 unk89;
} HalfwordJob;

extern s16 D_00472F90[0x80][0x18];  /* the scenario's halfword table: [row][column] */
extern u8 D_00470090[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void animate_x_rotation_child_with_terminal_ack_flag_candidate(void *t);

#ifdef NON_MATCHING /* draft, same behaviour: the original copies the pose inline at each use (159 against 217 instructions) */
/* Moves the child's pose back to its slot's pose and replays the sound that goes with it. */
static void ResetChildPose(HalfwordChild *c) {
    c->unkC = 0;
    c->unkE = 0;
    c->pose = *(Mat44 *)(D_00470090 + c->slot * 64 + 0xB20);
    bind_model_slot_to_external_pose_and_copy_current_pose(c->slot, &c->pose);
}

/* Watches one halfword of the scenario's table and makes its child react when it changes; the job ends after the
   child's last step. */
void track_room_halfword_changes_in_single_child_task_candidate(HalfwordJob *j) {
    HalfwordChild *c;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        j->unk88 = 0;
        j->unk89 = 0;
        j->args[1] = D_00472F90[j->args[3]][j->args[4]];
        j->count = 0x22;
        c = create_callback_task(j, animate_x_rotation_child_with_terminal_ack_flag_candidate);
        if (c != NULL) {
            c->slot = resolve_resource_byte_id_table32((u8)j->args[2]);
            c->state = 2;
            j->child = c;
            return;
        }
        Job_Clear(j);
        return;
    case 1:
        value = D_00472F90[j->args[3]][j->args[4]];
        c = j->child;
        if (value <= 0) {
            j->step++;
            ResetChildPose(c);
            c->state = 1;
            c->unk8 = 1;
            c->acked = 1;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, (func_001ADEF0(1) & 1) + 0x16);
        } else if (j->args[1] != value) {
            ResetChildPose(c);
            c->state = 0;
            c->acked = 1;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, (func_001ADEF0(1) & 1) + 0x16);
        } else if (c->acked == 0 && c->state == 3) {
            if (func_001ADEF0(1) % 0x80 == 1) {
                ResetChildPose(c);
                c->state = 2;
                c->unkC = 1;
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, (func_001ADEF0(1) & 1) + 0x7E);
            } else {
                c->state = 3;
            }
        }
        j->args[1] = D_00472F90[j->args[3]][j->args[4]];
        return;
    case 2:
        j->count--;
        if (j->count == 0) {
            EvFlag_PutAsOurs(j->args[0], 1);
            Job_Clear(j);
        }
        return;
    }
}
#endif

/* The room-counter burst task: its job (a counter falls from above 0x50 to 0; bursts and sounds mark the way). */
typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 count;           /* 0x06 */
    s8 warned;          /* 0x07: the sound for the last stretch was played */
    u8 unk8[0x1A - 8];
    s16 last;           /* 0x1A: the counter at the last burst */
    u8 unk1C[0x60 - 0x1C];
    s32 args[5];        /* 0x60: [0] the event flag, [1] the counter last seen, [3] row, [4] column */
    u8 unk74[0x89 - 0x74];
    s8 unk89;
} BurstJob;

extern Vec3 D_006D5D90;
void spawn_table_counted_directional_type19_effect_burst_candidate(f32 *pos, s32 yaw, s32 n);

/* Counts a room counter down to zero: a burst of effects at each drop and an event flag at 0x50 and at 0. */
#ifdef NON_MATCHING /* draft, same behaviour: register and branch order differ (183 against 181 instructions) */
void emit_position_bursts_when_room_counter_crosses_eighty_and_zero_candidate(BurstJob *j) {
    Vec3 pos = D_006D5D90;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        j->unk89 = 0;
        j->args[1] = D_00472F90[j->args[3]][j->args[4]];
        j->count = 0x22;
        j->last = D_00472F90[j->args[3]][j->args[4]];
        return;
    case 1:
        value = D_00472F90[j->args[3]][j->args[4]];
        if (value <= 0) {
            j->args[0] = 0x11;
            EvFlag_PutAsOurs(j->args[0], 1);
            j->step++;
            j->step++;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 5);
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x93);
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 2);
            return;
        }
        if (value <= 0x50) {
            if (j->warned == 0) {
                j->warned = 1;
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 6);
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x93);
            }
            j->args[0] = 0x10;
            EvFlag_PutAsOurs(j->args[0], 1);
            j->step++;
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 1);
            j->last = value;
            return;
        }
        if (value < j->last) {
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 0);
            j->last = value;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x93);
        }
        return;
    case 2:
        value = D_00472F90[j->args[3]][j->args[4]];
        if (value <= 0) {
            j->args[0] = 0x11;
            EvFlag_PutAsOurs(j->args[0], 1);
            j->step++;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 5);
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x93);
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 2);
            return;
        }
        if (value < j->last) {
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 0);
            j->last = value;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x93);
        }
        return;
    case 3:
        Job_Clear(j);
        return;
    }
}
#endif

extern Vec3 D_006D5DA0;
void spawn_effect62_at_position_with_flag80_candidate(f32 *pos);

/* The same counter task with the other set of effects, sounds and event flags. */
#ifdef NON_MATCHING /* draft, same behaviour: register and branch order differ (164 against 162 instructions) */
void emit_alternate_position_bursts_on_room_counter_thresholds_candidate(BurstJob *j) {
    Vec3 pos = D_006D5DA0;
    s16 value;

    switch (j->step) {
    case 0:
        j->step++;
        j->unk89 = 0;
        j->args[1] = D_00472F90[j->args[3]][j->args[4]];
        j->count = 0x22;
        j->last = D_00472F90[j->args[3]][j->args[4]];
        return;
    case 1:
        value = D_00472F90[j->args[3]][j->args[4]];
        if (value <= 0) {
            j->args[0] = 0x104;
            EvFlag_PutAsOurs(j->args[0], 1);
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x64);
            j->step++;
            j->step++;
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 4);
            return;
        }
        if (value <= 0x50) {
            if (j->warned == 0) {
                j->warned = 1;
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x63);
            }
            j->args[0] = 0x105;
            EvFlag_PutAsOurs(j->args[0], 1);
            j->step++;
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 3);
            j->last = value;
            return;
        }
        if (value < j->last) {
            spawn_effect62_at_position_with_flag80_candidate(&pos.x);
            j->last = value;
        }
        return;
    case 2:
        value = D_00472F90[j->args[3]][j->args[4]];
        if (value <= 0) {
            j->args[0] = 0x104;
            EvFlag_PutAsOurs(j->args[0], 1);
            j->step++;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(0, 0x64);
            spawn_table_counted_directional_type19_effect_burst_candidate(&pos.x, 0, 4);
            return;
        }
        if (value < j->last) {
            spawn_effect62_at_position_with_flag80_candidate(&pos.x);
            j->last = value;
        }
        return;
    case 3:
        Job_Clear(j);
        return;
    }
}
#endif

/* A related actor (a partner or a helper that follows its player) at the moment its model is set up. */
typedef struct { f32 x, y, z, w; } Vec4;
typedef struct {
    u8 pad0[0x1 - 0x0];
    s8 active;              /* 0x1 */
    u8 pad2[0x8 - 0x2];
    s8 act[4];              /* 0x8 */
    s16 timerC;             /* 0xC */
    s16 timerE;             /* 0xE */
    u8 pad10[0x38 - 0x10];
    Vec3 pos;               /* 0x38 */
    Vec3 posBefore;         /* 0x44 */
    f32 rot[16];            /* 0x50: the matrix func_00340310 builds from the three angles */
    s16 angleX;             /* 0x90 */
    s16 angleY;             /* 0x92 */
    s16 angleZ;             /* 0x94 */
    u8 pad96[0xF0 - 0x96];
    f32 scale;              /* 0xF0 */
    u8 padF4[0xF6 - 0xF4];
    s8 unkF6;               /* 0xF6 */
    u8 padF7[0x190 - 0xF7];
    u32 drawFlags;          /* 0x190 */
    s32 unk194;             /* 0x194 */
    u8 pad198[0x1A8 - 0x198];
    s32 shadow;             /* 0x1A8 */
    Vec4 unk1AC;            /* 0x1AC */
    Vec4 unk1BC;            /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8;             /* 0x1D8 */
    u8 pad1DC[0x520 - 0x1DC];
    s16 unk520;             /* 0x520 */
    u8 pad522[0x544 - 0x522];
    s16 health;             /* 0x544 */
    u8 pad546[0x551 - 0x546];
    s8 unk551;              /* 0x551 */
    s8 lookBone;            /* 0x552 */
    s8 castsShadow;         /* 0x553 */
    u8 pad554[0xB98 - 0x554];
    u8 character;           /* 0xB98 */
    u8 padB99[0xBE8 - 0xB99];
    u8 unkBE8[4];           /* 0xBE8 */
    u8 padBEC[0xC36 - 0xBEC];
    s8 unkC36;              /* 0xC36 */
    u8 padC37[0xC70 - 0xC37];
    Vec4 unkC70;            /* 0xC70 */
    s8 unkC80;              /* 0xC80 */
    u8 padC81[0xC94 - 0xC81];
    u32 flagsC94;           /* 0xC94 */
    u8 padC98[0xCE8 - 0xC98];
    s8 unkCE8;              /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;              /* 0xCFC */
    u8 padCFD[0xD00 - 0xCFD];
} RelatedActorInit;

extern s32 D_0023AC20[];        /* the blob shadow's first value */
extern s32 D_0023AC24[];
extern Vec4 *D_0023AC28[];
extern u8 D_0023BF7C;           /* frames per second divisor of the status timer */
extern u8 D_0071A071[];         /* per character (0x60 bytes each): the saved health */
extern u8 D_0071A075[];         /* per character: its flags (1: starts down) */
extern u16 D_003065AA[];        /* the scenario */
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void *memset(void *p, s32 c, u32 n);
void initialize_related_actor_transition_counter_or_random_variant_candidate(void *o);
void initialize_related_actor_default_or_action_four_motion_candidate(void *o);

/* Sets a related actor up: its orientation, shadow and draw flags, its first action (down, restored from the saved
   health or from the start), and the lighting height in the one scenario that moves it. */
#ifdef NON_MATCHING /* draft, same behaviour: register choice and store order differ (167 against 169 instructions) */
void initialize_related_actor_model_collision_style_and_saved_health_state_candidate(RelatedActorInit *o) {
    s32 saved;

    func_00340310(o->angleX, o->angleY, o->angleZ, o->rot);
    o->active = 1;
    o->castsShadow = 1;
    o->scale = 1.0f;
    o->unkC80 = 0;
    o->unk520 = -1;
    o->shadow = D_0023AC20[0];
    o->unk1D8 = D_0023AC24[0];
    o->unkC70 = *D_0023AC28[0];
    o->unk1AC = o->unkC70;
    o->unk1BC = o->unk1AC;
    o->flagsC94 |= 0x40;
    o->flagsC94 |= 0x201;
    o->drawFlags = 0x20FFFF;
    o->unk194 = 0;
    o->unk551 = 4;
    o->lookBone = 0xE;
    o->unkCE8 = 0;
    o->unkCFC = 0;
    o->unkF6 = 0;
    memset(o->unkBE8, 0, 4);
    memset(&o->timerC, 0, 8);
    o->timerC = 0;
    if (o->health > 0 && !(D_0071A075[o->character * 0x60] & 1)) {
        saved = D_0071A071[o->character * 0x60];
        if (saved > 0) {
            o->timerE = saved * 0x3C / D_0023BF7C;
            o->act[0] = 1;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            o->unkC36 = 1;
        } else {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            initialize_related_actor_transition_counter_or_random_variant_candidate(o);
            o->unkC36 = 1;
        }
    } else {
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 3;
        o->act[3] = 0;
        o->health = 0;
    }
    if (D_003065AA[0] == 2 && D_003065AA[1] == 0x23) {
        if (o->health <= 0) {
            o->pos.y = 300.0f;
        } else {
            o->pos.y = 611;
        }
    }
    D_0071A071[o->character * 0x60] = 0;
    o->posBefore = o->pos;
    initialize_related_actor_default_or_action_four_motion_candidate(o);
}
#endif

extern u8 D_0023A880[5];        /* the rooms where a player counts as present */
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];        /* the event flags */
extern u8 D_0048BBE0[];         /* per event flag: who set it + 1 */
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);

/* Picks which player an event belongs to (a random one in the 0x18 branch, else the first partner in one of the five
   rooms), sets the event and player flags for it, and sets the dead partner's flags in the room 0x14. */
#ifdef NON_MATCHING /* draft, same behaviour: loop and branch order differ (168 against 175 instructions) */
void choose_flag_owner_from_random_branch_or_admitted_actor_rooms_candidate(Job *j) {
    s32 who = 0;
    s32 i;
    s32 k;
    u32 bit;
    DrawObjFull *p;

    if (D_0048AD90[2] & 0x8000) {
        Job_Clear(j);
        return;
    }
    if (j->args[0] == 0x18) {
        if (func_001ADEF0(1) & 3) {
            EvFlag_PutAsOurs(j->args[3], 1);
            PlayerFlag_Put(j->args[4], 1, 0);
            PlayerFlag_Put(0x85, 1, 0);
            bit = j->args[2];
            who = 1;
            D_0048ACD0[bit >> 5] |= 1 << (bit & 0x1F);
        }
    } else {
        for (i = 1; i < 3; i++) {
            p = &D_00476DD0[i];
            if (Char_IsOutOfGame(p, 0) || (p->unkBA0 & 8)) {
                continue;
            }
            for (k = 0; k < 5; k++) {
                if (D_0023A880[k] == D_00476DD0[i].unk1E2) {
                    EvFlag_PutAsOurs(j->args[3], 1);
                    D_0048BBE0[j->args[3]] = i + 1;
                    PlayerFlag_Put(j->args[4], 1, i);
                    PlayerFlag_Put(i + 0x85, 1, 0);
                    who = i + 1;
                    k = 100;
                    i = 100;
                }
            }
        }
    }
    if (who != 0) {
        for (i = 0; i < 3; i++) {
            p = &D_00476DD0[i];
            if (!Char_IsOutOfGame(p, 0) && p->unk1E2 == 0x14 && i != who - 1) {
                if (who != 1) {
                    PlayerFlag_Put(0x54, 1, 0);
                }
                PlayerFlag_Put(0x8B, 1, 0);
                PlayerFlag_Put((u8)p->unkB99 + 0x88, 1, 0);
                PlayerFlag_Put(j->args[4], 0, who - 1);
                break;
            }
        }
    }
    Job_Clear(j);
}
#endif

extern s8 D_006FC010[];         /* per room: how many candidate points */
extern f32 *D_006FC040[];       /* per room: the candidate points (3 floats each) */
extern ItemSlot D_003967D0[];
extern s8 D_0023BE14;           /* how many players are in the game */
f32 flvecCalcDistance(const f32 *a, const f32 *b);

/* Picks which of a room's candidate points is nearest to something found in the room (an item of kind 0x3200 for
   mode 0 and 1, a player in danger for mode 2, any player for mode 3), or a random one for any other mode. Returns
   the point's index, or 0xFF when the room has none. */
#ifdef NON_MATCHING /* draft, same behaviour: the original writes the point search out in each case (148 against 197 instructions) */
static void NearestPoint(const f32 *from, const f32 *points, s32 room, f32 *bestDist, s32 *bestIndex) {
    s8 k;

    for (k = 0; k < D_006FC010[room]; k++) {
        f32 dist = flvecCalcDistance(from, points + k * 3);

        if (dist < *bestDist) {
            *bestDist = dist;
            *bestIndex = (u8)k;
        }
    }
}

s32 choose_room_position_candidate_nearest_resource_actor_or_random_candidate(s32 room, s8 mode) {
    s32 best = 0xFF;
    f32 bestDist = 10000;
    f32 *points;
    s32 i;

    room &= 0xFF;
    points = D_006FC040[room];
    if (points == NULL) {
        return 0xFF;
    }
    switch (mode) {
    case 0:
    case 1:
        for (i = 0; i < 0x100; i++) {
            ItemSlot *it = &D_003967D0[i];

            if (it->active != 0 && it->owner == 0 && (it->flags & 1) && (u8)it->unk1 == room && it->unk6 == 0x3200) {
                NearestPoint(it->pos, points, room, &bestDist, &best);
            }
        }
        break;
    case 2:
        for (i = 0; i < D_0023BE14; i++) {
            DrawObjFull *p = &D_00476DD0[i];

            if (p->active != 0 && p->unk1E2 == room && (p->unkBA0 & 2)) {
                NearestPoint(p->unk38, points, room, &bestDist, &best);
            }
        }
        break;
    case 3:
        for (i = 0; i < D_0023BE14; i++) {
            DrawObjFull *p = &D_00476DD0[i];

            if (p->active != 0 && p->unk1E2 == room) {
                NearestPoint(p->unk38, points, room, &bestDist, &best);
            }
        }
        break;
    default:
        best = (func_001ADEF0(1) % D_006FC010[room]) & 0xFF;
        break;
    }
    return best;
}
#endif

/* One of the loaded message's character entries (D_00360E80[i][7]): 0xFFFF in time means unused. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 kind;           /* 0x04: 0 a character by id, 3 one of the players listed in the message */
    s16 param;          /* 0x06: the character id (kind 0); 0 for the first free one (kind 3) */
    u8 unk8[2];
    s16 flag;           /* 0x0A */
    u8 unkC[0x24 - 0xC];
} CastEntry;

extern CastEntry *D_00360E80[16][8];
DrawObjFull *find_inactive_temporary_scene_actor(void);
void append_scene_character_reservation_unchecked(u8 v);
s32 func_005C0020(s32 v);
void configure_scene_actor_from_matching_primary_or_default_candidate(DrawObjFull *actor, MsgSet *set, s32 flag);
void func_005BFFA0(void *src, s8 n);

#ifdef NON_MATCHING /* draft, same behaviour: the original writes the free-character search out four times (188 against 308 instructions) */
/* Takes a player slot for the character, reserves it and sets it up from the message's set i. */
static void ReserveListedCharacter(CastEntry *e, s32 i, u8 chr) {
    DrawObjFull *actor = find_inactive_temporary_scene_actor();

    actor->unkB98 = chr;
    append_scene_character_reservation_unchecked(actor->unkB98);
    configure_scene_actor_from_matching_primary_or_default_candidate(actor, &D_0035FFD0.sets[i], e->flag ^ 1);
}

/* Searches the message's listed characters for one nobody has reserved and gives it to entry e. */
static s32 ReserveFirstFreeCharacter(CastEntry *e, s32 i) {
    s32 k;

    for (k = 0; k < D_0035FFD0.n; k++) {
        if (func_005C0020(D_0035FFD0.chr[k]) == 0) {
            ReserveListedCharacter(e, i, D_0035FFD0.chr[k]);
            return 1;
        }
    }
    return 0;
}

/* When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players)
   and tells the game which ids are taken. */
void reserve_and_allocate_scene_character_instances_candidate(void) {
    s8 ids[0x20];
    s32 i;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    DrawObjFull *actor;

    for (i = 0; i < D_0035FFD0.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF) {
            switch (e->kind) {
            case 0:
                kinds |= 1;
                break;
            case 3:
                kinds |= 2;
                break;
            }
        }
    }
    if (kinds == 0) {
        return;
    }
    placed = 1;
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    func_005BFFA0(ids, nIds);
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = find_inactive_temporary_scene_actor();
            actor->unkB98 = e->param;
            configure_scene_actor_from_matching_primary_or_default_candidate(actor, &D_0035FFD0.sets[i], e->flag ^ 1);
            append_scene_character_reservation_unchecked(actor->unkB98);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (D_0035FFD0.owner != 0 && func_005C0020(D_0035FFD0.chr[D_0035FFD0.owner - 1]) == 0) {
                    ReserveListedCharacter(e, i, D_0035FFD0.chr[D_0035FFD0.owner - 1]);
                    placed = 1;
                    used++;
                } else if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            } else if (D_0035FFD0.n - (used + 1) >= 0 && placed != 0) {
                if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            }
            break;
        }
    }
}
#endif

/* A cutscene's actor and one command record for it (kind at 0x01; the words after it mean different things per kind). */
typedef struct {
    s8 active;              /* 0x0 */
    s8 placed;              /* 0x1 */
    u8 variant;             /* 0x2 */
    u8 unk3;                /* 0x3 */
    u8 pad4[0x8 - 0x4];
    s8 act[4];              /* 0x8 */
    u8 padC[0x38 - 0xC];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x90 - 0x44];
    u16 angleX;             /* 0x90 */
    u16 angleY;             /* 0x92 */
    u16 angleZ;             /* 0x94 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];           /* 0xB4 */
    u8 padC0[0x54D - 0xC0];
    u8 unk54D;              /* 0x54D */
    u8 pad54E[0x553 - 0x54E];
    s8 castsShadow;         /* 0x553 */
    u8 pad554[0xB38 - 0x554];
    s8 cueState;            /* 0xB38 */
    u8 padB39[0xB3C - 0xB39];
    u32 cueKinds;           /* 0xB3C */
    s8 unkB40;              /* 0xB40 */
    s8 unkB41;              /* 0xB41 */
    s8 unkB42;              /* 0xB42 */
    s8 unkB43;              /* 0xB43 */
    f32 unkB44;             /* 0xB44 */
    s32 unkB48;             /* 0xB48 */
    s32 unkB4C;             /* 0xB4C */
    s32 unkB50;             /* 0xB50 */
    f32 unkB54;             /* 0xB54 */
    f32 unkB58;             /* 0xB58 */
    f32 unkB5C;             /* 0xB5C */
    s32 unkB60;             /* 0xB60 */
    s16 unkB64;             /* 0xB64 */
    s16 unkB66;             /* 0xB66 */
    s16 unkB68;             /* 0xB68 */
    u8 padB6A[0xB6C - 0xB6A];
    s16 unkB6C;             /* 0xB6C */
    s16 unkB6E;             /* 0xB6E */
    f32 unkB70;             /* 0xB70 */
    s32 unkB74;             /* 0xB74 */
    s32 unkB78;             /* 0xB78 */
    u8 padB7C[0xB8B - 0xB7C];
    u8 unkB8B;              /* 0xB8B */
    u8 padB8C[0xB98 - 0xB8C];
    u8 character;           /* 0xB98 */
    u8 unkB99;              /* 0xB99 */
    u8 padB9A[0xBB4 - 0xB9A];
    u16 unkBB4;             /* 0xBB4 */
    u8 padBB6[0xC50 - 0xBB6];
    s16 unkC50;             /* 0xC50 */
    u8 padC52[0xC60 - 0xC52];
} CueActor;


typedef union {
    s32 i;
    f32 f;
    struct {
        s16 lo, hi;
    } h;
} CueWord;

typedef struct {
    u8 unk0;
    u8 kind;            /* 0x01 */
    u8 unk2[2];
    CueWord w[7];       /* 0x04 */
} CueCommand;

extern f32 D_006E2498[][5];
extern u8 *D_00357500[][2];
extern char D_0070A230[];
s32 sprintf(char *buf, const char *fmt, ...);
void func_005A5FC0(void *o, s32 a);
void resolve_named_AFS_member_start_archive_three_and_unpause_candidate(s32 n, const char *name);
void claim_and_bind_face_motion_instance_candidate(void *o, u16 a, u8 b, u16 c);

/* Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3
   binds a face motion by file name, 4 whether it casts a shadow, 5 and 6 two more timed values. */
#ifdef NON_MATCHING /* draft, same behaviour: register choice and branch order differ (320 against 305 instructions) */
void apply_seven_cutscene_actor_command_kinds_candidate(CueActor *o, CueCommand *c) {
    char name[0x80];
    f32 size;

    if (o == NULL) {
        return;
    }
    o->active = 1;
    o->act[0] = 6;
    o->cueState = 2;
    o->cueKinds |= 1 << c->kind;
    switch (c->kind) {
    case 0:
        o->pos.x = c->w[0].f;
        o->pos.y = c->w[1].f;
        o->pos.z = c->w[2].f;
        o->angleX = 0.5f + 65536.0f * c->w[3].h.lo / 360.0f;
        o->angleY = 0.5f + 65536.0f * c->w[3].h.hi / 360.0f;
        o->angleZ = 0.5f + 65536.0f * c->w[4].h.lo / 360.0f;
        o->placed = 1;
        return;
    case 1:
        if (c->w[0].i != 0) {
            o->unkB40 = 1;
            o->unkB43 = c->w[1].i;
            o->unkB44 = c->w[5].i;
            if (c->w[4].i != 0 && o->unkB99 != 0) {
                o->unkB43 += 0x64;
            }
        } else {
            o->unkB40 = 0;
            o->unkB43 = o->character + c->w[1].i * 8;
            o->unkB41 = c->w[2].i;
            o->unkB42 = c->w[3].i;
            o->unkB44 = c->w[5].i;
        }
        o->unkB8B = c->w[6].i;
        if (o->unkB8B == 0) {
            o->scale[0] = 1.0f;
            o->scale[1] = 1.0f;
            o->scale[2] = 1.0f;
            func_005A5FC0(o, 1);
        } else {
            if (o->variant == 0) {
                o->scale[0] = D_006E6CB0[o->character][0];
                o->scale[1] = D_006E6CB0[o->character][1];
                o->scale[2] = D_006E6CB0[o->character][2];
            } else {
                if (o->variant == 1) {
                    size = D_006E2498[o->unkBB4][0];
                    o->scale[2] = size;
                    o->scale[1] = size;
                } else {
                    size = ((f32 *)(D_00357500[o->unk3][0] + o->unk54D * 0x10))[2];
                    o->scale[2] = size;
                    o->scale[1] = size;
                }
                o->scale[0] = size;
            }
            func_005A5FC0(o, 1);
        }
        o->cueState = 1;
        return;
    case 2:
        o->unkB48 = c->w[0].h.lo;
        o->unkB50 = c->w[1].i;
        o->unkB54 = c->w[2].f;
        o->unkB58 = c->w[3].f;
        o->unkB5C = c->w[4].f;
        o->unkB60 = c->w[5].i;
        o->unkB4C = D_0035FFD0.sets[c->w[0].h.hi].id;
        return;
    case 3:
        sprintf(name, D_0070A230, D_003065AA[0], D_0035FFD0.a, c->w[0].h.hi, (s8)(o->variant == 0 ? o->character + 1 : 0));
        resolve_named_AFS_member_start_archive_three_and_unpause_candidate(2, name);
        claim_and_bind_face_motion_instance_candidate(o, c->w[1].h.lo, D_0035FFD0.a, c->w[0].h.hi);
        return;
    case 4:
        o->castsShadow = c->w[4].i;
        return;
    case 5:
        o->unkB64 = c->w[0].h.lo;
        o->unkB66 = c->w[0].h.hi;
        o->unkB68 = c->w[1].h.lo;
        o->unkC50 = o->unkB64;
        return;
    case 6:
        o->unkB70 = c->w[0].f;
        o->unkB6C = c->w[2].f;
        o->unkB6E = c->w[1].f;
        o->unkB74 = c->w[4].i;
        o->unkB78 = c->w[5].i;
        return;
    default:
        o->cueState = 0;
        return;
    }
}
#endif

/* A collision proxy of class zero: what it does to the actor that touched it (a pending interaction, or a timed task). */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                /* 0x2 */
    u8 player;              /* 0x3 */
    u8 pad4[0x92 - 0x4];
    s16 yaw;                /* 0x92 */
    u8 pad94[0xAB9 - 0x94];
    s8 unkAB9;              /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    s8 unkABB;              /* 0xABB */
    Vec3 target;            /* 0xABC */
    s32 unkAC8;             /* 0xAC8 */
    u8 padACC[0xB99 - 0xACC];
    u8 unkB99;              /* 0xB99 */
} ProxyActor;

typedef struct {
    u8 pad0[0x34 - 0x0];
    void * actor;           /* 0x34 */
    u8 pad38[0x44 - 0x38];
    s32 matrix;             /* 0x44 */
    s32 yaw;                /* 0x48 */
    s32 kind;               /* 0x4C */
    s32 mode1;              /* 0x50 */
    s32 id1;                /* 0x54 */
    s32 mode2;              /* 0x58 */
    s32 id2;                /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 pose;               /* 0x78 */
} ProxyCmd;


extern Vec3 D_006D7810[];
extern Vec3 D_006D7840;
extern Vec3 D_006D7860;
extern Vec3 D_006D7880[];
extern Vec3 D_006D78B0;
extern Vec3 D_006D78C0;
extern Vec3 D_006D7600[];
extern Vec3 D_006D6D90;
extern void (*D_006D67AC[])(Job *j);
extern void (*D_006D67B0[])(Job *j);
s32 is_idle(void);
void flmatGetTrans(f32 *out, const f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void flvecNormalize(f32 *v);
void flvecCopy(f32 *dst, const f32 *src);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);

#define POSE_MATRIX(i) ((f32 *)(D_00470090 + ((i) << 6) + 0xB20))

#ifdef NON_MATCHING /* draft, same behaviour: the original writes the flag blocks out in each case (427 against 574 instructions) */
/* Sets an event flag (mode 1) or a player flag for the player who touched it (mode 2). */
static void ApplyProxyFlag(s32 mode, s32 id, ProxyActor *a) {
    switch (mode) {
    case 1:
        EvFlag_PutAsOurs(id, 1);
        break;
    case 2:
        if (is_idle() == 1) {
            PlayerFlag_Put(id, 1, a->player);
        } else {
            PlayerFlag_Put(id, 1, 0);
        }
        break;
    }
}

/* Runs a class-zero collision proxy on its actor: kinds 3 and 4 start a timed task, 2 14 13 26 27 31 33 and 34 aim
   the actor at the proxy and (for some) set flags, and all but 3 and 4 then publish the kind as the actor's pending
   interaction. */
void collision_proxy_dispatch_class_zero_pending_interaction_or_task_mode_candidate(ProxyCmd *c) {
    f32 mat[16];
    f32 spB0[3];
    f32 spC0[3];
    f32 spD0[3];
    f32 spE0[3];
    Vec3 forward = D_006D6D90;
    ProxyActor *a = c->actor;
    u8 who;
    s32 slot;
    s32 pose;

    if (a->unk2 != 0) {
        return;
    }
    who = 0;
    if (is_idle() == 1) {
        who = a->player;
    }
    func_00340310(0, c->yaw, 0, mat);
    flmatGetTrans(spC0, POSE_MATRIX(c->pose));
    switch (c->kind) {
    case 2:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        flvecApplyMat33(spE0, &D_006D7810[a->unkB99].x, mat);
        func_003404F0(spB0, spC0, spE0);
        flvecNormalize(spE0);
        func_00340310(0, a->yaw, 0, mat);
        flvecApplyMat33(spD0, &forward.x, mat);
        if (flvecInnerProduct(spE0, spD0) <= 0.0f) {
            flvecCopy(&a->target.x, spB0);
            publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
        }
        break;
    case 3:
        slot = c->id1;
        memset(&D_00387670[who][slot], 0, 0x110);
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 4, D_006D67B0[0], a->player);
        D_00387670[who][slot].args[0] = c->mode1;
        D_00387670[who][slot].args[1] = (s32)c;
        return;
    case 4:
        slot = c->id1;
        memset(&D_00387670[who][slot], 0, 0x110);
        install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(slot, 3, D_006D67AC[0], a->player);
        D_00387670[who][slot].args[0] = c->mode1;
        D_00387670[who][slot].args[1] = (s32)c;
        return;
    case 14:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        a->unkAB9 = 0x13;
        flvecApplyMat33(spE0, &D_006D7840.x, mat);
        func_003404F0(&a->target.x, spC0, spE0);
        ApplyProxyFlag(c->mode1, c->id1, a);
        ApplyProxyFlag(c->mode2, c->id2, a);
        publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
        break;
    case 13:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        a->unkAB9 = 0x13;
        flvecApplyMat33(spE0, &D_006D7860.x, mat);
        func_003404F0(&a->target.x, spC0, spE0);
        ApplyProxyFlag(c->mode1, c->id1, a);
        ApplyProxyFlag(c->mode2, c->id2, a);
        publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
        break;
    case 26:
    case 27:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        pose = a->unkB99 + (c->kind - 0x1A) * 2;
        flvecApplyMat33(spE0, &D_006D7880[pose].x, POSE_MATRIX(c->pose));
        func_003404F0(&a->target.x, spC0, spE0);
        publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
        break;
    case 31:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        flvecApplyMat33(spE0, &D_006D78B0.x, POSE_MATRIX(c->pose));
        func_003404F0(&a->target.x, spC0, spE0);
        publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
        break;
    case 33:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        a->unkAB9 = 0x2E;
        flmatGetTrans(spC0, POSE_MATRIX(c->pose));
        flvecApplyMat33(spE0, &D_006D7600[c->matrix].x, POSE_MATRIX(c->pose));
        func_003404F0(&a->target.x, spC0, spE0);
        ApplyProxyFlag(c->mode1, c->id1, a);
        ApplyProxyFlag(c->mode2, c->id2, a);
        publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
        break;
    case 34:
        a->unkAC8 = c->yaw;
        a->unkABB = c->pose;
        flvecApplyMat33(spE0, &D_006D78C0.x, POSE_MATRIX(c->pose));
        func_003404F0(spB0, spC0, spE0);
        flvecNormalize(spE0);
        func_00340310(0, a->yaw, 0, mat);
        flvecApplyMat33(spD0, &forward.x, mat);
        if (flvecInnerProduct(spE0, spD0) <= 0.0f) {
            flvecCopy(&a->target.x, spB0);
            ApplyProxyFlag(c->mode1, c->id1, a);
            ApplyProxyFlag(c->mode2, c->id2, a);
            publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
        }
        break;
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 15:
    case 16:
        publish_actor_pending_interaction_code_candidate(a, (u8)c->kind);
        break;
    }
}
#endif

/* A spinning effect that waits a random time, then falls (and optionally flies sideways) while its parts are redrawn. */
typedef struct {
    u8 pad0[0x1 - 0x0];
    s8 visible;             /* 0x1 */
    u8 pad2[0x3 - 0x2];
    u8 kind;                /* 0x3 */
    u8 pad4[0x8 - 0x4];
    u8 step;                /* 0x8 */
    u8 delay;               /* 0x9 */
    u8 padA[0xB - 0xA];
    u8 flightFrames;        /* 0xB */
    u8 padC[0xE - 0xC];
    s16 life;               /* 0xE */
    s16 age;                /* 0x10 */
    u8 pad12[0x31 - 0x12];
    u8 nparts;              /* 0x31 */
    u8 pad32[0x38 - 0x32];
    Vec3 pos;               /* 0x38 */
    Vec3 target;            /* 0x44 */
    u8 pad50[0x90 - 0x50];
    s16 angleX;             /* 0x90 */
    s16 angleY;             /* 0x92 */
    s16 angleZ;             /* 0x94 */
    u8 pad96[0x9A - 0x96];
    s16 spinStep;           /* 0x9A */
    u8 pad9C[0xC0 - 0x9C];
    Vec3 velocity;          /* 0xC0 */
    Vec3 accel;             /* 0xCC */
    u8 padD8[0xF4 - 0xD8];
    s8 partDrawn[16];       /* 0xF4 */
    u8 pad104[0x114 - 0x104];
    s16 partIds[16];        /* 0x114 */
    void * parts[16];       /* 0x134 */
    u8 pad174[0x1F4 - 0x174];
    void * source;          /* 0x1F4 */
    s32 sourceId;           /* 0x1F8 */
    u8 pad1FC[0x200 - 0x1FC];
    u32 flags;              /* 0x200 */
    u8 pad204[0x250 - 0x204];
} SpinEffect;


s8 sample_child_transform_with_flags_and_actor_offsets_candidate(SpinEffect *p, s32 part, s16 id, s32 a);
void release_render_work_child_matrix_records_candidate(SpinEffect *p);
void func_00620530(SpinEffect *p);

/* Waits a random number of frames, then spins and falls until its life runs out (with a sideways flight that is
   reseeded with a new fall speed when the flight ends). */
#ifdef NON_MATCHING /* draft, same behaviour: register choice differs (162 against 162 instructions) */
void update_random_delayed_spinning_effect_with_optional_horizontal_flight_and_reseeded_descent(SpinEffect *o) {
    s32 i;

    switch (o->step) {
    case 0:
        o->step++;
        o->delay = func_001ADEF0(1) % 5;
        o->kind = 0x12;
        o->visible = 0;
        o->flags |= 0x8000;
        o->sourceId = *(s32 *)((u8 *)o->source + 0x18);
        o->pos = o->target;
        o->angleZ = 0;
        o->angleX = 0;
        o->angleY = func_001ADEF0(1);
        o->spinStep = (func_001ADEF0(1) & 0xFFF) - 0x800;
        /* fall through */
    case 1:
        if (o->delay != 0) {
            o->delay--;
            return;
        }
        o->step = 2;
        o->visible = 1;
        /* fall through */
    case 2:
        if (o->life < 0) {
            release_render_work_child_matrix_records_candidate(o);
            func_00620530(o);
            return;
        }
        o->angleY += o->spinStep;
        o->target.y += o->velocity.y;
        o->velocity.y += o->accel.y;
        if (o->flightFrames != 0) {
            o->target.x += o->velocity.x;
            o->velocity.x += o->accel.x;
            o->target.z += o->velocity.z;
            o->velocity.z += o->accel.z;
            o->flightFrames--;
            if (o->flightFrames == 0) {
                o->velocity.y = (f32)((func_001ADEF0(1) & 0x3F) + 0x30) / -30.0f;
                o->accel.y = (f32)(func_001ADEF0(1) & 0x3F) / -300.0f;
            }
        }
        for (i = 0; i < o->nparts; i++) {
            o->partDrawn[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(o, (s32)o->parts[i], o->partIds[i], 0xA);
        }
        o->life -= 2;
        o->age += 2;
        return;
    }
}
#endif

/* An auxiliary actor (a partner's helper) and the table of its kinds. */
typedef struct {
    s8 active;              /* 0x0 */
    u8 pad1[0x2 - 0x1];
    s8 unk2;                /* 0x2 */
    u8 slot;                /* 0x3 */
    u8 type;                /* 0x4 */
    u8 pad5[0x14 - 0x5];
    void * update;          /* 0x14 */
    void * draw;            /* 0x18 */
    u8 pad1C[0x34 - 0x1C];
    u8 * model;             /* 0x34 */
    f32 pos[3];             /* 0x38 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3];           /* 0x90 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];           /* 0xB4 */
    u8 padC0[0xD8 - 0xC0];
    s32 unkD8[3];           /* 0xD8 */
    s32 unkE4[3];           /* 0xE4 */
    f32 unkF0;              /* 0xF0 */
    s8 partShown[16];       /* 0xF4 */
    u8 pad104[0x1A8 - 0x104];
    s32 shadow;             /* 0x1A8 */
    Vec4 unk1AC;            /* 0x1AC */
    Vec4 unk1BC;            /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8;             /* 0x1D8 */
    void * unk1DC;          /* 0x1DC */
    u8 pad1E0[0x1E2 - 0x1E0];
    u16 room;               /* 0x1E2 */
    u8 pad1E4[0x514 - 0x1E4];
    void * unk514;          /* 0x514 */
    void * unk518;          /* 0x518 */
    void * unk51C;          /* 0x51C */
    u8 pad520[0x524 - 0x520];
    s8 unk524;              /* 0x524 */
    u8 pad525[0x544 - 0x525];
    u16 health;             /* 0x544 */
    s16 healthMax;          /* 0x546 */
    u8 pad548[0x54D - 0x548];
    u8 mode;                /* 0x54D */
    u8 pad54E[0xAA8 - 0x54E];
    f32 unkAA8;             /* 0xAA8 */
    u8 padAAC[0xAB0 - 0xAAC];
    s32 unkAB0;             /* 0xAB0 */
    u8 padAB4[0xAEC - 0xAB4];
    u8 unkAEC[4];           /* 0xAEC */
    u8 padAF0[0xB98 - 0xAF0];
    s8 character;           /* 0xB98 */
    u8 unkB99;              /* 0xB99 */
    u8 unkB9A;              /* 0xB9A */
    u8 padB9B[0xBA4 - 0xB9B];
    u32 flagsBA4;           /* 0xBA4 */
    u8 padBA8[0xBB4 - 0xBA8];
    s16 variant;            /* 0xBB4 */
    u8 padBB6[0xCB8 - 0xBB6];
    void * unkCB8;          /* 0xCB8 */
    u8 padCBC[0xFB4 - 0xCBC];
    u8 child;               /* 0xFB4 */
    u8 padFB5[0xFD7 - 0xFB5];
    s8 unkFD7;              /* 0xFD7 */
    u8 padFD8[0xFE0 - 0xFD8];
} AuxActor;

typedef struct {
    u8 unk0[2];
    u8 unk2;            /* 0x02: its B99 */
    u8 unk3;            /* 0x03: its B9A */
    u8 tableIndex;      /* 0x04: its entry in D_006E2480 and D_004A8180 */
    u8 unk5;
    u16 health;         /* 0x06 */
    f32 scale;          /* 0x08 */
    f32 unkC;           /* 0x0C */
    u8 unk10[4];
} AuxKind;

extern AuxKind D_006E2490[];
extern s32 D_006E2480[];
extern s32 D_006E7C30[];
extern Vec4 **D_006E7C50[];
extern u8 D_00341EB0[];
extern u8 D_003F3090[][0x1468];
extern u8 D_0048D990[];
extern u8 D_004A8180[][0x1F44];
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern s32 D_0023AE88;
AuxActor *Npc_Alloc(s32 back);
u8 claim_first_of_four_auxiliary_actor_attachment_slots(void);
void prepare_actor_transient_frame_fields_and_run_core_state_motion_helpers_candidate(void *o);
void compact_resource_heap_around_two_parameterized_load_calls_candidate(u8 slot, u8 model, u8 a, u8 b);

/* Creates an auxiliary actor of kind `kind` (health, size and look from D_006E2490); mode 1 also claims one of the
   four attachment slots. Returns NULL when no actor is free. */
#ifdef NON_MATCHING /* draft, same behaviour: register choice differs (179 against 178 instructions) */
AuxActor *construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot(s16 kind, u8 mode) {
    AuxActor *o = Npc_Alloc(1);
    AuxKind *k;
    Vec4 **look;
    u8 i;

    if (o == NULL) {
        return NULL;
    }
    k = &D_006E2490[(u16)kind];
    o->active = 1;
    o->character = k->unk2 != 0 ? 5 : 3;
    o->variant = kind;
    o->type = k->unk2 != 0 ? 5 : 3;
    o->unk2 = 1;
    o->update = prepare_actor_transient_frame_fields_and_run_core_state_motion_helpers_candidate;
    o->draw = D_00341EB0;
    o->model = D_003F3090[o->slot];
    o->mode = mode;
    if (mode == 1) {
        o->child = claim_first_of_four_auxiliary_actor_attachment_slots();
    } else {
        o->child = 0xFF;
    }
    compact_resource_heap_around_two_parameterized_load_calls_candidate(o->slot, (u8)o->variant, o->mode, o->child);
    o->unkB99 = k->unk2;
    o->unkB9A = k->unk3;
    o->health = k->health;
    o->healthMax = o->health;
    o->unkAA8 = k->unkC;
    for (i = 0; i < *(u16 *)(o->model + 0x812); i++) {
        o->partShown[i] = 1;
    }
    if (o->mode != 1) {
        o->partShown[1] = 0;
    }
    o->pos[2] = 0;
    o->pos[1] = 0;
    o->pos[0] = 0;
    o->angle[2] = 0;
    o->angle[1] = 0;
    o->angle[0] = 0;
    o->scale[2] = k->scale;
    o->scale[1] = k->scale;
    o->scale[0] = k->scale;
    o->unkD8[2] = 0;
    o->unkD8[1] = 0;
    o->unkD8[0] = 0;
    o->unkE4[2] = 0;
    o->unkE4[1] = 0;
    o->unkE4[0] = 0;
    o->unkF0 = 1.0f;
    o->shadow = D_006E7C30[0];
    look = D_006E7C50[0];
    o->unk1AC = **look;
    o->unk1BC = o->unk1AC;
    o->unkCB8 = *look;
    o->unkAB0 = D_0023AE88;
    o->unk1D8 = D_006E2480[k->tableIndex];
    o->unk1DC = o->unkAEC;
    o->flagsBA4 |= 2;
    o->unk514 = D_0048D990;
    o->unk518 = o->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
    o->unk524 = 1;
    o->unk51C = D_004A8180[o->type];
    o->room = D_003065AA[1];
    o->unkFD7 = 1;
    return o;
}
#endif

/* The front of every actor record (players, NPCs, things): in use, visible, and where it stands. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 pad2[0x38 - 2];
    f32 pos[3];         /* 0x38 */
} Occupant;

typedef struct {
    f32 v[8][2];
} FootprintOffsets;

extern FootprintOffsets D_006E5880;     /* the eight points around an actor that count as its footprint (x, z) */
extern u32 D_00710C00[][3];             /* the room grid's cells in use this frame: a bit per row cell */
extern u32 D_00711080[96][3];           /* the room grid's cells the room itself takes */
extern f32 D_00395EA4[];                /* the room's floor height */
extern u8 D_003E8230[10][0x1170];
extern u8 D_003FFCA0[50][0xD90];
s32 RoomObj_GetCell(s32 *xy, f32 *pos);
void *memcpy(void *dst, const void *src, u32 n);

#ifdef NON_MATCHING /* draft, same behaviour: the original writes the cell marking out for each of the three lists (69 against 258 instructions) */
/* Marks the grid cells under an actor's footprint, when it stands near the floor. */
static void MarkOccupiedCells(Occupant *o, FootprintOffsets *offsets) {
    s32 cell[2];
    f32 probe[3];
    s32 k;

    if (o->active == 0 || o->visible == 0) {
        return;
    }
    if ((s32)(1.0f + (o->pos[1] - D_00395EA4[0])) / 50 != 0) {
        return;
    }
    for (k = 0; k < 8; k++) {
        probe[0] = o->pos[0] + offsets->v[k][0];
        probe[2] = o->pos[2] + offsets->v[k][1];
        if (RoomObj_GetCell(cell, probe) != 0) {
            D_00710C00[cell[0]][cell[1] >> 5] |= 1 << (cell[1] & 0x1F);
        }
    }
}

/* Each frame, starts the combined room grid from the room's own cells and adds the cells every player, NPC and thing
   stands on. */
void rebuild_room_grid_combined_object_and_actor_occupancy_candidate(void) {
    FootprintOffsets offsets = D_006E5880;
    s32 i;

    memcpy(D_00710C00, D_00711080, 0x480);
    for (i = 0; i < 8; i++) {
        MarkOccupiedCells((Occupant *)&D_00476DD0[i], &offsets);
    }
    for (i = 0; i < 10; i++) {
        MarkOccupiedCells((Occupant *)D_003E8230[i], &offsets);
    }
    for (i = 0; i < 50; i++) {
        MarkOccupiedCells((Occupant *)D_003FFCA0[i], &offsets);
    }
}
#endif

/* Room grid objects that can be pushed: the slot's cell and size, and the grid's size and padded mask of taken cells
   (the mask has a one-cell border, so cell (x, y) is mask cell (x + 1, y + 1)). */
typedef struct {
    s8 used;                /* 0x0 */
    u8 pad1[0x18 - 0x1];
    s8 x;                   /* 0x18 */
    s8 y;                   /* 0x19 */
    u8 pad1A[0x1F - 0x1A];
    s8 w;                   /* 0x1F */
    u8 pad20[0x21 - 0x20];
    s8 h;                   /* 0x21 */
    u8 pad22[0x3C - 0x22];
} GridSlot;

typedef struct {
    u8 pad0[0xC - 0x0];
    s16 width;              /* 0xC */
    s16 height;             /* 0xE */
    u8 pad10[0x490 - 0x10];
    u32 taken[96][3];       /* 0x490 */
} GridDef;


extern GridSlot D_00395720[32];
extern GridDef D_00395EA0;
s8 RoomObj_AtCell(s8 x, s8 y);

/* Whether the object in slot id can move one cell towards dir (1 +y, 2 +x, 4 -y, 8 -x): the strip of mask cells it
   would enter is free and no other slot takes the matching real cells. */
#ifdef NON_MATCHING /* draft, same behaviour: register choice and loop shape differ (269 against 256 instructions) */
s32 test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(s32 id, s32 dir) {
    GridSlot *s = &D_00395720[(u8)id & 0x1F];
    s8 px;
    s8 py;
    s8 edge;
    s8 c;
    s32 n;

    if (s->used == 0) {
        return 0;
    }
    if (s->x < 0 || s->x >= D_00395EA0.width) {
        return 0;
    }
    if (s->y < 0 || s->y >= D_00395EA0.height) {
        return 0;
    }
    px = s->x + 1;
    py = s->y + 1;
    switch ((u8)dir) {
    case 2:
        edge = px + s->w;
        c = py;
        for (n = 0; n < s->h; n++, c++) {
            if (D_00395EA0.taken[edge][c >> 5] & (1 << (c & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(edge - 1, c - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 1:
        edge = py + s->h;
        c = px;
        for (n = 0; n < s->w; n++, c++) {
            if (D_00395EA0.taken[c][edge >> 5] & (1 << (edge & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(c - 1, edge - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 8:
        edge = px - 1;
        c = py;
        for (n = 0; n < s->h; n++, c++) {
            if (D_00395EA0.taken[edge][c >> 5] & (1 << (c & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(edge - 1, c - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 4:
        edge = py - 1;
        c = px;
        for (n = 0; n < s->w; n++, c++) {
            if (D_00395EA0.taken[c][edge >> 5] & (1 << (edge & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(c - 1, edge - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    default:
        return 0;
    }
}
#endif

/* A cutscene light's key record, and the block of values its light work starts from (0x34 bytes). */
typedef struct {
    u8 pad0[0x1 - 0x0];
    u8 unk1;                /* 0x1 */
    u16 time;               /* 0x2 */
    s16 flags;              /* 0x4 */
    s16 list;               /* 0x6 */
    Vec3 pos;               /* 0x8 */
    Vec3 unk14;             /* 0x14 */
    f32 unk20;              /* 0x20 */
    u8 colorA[3];           /* 0x24 */
    u8 pad27[0x28 - 0x27];
    u8 colorB[3];           /* 0x28 */
    u8 pad2B[0x2C - 0x2B];
    f32 unk2C;              /* 0x2C */
} LightKey;


typedef struct {
    f32 colorA[4];
    f32 colorB[4];
    f32 pos[3];
    f32 unk2C;
    f32 unk20;
} LightStart;

extern LightKey *D_0035FE60[][2];       /* per light: the key record of each of its two lists */
extern u8 *D_007122A0[32];              /* the light works */
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);

/* Binds a light's key record in list 0 (or just remembers it for list 1): the colours as 0 to 1 values, the position,
   the floor class under it and a kind chosen by the record's low bit. */
#ifdef NON_MATCHING /* draft, same behaviour: register choice and store order differ (166 against 172 instructions) */
void bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(LightKey *m, s8 i) {
    LightStart start;
    u8 floorClass;
    u8 *work;

    if (m->list != 0) {
        D_0035FE60[i][1] = m;
        return;
    }
    D_0035FE60[i][0] = m;
    if (m == NULL) {
        return;
    }
    start.colorA[0] = m->colorA[0] / 255.0f;
    start.colorA[1] = m->colorA[1] / 255.0f;
    start.colorA[2] = m->colorA[2] / 255.0f;
    start.colorA[3] = 0;
    start.colorB[0] = m->colorB[0] / 255.0f;
    start.colorB[1] = m->colorB[1] / 255.0f;
    start.colorB[2] = m->colorB[2] / 255.0f;
    start.colorB[3] = 0;
    start.pos[0] = m->pos.x;
    start.pos[1] = m->pos.y;
    start.pos[2] = m->pos.z;
    start.unk20 = m->unk20;
    start.unk2C = m->unk2C;
    query_floor_height_and_return_class_with_local_scratch_candidate(start.pos, &floorClass, 0xFF);
    work = D_007122A0[i & 0x1F];
    memcpy(work + 4, &start, 0x34);
    work[1] = floorClass;
    work[2] = (m->flags & 1) + 2;
}
#endif

/* The light work: the floor class and kind, then the block of values (see LightStart). */
typedef struct {
    u8 unk0;
    u8 floorClass;      /* 0x01 */
    u8 kind;            /* 0x02: 2 mirrors the block into D_0023BF58's work */
    u8 unk3;
    LightStart v;       /* 0x04 */
} LightWork;

extern LightWork *D_0023BF58;
extern u8 D_0030659C[];
void func_003415E0(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);

/* Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours,
   radius and the last value in even steps), or fixed to the key when it is the last. */
#ifdef NON_MATCHING /* draft, same behaviour: register choice and float order differ (431 against 473 instructions) */
void interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(s8 i) {
    LightKey *key = D_0035FE60[i][0];
    LightKey *next;
    LightWork *work;
    LightStart *v;
    f32 steps;
    f32 t;

    if (key == NULL) {
        return;
    }
    if (D_0035FE60[i][1] == NULL) {
        return;
    }
    work = (LightWork *)D_007122A0[i & 0x1F];
    if (work == NULL) {
        return;
    }
    v = &work->v;
    next = key + 1;
    if (next->time == 0xFFFF) {
        v->pos[0] = key->pos.x;
        v->pos[1] = key->pos.y;
        v->pos[2] = key->pos.z;
        query_floor_height_and_return_class_with_local_scratch_candidate(v->pos, &work->floorClass, 0xFF);
        v->unk20 = key->unk20;
        v->colorA[0] = key->colorA[0] / 255.0f;
        v->colorA[1] = key->colorA[1] / 255.0f;
        v->colorA[2] = key->colorA[2] / 255.0f;
        v->colorB[0] = key->colorB[0] / 255.0f;
        v->colorB[1] = key->colorB[1] / 255.0f;
        v->colorB[2] = key->colorB[2] / 255.0f;
        v->unk2C = key->unk2C;
    } else {
        steps = next->time - key->time;
        if (steps == 0.0f) {
            t = 1.0f;
        } else {
            t = (f32)(D_0035FFD0.frames - key->time) / steps;
        }
        func_003415E0(t, &key->pos.x, &key->unk14.x, &next->pos.x, v->pos);
        query_floor_height_and_return_class_with_local_scratch_candidate(v->pos, &work->floorClass, 0xFF);
        if (D_0030659C[0] != 0) {
            steps /= 2.0f;
        }
        if (steps > 1.0f) {
            v->unk20 += (next->unk20 - key->unk20) / steps;
            v->colorA[0] += ((f32)next->colorA[0] - (f32)key->colorA[0]) / 255.0f / steps;
            v->colorA[1] += ((f32)next->colorA[1] - (f32)key->colorA[1]) / 255.0f / steps;
            v->colorA[2] += ((f32)next->colorA[2] - (f32)key->colorA[2]) / 255.0f / steps;
            v->colorB[0] += ((f32)next->colorB[0] - (f32)key->colorB[0]) / 255.0f / steps;
            v->colorB[1] += ((f32)next->colorB[1] - (f32)key->colorB[1]) / 255.0f / steps;
            v->colorB[2] += ((f32)next->colorB[2] - (f32)key->colorB[2]) / 255.0f / steps;
            v->unk2C += (next->unk2C - key->unk2C) / steps;
        }
    }
    if (work->kind == 2) {
        D_0023BF58->floorClass = work->floorClass;
        memcpy(&D_0023BF58->v, v, 0x34);
    }
    if (D_0035FE60[i][1]->unk1 == 0) {
        v->unk2C = 0.0f;
    }
}
#endif

/* A curve task that drives a model slot's matrix from ten channels of keyframes (three angles, three offsets, and a
   sound id): one channel's keyframes and the task. */
typedef struct {
    f32 value;          /* 0x00 */
    s32 time;           /* 0x04: the frame it is reached at; -1 ends the list */
} CurveKey;

typedef struct {
    CurveKey *keys;     /* 0x00: NULL when the channel has no keys */
    s32 commit;         /* 0x04: (channel 0) copy the matrix back to the slot at the end */
} CurveChannel;

typedef struct {
    u8 pad0[0x6 - 0x0];
    u8 slot;                /* 0x6 */
    u8 pad7[0x8 - 0x7];
    u8 step;                /* 0x8 */
    u8 pad9[0xC - 0x9];
    s16 time;               /* 0xC */
    s16 unkE;               /* 0xE */
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    CurveChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    Mat44 pose;             /* 0x30 */
} CurveTask;


void flmatInit(f32 *m);
void flmatMul33(f32 *out, const f32 *a, const f32 *b);
void build_matrix_basis_yxz_rotation_candidate(f32 rx, f32 ry, f32 rz, f32 *m);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
s32 func_005436F0(void *t);

#define SLOT_POSE(i) ((Mat44 *)(D_00470090 + ((i) << 6) + 0xB20))

#ifdef NON_MATCHING /* draft, same behaviour: the original writes the matrix copies out (203 against 207 instructions) */
/* After a delay, steps ten keyframe channels one frame at a time to turn and move a model slot's matrix; when every
   channel is past its last key it ends, writing the matrix back to the slot if asked. */
void tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate(CurveTask *t) {
    f32 chan[10];
    f32 rot[16];
    CurveChannel *ch;
    CurveKey *k;
    s32 i;
    s8 finished;

    switch (t->step) {
    case 0:
        t->delay--;
        if (t->delay >= 0) {
            return;
        }
        t->time = 0;
        t->unkE = 0;
        t->delay = 0;
        t->step++;
        t->pose = *SLOT_POSE(t->slot);
        /* fall through */
    case 1:
        ch = t->channels;
        finished = 0;
        memset(chan, 0, sizeof(chan));
        for (i = 0; i < 10; i++, ch++) {
            k = ch->keys;
            if (k == NULL) {
                finished++;
                continue;
            }
            while (k[1].time != -1 && t->time >= k[1].time) {
                k++;
            }
            if (k[1].time == -1) {
                finished++;
                chan[i] = k->value;
            } else {
                chan[i] = (k[1].value - k->value) * (f32)(t->time - k->time) / (f32)(k[1].time - k->time) + k->value;
            }
            if (i == 9 && t->time == k->time) {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->pose.m[3][0], (s32)chan[9]);
            }
        }
        t->time++;
        flmatInit(rot);
        build_matrix_basis_yxz_rotation_candidate(chan[0], chan[1], chan[2], rot);
        flmatInit(&t->pose.m[0][0]);
        flmatMul33(&t->pose.m[0][0], rot, &SLOT_POSE(t->slot)->m[0][0]);
        t->pose.m[3][0] = SLOT_POSE(t->slot)->m[3][0] + chan[3];
        t->pose.m[3][1] = SLOT_POSE(t->slot)->m[3][1] + chan[4];
        t->pose.m[3][2] = SLOT_POSE(t->slot)->m[3][2] + chan[5];
        t->pose.m[3][3] = SLOT_POSE(t->slot)->m[3][3];
        if (finished == 10) {
            t->step = 2;
        }
        return;
    case 2:
        if (t->channels[0].commit != 0) {
            *SLOT_POSE(t->slot) = t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        return;
    }
}
#endif

/* A cutscene's scene record (a linked list) and the actor that is placed from the last one of a category. */
typedef struct SceneRec {
    u8 pad0[0x28 - 0x0];
    struct SceneRec *next;  /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    u8 type;                /* 0x30 */
    u8 pad31[0x40 - 0x31];
    s32 category;           /* 0x40 */
    u8 pad44[0x4C - 0x44];
    Vec3 pos;               /* 0x4C */
    s32 yaw;                /* 0x58 */
    u8 pad5C[0x6C - 0x5C];
    u32 kind;               /* 0x6C */
    u32 timer;              /* 0x70 */
    u8 pad74[0x78 - 0x74];
    s32 pose;               /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    u16 flag;               /* 0x86 */
} SceneRec;

typedef struct {
    u8 pad0[0x38 - 0x0];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x92 */
    u8 pad94[0xAB8 - 0x94];
    s8 placed;              /* 0xAB8 */
    u8 action;              /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    s8 unkABB;              /* 0xABB */
    Vec3 target;            /* 0xABC */
    s32 unkAC8;             /* 0xAC8 */
    f32 unkACC;             /* 0xACC */
    u8 padAD0[0xB99 - 0xAD0];
    u8 unkB99;              /* 0xB99 */
} PlacedActor;


extern SceneRec *D_0023BD90;
extern u8 D_006D6D70[];
extern Vec3 D_006D7720[];
extern Vec3 D_006D7780[];

#ifdef NON_MATCHING /* draft, same behaviour: the original writes the similar cases out (185 against 227 instructions) */
/* Places an actor where the last scene record of a category says (position, facing, action and timer by the record's
   kind) and sets the record's event flag; kind 6 also publishes interaction 0xB. */
void place_actor_from_last_matching_category_one_scene_record_candidate(PlacedActor *o, s32 category) {
    SceneRec *rec;
    SceneRec *last = NULL;
    f32 mat[16];
    f32 dir[3];

    if (D_0023BD88 == 0x80) {
        return;
    }
    for (rec = D_0023BD90; rec != NULL; rec = rec->next) {
        if (rec->type == 1 && rec->category == (u8)category) {
            last = rec;
        }
    }
    if (last == NULL) {
        return;
    }
    o->action = D_006D6D70[last->kind];
    if (last->flag != 0xFFFF) {
        EvFlag_PutAsOurs(last->flag, 1);
        o->action = 0x31;
    }
    switch (last->kind) {
    case 0:
    case 7:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        o->target = last->pos;
        o->pos = o->target;
        o->unkACC = last->timer;
        break;
    case 1:
        o->unkAC8 = last->yaw - 0x8000;
        o->yaw = last->yaw - 0x8000;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7720[o->unkB99].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = 0.0f;
        o->unkABB = last->pose;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7780[o->unkB99].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = last->timer;
        break;
    case 6:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        o->target = last->pos;
        o->pos = o->target;
        publish_actor_pending_interaction_code_candidate(o, 0xB);
        return;
    }
    o->placed = 1;
}
#endif

s32 count_other_visual_state8_actors_sharing_room_object_id_candidate(DrawObjFull *o);
s8 get_room_grid_object_type_signed_parameter4_candidate(u8 type, s32 a);
s8 get_room_grid_object_type_primary_request_threshold_candidate(u8 type);
s32 classify_actor_room_grid_object_direction_interaction_candidate(s32 id, DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);

#ifdef NON_MATCHING /* draft, same behaviour: the original writes the two end sequences out at each use (108 against 275 instructions) */
/* Lets go of the room object the actor pushes: back to the first action with the stop motion. */
static void ReleaseRoomObject(DrawObjFull *o) {
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
    activate_actor_animation_track_banks(o);
}

/* Keeps hold of the room object: waits in action 1, step 0xAF. */
static void HoldRoomObject(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0xAF;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Decides, from the server's answer (online) or the number of other actors sharing the room object, whether the actor
   keeps pushing it or lets go. Returns 1 when the actor changed action, else 0. */
s32 route_room_object_request_count_and_direction_states_candidate(DrawObjFull *o) {
    s8 limit;

    if (o->unkCB0 == 0) {
        ReleaseRoomObject(o);
        return 1;
    }
    if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
        o->unkB34 = 0;
    }
    if (o->unkB34 == 2) {
        o->unkB34 = 0;
        switch (classify_actor_room_grid_object_direction_interaction_candidate(o->unkCB0, o)) {
        case 0:
        case 2:
        case 3:
        case 4:
            FIELD(o, s8, 0xBBD) = 0;
            ReleaseRoomObject(o);
            return 1;
        case 1:
            HoldRoomObject(o);
            return 1;
        default:
            return 0;
        }
    }
    if (o->unkB34 != 1) {
        if (o->unkC != 0) {
            o->unkC--;
            return 0;
        }
        FIELD(o, s8, 0xBBD) = 0;
        ReleaseRoomObject(o);
        return 1;
    }
    o->unkB34 = 0;
    limit = get_room_grid_object_type_signed_parameter4_candidate(o->unkCB0, 1);
    if (limit < (u8)count_other_visual_state8_actors_sharing_room_object_id_candidate(o) + 1) {
        FIELD(o, s8, 0xBBD) = 0;
        ReleaseRoomObject(o);
        return 1;
    }
    limit = get_room_grid_object_type_primary_request_threshold_candidate(o->unkCB0);
    if ((u8)count_other_visual_state8_actors_sharing_room_object_id_candidate(o) + 1 < limit) {
        FIELD(o, s8, 0xBBD) = 0;
        ReleaseRoomObject(o);
        return 1;
    }
    HoldRoomObject(o);
    return 1;
}
#endif
