#include "common.h"
#include "script.h"

/* match: File 2's ScriptVM is 0x10 bytes longer before `cur`, so the running thread is the byte at 0x491291 (the
   original reads it through an absolute address, not through D_0048BE70). */
#define SCRIPT_CUR (*(u8 *)0x491291)
extern u32 D_0048AC10[];
extern u32 D_0048ACD0[];
void Script_SkipFalseIf(void);

s32 script_op_condition_byte_index_flag_bank(u32 *args);
s32 script_op_condition_flag_bank_4b9a80(u32 *args);

s32 script_op_condition_byte_index_flag_bank(u32 *args) {
    u8 n = args[0];
    u8 v = args[1];
    s32 k;
    u32 *w;

    D_0048BE70.unk78[SCRIPT_CUR]++;
    if (v != 0) {
        k = n;
        w = (u32 *)((u8 *)D_0048ACD0 + (k >> 5) * 4);
        if ((*w & (1 << (k & 0x1F))) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        k = n;
        w = (u32 *)((u8 *)D_0048ACD0 + (k >> 5) * 4);
        if (*w & (1 << (k & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

s32 script_op_condition_flag_bank_4b9a80(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[SCRIPT_CUR]++;
    if (v != 0) {
        if (((1 << (n & 0x1F)) & D_0048AC10[n >> 5]) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1 << (n & 0x1F)) & D_0048AC10[n >> 5]) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}
