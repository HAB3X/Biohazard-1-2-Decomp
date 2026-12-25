// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > libmc2_00187F80_f2.c */
/* The read request of kind 1 (its own file: func_00188118 calls it as a void function, which a definition in the
   same file would contradict).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/libmc2.h"

Mc2Reply *func_001876A8();
void *memcpy();

/* Reads pages from a memory card (File 2's copy of _sceMcCoreReadPage2). In: `i`, the card connection; `dst`, where to
   put the data; `sec`, the first page; `n`, how many; `a5`, an option passed to the driver. Out: `n` when read, 0 on
   failure.
   The card code calls it for every read from the card (func_00188118, func_00187460).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00187F80(s32 i, char *dst, s32 sec, s32 n, s32 a5) {
    s32 req;
    Mc2Reply *r;
    char *src;
    char *q;
    s32 k;

    /* Step 1. Nothing plugged in: give up. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    /* Step 2. Fill in the request: which pages, and the card's measurements. */
    D_0027D0C0.unk0 = sec;
    D_0027D0C0.unk4 = n;
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = 0;
    D_0027D0C0.unk24 = a5;
    /* Step 3. Send card command 1, trying until it is taken, and wait for the pages to arrive. */
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 1;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    r = func_001876A8();
    if (r->unk8 == 0) {
        return 0;
    }
    /* Step 4. Copy the pages from the arrival area to the caller, one page at a time. */
    q = dst;
    src = (char *)&D_0027F1C0;
    for (k = 0; k < n; k++) {
        SyncDCache(src, src + D_0027D0C0.unk8);
        memcpy(q, src, D_0027D0C0.unk8);
        src += D_0027D0C0.unk8;
        q += D_0027D0C0.unk8;
    }
    return n;
}
