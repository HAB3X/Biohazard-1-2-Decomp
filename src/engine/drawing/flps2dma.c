// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2
/* BOTH GAMES | engine > drawing > flps2dma.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/AcrSDK/ps2/flps2dma.c. The function below is that file's flPS2VIF1MakeLoadImage and compiles
   to the same bytes as Outbreak's; our name for it, Dma_BuildLoadImage, comes from Monster Hunter 2's decomp. The DMA
   tag writers it calls are declared here.

   Words used: DMA is the PlayStation 2's way of copying memory to a chip without the main processor; a DMA chain is a
   list of tags, each saying what to send next. The GS is the graphics chip; its memory (VRAM) holds the pictures it
   draws. A GIF header tells the GS what the data after it is. See docs/GLOSSARY.md.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/flps2dma.h"
#include "cri/common_11.h"
#include "capcom/flps2debug.h"
#include "capcom/flps2etc.h"
#include "capcom/foundaps2.h"

#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#include "capcom/libdma_3.h"
#include "capcom/libgraph_4.h"

uintptr_t flPS2DmaAddCntTag(uintptr_t tag, s32 qwc, s32 irq, s32  );
uintptr_t flPS2DmaAddRefTag(uintptr_t tag, s32 qwc, uintptr_t data_adrs, s32 irq, s32  );
uintptr_t flPS2DmaAddRefeTag(uintptr_t tag, s32 qwc, uintptr_t data_adrs, s32 irq, s32  );

/* Builds, at buff_ptr, the list of commands (a DMA chain: headings the copier follows one after another) that copies a
   picture of size bytes from data_ptr into the graphics chip's memory. Where it goes: dbp, the place in the chip's
   memory (counted in blocks of 256 bytes); dbw, how wide a row of that memory is (in 64-dot units); dpsm, how each dot
   is stored (its colour format); then x, y, w by h dots inside it. A big picture goes in slices of at most 0x70000
   bytes (448 KB), each with its own headers. irq asks for an interrupt (a signal to the processor) when the last slice
   is sent. Answers the address of the last slice's tag, where the chain ends. Runs when a texture is sent to the
   graphics chip (Tex_SendLevels, flPS2VramTrans).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2dma.c flPS2VIF1MakeLoadImage
uintptr_t Dma_BuildLoadImage(uintptr_t buff_ptr, u32 irq, uintptr_t data_ptr, u32 size, s16 dbp, s16 dbw, s16 dpsm,
                                 s16 x, s16 y, s16 w, s16 h) {
    u_long* work_ptr;
    u32 lp0;
    u32 count;
    u32 trans_size;
    s16 wk_h;
    FLPS2LoadImageData* load_image;
    uintptr_t last_tag;

    last_tag = 0;
    /* How many slices of at most 0x70000 bytes. */
    count = size / 0x70000;

    if ((size % 0x70000) != 0) {
        count += 1;
    }

    /* One slice: all h rows. More: as many rows as fit in a slice, by the bytes per pixel (32- and 24-bit 4, 16-bit 2,
       8-bit 1, 4-bit a half). */
    if (count == 1) {
        wk_h = h;
    } else {
        switch (dpsm) {
        case SCE_GS_PSMCT32:
        case SCE_GS_PSMCT24:
            wk_h = 0x70000 / (w * 4);
            break;

        case SCE_GS_PSMCT16:
        case SCE_GS_PSMCT16S:
            wk_h = 0x70000 / (w * 2);
            break;

        case SCE_GS_PSMT8:
            wk_h = 0x70000 / w;
            break;

        case SCE_GS_PSMT4:
            wk_h = 0x70000 / (w >> 1);
            break;
        }
    }

    if (dbw == 0) {
        dbw = 1;
    }

    work_ptr = (u_long*)buff_ptr;

    /* Each slice: its byte size, then its headers and the tag that sends its pixels. */
    for (lp0 = 0; lp0 < count; lp0++) {
        switch (dpsm) {
        case SCE_GS_PSMCT32:
        case SCE_GS_PSMCT24:
            trans_size = w * wk_h * 4;
            break;

        case SCE_GS_PSMCT16:
        case SCE_GS_PSMCT16S:
            trans_size = w * wk_h * 2;
            break;

        case SCE_GS_PSMT8:
            trans_size = w * wk_h;
            break;

        case SCE_GS_PSMT4:
            trans_size = (w * wk_h) / 2;
            break;
        }

        /* The headers: wait for the chip, then four GS settings (where the picture goes in its memory, the place, the
           size, the direction: into the chip). */
        load_image = (FLPS2LoadImageData*)work_ptr;
        flPS2DmaAddCntTag((uintptr_t)load_image, 6, 0, 0);
        /* The data gate's two commands: 0x13000000 (FLUSHA: wait until the chip has finished drawing) and 0x51000006
           (DIRECT: pass the next 6 16-byte units straight to the chip). */
        load_image->dmatag.data.UI32[2] = 0x13000000;
        load_image->dmatag.data.UI32[3] = 0x51000006;

        load_image->giftag.data.UI64[0] = SCE_GIF_SET_TAG(4, 0, 0, 0, SCE_GIF_PACKED, 1);
        load_image->giftag.data.UI64[1] = SCE_GIF_PACKED_AD;

        /* The four settings, in Sony's names: BITBLTBUF where it goes, TRXPOS the place, TRXREG the size, TRXDIR the
           direction (0: into the chip). */
        load_image->bitbltbuf.UI64[0] = SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm);
        load_image->bitbltbuf.UI64[1] = SCE_GS_BITBLTBUF;

        load_image->trxpos.UI64[0] = SCE_GS_SET_TRXPOS(0, 0, x, y, 0);
        load_image->trxpos.UI64[1] = SCE_GS_TRXPOS;

        load_image->trxreg.UI64[0] = SCE_GS_SET_TRXREG(w, wk_h);
        load_image->trxreg.UI64[1] = SCE_GS_TRXREG;

        load_image->trxdir.UI64[0] = SCE_GS_SET_TRXDIR(0);
        load_image->trxdir.UI64[1] = SCE_GS_TRXDIR;

        /* The last slice: send what is left and end the chain here. */
        if (lp0 >= count - 1) {
            load_image->giftag1.data.UI64[0] = SCE_GIF_SET_TAG(size / 16, 1, 0, 0, SCE_GIF_IMAGE, 0);
            load_image->giftag1.data.UI64[1] = 0;
            flPS2DmaAddRefeTag((uintptr_t)load_image + 0x70, size / 16, data_ptr, irq, 0);

            load_image->dmatag1.data.UI32[2] = 0;
            load_image->dmatag1.data.UI32[3] = (size / 16) | 0x51000000;
            last_tag = (uintptr_t)load_image + 0x70;
        } else {
            /* Not the last: send a full slice and move on down the picture by its rows. */
            load_image->giftag1.data.UI64[0] = SCE_GIF_SET_TAG(0xF000, 0, 0, 0, 2, 0);
            load_image->giftag1.data.UI64[1] = 0;
            flPS2DmaAddRefTag((uintptr_t)load_image + 0x70, 0x7000, data_ptr, 0, 0);

            load_image->dmatag1.data.UI32[2] = 0;
            load_image->dmatag1.data.UI32[3] = 0x51000000 | 0x7000;
            work_ptr = (u_long*)load_image + 0x10;
            data_ptr += trans_size;
            y += wk_h;

            if (y + wk_h > h) {
                wk_h = h - y;
            }

            size -= trans_size;
        }
    }

    return last_tag;
}
