#include "common.h"
#include "gamedecl.h"

void func_005479C0(s32 n);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n);
s32 f2_func_0066E500(u32 *args);
s32 f2_func_00671430(u32 *args);

s32 f2_func_0066E500(u32 *args) {
    kill_player_actor(args[0]);
    return 0;
}

s32 f2_func_00671430(u32 *args) {
    set_indexed_upper_scene_render_mask_bit_candidate(args[0]);
    return 0;
}
