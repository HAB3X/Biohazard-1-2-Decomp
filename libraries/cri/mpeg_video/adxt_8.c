// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_8.c */
/* CRI M2V movie decoder hooks: the bit rate.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the MPEG-2 decoder (M2V) is the picture decoder's part for MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_GetBitRate)(M2vObj *hn, int *bit_rate);

/* Gives the movie's data rate, in units of 400 bits (0s and 1s) a second as MPEG-2 stores it. It only passes the call
   on to the MPEG-2 decoder, when it is installed; otherwise it does nothing. The picture decoder asks it when it reads
   a movie's details (mpv_GetLowerInf).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx (the same bytes as this function, under the donor's name)
void M2V_GetBitRate(M2vObj *hn, int *bit_rate) {
    if (m2vapi_GetBitRate != 0) {
        m2vapi_GetBitRate(hn, bit_rate);
    }
}
