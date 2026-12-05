// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c. */
#define fn_80045414 func_00130AD0
#define fn_800454D4 func_0012D3B0
#define fn_800454DC func_0012D398
#define fn_800454FC func_0013EDA0
#define fn_8004550C func_0013F490
#define fn_80045514 func_00124BA8
#define fn_80045594 func_00124B30
#include "fzero/types.h"

typedef void (*AdxGetWriteInfo)(void *, s32 *, s32 *, s32 *);
typedef void (*AdxAddWriteInfo)(void *, s32, s32);

typedef struct AdxDecodeParams {
    const u16 *input;
    s32 input_blocks;
    s32 channel_count;
    s32 block_size;
    s32 samples_per_block;
    s16 *pcm_buffer;
    s32 pcm_size;
    s32 pcm_distance;
    s32 write_position;
    s32 room;
    s32 loop_samples;
} AdxDecodeParams;

typedef struct AdxBasicDecoder {
    s16 used;
    s16 header_decoded;
    s32 status;
    void *expander;
    s8 encoding;
    s8 bits_per_sample;
    s8 channel_count;
    s8 block_length;
    s32 samples_per_block;
    s32 sample_rate;
    s32 total_samples;
    s16 coefficient;
    s16 pad_1E;
    s32 loop_insert_samples;
    s16 loop_count;
    s16 loop_type;
    s32 loop_start_sample;
    s32 loop_start_offset;
    s32 loop_end_sample;
    s32 loop_end_offset;
    s32 max_channels;
    s16 *pcm_buffer;
    s32 pcm_size;
    s32 pcm_distance;
    AdxDecodeParams decode;
    s32 field_74;
    AdxGetWriteInfo get_write_info;
    void *get_write_object;
    AdxAddWriteInfo add_write_info;
    void *add_write_object;
    s32 total_decoded_samples;
    s32 current_write_position;
    s32 decoded_samples;
    s32 decoded_data_length;
    s16 format_type;
    s16 raw_format_type;
} AdxBasicDecoder;

// src: FZERO src/dol/adx/adx_bsc.c fn_80045414
s32 fn_80045414(AdxBasicDecoder *arg0) {
    return arg0->status;
}

// src: FZERO src/dol/adx/adx_bsc.c fn_800454D4
s32 fn_800454D4(AdxBasicDecoder *arg0) {
    return arg0->loop_end_offset;
}

// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC
s32 fn_800454DC(AdxBasicDecoder *context) {
    return context->loop_end_sample;
}

// src: FZERO src/dol/adx/adx_bsc.c fn_800454FC
s32 fn_800454FC(AdxBasicDecoder *arg0) {
    return arg0->loop_start_sample;
}

// src: FZERO src/dol/adx/adx_bsc.c fn_8004550C
s32 fn_8004550C(AdxBasicDecoder *arg0) {
    return arg0->total_samples;
}

// src: FZERO src/dol/adx/adx_bsc.c fn_80045514
s32 fn_80045514(AdxBasicDecoder *arg0) {
    return arg0->samples_per_block;
}

// src: FZERO src/dol/adx/adx_bsc.c fn_80045594
s32 fn_80045594(AdxBasicDecoder *arg0) {
    return arg0->sample_rate;
}
