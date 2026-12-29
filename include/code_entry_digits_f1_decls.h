/* FILE 1 ONLY | include > code_entry_digits_f1_decls.h */
#ifndef CODE_ENTRY_DIGITS_F1_DECLS_H
#define CODE_ENTRY_DIGITS_F1_DECLS_H

#include "common.h"

/* A four-digit entry task: which step it is in, the digit under the cursor and the four digits. */
typedef struct {
    u8 pad0[4];
    s8 step;                /* 0x04 */
    u8 pad5[0x12 - 5];
    s16 cursor;             /* 0x12 */
    s16 digit[4];           /* 0x14 */
} DigitEntry;

extern u32 gMenuPadRepeat[];    /* the buttons pressed this frame */
extern u32 D_0048C020[];        /* the confirm and cancel buttons */
extern u8 *D_0070E2A4[];
void play_bank_sound_default(s32 id, s32 bank);
void Prompt_ShowMessage(s32 msg, u16 color);
void Prompt_DrawLines(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void CodeEntry_RedrawLine(DigitEntry *j);

#endif
