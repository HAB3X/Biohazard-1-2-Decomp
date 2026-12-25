/* BOTH GAMES | engine > drawing > dma_packets.c */
/* Headings for lists of drawing commands. The game sends its drawing commands to the graphics hardware as a chain of
   pieces; each piece starts with a 16-byte heading (a "DMA tag") that says how long the piece is, where its data is,
   and whether another piece follows.
   Games: Both games.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "engine_pictures_and_textures_decls.h"

u128 *flPS2DmaAddEndTag(u128 *tag, s32 qwc, s32 irq, s32 unused);

/* flPS2DmaAddRefTag: writes a heading that says "send this many 16-byte units from that address, then carry on with
   what comes after this heading". In: tag, where to write; qwc, how many units; addr, where the data is (an address
   in the console's fast scratch memory gets a mark saying so); irq, 1 to have the hardware signal when it gets here;
   one unused value. Out: the place just after the heading.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00179620
// src: MH1 0x0016DA50
u128 *flPS2DmaAddRefTag(u128 *tag, s32 qwc, u32 addr, s32 irq, s32 unused) {
    u32 *words = (u32 *)tag;
    u32 physAddr = DMA_TAG_ADDR(addr);
    u32 scratchpadBit = 0;

    if (DMA_ADDR_IS_SPR(addr)) {
        scratchpadBit = 0x80000000;
    }
    *tag = 0;
    words[0] = qwc + 0x30000000;
    words[1] = physAddr | scratchpadBit;
    if (irq == 1) {
        words[0] |= 0x80000000;
    }
    return tag + 1;
}

/* flPS2DmaAddRefeTag: the same as flPS2DmaAddRefTag, but the chain ends after this piece.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00179680
// src: MH1 0x0016DAB0
u128 *flPS2DmaAddRefeTag(u128 *tag, s32 qwc, u32 addr, s32 irq, s32 unused) {
    u32 *words = (u32 *)tag;
    u32 physAddr = DMA_TAG_ADDR(addr);
    u32 scratchpadBit = 0;

    if (DMA_ADDR_IS_SPR(addr)) {
        scratchpadBit = 0x80000000;
    }
    *tag = 0;
    words[0] = qwc;
    words[1] = physAddr | scratchpadBit;
    if (irq == 1) {
        words[0] |= 0x80000000;
    }
    return tag + 1;
}

/* flPS2VIF1MakeEndLoadImage: Capcom's PS2 hardware code, vector unit input (VIF) 1 make end load image.
   Writes the piece that ends a chain which has just loaded pictures into video memory.
   Its one command tells the graphics chip to forget its remembered copy of the pictures, so it uses the new ones.
   In: pkt, where to write; irq, 1 to have the hardware signal when it is done.
   Name: from Monster Hunter 1's symbols.

   match: the tags are written through the u64 view (`(u128 *)words`), which orders the argument set-up as the
   original.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00179D20
// src: MH1-SYM 0x0016E150
void flPS2VIF1MakeEndLoadImage(u128 *pkt, s32 irq) {
    u64 *words = (u64 *)pkt;

    flPS2DmaAddEndTag((u128 *)words, 3, irq, 0);
    flPS2VIF1CodeAddDirectHL((u128 *)words + 1, 2);
    words[4] = 0x1000000000008001;
    words[5] = 14;
    words[6] = 0;
    words[7] = 63;
}
