// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > system > dtr_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dtr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/dtr_2.h"
#include "cri/dtx_2.h"
#include "cri/structs_2.h"
#include "cri/cri_xpts.h"
#include "cri/sj_3.h"
#include "cri/eekernel_7.h"
#include "cri/sif_3.h"
#include "cri/string_5.h"
#define DTR_MAX_OBJ 32
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern DTR_OBJ dtr_obj[DTR_MAX_OBJ];

const char D_0021E470[] = "DTR_ExecHndl: Internal Error\n";

const char D_0021E490[] = "DTR_ExecHndl: Internal Error len\n";

const char D_0021E4B8[] = "cks.data=%08x, ckd.data=%08x, cks.len=%d\n";

const char D_0021E4E8[] = "DTR_ExecHndl: Internal Error cks.data\n";

const char D_0021E510[] = "DTR_ExecHndl: Internal Error ckd.data\n";

const char D_0021E538[] = "E0101701 DTR_ExecHndl: can't use DMA\n";

/* Does one round of work for a transfer: finishes the copy in flight if it has ended, and starts the next. Each copy
   takes the next stretch of sound data from the source pipe and sends it across to the second processor with the
   console's fast memory copier.
   In: `dtr`, the transfer.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtr.c DTR_ExecHndl
void DTR_ExecHndl(DTR dtr)  {
    SJCK cks;
    SJCK sp10;
    SJCK ckd;
    SJCK sp30;
    Sint32 nbyte;
    Uint8 var_v1;

    /* Step 1. Nothing to do unless the transfer is switched on. */
    if (dtr->unk1 != 1) {
        return;
    }

    var_v1 = dtr->unk2;

    /* Step 2. A copy is in flight. If it has finished, hand the source memory back as free room and the destination
       memory as data. If not, come back later. */
    if (dtr->unk2 == dtr->unk1) {
        if (sceSifDmaStat(dtr->unk2C) < 0) {
            SJ_PutChunk(dtr->unk4, 0, &dtr->unkC);
            dtr->unkC.data = NULL;
            dtr->unkC.len = 0;
            SJ_PutChunk(dtr->unk8, 1, &dtr->unk14);
            dtr->unk14.data = NULL;
            dtr->unk14.len = 0;
            dtr->unk2 = 0;
            dtr->unk3C += dtr->unkC.len;

            if (dtr->unkC.len != 0) {
                scePrintf(D_0021E470 /* "DTR_ExecHndl: Internal Error\n" */);

                while (1) {
                    // Do nothing
                }
            }

            var_v1 = 0;
        } else {
            var_v1 = dtr->unk2;
        }
    }

    if (var_v1 != 0) {
        return;
    }

    /* Step 3. Take what the source pipe has to give and the room the destination has, and use the smaller, cut down to
       whole blocks. Hand back what is not used. */
    SJ_GetChunk(dtr->unk4, 1, SJCK_LEN_MAX, &cks);
    SJ_GetChunk(dtr->unk8, 0, SJCK_LEN_MAX, &ckd);
    nbyte = MIN(cks.len, ckd.len);
    nbyte = nbyte / dtr->unk38 * dtr->unk38;
    SJ_SplitChunk(&cks, nbyte, &cks, &sp10);
    SJ_UngetChunk(dtr->unk4, 1, &sp10);
    SJ_SplitChunk(&ckd, nbyte, &ckd, &sp30);
    SJ_UngetChunk(dtr->unk8, 0, &sp30);

    if (nbyte <= 0) {
        return;
    }

    /* Step 4. Safety checks for developers: the length and both addresses must be on 64-byte boundaries. A failure
       prints a message and halts. */
    if (cks.len & 0x3F) {
        scePrintf(D_0021E490 /* "DTR_ExecHndl: Internal Error len\n" */);
        scePrintf(D_0021E4B8 /* "cks.data=%08x, ckd.data=%08x, cks.len=%d\n" */, cks.data, ckd.data, cks.len);

        while (1) {
            // Do nothing
        }
    }

    if ((uintptr_t)cks.data & 0x3F) {
        scePrintf(D_0021E4E8 /* "DTR_ExecHndl: Internal Error cks.data\n" */);
        scePrintf(D_0021E4B8 /* "cks.data=%08x, ckd.data=%08x, cks.len=%d\n" */, cks.data, ckd.data, cks.len);

        while (1) {
            // Do nothing
        }
    }

    if ((uintptr_t)ckd.data & 0x3F) {
        scePrintf(D_0021E510 /* "DTR_ExecHndl: Internal Error ckd.data\n" */);
        scePrintf(D_0021E4B8 /* "cks.data=%08x, ckd.data=%08x, cks.len=%d\n" */, cks.data, ckd.data, cks.len);

        while (1) {
            // Do nothing
        }
    }

    /* Step 5. Make sure the data is really in memory (not only in the processor's fast copy), then start the copy. */
    SyncDCache(cks.data, cks.data + cks.len - 1);
    dtr->dma_data.data = (u32)((uintptr_t)cks.data & 0x0FFFFFFF);
    dtr->dma_data.addr = (u32)(uintptr_t)ckd.data;
    dtr->dma_data.size = cks.len;
    dtr->dma_data.mode = 0;
    dtr->unk2C = sceSifSetDma(&dtr->dma_data, 1);

    /* Step 6. The copier would not take it: hand everything back. Otherwise note the two pieces as in flight. */
    if (dtr->unk2C == 0) {
        scePrintf(D_0021E538 /* "E0101701 DTR_ExecHndl: can't use DMA\n" */);
        SJ_UngetChunk(dtr->unk4, 1, &cks);
        SJ_UngetChunk(dtr->unk8, 0, &ckd);
    } else {
        dtr->unkC = cks;
        dtr->unk14 = ckd;
        dtr->unk2 = 1;
    }
}

/* Does one round of work for every transfer in use, then for the message links. The library calls it regularly, many
   times a second.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtr.c DTR_ExecServer
void DTR_ExecServer()  {
    Sint32 i;

    for (i = 0; i < DTR_MAX_OBJ; i++) {
        if (dtr_obj[i].unk0 == 1) {
            DTR_ExecHndl(&dtr_obj[i]);
        }
    }

    DTX_ExecServer();
}
