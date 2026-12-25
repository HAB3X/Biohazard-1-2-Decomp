// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > func_00BD9840_1.c */
/* CRI MPV decoder: the M2V handle under each MPV handle.
   Words used here: the picture decoder (MPV) unpacks a movie's pictures; the MPEG-2 decoder (M2V) is the picture
   decoder's part for MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's name for this one */
#define mpvhook_Create func_0014FF80
#endif
#include "cri/mpv_ob.h" /* Outbreak's layout */

M2vObj *mpvhook_Create(void);
void mpvhook_Destroy(M2vObj *hn);

/* Makes an MPEG-2 decoder for a picture decoder. `hn`, the picture decoder, is not used. Out: the MPEG-2 decoder, or 0
   when none can be had. MPV_Create calls it when the movie player makes a picture decoder.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840 (the same bytes as this function, under the donor's name)
M2vObj *MPVM2V_Create(MpvHn *hn) {
    return mpvhook_Create();
}

/* Frees the MPEG-2 decoder that belongs to a picture decoder. MPV_Destroy calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840 (the same bytes as this function, under the donor's name)
void MPVM2V_Destroy(MpvHn *hn) {
    mpvhook_Destroy(hn->lower);
}
