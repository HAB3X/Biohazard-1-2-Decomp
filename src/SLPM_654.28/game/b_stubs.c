/* GAME.BIN (File 1): small functions that do nothing, return a constant or only hand their object on to the function
   that does the work (the per-kind slots of the actor handler tables). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"

/* The NPC cycle record at 0x10A4 of an NPC (npcs.c). */
typedef struct NpcCycle NpcCycle;

void advance_face_motion_weights_and_apply_node_matrices_candidate(void);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void Npc_FollowPlayer(Npc *n);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(Npc *n);
void collect_unowned_flagged_item_positions(void);
void Job_Clear(void *j);
void DemoCameraRequest(s32 id, s32 bank);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void request_bank2_sound_remapped(f32 *pos, s32 a);
s32 resolve_resource_byte_id_table32(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 slot, void *pose);
void reset_all_128_model_slot_style_words_to_minus_one(void);
void set_remapped_model_slot_style_word(u8 i, s32 v);
void display_indexed_task_message_without_extra_parameter_candidate(s32 index, s32 a);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *task, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 message, u16 color);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *task, s8 yes, s8 no);

/* The 4x4 light puzzle's work area (task + 0x60): which lights each press flips and the lit state. */
typedef struct MaskPuzzleWork {
    s16 start[8];       /* 0x00: the starting patterns */
    u16 toggle[16];     /* 0x10: the lights a press of each cell flips */
    u8 order[4][4];     /* 0x30: cell number of each cursor position */
    s16 unk40;          /* 0x40 */
    u16 lit;            /* 0x42: the lit lights, one bit each */
    u16 prevLit;        /* 0x44 */
    u16 flip;           /* 0x46: the lights the cell under the cursor flips */
    u16 unk48;          /* 0x48 */
    u8 unk4A[2];
    u8 model;           /* 0x4C */
    u8 unk4D[3];
    s32 slot;           /* 0x50 */
    u16 timer;          /* 0x54 */
} MaskPuzzleWork;

typedef struct MaskPuzzleTask {
    u8 unk0[3];
    u8 kind;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 unk5[3];
    s8 timer;           /* 0x08 */
    s8 col;             /* 0x09 */
    s8 row;             /* 0x0A */
    u8 unkB[0x15];
    f32 mtx[16];        /* 0x20 */
    MaskPuzzleWork w;   /* 0x60 */
    u8 unkB8[0x100 - 0xB8];
    u8 player;          /* 0x100 */
} MaskPuzzleTask;

typedef struct {
    f32 m[16];
} Mtx64;

typedef struct {
    u32 status;         /* 0x00 (a player's 0xBA0) */
    u8 unk4[0x10E0 - 4];
} PlayerStatus;

extern PlayerStatus D_00477970[];
extern u8 D_0048BF7D[];
extern u8 D_0048C01A[];
typedef struct {
    u8 unk0[0xB20];
    Mtx64 pose[0x80];   /* 0xB20: per model slot */
} RoomWork;
extern RoomWork D_00470090;
extern u32 D_0048AD90[];
extern u32 D_003063E0[];
extern u32 D_0048C020[];
u16 func_001ADEF0(s32 n);

extern u16 D_00470928[];
extern u8 D_00720BE4[];

/* (empty) */
void func_0064A660(void) {
}

/* Calls advance_face_motion_weights_and_apply_node_matrices_candidate. */
void func_0064A6E0(void) {
    advance_face_motion_weights_and_apply_node_matrices_candidate();
}

/* Returns 0. */
s32 func_0065A0C0(void) {
    return 0;
}

/* Returns 0. */
s32 script_op_secondary_noop_192(void) {
    return 0;
}

/* Calls route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260 with its
   arguments. */
void func_0066F650(Thing *t) {
    route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
}

/* Puts the actor in action 1, substate 4. */
void enter_actor_primary_one_substate_four(Thing *t) {
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 4);
}

/* (empty) */
void func_00683D40(void) {
}

/* Calls Npc_FollowPlayer with its arguments. */
void tail_follow_script_roster_target_6bcba0(Npc *n) {
    Npc_FollowPlayer(n);
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void tail_enter_command_625930_without(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void tail_enter_command_625c50_from_6bda50(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void tail_enter_command_625670_from_6bda50(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void tail_route_actor_motion_10a4_from_6bda50(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6bda50_command_state_four_noop(Npc *n) {
}

/* Clears the actor's selector byte and runs its motion step. */
void clear_actor_selector32(Npc *n) {
    FIELD(n, u8, 0x32) = 0xFF;
    tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(n);
}

/* Returns 0. */
s32 func_0068F680(void) {
    return 0;
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_0068FD00(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_0068FD10(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_0068FD20(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_0068FD30(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_0068FD40(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_00690800(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_00690810(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_00690820(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_00690830(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00690840(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_00692210(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_00692220(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_00692230(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_00692240(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00692250(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_00692ED0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_00692EE0(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_00692EF0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_00692F00(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00692F10(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void actor_6d6de0_saved_transform_restore(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void actor_6d6de0_route_transfer_adapter(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void actor_6d6de0_command_transition_poll(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void actor_6d6de0_related_record_retry(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6d6de0_primary_four_original_noop(Npc *n) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void actor_6ed9c0_restore_saved_transform(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void actor_6ed9c0_route_endpoint_transition(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void actor_6ed9c0_primary_transition_adapter(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void actor_6ed9c0_transition_work10a4_adapter(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6ed9c0_command_four_noop(Npc *n) {
}

/* (empty) */
void actor_6d75d0_variant_callback_original(Npc *n) {
}

/* (empty) */
void scene_context_noop_entry_6ec9f0(void) {
}

/* Calls collect_unowned_flagged_item_positions. */
void collect_world_resource_positions_adapter(void) {
    collect_unowned_flagged_item_positions();
}

/* Calls Job_Clear with its arguments. */
void clear_actor_category_two_record_adapter(void *j) {
    Job_Clear(j);
}

/* Runs the 4x4 light puzzle task: pad presses move a cursor and flip a pattern of lights; all lit sets an event flag. */
void tick_actor_category_four_4x4_xor_mask_puzzle_candidate(MaskPuzzleTask *t) {
    MaskPuzzleWork *w = &t->w;
    RoomWork *rw = &D_00470090;
    s16 i;
    s16 k;
    u16 m;
    u16 p;
    u32 pad;
    f32 dy;
    f32 dz;

    if (D_00477970[D_0048BF7D[0]].status & 0x20000) {
        t->step = 7;
    }
    if (D_0048AD90[2] & 0x40000000) {
        t->step = 0xC;
    }
    switch (t->step) {
    case 0:
        t->step = 1;
        t->kind = 0xD;
        w->start[0] = 0x33CC;
        w->start[1] = -0x661;
        w->start[2] = -0x6FF7;
        w->start[3] = 0x4422;
        w->start[4] = 0x300C;
        w->start[5] = 0xE22;
        w->start[6] = 0;
        w->start[7] = 0x810;
        w->toggle[0] = 0x21;
        w->toggle[1] = 0x52;
        w->toggle[2] = 0xA4;
        w->toggle[3] = 0x48;
        w->toggle[4] = 0x212;
        w->toggle[5] = 0x525;
        w->toggle[6] = 0xA4A;
        w->toggle[7] = 0x484;
        w->toggle[8] = 0x2120;
        w->toggle[9] = 0x5250;
        w->toggle[10] = 0xA4A0;
        w->toggle[11] = 0x4840;
        w->toggle[12] = 0x1200;
        w->toggle[13] = 0x2500;
        w->toggle[14] = 0x4A00;
        w->toggle[15] = 0x8400;
        w->order[0][0] = 0;
        w->order[0][1] = 1;
        w->order[0][2] = 2;
        w->order[0][3] = 3;
        w->order[1][0] = 4;
        w->order[1][1] = 5;
        w->order[1][2] = 6;
        w->order[1][3] = 7;
        w->order[2][0] = 8;
        w->order[2][1] = 9;
        w->order[2][2] = 0xA;
        w->order[2][3] = 0xB;
        w->order[3][0] = 0xC;
        w->order[3][1] = 0xD;
        w->order[3][2] = 0xE;
        w->order[3][3] = 0xF;
        reset_all_128_model_slot_style_words_to_minus_one();
        set_remapped_model_slot_style_word(1, -1);
        set_remapped_model_slot_style_word(2, 0x88888888);
        break;
    case 1:
        t->step = 2;
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, 0x88888888);
        }
        break;
    case 2:
        if (*(u32 *)&D_0048AC10 & 0x20000000) {
            t->step = 3;
            t->timer = 0;
        }
        break;
    case 3:
        k = D_0048C01A[0] * 2;
        i = k + (func_001ADEF0(0) & 1);
        w->lit = w->start[i];
        m = w->lit;
        if (++t->timer < 0xF) {
            for (i = 0; i < 16; m = m >> 1, i++) {
                if ((m & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, (s32)(t->timer * 0x1111111111111111LL + 0x1111111111111111LL));
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
            }
        } else {
            t->step = 4;
        }
        break;
    case 4:
        t->step = 5;
        w->unk40 = 0;
        w->lit = 0;
        w->prevLit = 0;
        w->flip = w->toggle[w->order[t->row][t->col]];
        k = D_0048C01A[0] * 2;
        i = k + (func_001ADEF0(0) & 1);
        w->lit = w->start[i];
        w->unk48 = w->flip;
        w->timer = 0x384;
        m = w->lit;
        for (i = 0; i < 16; m = m >> 1, i++) {
            if ((m & 1) == 1) {
                set_remapped_model_slot_style_word(i + 3, -1);
            } else {
                set_remapped_model_slot_style_word(i + 3, 0x88888888);
            }
        }
        w->slot = resolve_resource_byte_id_table32(w->model) & 0xFF;
        *(Mtx64 *)t->mtx = rw->pose[w->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(w->slot, t->mtx);
        break;
    case 5:
        if (--w->timer <= 0) {
            t->step = 0xB;
            request_bank2_sound_remapped(0, 0xCE);
            display_indexed_task_message_without_extra_parameter_candidate(0x17, 0x28);
            w->timer = 0x3C;
            break;
        }
        if (w->lit == 0xFFFF) {
            t->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            w->timer = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
            break;
        }
        pad = D_003063E0[0];
        if (pad & 1) {
            if (--t->row <= -1) {
                t->row = 0;
            } else {
                DemoCameraRequest(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 2) {
            if (++t->row >= 4) {
                t->row = 3;
            } else {
                DemoCameraRequest(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 4) {
            if (--t->col <= -1) {
                t->col = 0;
            } else {
                DemoCameraRequest(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 8) {
            if (++t->col >= 4) {
                t->col = 3;
            } else {
                DemoCameraRequest(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        }
        if (D_0048C020[0] & 0x20) {
            t->step = 9;
            t->timer = 0;
            w->prevLit = w->lit;
            w->lit = w->lit ^ w->flip;
            request_bank2_sound_remapped(0, 0x9D);
        }
        if (D_0048C020[0] & 0x10) {
            t->step = 6;
            initialize_confirmation_selection_and_register_draw_callback_candidate(t, 1);
        }
        dy = t->row * 8;
        dz = t->col * -12;
        t->mtx[12] = rw->pose[w->slot].m[12];
        t->mtx[13] = rw->pose[w->slot].m[13] - dy;
        t->mtx[14] = rw->pose[w->slot].m[14] + dz;
        t->mtx[15] = rw->pose[w->slot].m[15];
        break;
    case 6:
        tick_confirmation_input_and_route_parent_task_phase_candidate(t, 7, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(0x46, 1);
        break;
    case 7:
        t->step = 0;
        t->timer = 0;
        t->col = 0;
        t->row = 0;
        if (*(u32 *)&D_0048AC10 & 0x20000000) {
            PlayerFlag_Put(0x1D, 0, t->player);
            PlayerFlag_Put(0x1E, 1, t->player);
        }
        w->slot = resolve_resource_byte_id_table32(w->model) & 0xFF;
        *(Mtx64 *)t->mtx = rw->pose[w->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(w->slot, t->mtx);
        break;
    case 8:
        if (--w->timer <= 0) {
            t->step = 0xA;
            EvFlag_PutAsOurs(0x5E, 1);
        }
        break;
    case 9:
        if (++t->timer < 8) {
            m = w->lit;
            p = w->prevLit;
            for (i = 0; i < 16; i++) {
                if ((m & 1) == 1) {
                    if ((p & 1) == 1) {
                        set_remapped_model_slot_style_word(i + 3, -1);
                    } else {
                        set_remapped_model_slot_style_word(i + 3, (s32)(t->timer * 0x1111111111111111LL + 0x8888888888888888ULL));
                    }
                } else if ((p & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, (s32)(-1ULL - t->timer * 0x1111111111111111LL));
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                m = m >> 1;
                p = p >> 1;
            }
        } else {
            t->step = 5;
        }
        break;
    case 10:
        Job_Clear(t);
        break;
    case 11:
        if (--w->timer <= 0) {
            t->step = 7;
        }
        break;
    case 12:
        t->step = 0xA;
        reset_all_128_model_slot_style_words_to_minus_one();
        set_remapped_model_slot_style_word(1, 0x88888888);
        set_remapped_model_slot_style_word(2, -1);
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, -1);
        }
        break;
    case 13:
        t->step = 7;
        break;
    }
}

/* (empty) */
void func_006CCBA0(void) {
}

/* (empty) */
void func_006CCBB0(void) {
}

/* Returns 0. */
s32 return_zero_o2_terminal_adapter(void) {
    return 0;
}

/* Script command: stores its first argument in a global halfword; returns 0. */
s32 script_op_store_global_halfword_49f788(u32 *args) {
    D_00470928[0] = args[0];
    return 0;
}

/* Puts the actor in action 6, substate 0. */
void enter_actor_twenty_step_pose_correction(Thing *t) {
    t->act[0] = 6;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Puts the actor in action 1, substate 0x17. */
void set_actor_primary_one_substate_seventeen(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x17;
}

/* Puts the actor in action 1, substate 0x25 and clears its step. */
void set_actor_primary_one_substate_twenty(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x25;
    t->act[2] = 0;
}

/* Tells whether the NPC's byte at 0xFCC is zero. */
s32 test_actor_signed_fcc_equals_zero(Npc *n) {
    /* match: `!(x != 0)` gives the original's sltu/xori; `x == 0` gives sltiu. */
    return !(FIELD(n, s8, 0xFCC) != 0);
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_command_state_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_room_route_command_two_enable(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_scenario29_command_two_enable(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_related_command_two_enable(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void start_actor_6d6de0_related_record_retry(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_actor_6ed9c0_command_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Puts the actor in action 5, substate 0. */
void enter_primary_five_saved_state(Thing *t) {
    t->act[0] = 5;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Sets the NPC's command state to 2 and shows it. */
void set_command_state_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
}

/* Shows the actor and sets two of its bytes for its second variant. */
void initialize_actor_6d75d0_variant_two_flag(u8 *o) {
    FIELD(o, u8, 0x1) = 1;
    FIELD(o, u8, 0x553) = 0;
    FIELD(o, u8, 0xBB5) = 0x2C;
}

/* Returns a counter minus one. */
s32 func_006AE410(void) {
    return D_00720BE4[0] - 1;
}

/* Hides the actor and sets its flags and selector. */
void func_006BF790(u8 *o) {
    FIELD(o, u8, 0x1) = 0;
    FIELD(o, s16, 0x54A) = 0xF;
    FIELD(o, u8, 0x32) = 0xFF;
}

/* Tells whether bit 0x40 of the actor's byte at 0x143 is set. */
s32 func_006C4DA0(u8 *o) {
    return (FIELD(o, u8, 0x143) & 0x40) != 0;
}

typedef struct {
    union {
        struct {
            u8 type;
            u8 id;
        };
        s16 head;
    };
    s16 x;
    s16 y;
    s16 z;
} PosPoolEntry;

extern PosPoolEntry D_00724030[];
void deactivate_first_position_record(s32 id);

/* Stores a position record in the 64-entry pool, reusing the slot of an active record with the same id, or the first
   free slot, or the last slot after shifting the others down. */
void insert_or_replace_bounded_position_record_by_byte_id_candidate(PosPoolEntry *rec);
#ifdef NON_MATCHING   /* 1 extra word near the start: the original leaves the delay slot of the type-5 test empty (a nop) where this fills it with the li 4; the rest was not compared past that shift */
void insert_or_replace_bounded_position_record_by_byte_id_candidate(PosPoolEntry *rec) {
    PosPoolEntry *e;
    s32 i;
    s32 n;
    PosPoolEntry *src;

    if (rec->type == 5) {
        rec->type = 4;
    }
    for (i = 0, e = D_00724030; i < 0x40; i++, e++) {
        if (e->type & 0x80) {
            if (e->id == rec->id) {
                if ((e->type & 0x7F) != 4) {
                    return;
                }
                deactivate_first_position_record(e->id);
                break;
            }
        } else {
            break;
        }
    }
    if (i >= 0x40) {
        e = D_00724030;
        src = &D_00724030[1];
        for (n = 0; n < 0x3F; n++) {
            s16 h = src->head;
            s16 x = src->x;
            s16 y = src->y;
            s16 z = src->z;
            e->head = h;
            e->x = x;
            e->y = y;
            e->z = z;
            src++;
            e++;
        }
    }
    {
        s16 h = rec->head;
        s16 x = rec->x;
        s16 y = rec->y;
        s16 z = rec->z;
        e->head = h;
        e->x = x;
        e->y = y;
        e->z = z;
    }
    e->type = (e->type & 0x7F) | 0x80;
}
#endif
