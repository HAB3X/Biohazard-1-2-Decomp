// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* A request of kind 6 with the slot's block. */

#include "libmc2.h"

Mc2Reply *func_001875D8();
s32 scePrintf();

/* "** PANIC!\n" */
extern char f2_D_00229FF0[];

/* Sends the request; 0 when the connection is not up or the block's first two words are not set. Otherwise gives the
   reply's 8 member. */
s32 func_00187D40(s32 i) {
    s32 req;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    if (D_0027D048[i].unk8.w[0] == 0 || D_0027D048[i].unk8.w[1] == 0) {
        scePrintf(f2_D_00229FF0);
        return 0;
    }
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = D_0027D048[i].unk20;
    D_0027D0C0.unk18 = D_0027D048[i].unk1C;
    D_0027D0C0.unk24 = D_0027D048[i].unk8.w[3];
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 6;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    return func_001875D8()->unk8;
}
