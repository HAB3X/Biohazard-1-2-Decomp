#include "common.h"
#include "script.h"

/* match: File 2's ScriptVM is 0x10 bytes longer before `cur`, so the running thread is the byte at 0x491291 (the
   original reads it through an absolute address, not through D_0048BE70). */
#define SCRIPT_CUR (*(u8 *)0x491291)
extern u32 D_0048AC10[];

void Script_SkipFalseIf(void);

s32 script_op_condition_flag_bank_4b9a80(u32 *args);

/* Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns
   2 when it skips. */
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
