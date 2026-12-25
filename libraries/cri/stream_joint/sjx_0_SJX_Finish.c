// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_Finish.c */
/* CRI joint exchange between the EE and the IOP (SJX): closing it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/dtx.h"
#include "sdk/sifdev.h"

extern int sjx_init_cnt;
extern int sjx_iopheap;
extern DtxObj *sjx_dtx;

/* Counts one user of the pipe links out. The last one ends the message link they use, frees its memory on the second
   processor, and shuts the message links down.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the sound output shuts down (PS2RNA_Finish).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjx.c SJX_Finish
void SJX_Finish(void) {
    if (--sjx_init_cnt == 0) {
        DTX_Destroy(sjx_dtx);
        sjx_dtx = 0;
        if (sjx_iopheap != 0) {
            sceSifFreeIopHeap(sjx_iopheap);
            sjx_iopheap = 0;
        }
        DTX_Finish();
    }
}
