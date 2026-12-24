// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_f2.c */
/* CRI Sofdec stream splitter: running it and its calls that are errors; with them one call of the movie streams and one
   of the video output.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFMPS_ExecServer func_00169DF8
#define SFMPS_GetConcatCnt Sofdec_get_program_context_counter14_candidate
#define SFMPS_GetRead func_0016B6C8
#define SFMPS_GetWrite func_0016B688
#define sfvom_IsPrepEnd Sofdec_return_one_output_admission_leaf_178ED8_candidate
#include "cri/mps_2.h"
#include "cri/sfd_handle.h"
#define SFMPS_WORK(handle) ((SfmpsWork *)(handle)->transports[1].context)

typedef struct SfmpsWork {
    MpsHandle *decoder;
    int max_video_bound;
    int max_audio_bound;
    int video_pts_baseline;
    int audio_pts_baseline;
    int concat_count;
} SfmpsWork;

int ADXSTM_Start(void *stm);
int sfmps_ExecServerSub(SfdHandle *handle);
int SFLIB_SetErr(SfdHandle *handle, int code);

/* Starts a movie's file reader. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684 (the same bytes as this function, under the donor's name)
int func_001641B0(void *stm) {
    ADXSTM_Start(stm);
    return 0;
}

/* Does one round of work for the splitter stage.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26664 (the same bytes as this function, under the donor's name)
int SFMPS_ExecServer(SfdHandle *handle) {
    return sfmps_ExecServerSub(handle);
}

/* The picture-output stage has nothing to wait for before it is ready: always 1.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_25740 (the same bytes as this function, under the donor's name)
int sfvom_IsPrepEnd(SfdHandle *handle) {
    return 1;
}

/* The splitter has no output of its own to read from; it reports an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_25034 (the same bytes as this function, under the donor's name)
int SFMPS_GetRead(SfdHandle *handle, void *transfer) {
    return SFLIB_SetErr(handle, 0xFF000D0B);
}

/* The splitter's input cannot be written through it; it reports an error.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_2500C (the same bytes as this function, under the donor's name)
int SFMPS_GetWrite(SfdHandle *handle, void *transfer) {
    return SFLIB_SetErr(handle, 0xFF000D0B);
}

/* Gives how many files joined end to end the splitter has gone through so far.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_24E94 (the same bytes as this function, under the donor's name)
int SFMPS_GetConcatCnt(SfdHandle *handle) {
    return SFMPS_WORK(handle)->concat_count;
}
