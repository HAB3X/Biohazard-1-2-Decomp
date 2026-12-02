// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "ico/eekernel.h"
#include "ico/eeregs.h"
#include "ico/libkernl_internal.h"

#define SYNC() __asm__ __volatile__("sync" : : : "memory")

#define MFC0_STATUS(dst) __asm__ __volatile__("mfc0 %0, $12" : "=r"(dst))
#define COP0_STATUS_EIE 0x10000

int DisableIntc(int cause);

int EnableIntc(int cause);

int DisableDmac(int channel);

int EnableDmac(int channel);

int iEnableIntc(int cause);

int iDisableIntc(int cause);

int iEnableDmac(int channel);

int iDisableDmac(int channel);

void setup(int num, int addr);

void Copy(char *dst, char *src, int len);

int kCopy(int *dst, int *src, unsigned int n);


/* An EE syscall leaf (`addiu $3,$zero,NUM; syscall 0`, the `jr $31; nop`
   from gcc's epilogue) that takes an argument and returns the kernel's $v0:
   syscall 91 is GetEntryAddress(num). */
// src: ICO sce/libkernl/intr.c GetEntryAddress
int GetEntryAddress(int num) {
    __asm__ __volatile__("addiu $3, $0, 91\n\tsyscall 0" : : : "$3", "memory");
}

extern unsigned int alarm_handler[464];

extern unsigned int alarm_entry[8];

extern int alarm_syscalls[16];

void InitAlarm(void);
