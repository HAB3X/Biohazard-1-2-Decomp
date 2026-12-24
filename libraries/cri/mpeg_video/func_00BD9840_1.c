// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > func_00BD9840_1.c */
/* CRI MPV decoder: the M2V handle under each MPV handle.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's name for this one */
#define mpvhook_Create func_0014FF80
#endif
#include "cri/mpv_ob.h" /* Outbreak's layout */

M2vObj *mpvhook_Create(void);
void mpvhook_Destroy(M2vObj *hn);

/* Makes a movie header reader for a picture decoder. Out: the reader, or 0 when none can be had.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840 (the same bytes as this function, under the donor's name)
M2vObj *MPVM2V_Create(MpvHn *hn) {
    return mpvhook_Create();
}

/* Frees the movie header reader that belongs to a picture decoder.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840 (the same bytes as this function, under the donor's name)
void MPVM2V_Destroy(MpvHn *hn) {
    mpvhook_Destroy(hn->lower);
}
