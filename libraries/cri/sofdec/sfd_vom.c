// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_vom.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_vom.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_12_21D70 SFBUF_VfrmAddRead
#define fn_12_2FB5C Sofdec_release_video_output_picture_through_selected_input_stream_candidate
#include "cri/sfd_handle.h"

typedef struct SfdFrameTime SfdFrameTime;

extern int fn_12_21D70(SfdHandle *handle, int buffer, int amount);

int fn_12_2FB5C(SfdHandle *handle, int parameter, int value);

/* The picture-output stage's "I have used this much" step. (A stage is one part in the movie decoder's chain; the
   picture-output stage hands decoded pictures to the game.) It tells its input area (the decoded-picture store:
   fn_12_21D70, SFBUF_VfrmAddRead) that `parameter` more pictures have been taken. Out: what that answers. CRI's name
   for it is SFVOM_AddRead. No code in either game names it.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FB5C
int fn_12_2FB5C(SfdHandle *handle, int parameter, int value) {
    return fn_12_21D70(handle, handle->transports[6].parameter_10, parameter);
}
