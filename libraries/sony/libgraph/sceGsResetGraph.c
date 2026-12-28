// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > sceGsResetGraph.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libgraph/sceGsResetGraph.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libgraph_2.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define GS_CSR (*(volatile unsigned long long *)0x12001000)
#define GS_CSR_RESET 0x200
#define GS_CSR_FLUSH 0x100
#define INTC_VBLANK_START 2

int GsPutIMR(unsigned long long imr);

void SetGsCrt(short interlace, short omode, short ffmode);

GsGParam gp = { 1, 2, 1, 3 };

/* Resets the graphics chip and sets the kind of TV picture. The game calls it at start-up and when it changes screen
   mode.
   In: `mode`, 0 for a full reset, 1 to throw away drawing in progress, 5 to set the TV mode without a reset; `inter`,
   interlaced or not; `omode`, NTSC or PAL; `ffmode`, field or frame mode. Interlaced: the TV draws every other line
   on one pass and the lines between on the next; field mode makes a new half-picture for each pass, frame mode one
   whole picture over two passes.
   Name: Sony's, from Digimon World 4's decomp.
   Games: Both games; File 2 also has its own copy in sceGsResetGraph_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libgraph/sceGsResetGraph.c sceGsResetGraph
void sceGsResetGraph(short mode, short inter, short omode, short ffmode)  {
    GsGParam *g;

    switch (mode) {
    /* Full reset: reset the chip, record the new mode and the chip's version, block all the chip's signals, and remove
       any "picture finished" function. Then set the TV mode. */
    case 0:
        g = sceGsGetGParam();
        GS_CSR = GS_CSR_RESET;
        g->inter = inter;
        g->omode = omode;
        g->version = (GS_CSR >> 16) & 0xff;
        GsPutIMR(0xff00);
        g->ffmode = ffmode ? 1 : 0;
        if (g->vsync_set) {
            DisableIntc(INTC_VBLANK_START);
            RemoveIntcHandler(INTC_VBLANK_START, g->vsync_id);
            g->vsync_set = 0;
            g->vsync_id = 0;
        }
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    /* Throw away drawing in progress. */
    case 1:
        GS_CSR = GS_CSR_FLUSH;
        break;
    /* Record the new mode and set the TV mode, with no reset. */
    case 5:
        g = sceGsGetGParam();
        g->ffmode = ffmode ? 1 : 0;
        g->inter = inter;
        g->omode = omode;
        g->version = (GS_CSR >> 16) & 0xff;
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    }
}

/* Gives the library's record of the current screen mode: interlaced or not, NTSC or PAL, field or frame mode, and the
   chip's version. Every screen function in the library reads it (sceGsSyncV, sceGsPutDispEnv and the others).
   Name: Sony's, from Digimon World 4's decomp.
   Games: Both games; File 2 also has its own copy in sceGsResetGraph_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libgraph/sceGsResetGraph.c sceGsGetGParam
GsGParam *sceGsGetGParam(void)  {
    return &gp;
}
