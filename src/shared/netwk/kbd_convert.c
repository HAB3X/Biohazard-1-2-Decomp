/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/kbd_convert.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gKbdCandLines kouhogun
#define gKbdCands kouho_work
#define gKbdSymbolCands yn_kigou_tbl
#define Kbd_SetCandLine kouhogun_table_set
#define Kbd_SetSymbolCand yn_kouho_work_set

#include "mh2/common.h"
#include "mh2/kbd.h"
#include "mh2/sound.h"

char *strcat(char *dst, char *src);
s32 strcmp(char *a, char *b);
char *strcpy(char *dst, const char *src);
s32 strlen(char *s);
void strncpy(char *dst, const char *src, u32 n);
s32 ConvCmd_PrevCand(char *a, char *b);
s32 ConvCmd_NextCand(char *a, char *b);
s32 ConvCmd_CommitSegment(s32 a, u8 *b, char *c, char *d, s16 *e);
s32 ConvCmd_PrevSegment(char *a, char *b);
s32 ConvCmd_NextSegment(char *a, char *b);
s32 ConvCmd_SegmentForm2(char *a, char *b);
s32 ConvCmd_SegmentForm1(char *a, char *b);
extern u8 gKbdCands[];
extern u8 gKbdCandText[];
extern u8 gKbdSegText[];
extern u8 gKbdCandLines[];
extern s8 gKbdCandLinesCut[];
extern s8 gCaseCands;
extern s8 gCaseCandCount;
void *memset(void *dst, s32 c, u32 n);

s32 Str_NotWideAlnum(u8 *str);

s32 memcmp(char *a, char *b, s32 n);
void *memcpy(void *dst, const void *src, u32 n);

s32 Kbd_MakeCaseCands(char *src, char *out);

s32 CaseCands_Count(void);

s32 CaseCands_CopyFirst(s8 *dst, u8 count);

s32 CaseCands_Copy(s8 *dst, u8 start, u8 count);

s32 CaseCands_Copy2(s8 *dst, u8 start, u8 count);

s32 CaseCands_First(char *dst);

s32 Wide_ToUpper(char *dst, char *src);

s32 Wide_ToLower(char *dst, char *src);

s32 Wide_Capitalize(char *dst, char *src);

void Kbd_ClearCands(void);

void Kbd_SkipSameCands(void);

s32 Kbd_CountCands(void);

s32 ConvCmd_Start(char *src, char *a, char *b);
#pragma rodata on
extern char gKanaNChars_0[3];
extern char gKanaNChars_1[3];
extern char gKanaNChars_2[2];
extern char gKbdSymbolCands_0[2];
extern char gKbdSymbolCands_1[2];
extern char gKbdSymbolCands_2[2];
extern char gKbdSymbolCands_3[2];
extern char gKbdSymbolCands_4[2];
extern char gKbdSymbolCands_5[2];
extern char gKbdSymbolCands_6[2];
extern char gKbdSymbolCands_7[2];
extern char gKbdSymbolCands_8[2];
extern char gKbdSymbolCands_9[2];
extern char gKbdSymbolCands_10[2];
extern char gKbdSymbolCands_11[2];
extern char gKbdSymbolCands_12[2];
extern char gKbdSymbolCands_13[2];
extern char gKbdSymbolCands_14[2];
extern char gKbdSymbolCands_15[2];
extern char gKbdSymbolCands_16[2];
extern char gKbdSymbolCands_17[2];
extern char gKbdSymbolCands_18[2];
extern char gKbdSymbolCands_19[2];
extern char gKbdSymbolCands_20[2];
extern char gKbdSymbolCands_21[2];
extern char gKbdSymbolCands_22[2];
extern char gKbdSymbolCands_23[2];
extern char gKbdSymbolCands_24[2];
extern char gKbdSymbolCands_25[2];
extern char gKbdSymbolCands_26[2];
extern char gKbdSymbolCands_27[2];
extern char gKbdSymbolCands_28[2];
extern char gKbdSymbolCands_29[2];
extern char gKbdSymbolCands_30[2];
extern char gKbdSymbolCands_31[3];
extern char gKbdSymbolCands_32[3];
extern char gKbdSymbolCands_33[3];
extern char gKbdSymbolCands_34[3];
#pragma rodata off

void Kbd_StartConvert(void);

void Kbd_NextCandidate(void);

void Kbd_Convert(void);

void Kbd_CommitConversion(void);


/*
 * Copies candidate entry i's text (gKbdCands) into candidate line i
 * (gKbdCandLines, 256 bytes each) when it is not empty. A text longer
 * than 10 bytes is cut there and ends in three dots; the byte after them
 * is also cleared through gKbdCandLinesCut (gKbdCandLines + 13).
 */
extern char D_005FAA98[];
// src: MH2 0x00313D90
// src: MH1 0x00262FF0
void Kbd_SetCandLine(s32 i) {
    s32 off = i << 8;
    s32 entryOff = off + i;
    u8 *line;

    if ((s8)gKbdCandText[entryOff] != 0) {
        line = gKbdCandLines + off;
        strcpy((char *)line, (char *)gKbdCands + entryOff + 1);
        if ((u32)strlen((char *)gKbdCandLines + off) > 10) {
            strcpy((char *)line + 10, D_005FAA98 /* "..." */);
            gKbdCandLinesCut[off] = 0;
        }
    }
}


/*
 * Sets candidate entry line of gKbdCands to symbol first + line: its id
 * byte is that index, its text gKbdSymbolCands[first + line].
 */
// src: MH2 0x00313E30
// src: MH1 0x00263090
void Kbd_SetSymbolCand(s32 line, s32 first) {
    s32 symbol = line + first;
    u8 *entry = gKbdCands + line * 257;

    *entry = symbol;
    strcpy((char *)entry + 1, gKbdSymbolCands[symbol]);
}

void Kbd_TakeSymbolCand(void);

void Kbd_ListCandidates(s32 first, s32 dir);

void Kbd_InitCandList(void);

void Kbd_PrevCand(void);

void Kbd_NextCand(void);

void Kbd_PageUp(void);

void Kbd_PageDown(void);

void Kbd_PrevSegment(void);

void Kbd_NextSegment(void);
