// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Destroy.c */
/* CRI Sofdec handles: freeing one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern SfdPly *sfply_handles[8];

int sfply_TrDestroy(SfdPly *h);

/* Stops a movie and frees its decoder: the header, the pipes, every stage, and its place among the library's 8 decoder
   places. Out: 0, or an error from the stages; error 0xFF000131 (part 0x00, the movie decoder) for a decoder record
   that is not real or not in use, recorded and given back. MWSFCRE_DestroySfd calls it when the game frees its movie
   player, and SFD_Finish for any decoder left when the library shuts down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_Destroy
int SFD_Destroy(void *sfd) {
    SfdPly *h = sfd;
    int result;
    int i;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000131);
    }
    SFPLY_Stop(h);
    SFHDS_FinishFhd(&h->hdr);
    SFBUF_DestroySj(h);
    result = sfply_TrDestroy(h);
    for (i = 0; i < 8; i++) {
        if (sfply_handles[i] == h) {
            sfply_handles[i] = 0;
        }
    }
    return result;
}
