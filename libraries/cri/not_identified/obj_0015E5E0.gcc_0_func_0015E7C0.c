// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0015E5E0.gcc_0_func_0015E7C0.c */
/* CRI SFA: ending the library.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/ps2rna/obj_0015E5E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int sfa_init_cnt;         /* how often SFA was started */

/* Counts one user of a part of the movie library out and returns the count.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/ps2rna/obj_0015E5E0.gcc.c func_0015E7C0 (the same bytes as this function, under the donor's name)
int SFA_Finish() {
    return --sfa_init_cnt;
}
