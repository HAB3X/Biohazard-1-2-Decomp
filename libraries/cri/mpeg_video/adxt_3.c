// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_3.c */
/* CRI Sofdec: a user data stream of the M2V movie decoder, leaving the critical section, starting the memory input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/adx_ps2.h"

extern void (*m2vapi_SetUsrSj)(M2vObj *hn, int no, struct SfdSj *sj, M2vUsrDatFn fn, void *obj);

/* Sets the pipe that extra "user data" found in a movie's headers is sent to, and a function to call when some
   arrives. It only passes the call on to the movie header reader, when that part is installed; otherwise it does
   nothing. In: `no`, which level of header (movie, group or picture); `sj`; `fn`, `obj`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx (the same bytes as this function, under the donor's name)
void M2V_SetUsrSj(M2vObj *hn, int no, struct SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    if (m2vapi_SetUsrSj != 0) {
        m2vapi_SetUsrSj(hn, no, sj, fn, obj);
    }
}

/* Gives back the movie library's lock, which is the sound library's lock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutMode (the same bytes as this function, under the donor's name)
void SFLIB_UnlockCs(int *cs) {
    ADXM_Unlock();
}

/* Would start the movie library's "data from memory" input; there is nothing to start. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl (the same bytes as this function, under the donor's name)
int SFMEM_Init(void) {
    return 0;
}
