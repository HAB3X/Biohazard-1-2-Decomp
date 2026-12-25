// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0__sceSifSendCmd.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _data_table D_0023D498
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#define SIF_CMD_M_INTR 0x1
#define SIF_CMD_M_WBDC 0x4
#define SIF_CMD_PACKET_MIN 16
#define SIF_CMD_PACKET_MAX 112
#define SIF_DMA_PACKET 0x44

extern sceSifCmdState _data_table;

unsigned int isceSifSetDma(sceSifDmaData *transfers, int count);

/* Sends a short message to the second processor, with an optional block of data alongside. All requests to the disc
   drive, sound, controllers and network start as one of these.
   In: `cid`, the kind of message; `mode`, switches (called from an interruption handler, code that runs the moment
   hardware breaks in; data needs writing out of the processor's fast copy first); `packet`, `size`, the message; `src`,
   `dest`, `len`, the data, where it goes on the other side, and its length.
   Out: a ticket for the transfer, or 0 when the message is the wrong size or the link is full.
   sceSifSendCmd and isceSifSendCmd call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifcmd.c _sceSifSendCmd
unsigned int _sceSifSendCmd(unsigned int cid, int mode, void *packet, int size, void *src,
                                   void *dest, int len)  {
    sceSifDmaData transfers[2];
    sceSifCmdHdr *hdr = packet;
    int count;

    /* Step 1. Refuse a message that is too small or too big. */
    if (size < SIF_CMD_PACKET_MIN || size > SIF_CMD_PACKET_MAX) {
        return 0;
    }
    count = 0;
    /* Step 2. If there is data, list it as the first thing to send and note its length and destination in the message.
       If asked, write it out of the processor's fast copy so the link sends the latest values. */
    if (len > 0) {
        hdr->dsize = len;
        transfers[0].data = (unsigned int)src;
        transfers[0].addr = (unsigned int)dest;
        hdr->dest = (unsigned int)dest;
        transfers[0].size = len;
        transfers[0].mode = 0;
        count = 1;
        if (mode & SIF_CMD_M_WBDC) {
            sceSifWriteBackDCache(src, len);
        }
    } else {
        hdr->dsize = 0;
        hdr->dest = 0;
    }
    /* Step 3. List the message itself, addressed to the other side's arrival area, and fill in its kind and size. */
    transfers[count].data = (unsigned int)packet;
    transfers[count].addr = (unsigned int)_data_table.iopbuf;
    transfers[count].size = size;
    hdr->cid = cid;
    hdr->psize = size;
    transfers[count].mode = SIF_DMA_PACKET;
    /* Step 4. Write the message out of the fast copy too. */
    sceSifWriteBackDCache(packet, size);
    count++;
    /* Step 5. Hand the list to the link, in the form for interruption handlers or the ordinary one. */
    if (mode & SIF_CMD_M_INTR) {
        return isceSifSetDma(transfers, count);
    }
    return sceSifSetDma(transfers, count);
}

void sceSifWriteBackDCache(void *ptr, int size);
