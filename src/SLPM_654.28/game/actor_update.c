/* GAME.BIN: per-enemy-type update wrappers: refresh the previous position while in one particular state, run the
   shared step (build_up_alignment_quaternion_for_one_or_two_modes_candidate), then the type's own update. */

#include "actor.h"

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(void *a, void *b, s32 c);
void commit_actor_61c3e0_surface_pose_and_consume_extra_displacements_candidate(Actor *a);
void func_00629B30(Actor *a);
void consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(Actor *a);

void refresh_actor_61c3e0_surface_basis_and_commit_pose_candidate(Actor *a) {
    if (a->state == 1 && a->substate == 15) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(a->unkD18, a->unkD00, a->unkBA3);
    commit_actor_61c3e0_surface_pose_and_consume_extra_displacements_candidate(a);
}

void refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix(Actor *a) {
    if (a->state == 1 && a->substate == 15) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(a->unkD18, a->unkD00, a->unkBA3);
    func_00629B30(a);
}

void refresh_actor_6c_alignment_quaternion_and_commit_movement_candidate(Actor *a) {
    if (a->state == 1 && a->substate == 7) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(a->unkD18, a->unkD00, a->unkBA3);
    consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(a);
}
