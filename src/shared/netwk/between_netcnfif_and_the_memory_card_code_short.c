/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: unknown, between netcnfif and the memory card code). */
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_ver.h"
typedef long long s64;
typedef unsigned long long u64;

extern s8 D_0062E230[];
extern s8 D_0062E23F[];
extern u8 D_0062E65B[];

void func_005D0820(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == BY_GAME(0x1A, 0x1B))) {
        D_0062E65B[0] = 0;
        D_0062E23F[0] += 1;
    }
}

void func_005D0870(NetResult res) {
    NetFrontWork *w = (NetFrontWork *)D_0062E230;

    if (D_0062E230[0] != 6 && w->unk42B == BY_GAME(0x1B, 0x1C)) {
        w->unk42B = 0;
        w->unkF = 4;
        w->unk10 = 0;
        if (res.val == 0) {
            w->unk967 = 1;
        } else {
            w->unk967 = 2;
        }
    }
}

void McActInit(s32);

void periph_async_state_reset(u8 *s) {
    s[0] = 0;
    s[1] = 0;
    s[4] = 0;
    McActInit(0);
}
