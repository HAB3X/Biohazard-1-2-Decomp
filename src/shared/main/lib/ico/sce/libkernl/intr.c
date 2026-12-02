// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define _iDisableDmac func_00114130
#define _iDisableIntc func_00114110
#define _iEnableDmac func_00114120
#define _iEnableIntc func_00114100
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


// src: ICO sce/libkernl/intr.c iEnableIntc
int iEnableIntc(int cause) {
    int r = _iEnableIntc(cause);
    SYNC();
    return r;
}


// src: ICO sce/libkernl/intr.c iDisableIntc
int iDisableIntc(int cause) {
    int r = _iDisableIntc(cause);
    SYNC();
    return r;
}


// src: ICO sce/libkernl/intr.c iEnableDmac
int iEnableDmac(int channel) {
    int r = _iEnableDmac(channel);
    SYNC();
    return r;
}


// src: ICO sce/libkernl/intr.c iDisableDmac
int iDisableDmac(int channel) {
    int r = _iDisableDmac(channel);
    SYNC();
    return r;
}

void setup(int num, int addr);

void Copy(char *dst, char *src, int len);

int kCopy(int *dst, int *src, unsigned int n);

int GetEntryAddress(int num);

extern unsigned int alarm_handler[464];

extern unsigned int alarm_entry[8];

extern int alarm_syscalls[16];

void InitAlarm(void);
