// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define _data_table D_0023D498

#include "dw4/sony/sif.h"
#include "dw4/support/eekernel.h"
#include "dw4/support/eekernel_gp.h"
#include "dw4/sony/libkernl.h"

#define DMAC_SIF0 5

#define SIF_CMD_M_INTR 0x1
#define SIF_CMD_M_WBDC 0x4

#define SIF_CMD_PACKET_MIN 16
#define SIF_CMD_PACKET_MAX 112

#define SIF_DMA_PACKET 0x44

#define SIF_SYSREG_SUBADDR 0x80000000
#define SIF_SYSREG_MAINADDR 0x80000001
#define SIF_REG_SUBADDR 2
#define SIF_REG_SMFLAG 4
#define SIF_STAT_CMDINIT 0x20000

#define SIF_SYS_CMD_MAX 32

#define D_STAT (*(volatile unsigned int *)0x1000E010)
#define D_STAT_CIS_SIF0 (1 << DMAC_SIF0)
#define D5_CHCR (*(volatile unsigned int *)0x1000C000)
#define D_CHCR_STR 0x100

#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

int AddDmacHandler(int channel, int (*handler)(int), int next);
int sceSifSetDChain(void);

extern int _cmd_init_check;
extern char _pckt_buffer[128];
extern char _send_buffer[64];
extern sceSifCmdChangeAddr _csdata;
extern int sif0_handleid;
extern sceSifCmdState _data_table;
extern sceSifCmdData _sys_buffer[SIF_SYS_CMD_MAX];
extern unsigned int soft_reg[32];

unsigned int isceSifSetDma(sceSifDmaData *transfers, int count);
int _sceSifCmdIntrHdlr(int channel);
int isceSifSetDChain(void);

typedef int quadword ;

void _set_sreg(sceSifCmdSRegData *packet, sceSifCmdState *state);

void _change_addr(sceSifCmdChangeAddr *packet, sceSifCmdState *state);

unsigned int sceSifGetSreg(int reg);

unsigned int sceSifSetSreg(int reg, unsigned int value);

sceSifCmdState *sceSifGetDataTable(void);

void sceSifInitCmd(void);

void sceSifExitCmd(void);

sceSifCmdData *sceSifSetCmdBuffer(sceSifCmdData *table, int count);

sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *table, int count);


// src: DW4 src/sony/libkernl/sifcmd.c sceSifAddCmdHandler
void sceSifAddCmdHandler(unsigned int cid, sceSifCmdHandler func, void *data) {
    if ((int)cid < 0) {
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].func = func;
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].data = data;
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].gp = GetGp();
    } else {
        _data_table.userTable[cid].func = func;
        _data_table.userTable[cid].data = data;
        _data_table.userTable[cid].gp = GetGp();
    }
}

void sceSifRemoveCmdHandler(unsigned int cid);

unsigned int _sceSifSendCmd(unsigned int cid, int mode, void *packet, int size, void *src,
                                   void *dest, int len);

unsigned int sceSifSendCmd(unsigned int cid, void *packet, int size, void *src, void *dest, int len);

unsigned int isceSifSendCmd(unsigned int cid, void *packet, int size, void *src, void *dest, int len);

int _sceSifCmdIntrHdlr(int channel);

void sceSifWriteBackDCache(void *ptr, int size);
