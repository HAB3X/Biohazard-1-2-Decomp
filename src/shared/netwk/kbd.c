/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/kbd.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gKbdSymbolCands yn_kigou_tbl
#define Str_ToWide Han2zen

#include "mh2/common.h"
#include "mh2/sprite.h"
#include "mh2/em.h"
#include "mh2/kbd.h"
#include "mh2/scene.h"
#include "mh2/syssave.h"
#include "mh2/player.h"
#include "mh2/camera.h"
#include "mh2/pad.h"
#include "mh2/sound.h"
#pragma optimization_level 4

#include "mh2/ee_stdarg.h"
#include "mh2/model.h"
#include "mh2/render_state.h"
#include "mh2/bgm.h"
#include "mh2/chat_box.h"
#include "mh2/hud.h"
#include "mh2/prim.h"
#include "mh2/shake.h"
#include "mh2/text.h"
#include "mh2/engine_math.h"
#include "mh2/font.h"
#include "mh2/libusbkb.h"
void vsnprintf(char *buf, s32 size, const char *fmt, va_list ap);
void Font_Printf(const char *fmt, ...);
extern s32 gTextOff;
char *strcat(char *dst, char *src);
char *strcpy(char *dst, const char *src);
s32 strlen(char *s);
void strncpy(char *dst, const char *src, u32 n);
s32 ConvCmd_Open(void);
extern u8 gKbdDakutenSjis[];
extern u8 gKbdDakutenSjis_1;
extern u8 gKbdHandakutenSjis[];
extern u8 gKbdHandakutenSjis_1;
s32 strncmp(const char *a, const char *b, u32 n);
extern u8 gKbdPhrasePage;
extern u8 gKbdSavedKanaInput;
extern s8 D_005AEAD7;
typedef struct BoxSize {
    f32 w;
    s16 h;
} BoxSize;
extern BoxSize gKbdBoxSizes[];
typedef struct KeyPair {
    KbdKeyPos *cursors;
    s8 *grid;
    KbdKey key;         /* the key that switches to this page (Kbd_BindStartKeys puts it at keys 4-6) */
} KeyPair;
extern s32 gKbdSettings;
s32 Kbd_ShiftPair(u8 i);
typedef struct Rect16 {
    s16 x, y, w, h;
    s32 color;
} Rect16;
extern struct PrimLine;


/* The size of the character that ends at byte pos of s (moving the cursor back). */
// src: MH2 0x00314E00
s32 Sjis_PrevCharSize(u8 *str, s32 pos) {
    s32 i;
    s32 size = 0;
    s32 len = 0;

    while (*str != 0 && len < pos) {
        size = ((*str >= 128 && *str < 160) || (*str >= 224 && *str < 256)) ? 2 : 1;
        len += size;
        for (i = 0; i < size; i++) {
            str++;
        }
    }
    return size;
}


/* The size of the character at byte pos of s (0 for an empty s, -1 when pos is inside a character). */
// src: MH2 0x00314EF0
s32 Sjis_CharSizeAt(char *str, s32 pos) {
    u8 *scan;
    s32 i;
    u8 lead;
    s32 size;

    if (strlen(str) == 0) {
        return 0;
    }
    i = 0;
    scan = (u8 *)str;
    while (*scan != 0 && i < pos) {
        size = ((*scan >= 128 && *scan < 160) || (*scan >= 224 && *scan < 256)) ? 2 : 1;
        i += size;
        scan += size;
    }
    if (pos < i) {
        return -1;
    }
    lead = str[pos];
    return ((lead >= 128 && lead <= 159) || (lead >= 224 && lead < 256)) ? 2 : 1;
}

void Kbd_OpenConv(void);

void Kbd_KanaDakuten(void);

void Kbd_KanaHandakuten(void);

typedef struct Tbl17 {
    s8 v[17];
} Tbl17;

extern Tbl17 gKbdSetIsWide;

s32 Kbd_SetIsWide(void);

s32 Kbd_CheckGestureText(char *text, u16 *pos);

s32 Kbd_DoGesture(char *text, u16 *pos, s32 gesture);

extern u8 gKbdSavedKind;
extern u8 gKbdSavedKeySet;

void Kbd_SaveKeySet(void);

void Kbd_SetPhrasePage(u8 page);

extern s8 D_00418743[];

s8 Kbd_LookupKey(void);

void Kbd_InitState(s8 language);

void Kbd_ClearUnk34(s8 language);

s32 Sjis_IsSingleByte(u8 byte);

extern KbdKindConf gKbdKindConfs[];
extern u8 gKbdDelay;
extern u8 gKbdReplayKey;

extern KbdLayout gKbdSetLayouts[20];
extern u8 gKbdKindIs0;
extern u8 gKbdOpenKey;
extern s8 gKbdPrompt[];
extern s16 gKbdChatTarget;

void *memset(void *dst, s32 c, u32 n);

void Kbd_Open(s32 kind, u8 layout, u16 max, char *text);

extern s32 gKbdLayoutFlags[];
extern KbdKindKeys gKbdKeySets[];

void Kbd_SetLayout(u8 entryKind);

s32 Kbd_KeyRepeat(s16 held, s16 pressed);

void Kbd_PressCmdKey(KbdKey *key);

s8 Kbd_Run(char *dst, s16 held, s16 pressed);

void Kbd_MoveCursor(s16 keys, s16 held);

void Kbd_TypeKey(KbdKey *key);

extern const char gKanaDakutenTable_0[205];
extern const char gKanaHandakutenTable_0[81];
extern const char D_0046CC08[3];

extern void *gKanaDakutenTable;
extern void *gKanaHandakutenTable;

void Kbd_EnterChar(KbdKey *key);

void Kbd_CyclePhrase(void);

void Kbd_CycleGesture(void);

void Kbd_NextChatTarget(void);

extern u8 D_00418739[];

void Kbd_InsertPhrase(void);

extern s8 gKbdWidthPairs[];

s32 Kbd_WidthPair(u8 set);

void Kbd_ToggleWidth(void);

void Kbd_DeleteBack(s32 unused);

void Kbd_Submit(void);

void Kbd_NextRow(s32 back);

extern KeyPair gKbdGestureBinds[];
extern KeyPair gKbdPhrase1Binds[];
extern KeyPair gKbdPhrase2Binds[];

void Kbd_BindLayouts(s32 unused);

extern KbdKey gKbdKeysHira_4[];
extern KbdKey gKbdKeysHira_5;
extern KbdKey gKbdKeysHira_6;
extern KbdKey gKbdKeysKata_4[];
extern KbdKey gKbdKeysKata_5;
extern KbdKey gKbdKeysKata_6;
extern KbdKey gKbdKeysWideUpper_4[];
extern KbdKey gKbdKeysWideUpper_5;
extern KbdKey gKbdKeysWideUpper_6;
extern KbdKey gKbdKeysSmallHira_4[];
extern KbdKey gKbdKeysSmallHira_5;
extern KbdKey gKbdKeysSmallHira_6;
extern KbdKey gKbdKeysSmallKata_4[];
extern KbdKey gKbdKeysSmallKata_5;
extern KbdKey gKbdKeysSmallKata_6;
extern KbdKey gKbdKeysWideLower_4[];
extern KbdKey gKbdKeysWideLower_5;
extern KbdKey gKbdKeysWideLower_6;
extern KbdKey gKbdKeysHalfKata_4[];
extern KbdKey gKbdKeysHalfKata_5;
extern KbdKey gKbdKeysHalfKata_6;
extern KbdKey gKbdKeysHalfSmallKata_4[];
extern KbdKey gKbdKeysHalfSmallKata_5;
extern KbdKey gKbdKeysHalfSmallKata_6;
extern KbdKey gKbdKeysSymbol_4[];
extern KbdKey gKbdKeysSymbol_5;
extern KbdKey gKbdKeysSymbol_6;
extern KbdKey gKbdKeysGesture_4[];
extern KbdKey gKbdKeysGesture_5;
extern KbdKey gKbdKeysPhrase1_5;
extern KbdKey gKbdKeysPhrase1_6;
extern KbdKey gKbdKeysPhrase2_4[];
extern KbdKey gKbdKeysPhrase2_6;
extern KbdKey gKbdKeysAsciiUpper_4[];
extern KbdKey gKbdKeysAsciiUpper_5;
extern KbdKey gKbdKeysAsciiUpper_6;
extern KbdKey gKbdKeysAsciiLower_4[];
extern KbdKey gKbdKeysAsciiLower_5;
extern KbdKey gKbdKeysAsciiLower_6;

void Kbd_BindStartKeys(void);

s32 Kana_SwapBeforeCursor(s8 *table);


/* Copies the 2-byte characters of src to dst, turning ASCII letters into full-width (Shift-JIS) ones. */
// src: MH2 0x00317D20
// src: MH1 0x00261510
void Str_ToWide(s8 *src, s8 *dst) {
    s8 character;

    while ((character = *src++) != 0) {
        if (character >= 'A' && character <= 'Z') {
            dst[0] = 130;
            dst[1] = character + 31;
            src++;
            dst += 2;
        } else if (character >= 'a' && character <= 'z') {
            dst[0] = 130;
            dst[1] = character + 32;
            src++;
            dst += 2;
        } else {
            dst[0] = character;
            dst[1] = *src;
            src++;
            dst += 2;
        }
    }
    *dst = 0;
}

void Kbd_DrawCursorBox(s16 dy, s32 color, f32 dx);

typedef struct KeyPos {
    u8 row;
    u8 col;
} KeyPos;
extern KeyPos gKbdSpecialKeyPos[];

void Kbd_DrawSpecialKey(s16 dy, s32 color, f32 dx);

void Kbd_FillRect(s32 color, s16 x, s16 y, s16 right, s16 bottom);

void Kbd_DrawSprite(u32 color, s16 x, s16 y, s16 width, s16 height, s16 texLeft, s16 texTop, s16 texRight, s16 texBottom);

s32 Kbd_KeysShown(void);

extern const char D_0046CC10[3];

typedef struct KbdColor {
    u32 rgb : 24;
    u32 a : 8;
} KbdColor;
typedef struct KbdGlyph {
    u8 w;
    u8 scale;
    u8 h;
    u8 pad;
} KbdGlyph;
extern KbdGlyph gKbdGlyphs[];
extern u8 gKbdWidthKeys[];
extern u8 gKbdWidthKeys_1;
extern u32 gKbdPulseAmp[];
extern u32 gKbdLinePulseAmp[];
extern s8 gKbdPhraseKeyOrder[];
extern s32 gKbdInactive;
extern s32 gKbdCursorHideFrames;
void Kbd_DrawLine(f32 x, s16 y);

#define KBD_COLW(i) (((u32 *)gKbd->kindConf)[i])
#define KBD_COLOR(i) (((KbdColor *)gKbd->kindConf)[i])
#define KBD_PULSE(v, i, amp) v = KBD_COLW(i) & 0xFFFFFF; v |= (((KBD_COLW(i) >> 24) & 0xFF) + (s8)(sin * (amp))) << 24

void Kbd_Draw(u8 unused);

void Kbd_PressKey(KbdKey *key);

void Kbd_RefreshLayout(void);

s32 Kbd_DakutenKeyKind(KbdKey *kbdKey);

extern void *gKanaDakutenTable;

s32 Kana_AddDakuten(void);

s32 Kana_AddHandakuten(void);

s8 Kbd_IsOpen(void);

void Kbd_Cancel(void);

void Kbd_Close(void);

void Kbd_SetPos(s32 posY, f32 posX);

void Kbd_GetPos(f32 *x, s16 *y);

void Kbd_SetSubmitWait(s32 wait);

void Kbd_SetActive(void);

void Kbd_ClearActive(void);

void Kbd_SetOpen(void);

void Kbd_ClearOpen(void);

s32 Kbd_FindKind(u8 firstSet, u8 *outMode, u8 *outKeySet);

s32 Kbd_FindKindEx(u8 kind, u8 *outMode, u8 *outKeySet);

void Kbd_UpdateMode(void);

extern s8 gKbdShiftSets[];

s32 Kbd_ShiftPair(u8 set);

void Kbd_ToggleShift(void);

void Kbd_NextPhrasePage(void);

void Kbd_HomePageCursor(void);

extern KbdLayout gKbdAltLayouts[];
extern KbdLayout gKbdAltLayouts_1;
extern KbdLayout gKbdAltLayouts_2;
extern KbdLayout gKbdAltLayouts_3;

void Kbd_PickLayout(void);

void Kbd_EnterGestures(void);

void Kbd_ClearPolled(void);

s32 Kbd_CharIsSpecialKana(KbdKey *key);

s32 Kbd_CharBlocked(KbdKey *key);

s32 Kbd_CharInSet5_Unk(KbdKey *key);

s32 Kbd_CharInSet4_Unk(KbdKey *key);

s32 Kbd_CharInRows01(KbdKey *key);

s32 Kbd_CharInRowsHigh(KbdKey *key);

s32 Kbd_CharIsPlain(KbdKey *key);

void Kbd_SaveKanaInput(void);

void Kbd_Printf(const char *fmt, ...);

extern char gKanaNChars_0[];
extern char gKanaNChars_1[];
extern char gKanaNChars_2[];
extern char gKbdSymbolCands_0[];
extern char gKbdSymbolCands_1[];
extern char gKbdSymbolCands_2[];
extern char gKbdSymbolCands_3[];
extern char gKbdSymbolCands_4[];
extern char gKbdSymbolCands_5[];
extern char gKbdSymbolCands_6[];
extern char gKbdSymbolCands_7[];
extern char gKbdSymbolCands_8[];
extern char gKbdSymbolCands_9[];
extern char gKbdSymbolCands_10[];
extern char gKbdSymbolCands_11[];
extern char gKbdSymbolCands_12[];
extern char gKbdSymbolCands_13[];
extern char gKbdSymbolCands_14[];
extern char gKbdSymbolCands_15[];
extern char gKbdSymbolCands_16[];
extern char gKbdSymbolCands_17[];
extern char gKbdSymbolCands_18[];
extern char gKbdSymbolCands_19[];
extern char gKbdSymbolCands_20[];
extern char gKbdSymbolCands_21[];
extern char gKbdSymbolCands_22[];
extern char gKbdSymbolCands_23[];
extern char gKbdSymbolCands_24[];
extern char gKbdSymbolCands_25[];
extern char gKbdSymbolCands_26[];
extern char gKbdSymbolCands_27[];
extern char gKbdSymbolCands_28[];
extern char gKbdSymbolCands_29[];
extern char gKbdSymbolCands_30[];
extern char gKbdSymbolCands_31[];
extern char gKbdSymbolCands_32[];
extern char gKbdSymbolCands_33[];
extern char gKbdSymbolCands_34[];
extern RomajiEntry gRomajiKanaTbl[240];
extern char *gKbdHidWideStrs[10];
extern char *gKbdHidKeypadWideStrs[2];
extern char *gKbdHidChars[6];
extern char *gKbdHidNoRomaji[2];
extern char *gKbdHidKeypadChars[4];
extern u8 gKbdSetCharsets[32];
extern char gKbdKind8Chars[536];
extern char *gKanaNChars[3];
extern char *gKbdSymbolCands[36];
extern Tbl17 gKbdSetIsWide;
extern PhraseEntry gKbdGestureEntries[12];
extern KbdKindConf gKbdKindConfs[5];
extern PhraseEntry gKbdGestureEntries[12];
extern PhraseEntry gPhraseEntries[PHRASE_COUNT];
extern KbdKindKeys gKbdKeySets[16];
extern s32 gKbdLayoutFlags[16];
extern s8 gKbdWidthPairs[32];
extern BoxSize gKbdBoxSizes[4];
extern KbdKeyPos gKbdSetCursors[74];
extern KbdKeyPos gKbdBindCursors[26];
extern s8 gKbdSetGrid[21][4];
extern s8 gKbdBindGrid[21][4];
extern KbdGlyph gKbdGlyphs[8];
extern u8 gKbdWidthKeys[16];
extern KbdKey gKbdKeysHira[4];
extern KbdKey gKbdKeysHira_4[72];
extern KbdKey gKbdKeysKata[4];
extern KbdKey gKbdKeysKata_4[72];
extern KbdKey gKbdKeysWideUpper[4];
extern KbdKey gKbdKeysWideUpper_4[72];
extern KbdKey gKbdKeysWideUpperNoSym[76];
extern KbdKey gKbdKeysSmallHira[4];
extern KbdKey gKbdKeysSmallHira_4[72];
extern KbdKey gKbdKeysSmallKata[4];
extern KbdKey gKbdKeysSmallKata_4[72];
extern KbdKey gKbdKeysWideLower[4];
extern KbdKey gKbdKeysWideLower_4[72];
extern KbdKey gKbdKeysWideLowerNoSym[76];
extern KbdKey gKbdKeysHalfKata[4];
extern KbdKey gKbdKeysHalfKata_4[72];
extern KbdKey gKbdKeysHalfSmallKata[4];
extern KbdKey gKbdKeysHalfSmallKata_4[72];
extern KbdKey gKbdKeysSymbol[4];
extern KbdKey gKbdKeysSymbol_4[72];
extern KbdKey gKbdKeysBlank[76];
extern KbdKey gKbdKeysGesture[4];
extern KbdKey gKbdKeysGesture_4[24];
extern KbdKey gKbdKeysPhrase1[28];
extern KbdKey gKbdKeysPhrase2[4];
extern KbdKey gKbdKeysPhrase2_4[24];
extern KbdKey gKbdKeysAsciiUpper[4];
extern KbdKey gKbdKeysAsciiUpper_4[72];
extern KbdKey gKbdKeysAsciiUpperNoSym[76];
extern KbdKey gKbdKeysAsciiLower[4];
extern KbdKey gKbdKeysAsciiLower_4[72];
extern KbdKey gKbdKeysAsciiLowerNoSym[76];
extern KbdKey gKbdKeysDigit[76];
extern KeyPair gKbdPhrase1Binds[2];
extern KeyPair gKbdPhrase2Binds[2];
extern KeyPair gKbdGestureBinds[2];
extern KbdLayout gKbdSetLayouts[20];
extern KbdLayout gKbdAltLayouts[4];
extern void *gKanaDakutenTable;
extern void *gKanaHandakutenTable;
extern u32 gKbdPulseAmp[2];
extern u32 gKbdLinePulseAmp[2];
extern KeyPos gKbdSpecialKeyPos[16];
extern s8 gKbdPhraseKeyOrder[16];
extern u8 gKbdDakutenSjis[8];
extern u8 gKbdHandakutenSjis[8];
extern u8 gKbdSetModes[32];
extern s8 gKbdShiftSets[32];
