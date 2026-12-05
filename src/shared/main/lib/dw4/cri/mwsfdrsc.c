// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfdrsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/sony/libdma.h"
#define DMA_CH_FROM_SPR 8
#define DMA_CH_TO_SPR 9

void mwrsc_WaitSprDmaEnd(void);

int MWSPR_SaveSprMem(int sprOfs, int size, void *dst);

int MWSPR_RestoreSprMem(void *src, int size, int sprOfs);

void MWDMA_WaitEnd(int id);

void MWRSC_SaveRsc(void);

void MWRSC_RestoreRsc(void);

// src: DW4 src/cri/mwsfdrsc.c mwrsc_WaitSprDmaEnd
void mwrsc_WaitSprDmaEnd(void)  {
    MWDMA_WaitEnd(DMA_CH_FROM_SPR);
    MWDMA_WaitEnd(DMA_CH_TO_SPR);
}

int MWSPR_SaveSprByDma(int sprOfs, int size, void *dst) __asm__("MWSPR_SaveSprMem");

int MWSPR_SaveSprByDma(int sprOfs, int size, void *dst);

int MWSPR_SaveSprMem(int sprOfs, int size, void *dst);

// src: DW4 src/cri/mwsfdrsc.c MWSPR_SaveSprByDma
int MWSPR_SaveSprByDma(int sprOfs, int size, void *dst)  {
    sceDmaChan *ch = sceDmaGetChan(DMA_CH_FROM_SPR);
    ch->sadr = sprOfs;
    sceDmaRecvN(ch, dst, size / 16);
    return 0;
}

int MWSPR_RestoreSprByDma(void *src, int size, int sprOfs) __asm__("MWSPR_RestoreSprMem");

int MWSPR_RestoreSprByDma(void *src, int size, int sprOfs);

int MWSPR_RestoreSprMem(void *src, int size, int sprOfs);

// src: DW4 src/cri/mwsfdrsc.c MWSPR_RestoreSprByDma
int MWSPR_RestoreSprByDma(void *src, int size, int sprOfs)  {
    sceDmaChan *ch = sceDmaGetChan(DMA_CH_TO_SPR);
    ch->sadr = sprOfs;
    sceDmaSendN(ch, src, size / 16);
    return 0;
}

// src: DW4 src/cri/mwsfdrsc.c MWDMA_WaitEnd
void MWDMA_WaitEnd(int id)  {
    sceDmaChan *ch = sceDmaGetChan(id);
    while (sceDmaSync(ch, 1, 30) != 0) {
    }
}

// src: DW4 src/cri/mwsfdrsc.c MWDMA_GetStat
void MWDMA_GetStat(int id, int *stat)  {
    *stat = sceDmaSync(sceDmaGetChan(id), 1, 30);
}

// src: DW4 src/cri/mwsfdrsc.c mwPlySaveRsc
void mwPlySaveRsc(void)  {
    MWRSC_SaveRsc();
}

// src: DW4 src/cri/mwsfdrsc.c mwPlyRestoreRsc
void mwPlyRestoreRsc(void)  {
    MWRSC_RestoreRsc();
}

/* Empty hooks: the player calls the first two when it starts a file range and the third from its
 * server's stop path. */
// src: DW4 src/cri/mwsfdrsc.c MWSFSEE_StartFnameSub1
void MWSFSEE_StartFnameSub1(void *ply, int ofst, int nsct)  {
}
