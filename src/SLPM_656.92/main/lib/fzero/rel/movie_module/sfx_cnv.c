// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfx_cnv.c. */
#define fn_12_C60 sfxcnv_CnvFrmZcmn
#include "fzero/types.h"

typedef struct MovieState {
    int pad0;
    int value;
} MovieState;

typedef struct MovieData {
    int mode;
    int value;
    unsigned char pad[0x3c];
    int field44;
    int field48;
} MovieData;

extern struct fn_12_1578_lbl_12_rodata_60 {
    u8 pad_0[0xF4];
    f32 unk_F4;
    f64 unk_F8;
};

typedef struct MovieModule {
    u8 unk0[4];
    s32 field4;
    u8 unk8[0x18];
    u32 field20;
} MovieModule;

typedef struct MovieArg {
    s32 value;
} MovieArg;

extern struct fn_12_F70_Arg0 {
    u8 pad_0[0x4];
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
    u8 pad_10[0x28];
    u32 unk_38;
};

extern struct Sig_fn_12_49AC_fn_12_49AC_Arg0 {
    u8 pad_0[0x58];
    u32 unk_58;
};

extern struct Sig_fn_12_738_MovieData {
    u8 pad[0x64];
    int value;
};

extern struct fn_12_F70_Arg1 {
    u8 pad_0[0x4];
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
    u8 pad_10[0x4];
    s32 unk_14;
    s32 unk_18;
    u8 pad_1C[0x8];
    s32 unk_24;
    s32 unk_28;
    u8 pad_2C[0x18];
    s32 unk_44;
    s32 unk_48;
};

extern struct fn_12_13D0_Arg1 {
    u8 pad_0[0x48];
    u32 unk_48;
};

typedef MovieState Sig_fn_12_1578_MovieState;
typedef MovieData Sig_fn_12_1578_MovieData;

extern void fn_12_C60(MovieModule *module, MovieArg *arg1, s32 arg2, void *arg3);

// src: FZERO src/rel/movie_module/sfx_cnv.c fn_12_D38
void SFX_CnvFrmZ32(u32 arg0, u32 arg1, u32 arg2) {
    fn_12_C60( (MovieModule *)(u32)(arg0), (MovieArg *)(u32)(arg1), 0x20, (void *)(u32)(arg2));
}

/* --- rel/movie_module/SFX_CnvFrmZ16.c --- */
// src: FZERO src/rel/movie_module/sfx_cnv.c fn_12_D60
void SFX_CnvFrmZ16(void *arg0, void *arg1, void *arg2) {
    fn_12_C60( (MovieModule *)(void *)(arg0), (MovieArg *)(void *)(arg1), 16, arg2);
}

extern struct Sig_fn_12_13D0_fn_12_13D0_Arg1 {
    u8 pad_0[0x48];
    u32 unk_48;
};
