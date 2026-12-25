// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sftim_f2.c */
/* CRI Sofdec timer: the function that decides about skipping.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Registers a function of the game's that decides whether a picture is skipped. Out: 0. If the movie's record (the
   memory that holds one playing movie) is missing or closed, it reports an error instead.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. Nothing in the game calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_SetUsrIsSkipFn
int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn) {
    SfdPly *hn = sfd;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000124);
    }
    hn->tim.isSkipFn = fn;
    return 0;
}
