// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > func_00BD9840.c */
/* CRI MPV decoder: closing the M2V decoder under it. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese. */
void mpvhook_Finish(void);

/* Shuts down the movie header reader.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840 (the same bytes as this function, under the donor's name)
void MPVM2V_Finish(void) {
    mpvhook_Finish();
}
