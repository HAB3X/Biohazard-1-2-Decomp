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
   what comes after this heading". In: tag, where to write; qwc, how many units; addr, where the data is (an address in
   the console's fast scratch memory gets a mark saying so); irq, 1 to have the hardware signal when it gets here; one
   unused value. Out: the place just after the heading. The game's own drawing code calls it from code not yet in C.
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
    /* The length, plus the kind of heading: 0x30000000 is "send from there, then carry on after this heading". */
    words[0] = qwc + 0x30000000;
    words[1] = physAddr | scratchpadBit;
    if (irq == 1) {
        words[0] |= 0x80000000;
    }
    return tag + 1;
}

/* flPS2DmaAddRefeTag: the same as flPS2DmaAddRefTag, but the chain (the list of drawing commands the copier follows,
   one piece after another) ends after this piece. The game's own drawing code calls it from code not yet in C.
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
    /* The length alone: kind 0 is "send from there, and this is the end". */
    words[0] = qwc;
    words[1] = physAddr | scratchpadBit;
    if (irq == 1) {
        words[0] |= 0x80000000;
    }
    return tag + 1;
}

/* flPS2VIF1MakeEndLoadImage: flPS2 stands for Capcom's PS2 hardware code, VIF for vector unit input (VIF).
   flPS2VIF1MakeEndLoadImage: Capcom's PS2 hardware code (VIF1 is the gate the copier sends drawing data through to the
   graphics chip; "make end load image" is the piece that ends a picture load). Writes the piece that ends a chain which
   has just loaded pictures into video memory. Runs when a texture is reloaded (flPS2ReloadTexture). Its one command
   tells the graphics chip to forget its remembered copy of the pictures, so it uses the new ones.
   In: pkt, where to write; irq, 1 to have the hardware signal when it is done.
   Name: from Monster Hunter 1's symbols.

   match: the headings are written through 8-byte words, as the original does.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00179D20
// src: MH1-SYM 0x0016E150
void flPS2VIF1MakeEndLoadImage(u128 *pkt, s32 irq) {
    u64 *words = (u64 *)pkt;

    flPS2DmaAddEndTag((u128 *)words, 3, irq, 0);
    flPS2VIF1CodeAddDirectHL((u128 *)words + 1, 2);
    /* The graphics chip's own heading: one setting follows, and this is the last (0x1000000000008001), given as a value
       and the setting's number (14: "address and data" form). Then the value 0 for setting 63 (0x3F, TEXFLUSH: forget
       the old pictures). */
    words[4] = 0x1000000000008001;
    words[5] = 14;
    words[6] = 0;
    words[7] = 63;
}
