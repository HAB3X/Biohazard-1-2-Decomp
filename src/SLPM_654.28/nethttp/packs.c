/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/packs.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Pack_Count EVP_CIPHER_nid

#include "mh2/common.h"
#include "mh2/area.h"
#include "mh2/packs.h"

s32 LzDecompress(u8 *src, u8 *dst);


/*
 * A pack file (areas, models, textures): an s32 count of parts, then per
 * part its offset from the pack's start and its size, s32 each.
 */

/* The pack's part count. */
// src: MH2 0x003362E0
// src: MH1-SYM dnas_net 0x00A2AD28
s32 Pack_Count(s32 *pack) {
    return *pack;
}

void *Pack_GetPart(u8 *pack, s32 i);

s32 Pack_PartSize(u8 *pack, s32 i);

void *memcpy(void *dst, const void *src, unsigned long n);

void Pack_CopyParts01(u8 *pack, u8 *firstDst, u8 *secondDst);

u8 * AreaPack_ReadPart0(u8 *src);

u8 * AreaPack_ReadPart1(u8 *src);

u8 *AreaPack_ReadBlock3(u8 *src);

void AreaPack_ReadPart2(s32 *pack);
