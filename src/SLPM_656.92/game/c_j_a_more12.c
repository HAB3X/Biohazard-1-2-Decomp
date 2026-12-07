#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;
extern ActionWeaponRow D_006E5940[];
extern s16 D_003967F4[][0x1E];
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
s32 interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(DrawObjFull *o);
s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o);
extern u32 D_006E6C70[];
void Char_RunAction(DrawObjFull *o);
s32 consume_control_requests_then_choose_d0_d1_or_primary_three_state14(DrawObjFull *o);
s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o);
s32 interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(DrawObjFull *o);

s32 consume_control_requests_then_choose_d0_d1_or_primary_three_state14(DrawObjFull *o) {
    u32 f;

    if (actor_primary_transition_disabled_zero_stub_f680(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = FIELD(o, u32, 0xF90);
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = 0xD0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = 0xD1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (FIELD(o, u32, 0xF88) & 0x440) {
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
    return 0;
}

s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o) {
    u8 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if (FIELD(o, u32, 0xBC4) >= D_006E6C70[o->unkB98]) {
            o->act[2] = 0xFF;
        } else if (!(o->ctrl.cur & 0x10)) {
            o->act[2] = 0xFF;
        }
        break;
    case 5:
        if (FIELD(o, u32, 0xBC4) < D_006E6C70[o->unkB98]) {
            f = *(u8 *)((s32)o + 0xCEA);
            if ((f & 0x80) && (f & 0x40)) {
                FIELD(o, u8, 0xCEA) = f | 0x20;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_RunAction(o);
                return 1;
            }
        }
        break;
    }
    return 0;
}

s32 interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        f = FIELD(o, u32, 0xF90);
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (D_003967F4[o->unkC7C][0] == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((FIELD(o, u8, 0xCEA) & 0x80) != 0) {
        if ((FIELD(o, u32, 0xF90) & 0x440) == 0) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
            return 1;
        }
    }
    return 0;
}
