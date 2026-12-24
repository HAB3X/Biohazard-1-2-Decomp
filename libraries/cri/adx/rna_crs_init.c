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

/* Sets the count of the pipes' "round in progress" marker back to 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/ps2rna/obj_0015E5E0.gcc.c func_0015E788 (the same bytes as this function, under the donor's name)
void RNACRS_Init(void) {
    D_005359A8 = 0;
}
