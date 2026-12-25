// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > kprintf2_0_kputchar.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"
#define SIO_ISR (*(volatile int *)0x1000F130)
#define SIO_TXFIFO (*(volatile char *)0x1000F180)
#define SIO_ISR_TX_FULL 0x8000

/* Sends one character out of the console's serial port (a socket for a developer's cable; a player never sees it).
   In: `c`. Out: `c`.
   serialPutchar calls it for each character of debug text.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/kprintf2.c kputchar
int kputchar(int c)  {
    /* Wait while the port is still busy with earlier characters. */
    while (SIO_ISR & SIO_ISR_TX_FULL)
        ;
    SIO_TXFIFO = c;
    return c;
}
