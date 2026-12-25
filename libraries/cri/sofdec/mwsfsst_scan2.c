// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsst_scan2.c */
/* CRI Sofdec player: the smaller work sizes of the input stream of its own (SST).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Gives the smaller of the add-on sound-track player's two sets of memory sizes (MWSST_CalcWorkLarge gives the larger):
   149,988 bytes (0x249E4) for its working part, 28,000 bytes (0x6D60) for its ring pipe and 2,048 bytes (0x800) of
   spare room past the ring's end, so a piece that runs over the end still fits. Out: the sum, 180,036 bytes.
   MWSST_CalcWorkAlt and mwPlyGetDolbyDigitalWorkSize call it when the game asks how much memory a movie player needs.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsst.c MWSST_CalcAdxWorkSize
int MWSST_CalcAdxWorkSize(int *size0, int *size1, int *size2) {
    *size0 = 0x249E4;
    *size1 = 0x6D60;
    *size2 = 0x800;
    return *size0 + *size1 + *size2;
}
