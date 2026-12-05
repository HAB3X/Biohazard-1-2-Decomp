// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/sony/sif.h"
#include "dw4/support/eekernel.h"
#include "dw4/support/eekernel_gp.h"
#include "dw4/sony/libkernl.h"
#define RETRY_CLOCK 0x800

// src: DW4 src/sony/libkernl/sifrpc.c _alarm_rdata
int _alarm_rdata(int id, int scheduled, int actual, void *arg)  {
    sceSifRpcRendPkt *rend = arg;

    return isceSifSendCmd(SIF_CMD_RPC_END, rend, SIF_CMD_PACKET_SIZE, (void *)rend->req.rdata.src,
                          (void *)rend->req.rdata.dest, rend->req.rdata.size)
               ? 0
               : RETRY_CLOCK;
}
