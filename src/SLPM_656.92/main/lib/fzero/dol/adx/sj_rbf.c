// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/sj_rbf.c. */
#define fn_80058434 func_0013F6A0
#define fn_80058440 func_0013F698
#include "fzero/types.h"

extern struct fn_80057DA0_Arg0 {
    u8 pad_0[0x24];
    u32 unk_24;
};

extern struct fn_80057DA8_Arg0 {
    u8 pad_0[0x20];
    u32 unk_20;
};

extern struct fn_80057DB0_Arg0 {
    u8 pad_0[0x1C];
    u32 unk_1C;
};

typedef struct Fn80057DB8Object Fn80057DB8Object;
typedef void (*Fn80057DB8Callback)(void *, int);

extern struct Fn80057DB8Object {
    u8 pad_0x00[0x0c];
    int value_0c;
    int value_10;
    int value_14;
    int value_18;
    u8 pad_0x1c[0x04];
    int value_20;
    int value_24;
    u8 pad_0x28[0x10];
    Fn80057DB8Callback callback_38;
    void *callback_arg_3c;
};

extern struct fn_80057EC4_Arg2 {
    u8 pad_0[0x4];
    u32 unk_4;
};

typedef struct Fn80058380Object Fn80058380Object;
typedef void (*Fn80058380Callback)(void *, int);

extern struct Fn80058380Object {
    u8 pad_0x00[0x0C];
    int value_0x0C;
    int value_0x10;
    u8 pad_0x14[0x24];
    Fn80058380Callback callback;
    void *callback_context;
};

extern struct fn_80058434_Arg0 {
    u8 pad_0[0x38];
    u32 unk_38;
    u32 unk_3C;
};

// src: FZERO src/dol/adx/sj_rbf.c fn_80058434
void fn_80058434(struct fn_80058434_Arg0 *arg0, u32 arg1, u32 arg2) {
    arg0->unk_38 = arg1;
    arg0->unk_3C = arg2;
}

extern struct fn_80058440_Arg0 {
    u8 pad_0[0x8];
    u32 unk_8;
};

// src: FZERO src/dol/adx/sj_rbf.c fn_80058440
u32 fn_80058440(struct fn_80058440_Arg0 *arg0) {
    return arg0->unk_8;
}

extern struct SjRingObj {
    u32 unk0;
    s32 used;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
};

extern struct Counter {
    u32 value;
};
