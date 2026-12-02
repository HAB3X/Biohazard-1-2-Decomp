// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0032f938.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "godhand/criStm.h"
#include "godhand/sync.h"
#include "godhand/globals.h"

extern void *func_003A52F0(void *p, int v, int n);
extern void ADXPS2_ResumeIdleThrd(void);
extern void func_00325FA8(void);
extern void func_0033BFB8(void);
extern void func_0033BFE8(void);
extern void SetFlagAndForward_325EF8(void);
extern int func_00348210(int *a, int *b, int *c);
extern int func_0033B810(int type, int arg0, int arg1, int arg2);
extern void sfxzmv_InitHn(int);
extern int D_003EE800;
extern void sfxalp_InitHn(int);
extern int D_003F1EC8;
extern int GetArrayElemA0C_35A1C8(int, int);
extern int SFH_AnlyMaxFrmNum(int, int *);
extern void Obj33F8_Init_D003EB858_F888(void);
extern int func_0033C520(void);
extern void func_0033C708(int);

__attribute__((section(".text.ADXB_Init")))
void ADXB_Init(void);

__attribute__((section(".text.func_0034B8D8")))
int func_0034B8D8(int value);

__attribute__((section(".text.func_00344F30")))
int func_00344F30(int value);


// src: GODHAND src/cod/0032f938.c QueryIntrContext
unsigned int QueryIntrContext(void) {
    unsigned int status;
    GH_MFC0_STATUS(status);
    return !(status & 1);
}

__attribute__((section(".text.ADXM_WaitVsync")))
void ADXM_WaitVsync(void);

__attribute__((section(".text.MWSFSVM_EntryIdleFunc")))
int MWSFSVM_EntryIdleFunc(int arg0, int arg1, int arg2);

__attribute__((section(".text.MWSFSVM_EntryMainFunc")))
int MWSFSVM_EntryMainFunc(int arg0, int arg1, int arg2);

__attribute__((section(".text.func_003481D8")))
int func_003481D8(void);

__attribute__((section(".text.sfadxt_GetHd")))
void *sfadxt_GetHd(char *self);

__attribute__((section(".text.sfmpv_GetHd")))
void *sfmpv_GetHd(char *self);

__attribute__((section(".text.func_0032F938")))
void func_0032F938(unsigned char *a0);

__attribute__((section(".text.sfadxt_GetNchSfreq")))
int sfadxt_GetNchSfreq(int a0, int *a1, int *a2);

__attribute__((section(".text.func_0035FEF0")))
void *func_0035FEF0(void);

__attribute__((section(".text.func_0036CAB0")))
void *func_0036CAB0(void);
