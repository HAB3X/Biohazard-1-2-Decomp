// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfrna_scan.c */
/* CRI Sofdec player: the sound's pan, and sharing the scratchpad with the game.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfrna.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef VERSION_F2   /* File 1's name for it */
#define SFD_GetOutPan func_00165F28
#endif
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Gives the left-right position of one channel of a movie's sound.
   Games: Both games; File 2 also has its own copy in mwsfrna_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfrna.c MWSFRNA_GetOutPan
int MWSFRNA_GetOutPan(MwsfdPly *ply, int ch) {
    return SFD_GetOutPan(ply->sfd, ch);
}

extern int mwrsc_owner;
extern char mwrsc_sfdrsc[];
extern char mwrsc_usrrsc[];
void mwrsc_WaitSprDmaEnd(void);
void MWSPR_SaveSprMem(int spr, int size, void *dst);
void MWSPR_RestoreSprMem(void *src, int size, int spr);
void MWDMA_WaitEnd(int ch);

/* Hands the scratchpad (the processor's small quick memory) back to the game: saves the movie's 16,384 bytes and
   puts the game's back. Does nothing when the game already has it.
   Games: Both games.
   Versions: Japanese. */
void MWRSC_RestoreRsc(void) {
    if (mwrsc_owner != 0) {
        mwrsc_WaitSprDmaEnd();
        MWSPR_SaveSprMem(0, 0x4000, mwrsc_sfdrsc);
        MWDMA_WaitEnd(8);
        MWSPR_RestoreSprMem(mwrsc_usrrsc, 0x4000, 0);
        MWDMA_WaitEnd(9);
        mwrsc_owner = 0;
    }
}

/* Hands the scratchpad to the movie decoder: saves the game's 16,384 bytes and puts the movie's in. Does nothing
   when the movie already has it.
   Games: Both games.
   Versions: Japanese. */
void MWRSC_SaveRsc(void) {
    if (mwrsc_owner != 1) {
        mwrsc_WaitSprDmaEnd();
        MWSPR_SaveSprMem(0, 0x4000, mwrsc_usrrsc);
        MWDMA_WaitEnd(8);
        MWSPR_RestoreSprMem(mwrsc_sfdrsc, 0x4000, 0);
        MWDMA_WaitEnd(9);
        mwrsc_owner = 1;
    }
}
