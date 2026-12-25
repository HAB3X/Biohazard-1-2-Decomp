// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_tsvr.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_tsvr.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a channel is one track of a sound,
   such as the left or the right; a header is the short description at the front of a sound file (its rate, channels,
   loop points and so on); a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free
   room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound
   values; a loop is a stretch of a sound that plays again and again, as music does; the sound player (ADXT) plays one
   sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_80041410 ADXSJD_RestoreSnapshot
#define fn_80041554 ADXSJD_GetLpEndPos
#define fn_80041578 ADXSJD_GetLpStartOfst
#define fn_800415AC ADXSJD_GetLpStartPos
#define fn_800416CC ADXSJD_SetTrapDtLen
#define fn_800416D4 ADXSJD_SetTrapCnt
#define fn_800416DC ADXSJD_SetTrapNumSmpl
#define fn_800416F0 ADXSJD_SetDecPos
#define fn_800474E4 ADXERR_CallErrFunc1
#define lbl_80091104 D_0021D340
#include "cri/types_3.h"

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

typedef struct AdxSjdHandle AdxSjdHandle;
typedef struct ADXStream ADXStream;
typedef struct AXRNAHandle AXRNAHandle;
typedef struct LSCObject LSCObject;
typedef struct ADX_AMP ADX_AMP;

typedef struct ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    AdxSjdHandle *decoder;
    ADXStream *stream;
    AXRNAHandle *rna;
    SJ *stream_sj;
    SJ *input_sj;
    SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 field_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 link_data_length;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 field_64;
    s16 field_68;
    s16 field_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amplifier;
    SJ *amplifier_input[2];
    SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *work_end;
    s32 pending_filename;
    s32 pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} ADXTHandle;

extern enum {
    ADXT_STATUS_DECODING_HEADER = 1,
    ADXT_STATUS_BUFFERING = 2,
    ADXT_STATUS_PLAYING = 3,
    ADXT_STATUS_DRAINING = 4,
    ADXT_STATUS_ERROR = 6,
    ADXT_STREAM_TYPE_FILE = 0,
    ADXT_STREAM_TYPE_RANGE = 1,
    ADXT_STREAM_TYPE_MEMORY = 2,
    ADXT_STREAM_TYPE_LINKED = 3,
    ADXSJD_STATUS_HEADER_READY = 2,
    ADXSJD_STATUS_INPUT_END = 3,
    ADXSTM_STATUS_READING = 2,
    ADXSTM_STATUS_END = 3,
    ADXSTM_STATUS_ERROR = 4,
    ADXT_SECTOR_SIZE = 0x800,
    ADXT_MIN_PLAY_DATA = 0x40
};

extern struct Vec {
    u32 *a;
    u32 b;
};

extern const char lbl_80091104[];

extern void fn_800474E4(const char *);
extern s32 fn_80041554(void *);
extern s32 fn_80041578(void *);
extern s32 fn_800415AC(void *);
extern void fn_80041410(void *);
extern void fn_800416DC(void *, s32);
extern void fn_800416CC(void *, s32);
extern void fn_800416D4(void *, s32);
extern void fn_800416F0(void *, s32);

void adxt_trap_entry(void *object);

/* Runs when a looping sound reaches the end of its loop. It sends the decoder back to the loop's start, so the music
   carries on without a gap. In: `object`, the sound player. No function calls it by name.
   The fn_ and lbl_ names below are the donor's; the #define lines at the top of this file give each its Outbreak
   name: fn_800415AC ADXSJD_GetLpStartPos, fn_80041578 ADXSJD_GetLpStartOfst, fn_80041554 ADXSJD_GetLpEndPos (the
   loop's start in values, its start in bytes, its end); fn_800416DC ADXSJD_SetTrapNumSmpl, fn_800416D4
   ADXSJD_SetTrapCnt, fn_800416CC ADXSJD_SetTrapDtLen, fn_800416F0 ADXSJD_SetDecPos (the decoder's stopping point,
   its counts, and its position); fn_80041410 ADXSJD_RestoreSnapshot (restart from a saved state); fn_800474E4
   ADXERR_CallErrFunc1 with lbl_80091104 (D_0021D340, the error's text).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_tsvr.c fn_8004DE70 (the same bytes as this function, under the donor's name)
void adxt_trap_entry(void *object) {
    ADXTHandle *handle = (ADXTHandle *)object;
    AdxSjdHandle *decoder = handle->decoder;
    SJ *input = handle->input_sj;
    SJCK chunk;
    s32 loop_start_position;
    s32 loop_start_offset;
    s32 loop_end_position;
    s32 loop_sample_count;

    /* Step 1. Take the loop's start and end from the sound's header. */
    loop_start_position = fn_800415AC(decoder);
    loop_start_offset = fn_80041578(decoder);
    loop_end_position = fn_80041554(decoder);
    /* A sound that neither streams nor loops: switch the decoder's "reached this point" mark off (-1) and do no
       more. */
    if (handle->stream == 0 && handle->stream_loop_enabled == 0) {
        fn_800416DC(handle->decoder, -1);
        return;
    }
    /* Step 2. Throw away the data left in the pipe beyond the loop's end. */
    input->interface->get_chunk(input, 1, handle->link_data_length, &chunk);
    if (chunk.len < handle->link_data_length) {
        fn_800474E4(lbl_80091104);
    }
    input->interface->put_chunk(input, 0, &chunk);
    /* Step 3. Tell the decoder the loop's length and where its start is. */
    fn_800416D4(decoder, 0);
    loop_sample_count = loop_end_position - loop_start_position;
    handle->loop_sample_count = loop_sample_count;
    fn_800416DC(decoder, loop_sample_count);
    fn_800416CC(decoder, loop_start_offset);
    fn_800416F0(decoder, loop_start_position);
    /* Step 4. A sound held whole in memory is rewound to the loop's start here. */
    if (handle->stream_type == ADXT_STREAM_TYPE_MEMORY) {
        input->interface->reset(input);
        input->interface->get_chunk(input, 1, loop_start_offset, &chunk);
        input->interface->put_chunk(input, 0, &chunk);
    }
    /* Step 5. Restart the decoder and count the loop. */
    fn_80041410(decoder);
    handle->loop_count++;
}
