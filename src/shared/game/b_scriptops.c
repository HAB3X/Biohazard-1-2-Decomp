/* GAME.BIN: script ops (s32 op(u32 *args), 0 returned) that only pass their first argument on to the function
   that does the work, or store it. */

#include "common.h"
#include "gamedecl.h"

void stop_stream_channel_and_clear_engine_flag_candidate(s32 stream);
void store_shared_control_byte_by_low8_index_candidate(s32 index, u8 value);

extern u8 D_0048C019[];

s32 script_op_call_1ae190_zero(u32 *args) {
    stop_stream_channel_and_clear_engine_flag_candidate(0);
    return 0;
}

s32 script_op_duplicate_byte_adapter_63f370(u8 *args) {
    store_shared_control_byte_by_low8_index_candidate(args[0], args[0]);
    return 0;
}

s32 script_op_set_global_byte_4bae89_bit1(u32 *args) {
    D_0048C019[0] |= 1;
    return 0;
}
