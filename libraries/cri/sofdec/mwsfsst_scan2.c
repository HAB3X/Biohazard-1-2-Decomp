// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsst_scan2.c */
/* CRI Sofdec player: the smaller work sizes of the input stream of its own (SST).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Gives the smaller set of sizes for the add-on sound-track player: its own working room, its input ring and the
   ring's spare tail. Out: their sum.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_CalcAdxWorkSize
int MWSST_CalcAdxWorkSize(int *size0, int *size1, int *size2) {
    *size0 = 0x249E4;
    *size1 = 0x6D60;
    *size2 = 0x800;
    return *size0 + *size1 + *size2;
}
