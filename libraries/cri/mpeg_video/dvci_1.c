// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > dvci_1.c */
/* CRI stream splitter (MPS): its version text. The code is the same as DW4's dvCiGetRootDir.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dvci.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern char MPSLIB_version_str[];

// src: DW4 src/cri/dvci.c dvCiGetRootDir

/* Gives the version text of the part of the library that splits a movie file into its streams (the separate runs of
   picture data and sound data mixed in one file). MPS_Init notes it when that part starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
char *MPS_GetVersionStr(void) {
    return MPSLIB_version_str;
}
