// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsAddVolume.c */
/* CRI file system (CVFS): adding a volume.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Would add a volume (a part of a disc or drive with files of its own; not loudness) to a device; in this build it does
   nothing. Out: 0. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/cvfs.c cvFsAddVolume
int cvFsAddVolume(void) {
    return 0;
}
