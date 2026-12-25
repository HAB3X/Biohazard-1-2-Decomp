// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_scan2.c */
/* CRI Sofdec library: the size of a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define SFD_HN_SIZE 11136 /* sizeof(SfdPly) in Outbreak */

/* Says whether a size is the size of a decoder record in this version of the library (11,136 bytes); the movie player
   uses it to check it was built for this version. Out: 1 when it is. mwPlySfdInit asks it when the movie library
   starts.
   Name: from Digimon World 4's decomp (CRI's own name).
   How the games differ: File 2 also has its own copy in sfdlib_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c SFD_IsHnSize
int SFD_IsHnSize(void *work, int size) {
    return size == SFD_HN_SIZE;
}
