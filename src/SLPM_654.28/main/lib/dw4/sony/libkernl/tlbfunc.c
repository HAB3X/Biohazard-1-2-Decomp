// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tlbfunc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/sony/libkernl.h"

#define EXC_TLB_MOD 1
#define EXC_TLB_COUNT 3
#define EXC_COUNT 13

#define TLB_ENTRIES 48
#define TLB_USER_FIRST 13
#define TLB_USER_COUNT (TLB_ENTRIES - TLB_USER_FIRST)

#define TLB_PATCH_ADDR ((void *)0x80075000)
#define TLB_PATCH_SIZE 0x330

#define EXTENDED_MEMORY 0x02000000

typedef unsigned int u_int;

typedef u_int TlbEntry[4];

typedef struct {
    int nkernel;
    int ndefault;
    int nextend;
    int wired;
    TlbEntry *kernel;
    TlbEntry *deflt;
    TlbEntry *extend;
} TlbInfo;

void *SetVTLBRefillHandler(int cause, void *handler);
void *SetVCommonHandler(int cause, void *handler);
void _kTLBException(void);
void _kExitTLBHandler(void);
void _kDebugException(void);
int GetMemorySize(void);
int _InitTLB(void);

int kCopy(int *dst, int *src, unsigned int size);
int InitTLB32MB(void);

extern unsigned char tlbsrc[TLB_PATCH_SIZE];

extern void *_kTLBRefillHandler;
extern void *_kDebugHandler[16];
extern char *_kExecArg;

extern SyscallEntry SysEntry_tlbfunc[8];

extern TlbEntry kernelTLB[13];

extern TlbEntry defaultTLB[18];

extern TlbEntry extendTLB[8];

extern TlbInfo TLBInfo;

void *SetTLBHandler(void *handler);

void *SetDebugHandler(int cause, void *handler);

int Copy(void *dst, void *src, int size);

int kCopy(int *dst, int *src, unsigned int size);

void *GetEntryAddress(int number);

void setup(int number, void *handler);

void InitTLBFunctions(void);

int PutTLBEntry(u_int pagemask, u_int hi, u_int lo0, u_int lo1);

int iPutTLBEntry(u_int pagemask, u_int hi, u_int lo0, u_int lo1);

int _SetTLBEntry(int index, u_int pagemask, u_int hi, u_int lo0, u_int lo1);

int SetTLBEntry(int index, u_int pagemask, u_int hi, u_int lo0, u_int lo1);

int iSetTLBEntry(int index, u_int pagemask, u_int hi, u_int lo0, u_int lo1);

int GetTLBEntry(int index, u_int *pagemask, u_int *hi, u_int *lo0, u_int *lo1);

int iGetTLBEntry(int index, u_int *pagemask, u_int *hi, u_int *lo0, u_int *lo1);

int ProbeTLBEntry(u_int hi, u_int *pagemask, u_int *lo0, u_int *lo1);

int iProbeTLBEntry(u_int hi, u_int *pagemask, u_int *lo0, u_int *lo1);


// src: DW4 src/sony/libkernl/tlbfunc.c ExpandScratchPad
int ExpandScratchPad(u_int page) {
    __asm__("li $3, 89\n\tsyscall");
}

int InitTLB(void);

int InitTLB32MB(void);
