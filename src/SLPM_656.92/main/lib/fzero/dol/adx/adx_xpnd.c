// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_xpnd.c. */
#define fn_8004E4AC initialize_sixteen_ADX_predictor_context_pool_candidate
#define lbl_8017E5BC adxpd_obj
#include "fzero/types.h"

typedef struct AdxXpndParams {
    int channel_count;
    const signed char *input;
    int num_blocks;
    short *output_left;
    short *output_right;
} AdxXpndParams;

typedef struct AdxXpnd {
    int used;
    int index;
    int mode;
    int status;
    int num_decoded_blocks;
    AdxXpndParams params;
    short delay[2][2];
    short coefficients[2];
    short random_state;
    short random_multiplier;
    short random_increment;
    short reserved;
} AdxXpnd;

extern void *memset(void *destination, int value, unsigned long size);

extern AdxXpnd lbl_8017E5BC[16];

extern struct Fn8004E190 {
    u8 pad_0[0x10];
    u32 field_10;
};

extern struct fn_8004E198_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

extern struct fn_8004E1B0_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

extern struct fn_8004E1E4_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
    u32 unk_10;
};

extern struct fn_8004E204_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

extern struct fn_8004E270_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

extern struct fn_8004E278_Arg0 {
    u32 unk_0;
};

extern struct fn_8004E2CC_Arg0 {
    u8 pad_0[0x34];
    u16 unk_34;
    u16 unk_36;
    u16 unk_38;
};

extern struct fn_8004E2DC_Arg0 {
    u8 pad_0[0x28];
    s16 unk_28;
    s16 unk_2A;
    s16 unk_2C;
    s16 unk_2E;
};
extern struct fn_8004E2DC_Arg1 {
    u16 unk_0;
    u16 unk_2;
};
extern struct fn_8004E2DC_Arg2 {
    u16 unk_0;
    u16 unk_2;
};

extern struct Fn8004E300 {
    u8 pad_0[0x28];
    s16 field_28;
    s16 field_2A;
    s16 field_2C;
    s16 field_2E;
};

// src: FZERO src/dol/adx/adx_xpnd.c fn_8004E4AC
void fn_8004E4AC(void) {
    memset(lbl_8017E5BC, 0, 960);
}
