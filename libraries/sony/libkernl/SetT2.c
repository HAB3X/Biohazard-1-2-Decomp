// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > SetT2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/timer.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "libc/string_3.h"
/* Bits of the processor's status word (coprocessor 0 register 12): EIE, interruptions allowed; EXL and ERL, the
   processor is handling an interruption or an error (its privileged state, where the counter chip may be written). */
#define SR_EIE 0x10000
#define SR_EXL 0x2
#define SR_ERL 0x4

void SetT2(unsigned int addr, unsigned int value);

/* Writes one value to the console's counter chip (see InitTimer) with interruptions held off, so the write cannot be
   broken into. It is written in assembly (the processor's own instructions, with mfc0/mtc0 reading and writing the
   status word and eret leaving the privileged state) because the chip can only be written from the processor's
   privileged state.
   In: `addr`, which of the chip's settings; `value`, what to write. Out: nothing. The timer library's SetT2_COUNT,
   SetT2_MODE and SetT2_COMP call it, when InitTimer starts the stopwatch the library's alarms and time-limit counts
   run on.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/timer.c SetT2
void SetT2(unsigned int addr, unsigned int value)  {
    unsigned int eie;
    unsigned int status;

    /* Step 1. Read whether interruptions are allowed right now. */
    __asm__("mfc0 %0, $12" : "=r"(eie));
    eie &= SR_EIE;
    /* Step 2. If they are, switch them off, and check until they really are off. */
    if (eie) {
        do {
            __asm__ volatile(".p2align 3\n"
                             "di\n"
                             "sync.p\n"
                             "mfc0 %0, $12" : "=r"(status));
        } while (status & SR_EIE);
    }
    /* Step 3. Move the processor into its privileged state, keeping the "interruptions allowed" setting as it was. */
    __asm__ volatile("mfc0 %0, $12\n\tsync.p" : "=r"(status));
    status = ((status | SR_EXL | SR_ERL) ^ SR_EXL) | eie;
    __asm__("mtc0 %0, $12\n\tsync.p" : : "r"(status));
    /* Step 4. Write the value to the chip. */
    *(unsigned int *)addr = value;
    /* Step 5. Leave the privileged state and return to the caller in one move. */
    __asm__(".set push\n\t.set noreorder\n\tmtc0 $31, $30\n\tsync.p\n\teret\n\t.set pop");
}
