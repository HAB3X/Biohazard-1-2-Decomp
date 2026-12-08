/* GAME.BIN (File 1 only): a script condition on the selected player. */

#include "common.h"
#include "object.h"
#include "script.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];

void Script_SkipFalseIf(void);

/* Script condition: skips the false branch when the selected actor has flag 0x80 set. */
s32 script_op_condition_selected_actor(u32 *args) {
    s32 v = args[0];

    D_0048BE70.unk78[(u8)D_0048BE70.cur]++;
    if (v == 0) {
        if (D_00476DD0[D_0048BF7D[0]].unkBA0 & 0x80) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}
