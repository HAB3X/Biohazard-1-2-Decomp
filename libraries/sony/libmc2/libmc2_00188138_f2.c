// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > libmc2_00188138_f2.c */
/* Sony's memory card library (libmc2): writing pages to a card. Source: decompiled for this project from the game's
   code; no donor. It has its own file because the build keeps one function's read-only data per file.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/libmc2.h"

Mc2Reply *func_001875D8();
s32 scePrintf();
void *memcpy();

/* Writes pages to a memory card (File 2's copy of _sceMcCoreWritePage). In: `i`, the card connection; `buf`, the data;
   `sec`, the first page; `n`, how many. Out: `n` when written, 0 on failure.
   func_00186E08 calls it for every write to the card, so every save goes through it.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00188138(s32 i, char *buf, s32 sec, s32 n) {
    s32 req;
    u32 size;

    /* Step 1. Nothing plugged in: give up. One request carries at most 8,192 bytes. */
    if (sceDbcGetConnection(D_0027D048[i].socket) == 3) {
        return 0;
    }
    size = D_0027D048[i].unk8.w[0] * n;
    if (size > 0x2000) {
        scePrintf("libmc2: Invalid data length (over 8192)\n");
        return 0;
    }
    /* Step 2. Fill in the request: which pages, the card's measurements, and the data itself. */
    D_0027D0C0.unk0 = sec;
    D_0027D0C0.unk4 = n;
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = D_0027D048[i].unk20;
    D_0027D0C0.unk18 = D_0027D048[i].unk1C;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = 0;
    D_0027D0C0.unk24 = D_0027D048[i].unk8.w[3];
    memcpy(D_0027D0C0.unk28, buf, size);
    /* Step 3. Send card command 2, trying until it is taken, and wait for the driver to say it worked. */
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0xFF);
    D_00216324 = 2;
    while (sceDbcSendData3(D_0027D048[i].socket, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    if (func_001875D8()->unk8 == 0) {
        return 0;
    }
    return n;
}
