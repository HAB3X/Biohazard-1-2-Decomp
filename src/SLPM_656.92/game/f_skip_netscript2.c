#include "common.h"
#include "ver.h"
#include "script.h"

/* The running thread of the script VM: File 2 keeps it at 0xF1 (File 1: 0xE1). */
#define CUR_THREAD() (*((u8 *)&D_0048BE70 + 0xF1))

s32 query_first_context_selected_script_flag_family(u32 n);

/* Online script op 0xE3: skips the next block unless flag args[0] of the first context equals args[1]. */
s32 script_op_e3_condition_first_context_flag_candidate(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[CUR_THREAD()]++;
    if (v != 0) {
        if (query_first_context_selected_script_flag_family(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_first_context_selected_script_flag_family(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}
