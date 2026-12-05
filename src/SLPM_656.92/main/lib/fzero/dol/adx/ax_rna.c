// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/ax_rna.c. */
#define AXRNA_EntryErrFunc func_00139E28
#define fn_8005A614 dvci_getfilesize32
#include "fzero/types.h"

extern struct fn_8005A5BC_lbl_80190B70 {
    u32 unk_0;
    u32 unk_4;
    char buffer[1];
};

extern struct fn_8005A668_Arg0 {
    u8 pad_0[0xA0];
    u16 unk_A0;
};

extern struct fn_8005A688_Arg0 {
    u8 pad_0[0x80];
    u32 unk_80;
};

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

typedef void (*ARQCallback)(unsigned long request_address);

typedef struct ARQRequest {
    struct ARQRequest *next;
    unsigned long owner;
    unsigned long type;
    unsigned long priority;
    unsigned long source;
    unsigned long destination;
    unsigned long length;
    ARQCallback callback;
} ARQRequest;

typedef struct AXPBMIX {
    unsigned short vL, vDeltaL, vR, vDeltaR;
    unsigned short vAuxAL, vDeltaAuxAL, vAuxAR, vDeltaAuxAR;
    unsigned short vAuxBL, vDeltaAuxBL, vAuxBR, vDeltaAuxBR;
    unsigned short vAuxBS, vDeltaAuxBS, vS, vDeltaS;
    unsigned short vAuxAS, vDeltaAuxAS;
} AXPBMIX;

typedef struct AXPBITD {
    unsigned short flag, bufferHi, bufferLo, shiftL, shiftR;
    unsigned short targetShiftL, targetShiftR;
} AXPBITD;

typedef struct AXPBUPDATE {
    unsigned short updNum[5];
    unsigned short dataHi, dataLo;
} AXPBUPDATE;

typedef struct AXPBDPOP {
    short aL, aAuxAL, aAuxBL, aR, aAuxAR, aAuxBR, aS, aAuxAS, aAuxBS;
} AXPBDPOP;

typedef struct AXPBVE {
    unsigned short currentVolume;
    short currentDelta;
} AXPBVE;

typedef struct AXPBFIR {
    unsigned short numCoefs, coefsHi, coefsLo;
} AXPBFIR;

typedef struct AXPBADDR {
    unsigned short loopFlag, format;
    unsigned short loopAddressHi, loopAddressLo;
    unsigned short endAddressHi, endAddressLo;
    unsigned short currentAddressHi, currentAddressLo;
} AXPBADDR;

typedef struct AXPBADPCM {
    unsigned short a[8][2];
    unsigned short gain, pred_scale, yn1, yn2;
} AXPBADPCM;

typedef struct AXPBSRC {
    unsigned short ratioHi, ratioLo, currentAddressFrac;
    unsigned short last_samples[4];
} AXPBSRC;

typedef struct AXPBADPCMLOOP {
    unsigned short loop_pred_scale, loop_yn1, loop_yn2;
} AXPBADPCMLOOP;

typedef struct AXPBLPF {
    unsigned short on, yn1, a0, b0;
} AXPBLPF;

typedef struct AXPB {
    unsigned short nextHi, nextLo, currHi, currLo;
    unsigned short srcSelect, coefSelect, mixerCtrl, state, type;
    AXPBMIX mix;
    AXPBITD itd;
    AXPBUPDATE update;
    AXPBDPOP dpop;
    AXPBVE ve;
    AXPBFIR fir;
    AXPBADDR addr;
    AXPBADPCM adpcm;
    AXPBSRC src;
    AXPBADPCMLOOP adpcmLoop;
    AXPBLPF lpf;
    unsigned short pad[25];
} AXPB;

typedef struct _AXVPB {
    struct _AXVPB *next;
    struct _AXVPB *prev;
    struct _AXVPB *next1;
    unsigned long priority;
    void (*callback)(void *);
    unsigned long user_context;
    unsigned long index, sync, depop;
    unsigned long updateMS, updateCounter, updateTotal;
    unsigned short *updateWrite;
    unsigned short updateData[128];
    void *itdBuffer;
    AXPB pb;
} AXVPB;

typedef struct RNAResource RNAResource;

typedef struct AXRNAHandle {
    signed char used;
    unsigned char switches;
    signed char allocated_channels;
    signed char num_channels;
    int play_position;
    AXVPB *voices[2];
    RNAResource *resources[2];
    u32 aram_addresses[2];
    int buffer_size;
    int sample_rate;
    u32 request_owners[2];
    SJ *inputs[2];
    SJ *buffers[2];
    SJCK input_chunks[2];
    SJCK buffer_chunks[2];
// Hardware or OS state can change asynchronously.
    volatile int transfer_pending[2];
    int transfer_samples;
    int transfer_position;
// Hardware or OS state can change asynchronously.
    volatile int flash_pending[2];
    int flash_samples;
    int flash_position;
    int bits_per_sample;
    int output_volume;
    int output_pan[2];
    int surround_pan;
    int aux_a;
    int aux_b;
    int fader;
    short adjust_sample_rate;
    short sample_rate_state;
    int source_type;
    ARQRequest requests[2];
} AXRNAHandle;

extern struct AXRNAHandle;

typedef void (*fn_8005ADBC_Fn)(void *obj, u32 slot, void *ptr);

extern struct fn_8005ADBC_ObjectVtable {
    u8 pad_0[0x20];
    fn_8005ADBC_Fn fn;
};

extern struct fn_8005ADBC_Object {
    struct fn_8005ADBC_ObjectVtable *vtable;
};

extern struct fn_8005ADBC_Entry {
    u8 pad_0[0x3];
    s8 unk_3;
    u8 pad_4[0x2C];
    struct fn_8005ADBC_Object *obj_30[2];
    struct fn_8005ADBC_Object *obj_38[2];
    u8 item_40[2][8];
    u8 item_50[2][8];
    s32 unk_60[2];
    u32 unk_68;
    u32 unk_6C;
    u8 pad_70[0x78];
};

extern struct fn_8005ADBC_Arg0 {
    u8 pad_0[0x4];
    u32 unk_4;
};

typedef struct SJCK_u1 {
    unsigned char *data;
    long len;
} SJCK_u1;

typedef struct SJ_u1 SJ_u1;

typedef struct SJInterface_u1 SJInterface_u1;

extern struct SJInterface_u1 {
    void *reserved[3];
    void (*destroy)(SJ_u1 *sj);
    const void *(*get_uuid)(SJ_u1 *sj);
    void (*reset)(SJ_u1 *sj);
    void (*get_chunk)(SJ_u1 *sj, long channel, long max_size, SJCK_u1 *chunk);
    void (*unget_chunk)(SJ_u1 *sj, int channel, SJCK_u1 *chunk);
    void (*put_chunk)(SJ_u1 *sj, int channel, SJCK_u1 *chunk);
    int (*get_num_data)(SJ_u1 *sj, int channel);
    int (*is_get_chunk)(SJ_u1 *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ_u1 *sj, SJErrorCallback callback, void *object);
};

extern struct SJ_u1 {
    const SJInterface_u1 *interface;
};

typedef struct SJCK_u2 {
    unsigned char *data;
    long len;
} SJCK_u2;

typedef struct SJ_u2 SJ_u2;

typedef struct SJInterface_u2 SJInterface_u2;

extern struct SJInterface_u2 {
    void *reserved[3];
    void (*destroy)(SJ_u2 *sj);
    const void *(*get_uuid)(SJ_u2 *sj);
    void (*reset)(SJ_u2 *sj);
    void (*get_chunk)(SJ_u2 *sj, long channel, long max_size, SJCK_u2 *chunk);
    void (*unget_chunk)(SJ_u2 *sj, int channel, SJCK_u2 *chunk);
    void (*put_chunk)(SJ_u2 *sj, int channel, SJCK_u2 *chunk);
    int (*get_num_data)(SJ_u2 *sj, int channel);
    int (*is_get_chunk)(SJ_u2 *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ_u2 *sj, SJErrorCallback callback, void *object);
};

extern struct SJ_u2 {
    const SJInterface_u2 *interface;
};

extern u32 fn_8005A614(void);

// src: FZERO src/dol/adx/ax_rna.c AXRNA_EntryErrFunc
void AXRNA_EntryErrFunc(void) {
    fn_8005A614();
}
