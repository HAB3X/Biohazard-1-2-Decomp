#include "common.h"
#include "script.h"
#include "zonerec.h"

/* match: File 2's ScriptVM is 0x10 bytes longer before `cur`, so the running thread is the byte at 0x491291 (the
   original reads it through an absolute address, not through D_0048BE70). */
#define SCRIPT_CUR (*(u8 *)0x491291)

s32 classify_timed_claim_slot_against_local(s32 n);
void Script_SkipFalseIf(void);

s32 script_op_condition_predicate_equals_one(u32 *args);
s32 script_op_condition_predicate_nonzero(u32 *args);

/* Script condition: skips the following block unless a timed claim slot is held by this player (or is not, if
   negated); returns 2 when it skips. */
s32 script_op_condition_predicate_equals_one(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[SCRIPT_CUR]++;
    if (v != 0) {
        if (classify_timed_claim_slot_against_local(n) != 1) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (classify_timed_claim_slot_against_local(n) == 1) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless a timed claim slot is held (or is not held, if negated);
   returns 2 when it skips. */
s32 script_op_condition_predicate_nonzero(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[SCRIPT_CUR]++;
    if (v != 0) {
        if (classify_timed_claim_slot_against_local(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (classify_timed_claim_slot_against_local(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}
