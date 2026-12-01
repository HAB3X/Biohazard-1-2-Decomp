// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopreset.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libkernl.h"

#define SIF_REG_MAINADDR 0x80000000
#define SIF_REG_MSFLAG 0x80000002
#define SIF_REG_SMFLAG 4

#define SIF_STAT_SIFINIT 0x10000
#define SIF_STAT_CMDINIT 0x20000
#define SIF_STAT_BOOTEND 0x40000

#define SIF_CMD_RESET 0x80000003
#define SIF_DMA_INT_O 0x04
#define SIF_DMA_ERT 0x40

#define RESET_ARG_MAX 80

typedef struct {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    void *dest;
    int cid;
    unsigned int opt;
    int size;
    int mode;
    char arg[RESET_ARG_MAX];
}  SifResetPacket;

void sceSifStopDma(void);

extern SifResetPacket resetPacket;

int sceSifResetIop(const char *arg, int mode);


// src: DW4 src/sony/libkernl/iopreset.c sceSifIsAliveIop
int sceSifIsAliveIop(void) {
    if (sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_SIFINIT) {
        return 1;
    }
    return 0;
}


// src: DW4 src/sony/libkernl/iopreset.c sceSifSyncIop
int sceSifSyncIop(void) {
    if (!(sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_BOOTEND)) {
        return 0;
    }
    sceResetttyinit();
    sceSifExecNotifyHandler(1, (void *)1);
    sceSifExecNotifyHandler(0, (void *)1);
    return 1;
}


extern char D_0021A820[];
extern char D_0021A830[];
// src: DW4 src/sony/libkernl/iopreset.c sceSifRebootIop
int sceSifRebootIop(const char *arg) {
    char param[RESET_ARG_MAX];
    const char *udnl = D_0021A820 /* "rom0:UDNL " */;
    const char *p;
    char *d;
    for (p = arg; *p; p++);
    /* "rom0:UDNL ", arg and the terminator must fit the reset argument */
    if ((unsigned int)(p + 11 - arg) > RESET_ARG_MAX) {
        scePrintf(D_0021A830 /* "too long parameter '%s'\n" */, arg);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = param;
    while (*udnl) *d++ = *udnl++;
    while (*arg) *d++ = *arg++;
    *d = 0;
    return sceSifResetIop(param, 0);
}
