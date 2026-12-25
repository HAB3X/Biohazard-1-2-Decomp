// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > iopheap_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopheap.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/sifdev.h"
#define IH_SERVER 0x80000003

extern int _bind;

extern sceSifClientData cd;

/* Connects to the second processor's memory service. The game calls it once at start-up, before asking for any memory
   on that side. Out: 0 when connected, -1 when the request link failed.
   Name: Sony's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifInitIopHeap
int sceSifInitIopHeap(void)  {
    int i;

    while (1) {
        /* Ask to connect. If the service is not up yet, pause (count down from 1,048,576 doing nothing) and ask
           again. */
        if (sceSifBindRpc(&cd, IH_SERVER, 0) < 0) {
            return -1;
        }
        if (cd.serve != 0) {
            _bind = 0;
            break;
        }
        i = 0x100000;
        while (i--)
            ;
    }
    return 0;
}
