/* GAME.BIN: script ops (s32 op(u32 *args), 0 returned) that only pass their first argument on to the function
   that does the work, or store it. */

#include "common.h"
#include "gamedecl.h"

void set_bounded_byte_bank_flag(s32 id);
void Map_ShowLevel(s32 n);
void publish_forced_selected_actor_terminal_state_with_optional_partial_state_restore(s32 a);
void func_005479C0(s32 n);
void func_00547A10(s32 n);
void enable_room_grid_object_by_id_and_rebuild_collision_candidate(s32 id);
void disable_room_grid_object_and_release_instance_then_rebuild_candidate(s32 id);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void invalidate_local_registry_ownership_and_route_release_notice(void);

s32 script_op_flag_value_adapter_candidate(u32 *args) {
    set_bounded_byte_bank_flag(args[0]);
    return 0;
}

s32 script_op_flag_value_adapter_5709e0(u32 *args) {
    Map_ShowLevel(args[0]);
    return 0;
}

s32 script_op_store_indexed_byte_4b9d20(u32 *args) {
    D_0048AEB0[args[0]] = args[1];
    return 0;
}

s32 script_op_actor_control_adapter_6671d0(u32 *args) {
    publish_forced_selected_actor_terminal_state_with_optional_partial_state_restore(args[0]);
    return 0;
}

s32 script_op_call_scene_parameter_577ab0(u32 *args) {
    func_005479C0(args[0]);
    return 0;
}

s32 script_op_call_scene_parameter_577b00(u32 *args) {
    func_00547A10(args[0]);
    return 0;
}

s32 script_op_signed_byte_adapter_6ae310(s8 *args) {
    enable_room_grid_object_by_id_and_rebuild_collision_candidate(args[0]);
    return 0;
}

s32 script_op_signed_byte_adapter_6ae390(s8 *args) {
    disable_room_grid_object_and_release_instance_then_rebuild_candidate(args[0]);
    return 0;
}

s32 script_op_word_adapter_5dcb60(u32 *args) {
    clear_indexed_upper_scene_render_mask_bit_candidate(args[0]);
    return 0;
}

s32 script_op_word_adapter_5dcb90(u32 *args) {
    set_indexed_upper_scene_render_mask_bit_candidate(args[0]);
    return 0;
}

s32 script_op_call_681c70(u32 *args) {
    invalidate_local_registry_ownership_and_route_release_notice();
    return 0;
}
