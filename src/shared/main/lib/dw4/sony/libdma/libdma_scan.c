// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libdma/libdma.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/sony/libdma.h"
#include "dw4/sony/libkernl.h"

#define D_CTRL (*(volatile unsigned int *)0x1000e000)
#define D_STAT (*(volatile unsigned int *)0x1000e010)
#define D_PCR (*(volatile unsigned int *)0x1000e020)
#define D_SQWC (*(volatile unsigned int *)0x1000e030)
#define D_RBSR (*(volatile unsigned int *)0x1000e040)
#define D_RBOR (*(volatile unsigned int *)0x1000e050)
#define D_STADR (*(volatile unsigned int *)0x1000e060)
#define D_ENABLER (*(volatile unsigned int *)0x1000f520)
#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)

#define D_CHCR_STR 0x100
#define D_ENABLE_CPND 0x10000
#define DMA_CHANNELS 10

unsigned int sceDmaPause(sceDmaChan *d);
int sceDmaPutEnv(sceDmaEnv *env);

extern char __ps2_libinfo__[16];

extern sceDmaChan *dch[DMA_CHANNELS];

extern sceDmaEnv sceDmaCurrentEnv;


/* Spins while the channel runs; after about 16M polls it reports and pauses it. */
extern char D_00219378[];
// src: DW4 src/sony/libdma/libdma.c WaitDma
void WaitDma(sceDmaChan *d) {
    int n = 0x1000000;

    while (*(volatile unsigned int *)&d->chcr.word & D_CHCR_STR) {
        if (--n < 0) {
            scePrintf(D_00219378 /* "libdma: sync timeout\n" */);
            sceDmaPause(d);
        }
    }
}

void WatchDma(sceDmaChan *d, unsigned int addr, int limit);

extern const int isclr[DMA_CHANNELS];

extern const unsigned char ststbl[DMA_CHANNELS];
extern const unsigned char stdtbl[DMA_CHANNELS];
extern const unsigned char mfdtbl[DMA_CHANNELS];

unsigned int CheckAddress(unsigned int addr);

void memclr(char *p, int size);

sceDmaChan *sceDmaGetChan(unsigned int id);

int sceDmaReset(int enable);

int sceDmaPutEnv(sceDmaEnv *env);

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env);

unsigned int sceDmaPutStallAddr(unsigned int addr);

void sceDmaSend(sceDmaChan *d, void *tag);

void sceDmaSendN(sceDmaChan *d, void *addr, int qwc);

void sceDmaSendI(sceDmaChan *d, void *addr, int qwc);

void sceDmaRecv(sceDmaChan *d);

void sceDmaRecvN(sceDmaChan *d, void *addr, int qwc);

void sceDmaRecvI(sceDmaChan *d, void *addr, int qwc);

int sceDmaSync(sceDmaChan *d, int mode, int timeout);

int sceDmaWatch(sceDmaChan *d, unsigned int addr, int mode, int limit);

unsigned int sceDmaPause(sceDmaChan *d);

unsigned int sceDmaRestart(sceDmaChan *d, unsigned int stat);
