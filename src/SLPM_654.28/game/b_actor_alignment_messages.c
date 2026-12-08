/* GAME.BIN (File 1 only): the scripted actor's up alignment and the aux descriptor position message. */

#include "common.h"
#include "thing.h"

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(void *a, void *b, s32 mode);
void consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0064B0F0(Thing *t);

/* Copies the actor's position into its matrix when it is in action 1, substate 0xF, and rebuilds its up-direction
   alignment. */
void refresh_scripted_actor_up_alignment_and_commit_local_world_motion(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 0xF) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + 0xD18, (u8 *)t + 0xD00, FIELD(t, s8, 0xBA3));
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0064B0F0(t);
}
