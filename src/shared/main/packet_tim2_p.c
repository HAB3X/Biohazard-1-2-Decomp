// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/packet_tim2.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Packet_Alloc flPS2GetSystemTmpBuff
#define Dma_WaitIdle flPS2DmaWait

#include "mh2/common.h"
#include "mh2/texture.h"
#include "mh2/dma.h"
#include "mh2/pad.h"
#include "mh2/syswork.h"
#include "mh2/packet_tim2.h"
#include "mh2/mem_util.h"
#include "mh2/tim2_file.h"

extern s32 gPacketMode;
extern s32 gPacketBufIdx;
extern u8 *gPacketBuf;
extern u8 *gPacketEnd;
extern u8 *gPacketCur;
extern void *gPacketBlocks[2];

void Packet_InitBuffers(void);

void Packet_Reset(void);


/*
 * Returns size bytes of the frame's packet buffer at the next multiple
 * of align (a power of two). When the buffer has no room, waits for the
 * DMA to finish and takes the bytes from the buffer's start.
 */
// src: MH2 0x001801A0
// src: MH1-SYM 0x0016F990
void *Packet_Alloc(u32 size, s32 align) {
    u8 *cur = gPacketCur;
    u8 *block;
    u8 *end;

    /* an empty check that align is a power of two: the game's code was
     * built with one here (a check compiled to nothing), and without it the
     * compiler gives the values other registers */
    if (align == 0 || (align & (align - 1)) != 0) {
    }
    block = (u8 *)(~(align - 1) & (u32)(cur + align - 1));
    end = block + size;
    if (gPacketEnd < end) {
        Dma_WaitIdle();
        block = gPacketBuf;
        end = block + size;
    }
    gPacketCur = end;
    return block;
}

u32 Tex_CreateFromTim2(u8 *file, s32 mode);

void Tex_AlphaToGs(u8 *pixels, s32 width, s32 height);
