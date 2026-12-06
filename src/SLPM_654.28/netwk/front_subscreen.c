// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* NETWK.BIN: a step of the front end that runs the sub-screen at unk8D0 and leaves it when it asks to go back. */
#include "common.h"
#include "netwk_front.h"

s32 func_005A9A20(NetFrontWork *, u8 *);
void *memset(void *, s32, u32);

/* match: this unit's switch indexes with addi, which mwcc 3.0.3-020716 emits and the default 3.0b52 does not. */
void func_005A9930(NetFrontWork *w) {
    switch (w->unkE) {
    case 0:
        w->unkE = 1;
        memset(w->unk8D0, 0, 0x20);
        func_005A9A20(w, w->unk8D0);
        break;
    case 1:
        switch (func_005A9A20(w, w->unk8D0)) {
        case -2:
            w->unk456 = 1;
            w->unk1 = 0;
            if (w->unk0 == 4) {
                w->unkE = 0;
                w->unkF = 6;
                w->unk10 = 0;
                w->unk11 = 0;
            } else {
                w->unkE = 0;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
            }
            break;
        case -1:
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        }
        break;
    case 2:
        break;
    }
}
