// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* The creation of a socket for a slot of D_0027D048. */

#include "libmc2.h"

/* The socket's name, "MC2SOCKET" with its end mark, copied whole. */
typedef struct Mc2SockName {
    u16 h[5];
} Mc2SockName;

/* What sceDbcCreateSocket takes: the request words, the socket's name and the rest. */
typedef struct Mc2SockReq {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Mc2SockName unk14;
    char unk1E[0x12];
} Mc2SockReq;

extern Mc2SockName f2_D_0022A030;

s32 func_00188568();
s32 sceDbcCreateSocket();

/* Makes a socket from the 4 words of in in the first free slot and sets the slot's block to its start values; gives
   the slot's number, or -1. */
s32 func_001885A0(s32 *in) {
    Mc2SockReq s;
    s32 i;
    s32 h;

    i = func_00188568();
    if (i < 0) {
        return -1;
    }
    s.unk0 = in[0];
    s.unk8 = in[1];
    s.unkC = in[2];
    s.unk10 = in[3];
    s.unk14 = f2_D_0022A030;
    s.unk4 = 2;
    s.unk0 |= 1;
    memset(&D_0027F140, 0, 0x100);
    h = sceDbcCreateSocket(&s, &D_0027F140, (char *)&D_0027F140 + 0x80);
    D_0027D048[i].unk4 = h;
    if (h < 0) {
        return -1;
    }
    D_0027D048[i].used = 1;
    D_0027D048[i].unk1C = 0;
    D_0027D048[i].unk20 = 0;
    D_0027D048[i].unk8.w[0] = 0x200;
    D_0027D048[i].unk8.w[1] = 0x10;
    D_0027D048[i].unk8.w[2] = 0x4000;
    return i;
}
