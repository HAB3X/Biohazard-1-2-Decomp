// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c. */
#define fn_12_24A88 sfd_ReportError
#define fn_12_24E94 Sofdec_get_program_context_counter14_candidate
#define fn_12_2500C func_0016B688
#define fn_12_25034 func_0016B6C8
#define fn_12_25740 Sofdec_return_one_output_admission_leaf_178ED8_candidate
#define fn_12_26534 sfmps_ExecServerSub
#define fn_12_26664 func_00169DF8
#define fn_12_26684 func_001641B0
#define fn_12_6DE8 ADXSTM_Start
#include "fzero/sofdec/mps.h"
#include "fzero/sofdec/sfd_handle.h"

typedef void (*SfmpsElementFn)(void *argument, int element_id);

typedef struct SfmpsWork {
    MpsHandle *decoder;
    int max_video_bound;
    int max_audio_bound;
    int video_pts_baseline;
    int audio_pts_baseline;
    int concat_count;
    int previous_video_stream;
    int previous_audio_stream;
    int first_video_stream;
    int first_audio_stream;
    int selected_video_id;
    int selected_audio_id;
    int delimiter_state;
    SJ *element_outputs[0x44];
    SfmpsElementFn element_callback;
    void *element_argument;
    u8 unknown_14C[0x1C];
} SfmpsWork;

#define SFMPS_WORK(handle) ((SfmpsWork *)(handle)->transports[1].context)

int fn_12_26684(SfdHandle *handle);
int fn_12_26664(SfdHandle *handle);
int fn_12_25034(SfdHandle *handle, void *transfer);
int fn_12_2500C(SfdHandle *handle, int parameter, int value);

int fn_12_25740(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts);

/* SFMPS_Finish */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684
int fn_12_26684(SfdHandle *handle) {
    fn_12_6DE8();
    return 0;
}

int fn_12_26534(SfdHandle *handle);

/* SFMPS_ExecServer */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26664
int fn_12_26664(SfdHandle *handle) {
    return fn_12_26534(handle);
}

/* sfmps_CopyPadding */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_25740
int fn_12_25740(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts) {
    return 1;
}

/* SFMPS_GetWrite */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_25034
int fn_12_25034(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000D0B);
}

/* SFMPS_AddWrite */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_2500C
int fn_12_2500C(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000D0B);
}

/* SFMPS_GetConcatCnt */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_24E94
int fn_12_24E94(SfdHandle *handle) {
    return SFMPS_WORK(handle)->concat_count;
}
