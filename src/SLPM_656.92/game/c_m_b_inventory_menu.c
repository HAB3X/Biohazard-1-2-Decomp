#include "uiscreen.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_0048BF7E[];
extern u8 D_0048C016[];
void func_006AE930(void);

s32 func_006AEF40(void) {
    DrawObjFull *p;
    s32 me = D_0048BF7D[0];
    u8 sel = D_0023BFBC->sel;

    if (sel != me) {
        return 0;
    }
    p = &D_00476DD0[sel];
    if (p->unkBA0 & 0x140) {
        func_006AE930();
        return 1;
    }
    if (p->unk54F != 9 && D_0048BF7E[0] == 0) {
        func_006AE930();
        return 1;
    }
    if ((D_0048C016[0] & (1 << me)) == 1) {
        func_006AE930();
        return 1;
    }
    return 0;
}
