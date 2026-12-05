// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/sj_mem.c. */
#define fn_80057B54 func_0013F120
#define fn_80057D60 func_0013E920
#define fn_80058A20 scePrintf
#define lbl_800922F0 D_002260C8
#include "fzero/types.h"

typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

typedef struct SJ SJ;

typedef struct SJInterface SJInterface;

typedef void (*SJErrorCallback)(void *object, int error);

extern struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

extern struct SJ {
    const SJInterface *interface;
};

extern struct fn_8005795C_Arg2 {
    u8 pad_0[0x4];
    u32 unk_4;
};

typedef void (*fn_80057AD8_Fn0)(u32, s32);

extern struct fn_80057AD8_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
    u8 pad_10[0xC];
    fn_80057AD8_Fn0 unk_1C;
    u32 unk_20;
};

extern struct fn_80057B34_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
    u32 unk_10;
    u8 pad_14[0x4];
    u32 unk_18;
};

extern struct fn_80057B48_Arg0 {
    u8 pad_0[0x1C];
    u32 unk_1C;
    u32 unk_20;
};

// src: FZERO src/dol/adx/sj_mem.c fn_80057B48
void SJMEM_EntryErrFunc(struct fn_80057B48_Arg0 *arg0, u32 arg1, u32 arg2) {
    arg0->unk_1C = arg1;
    arg0->unk_20 = arg2;
}

extern struct fn_80057B54_Arg0 {
    u8 pad_0[0x8];
    u32 unk_8;
};

// src: FZERO src/dol/adx/sj_mem.c fn_80057B54
u32 fn_80057B54(struct fn_80057B54_Arg0 *arg0) {
    return arg0->unk_8;
}

extern void fn_80057D60(void);

extern u32 fn_80058A20(const void *);
extern u32 lbl_800922F0[];

// src: FZERO src/dol/adx/sj_mem.c fn_80057D60
void fn_80057D60(void) {
    fn_80058A20(lbl_800922F0);
}
