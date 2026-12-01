/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/dma_packets.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Dma_BuildEndPacket flPS2VIF1MakeEndLoadImage
#define DmaTag_End flPS2DmaAddEndTag
#define DmaTag_Ref flPS2DmaAddRefTag
#define DmaTag_RefE flPS2DmaAddRefeTag
#define Vif_DirectHL flPS2VIF1CodeAddDirectHL

#include "mh2/common.h"
#include "mh2/dma.h"

#pragma optimization_level 4

u128 *DmaTag_Cnt(u128 *tag, s32 qwc, s32 irq, s32 unused);

u128 *DmaTag_Next(u128 *tag, s32 qwc, u32 addr, s32 irq, s32 unused);


/*
 * Writes a REF tag at tag: qwc quadwords are sent from addr, then the chain
 * goes on after the tag. An addr in scratchpad memory (top nibble 7) gets
 * the SPR bit. irq 1 sets the IRQ bit; unused is ignored. Returns the next
 * quadword.
 */
// src: MH2 0x00179620
// src: MH1 0x0016DA50
u128 *DmaTag_Ref(u128 *tag, s32 qwc, u32 addr, s32 irq, s32 unused) {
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


/*
 * Writes a REFE tag at tag: qwc quadwords are sent from addr and the chain
 * ends. An addr in scratchpad memory (top nibble 7) gets the SPR bit.
 * irq 1 sets the IRQ bit; unused is ignored. Returns the next quadword.
 */
// src: MH2 0x00179680
// src: MH1 0x0016DAB0
u128 *DmaTag_RefE(u128 *tag, s32 qwc, u32 addr, s32 irq, s32 unused) {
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

u128 *DmaTag_Call(u128 *tag, s32 qwc, u32 addr, s32 irq, s32 unused);

u128 *DmaTag_Ret(u128 *tag, s32 qwc, s32 irq, s32 unused);

u128 *DmaTag_End(u128 *tag, s32 qwc, s32 irq, s32 unused);

u128 *Vif_MsCnt(u128 *pos);

u128 *Vif_UnpackV4(u128 *pos, s32 qwc, s32 addr);

u128 *Vif_DirectHL(u128 *pos, s32 qwc);

s32 Dma_ImagePacketSize(u32 size);

s32 Dma_EndPacketSize(u32 unused0);

u128 *Dma_BuildLoadImage(u128 *pkt, u32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 psm, s16 dstX,
                         s16 dstY, s16 width, s16 height);


/* An END tag (qwc 3) and a GIF packet whose one A+D write is 0 to GS_REG_TEXFLUSH.
 * The tags are written through the u64 view (`(u128 *)p`, which orders the
 * argument set-up as the original). */
// src: MH2 0x00179D20
// src: MH1-SYM 0x0016E150
void Dma_BuildEndPacket(u128 *pkt, s32 irq) {
    u64 *words = (u64 *)pkt;

    DmaTag_End((u128 *)words, 3, irq, 0);
    Vif_DirectHL((u128 *)words + 1, 2);
    words[4] = 0x1000000000008001;
    words[5] = 14;
    words[6] = 0;
    words[7] = 63;
}
