// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_3.c */
/* CRI Sofdec: a user data stream of the M2V movie decoder, leaving the critical section, starting the memory input.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   a header is the short description in front of each part of a movie (the whole movie, a group of pictures, one
   picture); user data is the movie maker's own data, stored between the headers; the MPEG-2 decoder (M2V) is the
   picture decoder's part for MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/adx_ps2.h"

extern void (*m2vapi_SetUsrSj)(M2vObj *hn, int no, struct SfdSj *sj, M2vUsrDatFn fn, void *obj);

/* Sets the pipe that extra "user data" found in a movie's headers is sent to, and a function to call when some
   arrives. It only passes the call on to the MPEG-2 decoder, when the game has set it up; otherwise it does
   nothing. In: `hn`, the decoder's record; `no`, which level of header (1 the movie, 2 a group of pictures, 3 a
   picture); `sj`, the pipe; `fn`, the function; `obj`, a value of the caller's own handed to `fn`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx (a different function of DW4 with the same bytes)
void M2V_SetUsrSj(M2vObj *hn, int no, struct SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    if (m2vapi_SetUsrSj != 0) {
        m2vapi_SetUsrSj(hn, no, sj, fn, obj);
    }
}

/* Gives back the movie library's lock, which is the sound library's lock (ADXM_Unlock). The lock stops the sound and
   movie code that runs on its own timer from changing shared values while the game changes them. `cs` is not used.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutMode (a different function of DW4 with the same bytes)
void SFLIB_UnlockCs(int *cs) {
    ADXM_Unlock();
}

/* Would start the movie library's "data from memory" input (playing a movie already loaded into memory, not read
   from the disc); there is nothing to start. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl (a different function of DW4 with the same bytes)
int SFMEM_Init(void) {
    return 0;
}
