// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfdrsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/sony/libdma.h"

#define MWSFD_SPR_SIZE 0x4000
#define MWSFD_SPR_ADDR 0x70000000
#define DMA_CH_FROM_SPR 8
#define DMA_CH_TO_SPR 9

typedef void (*MwsfdSprCbFn)(void *ply, int sprEnable);

extern int mwsfd_enable;
extern MwsfdSprCbFn mwsfd_spr_cb;
extern int mwsfd_spr_swapped;
extern int mwsfd_spr_cpu_copy;
extern char mwsfd_spr_save_buf[MWSFD_SPR_SIZE];
extern char mwsfd_spr_work_buf[MWSFD_SPR_SIZE];

void mwrsc_InitVal(void);
int MWSFD_GetUseSPR(void);
void mwrsc_WaitSprDmaEnd(void);
int MWSPR_SaveSprMem(int sprOfs, int size, void *dst);
int MWSPR_RestoreSprMem(void *src, int size, int sprOfs);
void MWDMA_WaitEnd(int id);

void MWSFD_InitRsc(void);

void MWSFD_FinishRsc(void);

void MWRSC_SaveRsc(void);

void MWRSC_RestoreRsc(void);

void MWSFD_SetUseSPR(int enable);

int MWSFD_GetUseSPR(void);

void MWSFD_SetSprCbFn(MwsfdSprCbFn fn);

void MWSFD_ExecSprCbFn(void *ply);

void mwrsc_InitVal(void);

void mwrsc_WaitSprDmaEnd(void);

int MWSPR_SaveSprByCpu(int sprOfs, int size, void *dst);
int MWSPR_SaveSprByDma(int sprOfs, int size, void *dst);

int MWSPR_SaveSprMem(int sprOfs, int size, void *dst);

int MWSPR_SaveSprByCpu(int sprOfs, int size, void *dst);

int MWSPR_SaveSprByDma(int sprOfs, int size, void *dst);

int MWSPR_RestoreSprByCpu(void *src, int size, int sprOfs);
int MWSPR_RestoreSprByDma(void *src, int size, int sprOfs);

int MWSPR_RestoreSprMem(void *src, int size, int sprOfs);

int MWSPR_RestoreSprByCpu(void *src, int size, int sprOfs);

int MWSPR_RestoreSprByDma(void *src, int size, int sprOfs);

void MWSFD_SetSprCpMode(int on);

int MWSFD_GetSprCpMode(void);

void MWDMA_WaitEnd(int id);

void MWDMA_GetStat(int id, int *stat);

void ADXM_WaitVsync(void);


// src: DW4 src/cri/mwsfdrsc.c mwPlySwitchToIdle
void mwPlySwitchToIdle(void) {
    /* Outbreak's waits a vsync with the resources saved */
    mwPlySaveRsc();
    ADXM_WaitVsync();
    mwPlyRestoreRsc();
}

void mwPlySaveRsc(void);

void mwPlyRestoreRsc(void);

void MWSFSEE_StartFnameSub1(void *ply, int ofst, int nsct);

void MWSFSEE_StartFnameSub2(void *ply, int ofst, int nsct);

void MWSFSEE_ChkSupply(void *ply);
