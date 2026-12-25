// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | engine > pictures and textures > packet_tim2_p.c */
/* The frame's packet buffer allocator: Packet_Alloc hands out aligned memory from the temporary buffer that
   texture.c and the other packet builders write their DMA packets into.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/packet_tim2.c.
   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Packet_Alloc flPS2GetSystemTmpBuff
#define Dma_WaitIdle flPS2DmaWait

#include "capcom/common_9.h"
#include "capcom/texture.h"
#include "capcom/dma.h"
#include "capcom/pad_2.h"
#include "capcom/syswork.h"
#include "capcom/packet_tim2.h"
#include "capcom/mem_util.h"
#include "capcom/tim2_file.h"

extern u8 *gPacketBuf;

extern u8 *gPacketEnd;

extern u8 *gPacketCur;

/* Packet_Alloc: hands out a piece of the scratch memory in which each frame's drawing commands are written.

   The memory is used from its start onwards and never given back piece by piece; when it runs out, the function
   waits for the graphics hardware to finish with the commands already there and starts again from the beginning. In:
   size, how many bytes; align, 16, 64 or another power of two: the place the piece starts at must be a whole number
   of aligns from the start of memory, as the graphics hardware needs. Out: the piece. The place is moved up to the
   next such number.
   Name: from Monster Hunter 2's decomp.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x001801A0
void *Packet_Alloc(u32 size, s32 align) {
    u8 *cur = gPacketCur;
    u8 *block;
    u8 *end;

    /* An empty check: in the developers' version it complained when align was not a power of two; the shipped
       game keeps only the test.
       match: what is left of an assert that align is a power of two (its message compiled out of the release
       build); without the test the compiler gives the values other registers */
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
