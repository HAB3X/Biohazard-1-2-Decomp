// cc: ee-gcc2.9-991111-01 -O2 -G0 -DSKIP_ASM
/* BOTH GAMES | libraries > sony > libkernl > libkernl.c */
/* Sony's kernel library (libkernl): waiting for the TV's next picture (the vertical blank), printing a decimal number
   in debug text, and the routine developers set for crashes.
   From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission):
   src/dds1/sdk/libkernl.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _kDebugException D_0011D280
#include "sdk/common_3.h"
#include "sdk/sdk_libgcc.h"
#include "sdk/ps2asm.h"
#include "sdk/sdk_libkernl.h"

#define INTC_STAT (*(volatile u32 *)0x1000F000)
#define INTC_VBLANK_START 4

extern void (*putchar_hook)(s32 character);
extern void *_kDebugHandler[16];
/* printfloat's three texts, kept in the game's data (each use shows the text in a comment). */
extern char D_0021A640[];
extern char D_0021A648[];
extern char D_0021A650[];

void SetVSyncFlag(volatile u32 *flag, volatile u64 *result);
void kprintf(const char *format, ...);
s32 ftoi(u64 bits);
void _kDebugException();
void *SetVTLBRefillHandler(s32 index, void *handler);
void *SetVCommonHandler(s32 index, void *handler);

/* Waits until the TV starts its next picture (60 times a second). Programs use that moment to keep in step with the
   screen. sceGsSyncV (Sony's graphics library) calls it when the game waits for the screen.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DDS src/dds1/sdk/libkernl.c VSync
void VSync(void) {
    s32 enabled;

    /* Step 1. Clear the "picture started" mark, with interruptions off for a moment. */
    enabled = DIntr();
    INTC_STAT = INTC_VBLANK_START;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    /* Step 2. Spin until the mark appears again. */
    while ((INTC_STAT & INTC_VBLANK_START) == 0) {
    }
    /* Step 3. Clear the mark again. */
    enabled = DIntr();
    INTC_STAT = INTC_VBLANK_START;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
}

/* Waits until the TV starts its next picture, as VSync does, and also returns a value the console stores at that
   moment (the graphics chip's status, which says which half-picture is showing). Out: that value. sceGsSyncV calls
   it, like VSync.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DDS src/dds1/sdk/libkernl.c VSync2
u64 VSync2(void) {
    volatile u32 flag = 0;
    volatile u64 result;
    s32 enabled;

    /* Step 1. Ask the console to set `flag` and fill `result` when the picture starts. */
    SetVSyncFlag(&flag, &result);
    /* Step 2. Clear the "picture started" mark, with interruptions off for a moment. */
    enabled = DIntr();
    INTC_STAT = INTC_VBLANK_START;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    /* Step 3. Spin until the mark appears or the console sets the flag. */
    while ((INTC_STAT & INTC_VBLANK_START) == 0 && flag == 0) {
    }
    /* Step 4. Clear the mark again. */
    enabled = DIntr();
    INTC_STAT = INTC_VBLANK_START;
    EE_SYNC();
    if (enabled != 0) {
        EIntr();
    }
    return result;
}

/* Prints a decimal number in debug text, in the form 0.dddddd followed by a power of ten. In: `value`. kvprintf
   (Sony's debug printing, kprintf2.c) calls it for a number written with "%e" or "%f"; players never see that text.
   A line marked @bug is a mistake in Sony's original code, kept because the game's code has it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DDS src/dds1/sdk/libkernl.c printfloat
void printfloat(f64 value) {
    s32 exponent = 0;
    s32 digits;

    /* Step 1. A negative number: print "-" and carry on with its size. */
    if (value < 0.0) {
        value = 0.0 - value;
        putchar_hook('-');
    }
    /* Step 2. Scale the number into the range 0.1 to 1, counting the powers of ten taken out or put in. */
    if (value < 0.1) {
        /* @bug: 0.0 never leaves this loop. */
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
    /* Step 3. Print six digits after "0.".
       @bug: ftoi expects the number in the form the processor stores it, but gets an ordinary whole number here (the
       value times a million, at most 1,000,000). Read in that stored form, any such number is a tiny fraction, so ftoi
       answers 0 and every number prints as "0.0" with its power of ten. */
    digits = ftoi((u64)(value * 1000000.0));
    kprintf(D_0021A640 /* "0.%d" */, digits);
    /* Step 4. Print the power of ten, with a "+" when it is not negative. */
    if (exponent >= 0) {
        kprintf(D_0021A648 /* "e+%d" */, exponent);
    } else {
        kprintf(D_0021A650 /* "e%d" */, exponent);
    }
}

/* Sets the routine that runs when the program crashes in one of 13 ways (a bad address, a bad instruction and so on).
   Developers use it to show a crash screen. In: `index`, which kind of crash, 1 to 13; `handler`, the routine. Out:
   the routine set before, or -1 for a bad index. Nothing in the game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DDS src/dds1/sdk/libkernl.c SetDebugHandler
void *SetDebugHandler(s32 index, void *handler) {
    void *previous;

    /* Step 1. Refuse an index outside 1 to 13. */
    if (((u32)index - 1) >= 13) {
        return (void *)-1;
    }

    /* Step 2. Swap the routine in. */
    previous = _kDebugHandler[index];
    _kDebugHandler[index] = handler;
    /* Step 3. Tell the console to send that kind of crash to _kDebugException, which calls the routine. Kinds 1 to 3
       are faults in the table that turns the program's addresses into memory places (the TLB); the console keeps
       those apart, so they are set with SetVTLBRefillHandler. Every other kind is set with SetVCommonHandler. */
    if (((u32)index - 1) < 3) {
        SetVTLBRefillHandler(index, _kDebugException);
    } else {
        SetVCommonHandler(index, _kDebugException);
    }
    return previous;
}
