// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdrsc.c */
/* CRI Sofdec player: saving and loading the scratchpad by DMA, and sharing it with the game.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfdrsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libdma_2.h"

#define DMA_CH_FROM_SPR 8
#define DMA_CH_TO_SPR 9

void MWDMA_WaitEnd(int id);
void MWRSC_SaveRsc(void);
void MWRSC_RestoreRsc(void);

/* Waits until both fast copies to and from the processor's small quick memory (the "scratchpad", 16 KB inside the
   main processor) have finished. MWRSC_SaveRsc and MWRSC_RestoreRsc call it when the scratchpad changes hands
   between the game and the movie decoder.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c mwrsc_WaitSprDmaEnd
void mwrsc_WaitSprDmaEnd(void) {
    MWDMA_WaitEnd(DMA_CH_FROM_SPR);
    MWDMA_WaitEnd(DMA_CH_TO_SPR);
}

/* Starts a fast copy of part of the scratchpad out to ordinary memory. In: where in the scratchpad; how many bytes;
   where to. The copier moves 16 bytes at a time, so it is given "size / 16" pieces. Out: 0. MWRSC_SaveRsc and
   MWRSC_RestoreRsc call it when the scratchpad changes hands.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c MWSPR_SaveSprByDma (the same bytes as this function, under the donor's name)
int MWSPR_SaveSprMem(int sprOfs, int size, void *dst) {
    sceDmaChan *ch = sceDmaGetChan(DMA_CH_FROM_SPR);
    ch->sadr = sprOfs;
    sceDmaRecvN(ch, dst, size / 16);
    return 0;
}

/* Starts a fast copy from ordinary memory back into the scratchpad. In: where from; how many bytes; where in the
   scratchpad. The copier moves 16 bytes at a time, so it is given "size / 16" pieces. Out: 0. MWRSC_SaveRsc and
   MWRSC_RestoreRsc call it when the scratchpad changes hands.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c MWSPR_RestoreSprByDma (the same bytes as this function, under the donor's name)
int MWSPR_RestoreSprMem(void *src, int size, int sprOfs) {
    sceDmaChan *ch = sceDmaGetChan(DMA_CH_TO_SPR);
    ch->sadr = sprOfs;
    sceDmaSendN(ch, src, size / 16);
    return 0;
}

/* Waits until one fast-copy channel has finished: it asks Sony's sceDmaSync again and again (1: check and answer at
   once; 30 is a time limit Sony's code does not use) until the answer is 0. mwrsc_WaitSprDmaEnd and the scratchpad
   hand-over call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c MWDMA_WaitEnd
void MWDMA_WaitEnd(int id) {
    sceDmaChan *ch = sceDmaGetChan(id);
    while (sceDmaSync(ch, 1, 30) != 0) {
    }
}

/* Gives the state of one fast-copy channel: 0 when it has finished, 1 while it still runs. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c MWDMA_GetStat
void MWDMA_GetStat(int id, int *stat) {
    *stat = sceDmaSync(sceDmaGetChan(id), 1, 30);
}

/* Hands the scratchpad over to the movie decoder: the game's contents are saved and the movie's put in (CRI's name
   says "save": it saves the game's part). mwPlySwitchToIdle calls it each frame while a movie streams from the disc,
   and mwlSfdSleepDecSvr when a movie's decoding is put to sleep.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c mwPlySaveRsc
void mwPlySaveRsc(void) {
    MWRSC_SaveRsc();
}

/* Hands the scratchpad back to the game: the movie's contents are saved and the game's put back. mwPlySwitchToIdle
   calls it each frame while a movie streams from the disc, and mwlSfdSleepDecSvr when decoding is put to sleep.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c mwPlyRestoreRsc
void mwPlyRestoreRsc(void) {
    MWRSC_RestoreRsc();
}

/* Would be told each time a player starts reading a part of a file (`ofst`, where it starts, and `nsct`, how many
   2,048-byte disc blocks). A "hook" is an empty place left for extra code; it is empty in this version.
   mwSfdStartFnameSub calls it when a movie starts from a file name.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfdrsc.c MWSFSEE_StartFnameSub1
void MWSFSEE_StartFnameSub1(void *ply, int ofst, int nsct) {
}
