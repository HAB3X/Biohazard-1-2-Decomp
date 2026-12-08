/* GAME.BIN: callback tasks that run the four-digit code entry and its children. */

#include "common.h"
#include "ver.h"
#include "object.h"

void edit_four_digit_task_values_and_cursor_from_input_candidate(void *task, s32 limit, s32 value, s32 messageIndex);
void *create_callback_task(void *owner, void *fn);
s32 resolve_resource_byte_id_table32(u8 id);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
void animate_x_rotation_child_and_clear_two_parent_signal_halfwords_candidate(void);
void animate_x_rotation_child_with_terminal_ack_flag_candidate(void);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
u16 func_001ADEF0(s32 n);
void animate_z_translation_child_through_three_parent_acknowledgements_candidate(void);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 id, u16 duration);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *task, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 message, u16 color);
void display_indexed_task_message_without_extra_parameter_candidate(s32 index, s32 a);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(void *lines, s32 a, s32 b, s32 x, s32 y);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *task, s8 yes, s8 no);
s32 compare_four_task_digit_bytes_against_code(void *task, u8 *code);
void clear_current_notification_and_refresh_camera_view_dispatch_candidate(void);
s32 request_mode0_spk_text_with_explicit_lifetime_priority_one(u16 id, s32 frames);
void close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0(void *task);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
extern int sprintf(char *, const char *, ...);
s32 set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate(u8 *j, u8 v, s32 mode);
void display_two_cached_confirmation_strings_candidate(u16 color);
char *func_006AB9D0(s32 id);
char *get_resident_interaction_prompt_string_unchecked_candidate(s32 id);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(s32 text, s32 life, s32 prio);

/* One character cell of the code line: a style and a two-byte character code. */
typedef struct CodeCell {
    u8 style;           /* 0x00: 0x31 selected, 0x37 not */
    u8 unk1;
    u8 hi;              /* 0x02 */
    u8 lo;              /* 0x03 */
    u8 unk4[2];
} CodeCell;

typedef struct CodeLine {
    u8 unk0[8];
    CodeCell cell[4];   /* 0x08 */
} CodeLine;

extern s16 D_00472F90[0x80][0x18];
extern u32 D_0048AD90[];        /* pad buttons pressed */
extern u8 D_0048BF7D[];
extern DrawObjFull D_00476DD0[];
extern u8 D_0048C019[];
extern u32 D_0048AC14[];
extern u8 D_003AEF55[];
extern CodeLine *D_0070E2A4[];
extern u8 D_0023A820;
extern u8 D_0023A821;

/* Reads the value through a call so the original's compare comes out (see the match note on rewrite_code_line). */
static inline u32 IdU32(u32 v) {
    return v;
}
extern u8 D_006D5CC0[][4];
extern u8 D_0030659C[];
extern u8 D_0048C01D[];
extern u8 D_0048AEA9[];
extern u16 D_0048BE02[];
extern u8 D_00709CB0[];

typedef struct ChildModes {
    u8 mode[4];
} ChildModes;
extern ChildModes D_0023A81C;     /* 0, 1, 1, 0 */

typedef struct PoseBlock {
    u32 w[16];
} PoseBlock;

/* The model slots' pose records (0x40 bytes each, from 0xB20). */
typedef struct PoseTable {
    u8 unk0[0xB20];
    PoseBlock pose[1];
} PoseTable;

extern PoseTable D_470090;

/* A child task this one starts (the pose children also carry a copy of the model's pose from 0x30). */
typedef struct WatchChild {
    u8 unk0[4];
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 slot;            /* 0x06: the model slot */
    u8 unk7;
    u8 unk8;            /* 0x08 */
    u8 unk9[2];
    u8 unkB;            /* 0x0B */
    s16 unkC;           /* 0x0C */
    s16 unkE;           /* 0x0E */
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u8 unk14[0x1C];
    PoseBlock pose;     /* 0x30 */
} WatchChild;

/* What the task watches: the halfword D_00472F90[row][col]. */
typedef struct WatchData {
    s32 flag;           /* 0x00: the event flag set when it ends */
    s32 last;           /* 0x04: the value last seen */
    u8 childId;         /* 0x08 */
    u8 unk9[3];
    s32 row;            /* 0x0C */
    s32 col;            /* 0x10 */
    u8 unk14[4];
    WatchChild *child;  /* 0x18 */
    u8 unk1C[0xC];
    u8 unk28;           /* 0x28 */
    u8 unk29;           /* 0x29 */
} WatchData;

typedef struct WatchTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 unk6;            /* 0x06 */
    u8 unk7[0x59];
    WatchData data;     /* 0x60 */
} WatchTask;

typedef struct HandshakeChild {
    u8 unk0[4];
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 unk6;            /* 0x06 */
    u8 unk7[0xB];
    s16 unk12;          /* 0x12 */
} HandshakeChild;

typedef struct HandshakeData {
    s32 flag;           /* 0x00: the event flag set when it ends */
    u8 unk4[4];
    s32 base;           /* 0x08: the first of the four resource ids */
    u8 unkC[0xC];
    HandshakeChild *kids[4]; /* 0x18 */
    u8 started;         /* 0x28: children started */
    u8 acked;           /* 0x29: acknowledgements counted */
} HandshakeData;

typedef struct HandshakeTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[4];
    s8 timer;           /* 0x09 */
    u8 unkA[0x56];
    HandshakeData data; /* 0x60 */
} HandshakeTask;

typedef struct CodeEntryTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[7];
    s16 timer;          /* 0x0C */
    u8 unkE[4];
    s16 cursor;         /* 0x12 */
    s16 digits[4];      /* 0x14 */
    u8 unk1C[0x44];
    s32 flag;           /* 0x60: the event flag set when the code is right */
    s32 unk64;
    s32 unk68;
    s32 unk6C;          /* 0x6C: the notification shown */
    s32 text;           /* 0x70: the message in use, then 0 or 1 */
} CodeEntryTask;

/* Redraws the four-digit code line: the cell under the cursor gets the selected style and every cell the character code of its digit. */
/* match: the cursor goes through an identity inline so the compare is built as the original does. */
void rewrite_code_line(CodeEntryTask *task) {
    u16 code;
    u16 base;
    s32 i;
    CodeLine *line = D_0070E2A4[0];

    for (i = 0; i < 4; i++) {
        line->cell[i].style = IdU32(task->cursor) == i ? 0x31 : 0x37;
        base = (u16)(D_0023A820 << 8) | D_0023A821;
        code = base + (u8)task->digits[i];

        line->cell[i].hi = code >> 8;
        line->cell[i].lo = code;
    }
}

/* The item whose text is shown. */
typedef struct ItemTextTarget {
    u8 unk0[0x3C];
    u8 unk3C;           /* 0x3C */
} ItemTextTarget;

typedef struct ItemTextData {
    s32 itemId;         /* 0x00 */
    ItemTextTarget *target; /* 0x04 */
} ItemTextData;

typedef struct ItemTextTask {
    u8 unk0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 unk5[0x5B];
    ItemTextData data;  /* 0x60 */
} ItemTextTask;

/* A byte of each player record (D_00476DD0 + 0x10D4), in a table of players' size. */
typedef struct PlayerByte {
    u8 value;
    u8 unk1[0x10DF];
} PlayerByte;

extern PlayerByte D_004778A4[];

/* Task that follows a halfword of the room table D_00472F90 (cleared by the pad's 0x1000 and 0x2000 buttons): it starts a child that animates while the value stays above 0, pings it when the value changes, and sets an event flag once the child has finished. */
void update_halfword_watch_task(WatchTask *task) {
    WatchData *d = &task->data;
    WatchChild *child;
    u32 pad;
    s32 value;

    switch (task->step) {
    case 0:
        task->step++;
        d->unk28 = 0;
        d->unk29 = 0;
        d->last = D_00472F90[d->row][d->col];
        if ((child = create_callback_task(task, animate_x_rotation_child_and_clear_two_parent_signal_halfwords_candidate)) != NULL) {
            child->slot = resolve_resource_byte_id_table32(d->childId);
            child->unk4 = 0;
            d->child = child;
            d->unk28++;
        }
        break;
    case 1:
        pad = D_0048AD90[0];
        if (pad & 0x1000) {
            D_00472F90[d->row][d->col] = 0;
        }
        if (pad & 0x2000) {
            D_00472F90[d->row][d->col] = 0;
        }
        value = D_00472F90[d->row][d->col];
        if (value <= 0) {
            task->step++;
        } else {
            if (d->last != value) {
                child = d->child;
                child->unk10 = 1;
                child->unk12 = 1;
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x13);
            }
            d->last = D_00472F90[d->row][d->col];
        }
        break;
    case 2:
        if (d->child->unk12 == 0 && task->unk6 == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(task);
        }
        break;
    }
}

/* Task that follows a halfword of the room table D_00472F90 and drives one pose child: it copies the model's pose into the child when the value drops to 0 or changes, twitches it now and then while it holds, and sets an event flag when the countdown ends. */
void update_pose_watch_task(WatchTask *task) {
    PoseTable *poses = &D_470090;
    WatchData *d = &task->data;
    WatchChild *child;
    s32 value;

    switch (task->step) {
    case 0:
        task->step++;
        d->unk28 = 0;
        d->unk29 = 0;
        d->last = D_00472F90[d->row][d->col];
        task->unk6 = 0x22;
        if ((child = create_callback_task(task, animate_x_rotation_child_with_terminal_ack_flag_candidate)) != NULL) {
            child->slot = resolve_resource_byte_id_table32(d->childId);
            child->unk4 = 2;
            d->child = child;
        } else {
            Job_Clear(task);
        }
        break;
    case 1:
        value = D_00472F90[d->row][d->col];
        child = d->child;
        if (value <= 0) {
            task->step++;
            child->unkC = 0;
            child->unkE = 0;
            child->pose = poses->pose[child->slot];
            bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
            child->unk4 = 1;
            child->unk8 = 1;
            child->unkB = 1;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x16 + (func_001ADEF0(1) & 1));
        } else if (d->last != value) {
            child->unkC = 0;
            child->unkE = 0;
            child->pose = poses->pose[child->slot];
            bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
            child->unk4 = 0;
            child->unkB = 1;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x16 + (func_001ADEF0(1) & 1));
        } else if (child->unkB == 0 && child->unk4 == 3) {
            if ((s16)(func_001ADEF0(1) % 0x80) == 1) {
                child->unkC = 0;
                child->unkE = 0;
                child->pose = poses->pose[child->slot];
                bind_model_slot_to_external_pose_and_copy_current_pose(child->slot, &child->pose);
                child->unk4 = 2;
                *(u8 *)&child->unkC = 1;
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x7E + (func_001ADEF0(1) & 1));
            } else {
                child->unk4 = 3;
            }
        }
        d->last = D_00472F90[d->row][d->col];
        break;
    case 2:
        task->unk6--;
        if (task->unk6 == 0) {
            EvFlag_PutAsOurs(d->flag, 1);
            Job_Clear(task);
        }
        break;
    }
}

/* Starts four z-translation children and steps through their three acknowledgements, with a sound after the first two, then waits and sets its event flag. */
void update_four_child_handshake_task(HandshakeTask *task) {
    ChildModes modes = D_0023A81C;
    s16 i;
    s16 delay;
    HandshakeChild *child;
    HandshakeData *d = &task->data;

    switch (task->step) {
    case 0:
        task->step++;
        d->started = 0;
        d->acked = 0;
        delay = D_0030659C[0] ? 0x78 : 0xF0;
        for (i = 0; i < 4; i++) {
            if ((child = create_callback_task(task, animate_z_translation_child_through_three_parent_acknowledgements_candidate)) != NULL) {
                child->unk6 = resolve_resource_byte_id_table32((u8)(d->base + i));
                child->unk4 = modes.mode[i];
                child->unk12 = delay;
                d->kids[i] = child;
                d->started++;
            }
        }
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x19);
        break;
    case 1:
        if (d->acked == d->started) {
            task->step++;
            for (i = 0; i < 4; i++) {
                if (d->kids[i] == NULL) {
                    d->acked++;
                }
            }
        }
        break;
    case 2:
        if (d->acked == d->started * 2) {
            task->step++;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x1A);
            for (i = 0; i < 4; i++) {
                if (d->kids[i] == NULL) {
                    d->acked++;
                }
            }
        }
        break;
    case 3:
        if (d->acked >= d->started * 3) {
            task->step++;
            task->timer = D_0030659C[0] ? 0x258 : 0x4B0;
        }
        break;
    case 4:
        if (task->timer == 0) {
            task->step++;
            d->flag = 0x78;
            EvFlag_PutAsOurs(d->flag, 1);
        }
        task->timer--;
        break;
    case 5:
        Job_Clear(task);
        break;
    }
}

/* Four-digit code entry task: confirms, lets the player type the digits, then compares them with one of four codes chosen by the pad buttons; a right code sets the event flag, a wrong one ends the task. */
void update_code_entry_task(CodeEntryTask *task) {
    s32 sel;
    s16 n;

    if ((D_00476DD0[D_0048BF7D[0]].unkBA0 & 0x20000) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        task->step = 6;
    }
    switch (task->step) {
    case 0:
        task->step++;
        task->unk6C = 0x17;
        publish_selected_notification_ID_duration_and_active_record_candidate(task->unk6C, 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        task->cursor = task->digits[0] = task->digits[1] = task->digits[2] = task->digits[3] = 0;
        rewrite_code_line(task);
        display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
        break;
    case 1:
        if (tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 6) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(task->text + 1, 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(task->text, 1);
        }
        break;
    case 2:
        edit_four_digit_task_values_and_cursor_from_input_candidate(task, 9, 6, task->text + 1);
        break;
    case 3:
        D_0048C019[0] = 3;
        sel = 0;
        if (D_0048AC14[0] & 2) {
            sel = 1;
        }
        if (D_0048AC14[0] & 4) {
            sel = 2;
        }
        if (D_0048AC14[0] & 8) {
            sel = 3;
        }
        if (compare_four_task_digit_bytes_against_code(task, D_006D5CC0[sel]) == 1) {
            EvFlag_PutAsOurs(task->unk64, 1);
            clear_current_notification_and_refresh_camera_view_dispatch_candidate();
            task->step = 4;
            task->timer = 0x78;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0x4F);
            task->text = 1;
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0xB9);
            request_mode0_spk_text_with_explicit_lifetime_priority_one(task->text, 0x3C);
        } else {
            task->step = 5;
            task->text = 0;
            request_mode0_spk_text_with_explicit_lifetime_priority_one(task->text, 0x3C);
        }
        break;
    case 4:
        D_0048C019[0] = 3;
        n = task->timer - 1;
        task->timer = n;
        if (n < 0) {
            close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0(task);
        }
        break;
    case 5:
    case 6:
        if (D_003AEF55[0] == 0x17) {
            clear_current_notification_and_refresh_camera_view_dispatch_candidate();
        }
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
        PlayerFlag_Put(task->flag, 0, ((u8 *)task)[0x100]);
        Job_Clear(task);
        break;
    }
}

/* Task of a special item's text: asks for confirmation, shows the item's name and prompts, then records the consumed item id and releases itself. */
void update_item_text_task(ItemTextTask *task) {
    ItemTextData *d = &task->data;
    char text[0x100];
    DrawObjFull *player;
    char *name;

    set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate((u8 *)task, 3, 1);
    if (D_0048C01D[0] != 0) {
        task->step = 3;
    }
    task->unk3 = 3;
    player = &D_00476DD0[D_0048BF7D[0]];
    switch (task->step) {
    case 0:
        task->step = 1;
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 3);
        display_two_cached_confirmation_strings_candidate(1);
        name = func_006AB9D0(d->itemId);
        if (name != NULL) {
            sprintf(text, (char *)D_00709CB0, name, get_resident_interaction_prompt_string_unchecked_candidate(0x1D));
        }
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, 0x50, 0x17C, 1, 0x18, text);
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, 0x50, 0x198, 1, 0x18, get_resident_interaction_prompt_string_unchecked_candidate(0x1E));
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 5);
        D_004778A4[D_0048BF7D[0]].value = 2;
        break;
    case 2:
        D_0048BE02[D_0048AEA9[0]] = d->itemId;
        D_0048AEA9[0]++;
        d->target->unk3C = 0;
        task->step = 3;
        request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(0x1F, 0x3C, 2);
        break;
    case 3:
        publish_actor_pending_interaction_code_candidate(player, 0);
        Job_Clear(task);
        break;
    }
}
