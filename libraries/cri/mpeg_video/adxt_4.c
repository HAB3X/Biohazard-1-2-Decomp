// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_4.c */
/* CRI Sofdec: the user data buffer of the M2V movie decoder, ending the memory input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_SetPicUsrBuf)(M2vObj *hn, char *buf, int size);

/* Sets memory to receive the user data attached to each movie picture. It only passes the call on to the movie header
   reader, when that part is installed; otherwise it does nothing.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx (the same bytes as this function, under the donor's name)
void M2V_SetPicUsrBuf(M2vObj *hn, char *buf, int size) {
    if (m2vapi_SetPicUsrBuf != 0) {
        m2vapi_SetPicUsrBuf(hn, buf, size);
    }
}

/* Would end the movie library's "data from memory" input; there is nothing to end. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl (the same bytes as this function, under the donor's name)
int SFMEM_Finish(void) {
    return 0;
}
