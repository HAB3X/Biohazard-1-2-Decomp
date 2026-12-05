// cc: ee-gcc2.9-991111-01 -O2 -G0
/* Sony libkernl: DMA channel interrupt control. */
#include "ico/eekernel.h"
#include "ico/eeregs.h"
#include "ico/libkernl_internal.h"

#define SYNC() __asm__ __volatile__("sync" : : : "memory")

#define MFC0_STATUS(dst) __asm__ __volatile__("mfc0 %0, $12" : "=r"(dst))
#define COP0_STATUS_EIE 0x10000

// src: ICO sce/libkernl/intr.c iDisableDmac
int iDisableDmac(int channel) {
    int r = _iDisableDmac(channel);
    SYNC();
    return r;
}
