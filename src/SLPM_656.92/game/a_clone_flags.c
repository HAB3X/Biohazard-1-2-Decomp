/* GAME.BIN, File 2 only: functions that File 1 has once, in src/shared/game/flags.c, and File 2 has again at other addresses
   under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
void func_0059D490(void *o, u8 model);
void tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate(void *e);
void tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_00692020(void *e);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, void *m);

void f2_func_0059F8D0(void *o, u8 model);
void func_005432F0(u8 *o, u8 model, u8 b);

/* Only passes on to func_0059D490. */
void f2_func_0059F8D0(void *o, u8 model) {
    func_0059D490(o, model);
}

/* For a player (type 0): a job (tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_00692020) holding room model `model` with b. */
void func_005432F0(u8 *o, u8 model, u8 b) {
    u8 *e;

    if (o[2] == 0 && (e = create_callback_task(0, tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_00692020)) != NULL) {
        bind_model_slot_to_external_pose_and_copy_current_pose(model, e + 0x30);
        e[6] = model;
        e[4] = b;
        FIELD(e, u8 *, 0x28) = o;
    }
}
