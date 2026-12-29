// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_f2.c */
/* CRI Sofdec stream splitter: running it and its calls that are errors; with them one call of the movie streams.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/sfd_handle.h"

int ADXSTM_Start(void *stm);
int sfmps_ExecServerSub(SfdHandle *handle);
int SFLIB_SetErr(SfdHandle *handle, int code);

/* Starts a movie's file reader (ADXSTM_Start: the ADX library's disc reader). Out: always 0. This is File 2's copy of
   MWSTM_Start (File 1's, in mwstm_0_MWSTM_Start_f1.c, has the same code); it sits in this file only because the file
   was cut by address. No code in File 2 names it. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684 (the same bytes as this function, under the donor's name)
int func_001641B0(void *stm) {
    ADXSTM_Start(stm);
    return 0;
}

/* The splitter stage's round (its share of the decoder's regular work): splits what it can (sfmps_ExecServerSub). Out:
   what that gives back. The decoder calls it through the stage's table of steps on each round while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26664 (the same bytes as this function, under the donor's name)
int SFMPS_ExecServer(SfdHandle *handle) {
    return sfmps_ExecServerSub(handle);
}

/* The splitter's "where can I read?" step. The splitter hands its data straight to its outputs, so nothing reads from
   it through this call; asking is a mistake: it records error 0xFF000D0B (part 0x00, the movie decoder; check 0x0D0B,
   one of the splitter's) and gives that code back. The decoder can call it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_25034 (the same bytes as this function, under the donor's name)
int SFMPS_GetRead(SfdHandle *handle, void *transfer) {
    return SFLIB_SetErr(handle, 0xFF000D0B);
}

/* The splitter's "where can I write?" step. The splitter takes its input from the ring area in front of it, not through
   this call; asking is a mistake: it records error 0xFF000D0B and gives that code back. The decoder can call it through
   the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_2500C (the same bytes as this function, under the donor's name)
int SFMPS_GetWrite(SfdHandle *handle, void *transfer) {
    return SFLIB_SetErr(handle, 0xFF000D0B);
}
