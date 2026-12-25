// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_AddWritePtr.c */
/* CRI Sofdec handles: data was supplied.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Tells the decoder how many bytes of movie data (`a`) were written at the place SFD_GetWritePtr gave, through step 10
   ("I have written this much") of stage 0, the decoder's input. Out: 0, or an error; error 0xFF000135 (part 0x00, the
   movie decoder) for a decoder record that is not real or not in use, recorded and given back. mwPlySfdAddWritePtr
   calls it each time new movie data has been copied in from the disc, and sfply_ResetHn when a decoder is reset.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_AddWritePtr
int SFD_AddWritePtr(void *sfd, int a, int b) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000135);
    }
    return SFTRN_CallTrtTrif(h, 0, 10, a, b);
}
