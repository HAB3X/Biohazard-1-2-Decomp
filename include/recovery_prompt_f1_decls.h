/* FILE 1 ONLY | include > recovery_prompt_f1_decls.h */
#ifndef RECOVERY_PROMPT_F1_DECLS_H
#define RECOVERY_PROMPT_F1_DECLS_H

#include "common.h"

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0xC - 5];
    s16 time;           /* 0x0C */
    u8 unkE[0x12 - 0xE];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14 */
    u8 unk1C[0x60 - 0x1C];
    s32 args[5];        /* 0x60 */
} FlagCodeJob;

extern u32 D_0048ACD8[], D_0048AD18[], D_0048AD58[];
typedef struct {
    s8 room;
    s8 other;
    s8 model;
    s8 mode;
} RoomPairSeed;
extern RoomPairSeed D_006D5240[0x22];

extern u8 *D_0070E2A4[];
extern u8 D_006D4F40[][4];
void RoomCamera_ReleaseForced(void);
void CodeEntry_WriteCellsWithLetters(FlagCodeJob *j);
void Prompt_DrawLines(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void CodeInput_EditDigits(FlagCodeJob *j, s32 a, s32 b, s32 msg);
#endif
