// cc: ee-gcc2.9-991111-01 -O2 -G0 -DSKIP_ASM
/* From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission): src/dds1/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define _kDebugException D_0011D280
#define debugHandlers _kDebugHandler
#define printfPutchar putchar_hook
#include "dds/common.h"
#include "dds/newlib_stat.h"
#include "dds/sdk_libgcc.h"
#include "dds/ps2asm.h"
#include "dds/sif_rpc.h"
#include "dds/ps2asm.h"

extern s32 DIntr(void);

extern s32 EIntr(void);

// src: DDS src/dds1/sdk/libkernl.c VSync
void VSync(void)  {
    s32 enabled;

    enabled = DIntr();
    *(volatile u32 *)0x1000F000 = 4;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    while ((*(volatile u32 *)0x1000F000 & 4) == 0) {
    }
    enabled = DIntr();
    *(volatile u32 *)0x1000F000 = 4;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
}

extern void SetVSyncFlag(volatile u32 *flag, volatile u64 *result);

// src: DDS src/dds1/sdk/libkernl.c VSync2
u64 VSync2(void)  {
    /* Kernel-published outputs: keep the result read after interrupt restore. */
    volatile u32 flag = 0;
    volatile u64 result;
    s32 enabled;

    SetVSyncFlag(&flag, &result);
    enabled = DIntr();
    *(volatile u32 *)0x1000F000 = 4;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    while ((*(volatile u32 *)0x1000F000 & 4) == 0 && flag == 0) {
    }
    enabled = DIntr();
    *(volatile u32 *)0x1000F000 = 4;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    return result;
}

extern void kprintf(const char *format, ...);

extern void kprintf(const char *format, ...);

#undef TTY_CALLBACK_WORD

extern s32 sceDeci2Open(u16 protocol, void *argument,
                       void (*handler)(s32, s32, void *));

extern s32 ftoi(u64 bits);

extern void (*printfPutchar)(s32 character) ;

extern char D_0021A648[];

extern char D_0021A650[];

extern char D_0021A640[];

// src: DDS src/dds1/sdk/libkernl.c printfloat
void printfloat(f64 value)  {
    s32 exponent = 0;
    s32 digits;

    if (value < 0.0) {
        value = 0.0 - value;
        printfPutchar('-');
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = ftoi((u64)(value * 1000000.0));
    kprintf(D_0021A640 /* "0.%d" */, digits);
    if (exponent >= 0) {
        kprintf(D_0021A648 /* "e+%d" */, exponent);
    } else {
        kprintf(D_0021A650 /* "e%d" */, exponent);
    }
}

extern void (*printfPutchar)(s32 character) ;

void kprintf(const char *format, ...);

void sceSifAddCmdHandler(s32 command, void (*handler)(void *, void *), void *argument);

#include "dds/sdk_libkernl.h"

extern void sceSifAddCmdHandler(s32 command, void (*handler)(void *, void *), void *argument);

extern s32 DIntr(void);

extern s32 EIntr(void);

extern void sceSifAddCmdHandler(s32 command, void (*handler)(void *, void *), void *argument);

typedef void (*deci2Handler_t)(s32 event, s32 parameter, void *argument);

s32 sceDeci2Open(u16 protocol, void *argument, deci2Handler_t handler);

extern void *debugHandlers[16];

extern void _kDebugException();

extern void *SetVTLBRefillHandler(s32 index, void *handler);

extern void *SetVCommonHandler(s32 index, void *handler);

// src: DDS src/dds1/sdk/libkernl.c SetDebugHandler
void *SetDebugHandler(s32 index, void *handler)  {
    void *previous;

    if (((u32)index - 1) >= 13) {
        return (void *)-1;
    }

    previous = debugHandlers[index];
    debugHandlers[index] = handler;
    if (((u32)index - 1) < 3) {
        SetVTLBRefillHandler(index, _kDebugException);
    } else {
        SetVCommonHandler(index, _kDebugException);
    }
    return previous;
}
