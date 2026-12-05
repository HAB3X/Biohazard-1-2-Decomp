/* NETWK.BIN: the software keyboard's key codes and Shift-JIS helpers.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/kbd.c.
 * MH2's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
 * Everything else of MH2's file is
 * a declaration here. */
#define gKbdSymbolCands yn_kigou_tbl
#define Str_ToWide Han2zen

#include "common.h"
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
#include "mh1/sk_g.h"
#include "mh1/g_alias.h"
#include "netwk_ver.h"
#define lpSKey D_0023C050
s32 strlen(char *s);
extern u8 gKbdDakutenSjis[];
extern u8 gKbdHandakutenSjis[];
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

extern u8 *lpSKey;
#define SKP(o) (*(u8 **)(lpSKey + SKO(o)))
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))

// src: MH1 0x00208DC0 (the code of sk_get_key_code)
s8 sk_get_key_code() {
    u8 *l;

    SKS8(BY_GAME(0x2E, 0x32)) = *(s8 *)(*(u8 **)(SKP(0) + 8) + ((SKB(BY_GAME(0x24, 0x28)) << 2) + SKB(BY_GAME(0x25, 0x29))));
    SKP(4) = *(u8 **)(SKP(0) + 4) + SKS8(BY_GAME(0x2E, 0x32)) * 8;
    SKP(8) = *(u8 **)(SKP(0) + 0) + SKS8(BY_GAME(0x2E, 0x32)) * 4;
    if (*(u8 **)(SKP(0) + 0xC) != 0) {
        SKP(0xC) = *(u8 **)(SKP(0) + 0xC) + (SKS8(BY_GAME(0x2E, 0x32)) - 12) * 16;
    } else {
        SKP(0xC) = 0;
    }
    if (!(*(SKP(0) + 0x10) & 0x80)) {
        SKB(BY_GAME(0x34, 0x38)) = *(SKP(0) + 0x10) & 0x7F;
    }
    return SKS8(BY_GAME(0x2E, 0x32));
}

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

typedef struct Tbl17 {
    s8 v[17];
} Tbl17;

extern Tbl17 gKbdSetIsWide;

extern KbdKindConf gKbdKindConfs[];

extern KbdLayout gKbdSetLayouts[20];

extern s32 gKbdLayoutFlags[];
extern KbdKindKeys gKbdKeySets[];

extern void *gKanaDakutenTable;
extern void *gKanaHandakutenTable;

extern s8 gKbdWidthPairs[];

extern KeyPair gKbdGestureBinds[];
extern KeyPair gKbdPhrase1Binds[];
extern KeyPair gKbdPhrase2Binds[];

extern KbdKey gKbdKeysHira_4[];
extern KbdKey gKbdKeysKata_4[];
extern KbdKey gKbdKeysWideUpper_4[];
extern KbdKey gKbdKeysSmallHira_4[];
extern KbdKey gKbdKeysSmallKata_4[];
extern KbdKey gKbdKeysWideLower_4[];
extern KbdKey gKbdKeysHalfKata_4[];
extern KbdKey gKbdKeysHalfSmallKata_4[];
extern KbdKey gKbdKeysSymbol_4[];
extern KbdKey gKbdKeysGesture_4[];
extern KbdKey gKbdKeysPhrase2_4[];
extern KbdKey gKbdKeysAsciiUpper_4[];
extern KbdKey gKbdKeysAsciiLower_4[];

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

typedef struct KeyPos {
    u8 row;
    u8 col;
} KeyPos;
extern KeyPos gKbdSpecialKeyPos[];

typedef struct KbdGlyph {
    u8 w;
    u8 scale;
    u8 h;
    u8 pad;
} KbdGlyph;
extern KbdGlyph gKbdGlyphs[];
extern u8 gKbdWidthKeys[];
extern u32 gKbdPulseAmp[];
extern u32 gKbdLinePulseAmp[];
extern s8 gKbdPhraseKeyOrder[];

extern s8 gKbdShiftSets[];

extern KbdLayout gKbdAltLayouts[];

extern char *gKbdSymbolCands[36];
extern PhraseEntry gKbdGestureEntries[12];
extern KbdKindConf gKbdKindConfs[5];
extern KbdKindKeys gKbdKeySets[16];
extern s32 gKbdLayoutFlags[16];
extern s8 gKbdWidthPairs[32];
extern BoxSize gKbdBoxSizes[4];
extern KbdGlyph gKbdGlyphs[8];
extern u8 gKbdWidthKeys[16];
extern KbdKey gKbdKeysHira_4[72];
extern KbdKey gKbdKeysKata_4[72];
extern KbdKey gKbdKeysWideUpper_4[72];
extern KbdKey gKbdKeysSmallHira_4[72];
extern KbdKey gKbdKeysSmallKata_4[72];
extern KbdKey gKbdKeysWideLower_4[72];
extern KbdKey gKbdKeysHalfKata_4[72];
extern KbdKey gKbdKeysHalfSmallKata_4[72];
extern KbdKey gKbdKeysSymbol_4[72];
extern KbdKey gKbdKeysGesture_4[24];
extern KbdKey gKbdKeysPhrase2_4[24];
extern KbdKey gKbdKeysAsciiUpper_4[72];
extern KbdKey gKbdKeysAsciiLower_4[72];
extern KeyPair gKbdPhrase1Binds[2];
extern KeyPair gKbdPhrase2Binds[2];
extern KeyPair gKbdGestureBinds[2];
extern KbdLayout gKbdAltLayouts[4];
extern u32 gKbdPulseAmp[2];
extern u32 gKbdLinePulseAmp[2];
extern KeyPos gKbdSpecialKeyPos[16];
extern s8 gKbdPhraseKeyOrder[16];
extern u8 gKbdDakutenSjis[8];
extern u8 gKbdHandakutenSjis[8];
extern s8 gKbdShiftSets[32];

void func_00553EA0(s32);
s32 dakuten_ck_ten(void);

void func_005BF540(void) {
    if (lpSKey[0x33] == 0) {
        if (lpSKey[0x22] > 1U && lpSKey[0x22] != 6 && (lpSKey[0x23] != 4 || !(lpSKey[0x39] & 0xF))) {
            func_00553EA0(*(s32 *)(lpSKey + 8));
        } else if (dakuten_ck_ten() == 0) {
            func_00553EA0(*(s32 *)(lpSKey + 8));
        }
    }
}

s32 dakuten_ck_han(void);

void func_005BF5D0(void) {
    if (lpSKey[0x33] == 0) {
        if (lpSKey[0x22] > 1U && lpSKey[0x22] != 6 && (lpSKey[0x23] != 4 || !(lpSKey[0x39] & 0xF))) {
            func_00553EA0(*(s32 *)(lpSKey + 8));
        } else if (dakuten_ck_han() == 0) {
            func_00553EA0(*(s32 *)(lpSKey + 8));
        }
    }
}
