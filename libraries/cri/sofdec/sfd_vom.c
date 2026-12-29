// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_vom.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_vom.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/sfd_handle.h"

typedef struct SfdFrameTime SfdFrameTime;

extern int SFBUF_VfrmAddRead(SfdHandle *handle, int buffer, int frm);

int SFVOM_AddRead(SfdHandle *handle, int frm, int value);

/* The picture-output stage's "I have used this" step. (A stage is one part in the movie decoder's chain; the
   picture-output stage hands decoded pictures to the game.) It gives the picture `frm` back to its input area, the
   decoded-picture store (SFBUF_VfrmAddRead). Out: what that answers. SFD_RelFrm asks for it through the stage's table
   of steps.
   Name: CRI's, by its place in the stage's table of steps. */
// src: FZERO src/rel/movie_module/sfd_vom.c fn_12_2FB5C
int SFVOM_AddRead(SfdHandle *handle, int frm, int value) {
    return SFBUF_VfrmAddRead(handle, handle->transports[6].parameter_10, frm);
}
