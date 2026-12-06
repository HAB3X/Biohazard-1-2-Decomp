/* GAME.BIN: small functions of the actors, the script ops and the room grid objects: a few stores, one test or one call. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

extern u32 D_0048BFA0[];
extern u16 D_003065AA[];
extern u8 *D_006FC680[];
typedef struct { s8 unk0; u8 unk1[0x1D]; u8 unk1E; u8 unk1F[0x3C - 0x1F]; } RoomExtraSlot;

int is_session_submode_1_or_2(void);
void func_005C0CF0(u8 a, u8 *b);
void set_control_gate_4bae8d(void);
void clear_control_gates_and_tail_cleanup_candidate(void);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void request_bank_one_sound_with_optional_position_candidate(f32 *pos, s32 id);

void apply_received_scene_ack_tuple_for_packet_sender_candidate(u8 *p) {
    if (is_session_submode_1_or_2()) {
        func_005C0CF0(p[2], p + 4);
    }
}

s32 script_op_select_paired_control_action(s32 *args) {
    if (args[0] != 0) {
        set_control_gate_4bae8d();
    } else {
        clear_control_gates_and_tail_cleanup_candidate();
    }
    return 0;
}

s32 script_op_clear_extended_flag_bit(u32 *args) {
    u32 n = args[0];

    D_0048BFA0[n >> 5] &= ~(1 << (n & 0x1F));
    return 0;
}

void func_0066F250(Thing *t) {
    if (--t->unkE <= 0) {
        t->act[2]++;
    }
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
}

void request_position_sound_with_scenario_slot_byte_or_event_half_candidate(f32 *pos, u8 slot, u16 extra) {
    request_bank_one_sound_with_optional_position_candidate(pos, extra | D_006FC680[D_003065AA[0]][slot]);
}

void initialize_command_state_one_without_activation_or_phase_reset_candidate(Npc *n) {
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
}
