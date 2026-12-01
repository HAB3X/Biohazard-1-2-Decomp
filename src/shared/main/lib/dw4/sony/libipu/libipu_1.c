// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libipu/libipu.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define setD4_CHCR func_00113C78
#include "dw4/sony/libipu.h"
#include "dw4/sony/libkernl.h"

#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_CTRL (*(volatile unsigned int *)0x10002010)
#define IPU_BP (*(volatile unsigned int *)0x10002020)
#define D3_CHCR (*(volatile unsigned int *)0x1000b000)
#define D3_MADR (*(volatile unsigned int *)0x1000b010)
#define D3_QWC (*(volatile unsigned int *)0x1000b020)
#define D4_CHCR (*(volatile unsigned int *)0x1000b400)
#define D4_MADR (*(volatile unsigned int *)0x1000b410)
#define D4_QWC (*(volatile unsigned int *)0x1000b420)
#define D4_TADR (*(volatile unsigned int *)0x1000b430)
#define D_ENABLER (*(volatile unsigned int *)0x1000f520)
#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)

#define D_CHCR_STR 0x100
#define D_ENABLE_CPND 0x10000
#define IPU_CTRL_BUSY 0x80000000
#define IPU_CTRL_IFC_FP_MASK 0xf0

void setD3_CHCR(unsigned int chcr);


// src: DW4 src/sony/libipu/libipu.c setD4_CHCR
void setD4_CHCR(unsigned int chcr) {
    int intr = DIntr();

    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    if (intr) EIntr();
}

void sceIpuStopDMA(sceIpuDmaEnv *env);

void sceIpuRestartDMA(sceIpuDmaEnv *env);

int sceIpuSync(int mode, unsigned short timeout);
