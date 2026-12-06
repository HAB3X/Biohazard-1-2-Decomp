/* NETWK.BIN, File 2: the scenario pick list. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_f2.h"

extern u32 D_00312758[];
extern u8 ClassInfo_by39[];

void *memset(void *, int, unsigned int);
s32 func_005521F0(u16);
s32 func_00552230(u16);

/* Fills the pick list with the scenarios 1 to 11 the player's records and the lobby allow, and picks the first. */
void func_005AC450(NetF2Work *w) {
    s32 mask;
    s32 i;
    s32 k;
    s32 j;

    memset(w->pick, -1, sizeof(w->pick));
    w->picks = 0;
    mask = D_00312758[0] >> 1;
    mask &= func_005521F0(ClassInfo_by39[0] - 1);
    mask |= func_00552230(ClassInfo_by39[0] - 1);
    for (i = 1; i <= 0xB; i++) {
        if (mask & (1 << (i - 1))) {
            w->pick[i] = i;
            w->picks++;
        }
    }
    for (j = 1, k = 0; w->pick[j] < 0; ) {
        j++;
        if (j <= 0) {
            j = 0xB;
        }
        k++;
        if (k > 0x10) {
            j = 1;
            break;
        }
    }
    w->picked = j;
    w->unk6 = w->pick[w->picked];
    w->unk4 = 0;
}
