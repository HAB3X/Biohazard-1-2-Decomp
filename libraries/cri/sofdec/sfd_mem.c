// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfd_mem.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mem.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_12_224FC SFBUF_RingGetWrite
#define fn_12_24A88 SFLIB_SetErr
#define fn_12_24E00 Sofdec_peek_selected_backend_SJ_channel_zero_candidate
#include "cri/sfd_handle.h"

extern int fn_12_224FC(SfdHandle *handle, int buffer, SfdBufferTransfer *transfer);

int fn_12_24E00(SfdHandle *handle, void *transfer);
int SFMEM_GetRead(SfdHandle *handle, void *transfer);

/* The memory-input stage's "where can I write": passes the question to its ring area. (CRI's name for it is
   SFMEM_GetWrite.)
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24E00
int fn_12_24E00(SfdHandle *handle, void *transfer) {
    return fn_12_224FC(handle, handle->transports[0].parameter_14, transfer);
}

/* The memory-input stage cannot be read from through this call; it reports an error.
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mem.c fn_12_24DA8 (the same bytes as this function, under the donor's name)
int SFMEM_GetRead(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000501);
}
