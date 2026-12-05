// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BF4C90 func_00723D78
#define func_00BF5C98 func_00728348
#include "pes6/https/decode_context.h"

// src: PES6 src/overlays/https/func_00BEBBD8.c func_00BEBBD8
s32 func_0071ACC0(DecodeContext *state, DecodeInput *input) {
    s32 status;

    func_00BF5C98(&state->field04, 0, 0x18);
    status = func_00BF4C90(&state->allocations);
    if (status == 0)
        state->input = input;
    return status;
}
