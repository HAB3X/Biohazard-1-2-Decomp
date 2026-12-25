/* BOTH GAMES | engine > models and animation > anim_file.c */
/* Motion files: the size the keys of a chunk's curves take once converted.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/anim_file.c.
   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Anim_ChunkKeySize plGetMotionSizeFromAAN

#include "capcom/common_9.h"
#include "capcom/model_2.h"
#include "capcom/motion_2.h"
#include "capcom/heap.h"
#include "capcom/anim_file.h"
#include "capcom/engine_util.h"

/* Anim_ChunkKeySize: works out how much memory one part of an animation file will need once it is unpacked.

   An animation is stored as "curves": for each moving part of a body, a list of "keys" (a value at a moment in
   time). There are six ways a key can be stored (as decimal numbers or as small whole numbers; joined by straight
   lines, by smooth curves, or a mix), each with its own size. In: chunk, the part of the file. Out: the bytes all
   its keys will take: for each curve, its number of keys times the size of its kind of key.
   Called by plGetMotionSetSizeFromAAN, when the game works out how much memory a motion file needs before it builds
   the motions from it (chunk.c). The game calls it by Capcom's name, plGetMotionSizeFromAAN.
   Name: from Monster Hunter 2's decomp.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x002F5380
// src: MH1 0x0018F260
s32 Anim_ChunkKeySize(AnimFileChunk *chunk) {
    AnimFileCurve *rec;
    s32 count;
    s32 size;
    s32 i;

    count = chunk->count;
    rec = (AnimFileCurve *)(chunk + 1);
    size = 0;

    for (i = 0; i < count; i++) {
        switch (ANIM_FILE_KEY_FORMAT(rec->info)) {
        case ANIM_KEY_F32_LINEAR:
            size += rec->count * sizeof(KeyF2);
            break;
        case ANIM_KEY_F32_CUBIC:
            size += rec->count * sizeof(KeyF4);
            break;
        case ANIM_KEY_F32_MIXED:
            size += rec->count * sizeof(KeyFM);
            break;
        case ANIM_KEY_S16_LINEAR:
            size += rec->count * sizeof(KeyS2);
            break;
        case ANIM_KEY_S16_CUBIC:
            size += rec->count * sizeof(KeyS4);
            break;
        case ANIM_KEY_S16_MIXED:
            size += rec->count * sizeof(KeySM);
            break;
        }
        rec = (AnimFileCurve *)((u8 *)rec + rec->size);
    }
    return size;
}
