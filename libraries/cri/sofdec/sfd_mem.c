// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_mem.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mem.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/sfd_handle.h"

extern int SFBUF_RingGetWrite(SfdHandle *handle, int buffer, SfdBufferTransfer *transfer);

int SFMEM_GetWrite(SfdHandle *handle, void *transfer);
int SFMEM_GetRead(SfdHandle *handle, void *transfer);

/* The memory-input stage's "where can I write?" step. (A stage is one part in the movie decoder's chain; the
   memory-input stage feeds a movie held in memory rather than read from the disc.) It passes the question on to its
   ring area (SFBUF_RingGetWrite), with the ring number the stage keeps in its record, and gives back its answer. The
   decoder can call it through the stage's table of steps.
   Name: CRI's, by its place in the stage's table of steps. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E00
int SFMEM_GetWrite(SfdHandle *handle, void *transfer) {
    return SFBUF_RingGetWrite(handle, handle->transports[0].parameter_14, transfer);
}

/* The memory-input stage's "where can I read?" step. Nothing reads from this stage through it (the stage hands its data
   on through its ring area instead), so asking is a mistake: it records error 0xFF000501 (part 0x00, the movie decoder;
   check 0x0501, this stage's first) and gives that code back. The decoder can call it through the stage's table of
   steps (the list of functions each stage gives for start, stop, read and so on).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24DA8 (the same bytes as this function, under the donor's name)
int SFMEM_GetRead(SfdHandle *handle, void *transfer) {
    return SFLIB_SetErr(handle, 0xFF000501);
}
