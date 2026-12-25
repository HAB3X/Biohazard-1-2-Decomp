// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > rna_crs_init.c */
/* CRI PS2RNA sound output: its critical section.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/ps2rna/obj_0015E5E0.gcc.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2
#define D_005359A8 rna_crs_lvl
#else
#define D_005359A8 sjcrs_svr_cnt
#endif

extern int D_005359A8;

/* Sets the sound output's lock count back to 0. The lock (RNACRS) keeps two jobs from changing the sound output's data
   at once; the count says how many times it is held. File 2's symbol lists call that number rna_crs_lvl; File 1's call
   the word this code clears sjcrs_svr_cnt (the #if lines above pick the name). No code in either game calls it by name.
   Name: from File 1's December prototype (a Capcom test build that kept CRI's names), at the same place.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/ps2rna/obj_0015E5E0.gcc.c func_0015E788 (the same bytes as this function, under the donor's name)
void RNACRS_Init(void) {
    D_005359A8 = 0;
}
