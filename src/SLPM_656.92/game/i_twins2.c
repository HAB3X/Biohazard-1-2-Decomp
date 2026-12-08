#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* An actor that traces along its support direction: the mode byte at 0xBBB and the direction at 0xD18. */
typedef struct {
    u8 pad000[0xBBB];
    u8 mode; /* 0xBBB */
    u8 padBBC[0xD18 - 0xBBC];
    f32 dir[3]; /* 0xD18 */
} SupportActorF2;

s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void tick_actor_6d6de0_scenario16_wait_for_flag_candidate(ActorF2 *a);
void tick_actor_6d6de0_approach_fixed_scenario_position_candidate(ActorF2 *a);
void finish_actor_6d6de0_scenario_sequence_after_fcc_clear_candidate(ActorF2 *a);

/* Returns the requested kind while the peer is within that kind's range, and 0 once it is out of range. */
s32 filter_kind_by_distance(ActorF2 *a, s32 kind) {
    if (*(s16 *)((a->unkC43 << 1) + (s32)a + 0xC00) < 0xFA) { /* match: only the integer address form compiled */
        return kind;
    }
    switch ((u8)kind) {
    case 1:
        if (a->unkBEC <= 300.0f) {
            return 1;
        }
        break;
    case 2:
        if (a->unkBEC <= 150.0f) {
            return 2;
        }
        break;
    case 3:
        if (a->unkBEC <= 200.0f) {
            return 3;
        }
        break;
    }
    return 0;
}

/* Runs the scenario 0x16 sequence step selected by the actor's phase (0x1168); other scenarios just restart the held state. */
void dispatch_actor_6d6de0_scenario16_sequence_candidate(ActorF2 *a) {
    if (a->unk1E2 == 0x16) {
        switch (a->unk1168) {
        case 0:
            tick_actor_6d6de0_scenario16_wait_for_flag_candidate(a);
            break;
        case 1:
            tick_actor_6d6de0_approach_fixed_scenario_position_candidate(a);
            break;
        case 2:
            finish_actor_6d6de0_scenario_sequence_after_fcc_clear_candidate(a);
            break;
        case 3:
            ActorF2_EnterState(a, 0);
            break;
        }
    } else {
        ActorF2_EnterState(a, 0);
    }
}

/* Traces a segment 100 units against the actor's support direction (0xD18) and, when the hit is a floor contact (kind
   bits 0 and 20) and the mode byte at 0xBBB is 1, snaps the position to the hit offset by that direction and copies it to the previous position. */
void snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0(ActorF2 *a) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    SupportActorF2 *v = (SupportActorF2 *)a;

    if (v->mode == 1) {
        to[0] = a->pos[0] - 100.0f * v->dir[0];
        to[1] = a->pos[1] - v->dir[1];
        to[2] = a->pos[2] - 100.0f * v->dir[2];
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(a->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
            func_003404F0(a->pos, hit, v->dir);
            *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
        }
    }
}
