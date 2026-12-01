/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/anim_file.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Anim_ChunkKeySize plGetMotionSizeFromAAN

#include "mh2/common.h"
#include "mh2/model.h"
#include "mh2/motion.h"
#include "mh2/heap.h"
#include "mh2/anim_file.h"
#include "mh2/engine_util.h"

extern u8 *gAnimCurveBuf;
extern LinearHeap gAnimKeyHeap;

typedef struct FileKeyS2 { u16 v, t; } FileKeyS2;

typedef struct FileKeyS4 { u16 v, t, in, out; } FileKeyS4;
typedef struct FileKeySM { u32 mode; u16 v, t, in, out; } FileKeySM;

void *AnimFile_Header(void *file);

u8 *AnimFile_GetChunk(void *file, s32 n);

s32 AnimFile_GetLoopTime(void *file, f32 *loopTime);

s32 Anim_ConvertedSize(void *file);


/* The bytes the keys of chunk's curve records take once converted (Anim_ConvertKeys). */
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

s32 Anim_LoadSet(AnimSet *out, u8 *buf, void *file);

void Anim_LoadChunk(AnimHeader *anim, void *file, s32 i);

void Anim_ConvertChunk(void *file, AnimHeader *anim, AnimFileChunk *chunk, s32 unused);

void Anim_ConvertKeys(AnimFileCurve *rec, AnimCurve *curve);

void Anim_ConvertKeysF2(AnimFileCurve *rec, AnimCurve *curve);

void Anim_ConvertKeysF4(AnimFileCurve *rec, AnimCurve *curve);

void Anim_ConvertKeysFM(AnimFileCurve *rec, AnimCurve *curve);

void Anim_ConvertKeysS2(AnimFileCurve *rec, AnimCurve *curve);

void Anim_ConvertKeysS4(AnimFileCurve *rec, AnimCurve *curve);

void Anim_ConvertKeysSM(AnimFileCurve *rec, AnimCurve *curve);

f32 Anim_GetEndTime(AnimHeader *anim);

f32 Anim_GetStartTime(AnimHeader *anim);

s32 AnimFile_Count(void *file);
