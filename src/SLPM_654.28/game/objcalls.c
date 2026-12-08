/* GAME.BIN: File 1's seven copies of one function (see src/shared/game/objcalls.c): each runs release_render_work_child_matrix_records_candidate (effects.c)
   and then func_00620530 (pools.c) on the object given, the shape of a matched decomp.me scratch
   (decomp.me/scratch/27Fn0). */

#include "common.h"

typedef struct Obj250L Obj250L;

void release_render_work_child_matrix_records_candidate(Obj250L *p);
s32 func_00620530(Obj250L *p);

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources_slot(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void func_00547DE0(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_slot(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_slot(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void func_0055F840(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources_and_pool_slot_candidate_0055FAF0(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources_and_pool_slot_candidate_005B92F0(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}
