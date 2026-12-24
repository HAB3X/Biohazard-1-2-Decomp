// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_9.c */
/* CRI M2V movie decoder hooks: the buffer the stream needs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the MPEG-2 decoder (M2V) is the picture decoder's part for MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_GetVbvBufSiz)(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved);

/* Gives the size of the waiting area the movie asks its player to have, and the starting delay. It only passes the
   call on to the MPEG-2 decoder, when the game has set it up; otherwise it does nothing.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx (the same bytes as this function, under the donor's name)
void M2V_GetVbvBufSiz(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved) {
    if (m2vapi_GetVbvBufSiz != 0) {
        m2vapi_GetVbvBufSiz(hn, vbv_size, vbv_delay, reserved);
    }
}
