#include "common.h"
#include "ver.h"
#include "thing.h"

extern s32 D_0048BF38[];
s32 script_op_add_counter_four(u32 *args);
s32 script_op_subtract_counter_four(u32 *args);

s32 script_op_add_counter_four(u32 *args) {
    u32 i = args[0];
    s32 v = args[1];

    if (i > 7) {
        return 0;
    }
    D_0048BF38[i] += v;
    return 0;
}

s32 script_op_subtract_counter_four(u32 *args) {
    u32 i = args[0];
    s32 v = args[1];

    if (i > 7) {
        return 0;
    }
    D_0048BF38[i] -= v;
    return 0;
}
