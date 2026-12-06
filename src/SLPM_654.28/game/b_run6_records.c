/* GAME.BIN (File 1 only): effect binding, record dispatchers and resource pair ticks */

#include "common.h"
#include "ver.h"
#include "thing.h"

s32 choose_record_interaction_substate_or_prepare_route_relocation(void);
s32 service_record_route_substates_waits_point_progress_and_pose_transitions(s32 a, s32 b);
s32 initialize_record_relocation_wait_and_resource_refresh_timers_candidate(void);
s32 func_0069C4C0(s32 a, s32 b);

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0xBB0 - 0xB];
    u8 idA;
    u8 idB;
} PairView;

extern u8 D_00470930[];

u8 resolve_resource_byte_id_table32(s32 n);

typedef struct {
    u8 pad0[1];
    s8 mode;
    u8 pad2[8];
    u8 step;
    u8 padB[0x544 - 0xB];
    s16 unk544;
    u8 pad546[0xBB0 - 0x546];
    u8 idA;
    u8 idB;
} PairViewB;

s32 dispatch_record_pair_query_only_when_gate_byte_zero_candidate(s32 a, s32 b, s32 gate, s32 mode) {
    s32 ret = 0;
    s32 m = mode & 0xFF;

    if (m == 0) {
        if (gate & 0xFF) {
            ret = 0;
        } else {
            ret = choose_record_interaction_substate_or_prepare_route_relocation();
        }
    }
    if (m == 1) {
        if (gate & 0xFF) {
            return ret;
        }
        ret = service_record_route_substates_waits_point_progress_and_pose_transitions(a, b);
        return ret;
    }
    return ret;
}

s32 dispatch_record_relocation_queries_when_auxiliary_gate_zero_candidate(s32 a, s32 b, s32 gate, s32 mode) {
    s32 ret = 0;
    s32 m = mode & 0xFF;

    if (m == 0) {
        if (gate & 0xFF) {
            ret = 0;
        } else {
            ret = initialize_record_relocation_wait_and_resource_refresh_timers_candidate();
        }
    }
    if (m == 1) {
        if (gate & 0xFF) {
            return ret;
        }
        ret = func_0069C4C0(a, b);
        return ret;
    }
    return ret;
}

void tick_actor_6d75d0_active_resource_pair_visibility_candidate(Thing *t) {
    PairView *v = (PairView *)t;

    switch (v->step) {
    case 0:
        v->step++;
        v->idA = resolve_resource_byte_id_table32(0);
        v->idB = resolve_resource_byte_id_table32(1);
        break;
    default:
        break;
    }
    if (v->idA != 0xFF) {
        D_00470930[v->idA] = 1;
    }
    if (v->idB != 0xFF) {
        D_00470930[v->idB] = 0;
    }
}

void tick_actor_6d75d0_variant_one_terminal_resource_pair_candidate(Thing *t) {
    PairViewB *v = (PairViewB *)t;

    switch (v->step) {
    case 0:
        v->step++;
        v->mode = 0;
        v->unk544 = 0;
        v->idA = resolve_resource_byte_id_table32(0);
        v->idB = resolve_resource_byte_id_table32(1);
        break;
    default:
        break;
    }
    if (v->idA != 0xFF) {
        D_00470930[v->idA] = 0;
    }
    if (v->idB != 0xFF) {
        D_00470930[v->idB] = 1;
    }
}
