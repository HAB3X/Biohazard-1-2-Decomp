/* NETWK.BIN: the browser's HTML attribute readers.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_attr_readers.c.
 * MH2's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
 * Everything else of MH2's file is
 * a declaration here. */
#define Html_LookupKeyword get_input_type
#define Html_ReadMetaContent get_tag_in_parameter3
#define gCharClass D_005E46F0
#define gToUpper D_005E48F0

#define Html_ParseNumber get_numeric_parameter2
#define Html_ParseLength get_numeric_parameter4
#define Html_ParseColor get_numeric_parameter5
#define gHtmlHash D_005F4B08
#define gHexDigitValues D_005E47F0
#define gHtmlColorNames D_005E4250
#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/browser.h"

#pragma optimization_level 4
s32 strncmp(const char *, const char *, s32);

s32 strlen(const char *s);
s32 strncmp(const char *a, const char *b, s32 n);

extern HtmlColor gHtmlColorNames[];
extern char gHtmlHash[];

static inline void Html_MaxU16(u16 *dst, s32 value) {
    if (*dst < value) {
        *dst = value;
    }
}

/* Html_ReadAttrValue for keywords: the value upper-cased, no Shift-JIS. */
// src: MH2 0x007490E0
void Html_ReadAttrKeyword(u8 **cur, char *buf, s32 size) {
    u8 *pos;
    s32 state;
    s32 n;
    s32 ch;
    u8 charClass;

    pos = *cur;
    state = 0;
    n = 0;
    while ((ch = *pos) != 0) {
        if (n > size - 2) {
            break;
        }
        switch (state) {
        case 0:
            if (ch == '=') {
                state = 1;
            } else {
                state = 1;
                goto end;   /* no '=': the attribute has no value */
            }
            break;
        case 1:
            if (ch == '"') {
                state = 2;
            } else {
                state = 3;
                continue;
            }
            break;
        case 2:
            if (ch == '"') {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = gToUpper[(u8)ch];
            n++;
            break;
        case 3:
            charClass = gCharClass[(u8)ch];
            if (charClass & HTML_CHAR_VALUE_END) {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = gToUpper[(u8)ch];
            n++;
            break;
        }
        pos++;
    }
end:
    *buf = 0;
    *cur = pos;
}

// src: MH2 0x007490E0 (the code of Html_ReadAttrKeyword)
void get_tag_in_parameter2(u8 **cur, char *buf, s32 size)
{
    u8 *pos;
    s32 state;
    s32 n;
    s32 ch;
    u8 charClass;

    pos = *cur;
    state = 0;
    n = 0;
    while ((ch = *pos) != 0) {
        if (n > size - 2) {
            break;
        }
        switch (state) {
        case 0:
            if (ch == '=') {
                state = 1;
            } else {
                state = 1;
                goto end;   /* no '=': the attribute has no value */
            }
            break;
        case 1:
            if (ch == '"') {
                state = 2;
            } else {
                state = 3;
                continue;
            }
            break;
        case 2:
            if (ch == '"') {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = gToUpper[(u8)ch];
            n++;
            break;
        case 3:
            charClass = gCharClass[(u8)ch];
            if (charClass & HTML_CHAR_VALUE_END) {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = gToUpper[(u8)ch];
            n++;
            break;
        }
        pos++;
    }
end:
    *buf = 0;
    *cur = pos;
}

/* Html_ReadAttrValue for <META CONTENT=...>: the value ends at `"` or `;`. */
// src: MH2 0x00749220
// src: MH1-SYM lobby 0x00601BC0
void Html_ReadMetaContent(u8 **cur, char *buf, s32 size) {
    u8 *pos;
    s32 state;
    s32 n;
    s32 ch;

    pos = *cur;
    state = 0;
    n = 0;
    while ((ch = *pos) != 0) {
        if (n > size - 2) {
            break;
        }
        switch (state) {
        case 0:
            if (ch == '=') {
                state = 1;
            } else {
                state = 1;
                goto end;   /* no '=': the attribute has no value */
            }
            break;
        case 1:
            state = 2;
            if (ch != '"') {
                continue;
            }
            break;
        case 2:
            if (ch == '"' || ch == ';') {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = ch;
            n++;
            break;
        }
        pos++;
    }
end:
    *buf = 0;
    *cur = pos;
}

/* A keyword: s upper-cased, looked up in table (size bytes of HtmlKeyword);
 * its value, or 0. */
// src: MH2 0x00749840
// src: MH1-SYM lobby 0x006021D0
u8 Html_LookupKeyword(char *word, HtmlKeyword *table, u32 size) {
    char buf[256];
    u16 len;
    u16 i;
    u16 n;

    len = strlen(word);
    for (i = 0; i < len; i++) {
        buf[i] = gToUpper[(u8)word[i]];
    }
    buf[i] = 0;
    n = size / HTML_KEYWORD_SIZE;
    for (i = 0; i < n; i++) {
        if (strncmp(buf, table[i].name, table[i].size) == 0) {
            return table[i].value;
        }
    }
    return 0;
}

extern char gHtmlEntityNames_0[];
extern char gHtmlEntityNames_1[];
extern char gHtmlEntityNames_2[];
extern char gHtmlEntityNames_3[];
extern char gHtmlEntityNames_4[];
extern char gHtmlEntityNames_5[];
extern char gHtmlEntityNames_6[];
extern char gHtmlEntityNames_7[];
extern char gHtmlEntityNames_8[];
extern char gHtmlColorNames_0[];
extern char gHtmlColorNames_1[];
extern char gHtmlColorNames_2[];
extern char gHtmlColorNames_3[];
extern char gHtmlColorNames_4[];
extern char gHtmlColorNames_5[];
extern char gHtmlColorNames_6[];
extern char gHtmlColorNames_7[];
extern char gHtmlColorNames_9[];
extern char gHtmlColorNames_10[];
extern char gHtmlColorNames_11[];
extern char gHtmlColorNames_12[];
extern char gHtmlColorNames_13[];
extern char gHtmlColorNames_14[];
extern char gHtmlColorNames_15[];
extern char gHtmlColorNames_16[];
extern char gHtmlColorNames_17[];
extern char gHtmlColorNames_18[];
extern char gHtmlColorNames_19[];
extern char gHtmlColorNames_20[];
extern char gHtmlColorNames_21[];
extern char gHtmlColorNames_22[];
extern char gHtmlColorNames_23[];
extern char gHtmlColorNames_24[];
extern char gHtmlColorNames_25[];
extern char gHtmlColorNames_26[];
extern char gHtmlColorNames_27[];
extern char gHtmlColorNames_28[];
extern char gHtmlColorNames_29[];
extern char gHtmlColorNames_30[];
extern char gHtmlColorNames_31[];
extern char gHtmlColorNames_32[];
extern char gHtmlColorNames_33[];
extern char gHtmlColorNames_34[];
extern char gHtmlColorNames_35[];
extern char gHtmlColorNames_36[];
extern char gHtmlColorNames_42[];
extern char gHtmlColorNames_43[];
extern char gHtmlColorNames_44[];
extern char gHtmlColorNames_45[];
extern char gHtmlColorNames_46[];
extern char gHtmlColorNames_47[];
extern char gHtmlColorNames_48[];
extern char gHtmlColorNames_49[];
extern char gHtmlColorNames_50[];
extern char gHtmlColorNames_51[];
extern char gHtmlColorNames_52[];
extern char gHtmlColorNames_53[];
extern char gHtmlColorNames_54[];
extern char gHtmlColorNames_55[];
extern char gHtmlColorNames_56[];
extern char gHtmlColorNames_57[];
extern char gHtmlColorNames_58[];
extern char gHtmlColorNames_59[];
extern char gHtmlColorNames_60[];
extern char gHtmlColorNames_61[];
extern char gHtmlColorNames_62[];
extern char gHtmlColorNames_63[];
extern char gHtmlColorNames_64[];
extern char gHtmlColorNames_65[];
extern char gHtmlColorNames_66[];
extern char gHtmlColorNames_67[];
extern char gHtmlColorNames_68[];
extern char gHtmlColorNames_69[];
extern char gHtmlColorNames_70[];
extern char gHtmlColorNames_71[];
extern char gHtmlColorNames_72[];
extern char gHtmlColorNames_81[];
extern char gHtmlColorNames_82[];
extern char gHtmlColorNames_83[];
extern char gHtmlColorNames_84[];
extern char gHtmlColorNames_85[];
extern char gHtmlColorNames_86[];
extern char gHtmlColorNames_87[];
extern char gHtmlColorNames_93[];
extern char gHtmlColorNames_94[];
extern char gHtmlColorNames_95[];
extern char gHtmlColorNames_96[];
extern char gHtmlColorNames_97[];
extern char gHtmlColorNames_98[];
extern char gHtmlColorNames_99[];
extern char gHtmlColorNames_100[];
extern char gHtmlColorNames_101[];
extern char gHtmlColorNames_102[];
extern char gHtmlColorNames_103[];
extern char gHtmlColorNames_104[];
extern char gHtmlColorNames_105[];
extern char gHtmlColorNames_106[];
extern char gHtmlColorNames_107[];
extern char gHtmlColorNames_112[];
extern char gHtmlColorNames_113[];
extern char gHtmlColorNames_114[];
extern char gHtmlColorNames_115[];
extern char gHtmlColorNames_116[];
extern char gHtmlColorNames_117[];
extern char gHtmlColorNames_118[];
extern char gHtmlColorNames_119[];
extern char gHtmlColorNames_120[];
extern char gHtmlColorNames_121[];
extern char gHtmlColorNames_122[];
extern char gHtmlColorNames_123[];
extern char gHtmlColorNames_124[];
extern char gHtmlColorNames_125[];
extern char gHtmlColorNames_126[];
extern char gHtmlColorNames_127[];
extern char gHtmlColorNames_128[];
extern char gHtmlColorNames_129[];
extern char gHtmlColorNames_130[];
extern char gHtmlColorNames_131[];
extern char gHtmlColorNames_132[];
extern char gHtmlColorNames_133[];
extern char gHtmlColorNames_134[];
extern char gHtmlColorNames_135[];
extern char gHtmlColorNames_136[];
extern char gHtmlColorNames_137[];
extern char gHtmlColorNames_138[];
extern char gHtmlColorNames_139[];
extern char gHtmlColorNames_140[];
extern char gHtmlColorNames_141[];
extern char gHtmlColorNames_142[];
extern char gHtmlColorNames_143[];
extern char gHtmlColorNames_144[];
extern char gHtmlColorNames_145[];
extern char gHtmlColorNames_146[];
extern u8 gCharClass[256];
extern u8 gToUpper[256];
extern HtmlColor gHtmlColorNames[148];

#pragma rodata on
extern char gHtmlEntityNames_0[8];
extern char gHtmlEntityNames_1[8];
extern char gHtmlEntityNames_2[8];
extern char gHtmlEntityNames_3[8];
extern char gHtmlEntityNames_4[8];
extern char gHtmlEntityNames_5[8];
extern char gHtmlEntityNames_6[8];
extern char gHtmlEntityNames_7[8];
extern char gHtmlEntityNames_8[8];
extern char gHtmlColorNames_0[16];
extern char gHtmlColorNames_1[16];
extern char gHtmlColorNames_2[8];
extern char gHtmlColorNames_3[12];
extern char gHtmlColorNames_4[8];
extern char gHtmlColorNames_5[8];
extern char gHtmlColorNames_6[8];
extern char gHtmlColorNames_7[24];
extern char gHtmlColorNames_9[8];
extern char gHtmlColorNames_10[16];
extern char gHtmlColorNames_11[8];
extern char gHtmlColorNames_12[8];
extern char gHtmlColorNames_13[16];
extern char gHtmlColorNames_14[16];
extern char gHtmlColorNames_15[16];
extern char gHtmlColorNames_16[16];
extern char gHtmlColorNames_17[16];
extern char gHtmlColorNames_18[8];
extern char gHtmlColorNames_19[8];
extern char gHtmlColorNames_20[16];
extern char gHtmlColorNames_21[16];
extern char gHtmlColorNames_22[16];
extern char gHtmlColorNames_23[8];
extern char gHtmlColorNames_24[8];
extern char gHtmlColorNames_25[16];
extern char gHtmlColorNames_26[16];
extern char gHtmlColorNames_27[16];
extern char gHtmlColorNames_28[16];
extern char gHtmlColorNames_29[16];
extern char gHtmlColorNames_30[16];
extern char gHtmlColorNames_31[16];
extern char gHtmlColorNames_32[16];
extern char gHtmlColorNames_33[16];
extern char gHtmlColorNames_34[16];
extern char gHtmlColorNames_35[16];
extern char gHtmlColorNames_36[88];
extern char gHtmlColorNames_42[12];
extern char gHtmlColorNames_43[12];
extern char gHtmlColorNames_44[12];
extern char gHtmlColorNames_45[8];
extern char gHtmlColorNames_46[16];
extern char gHtmlColorNames_47[16];
extern char gHtmlColorNames_48[16];
extern char gHtmlColorNames_49[16];
extern char gHtmlColorNames_50[16];
extern char gHtmlColorNames_51[8];
extern char gHtmlColorNames_52[12];
extern char gHtmlColorNames_53[12];
extern char gHtmlColorNames_54[8];
extern char gHtmlColorNames_55[16];
extern char gHtmlColorNames_56[8];
extern char gHtmlColorNames_57[8];
extern char gHtmlColorNames_58[16];
extern char gHtmlColorNames_59[16];
extern char gHtmlColorNames_60[8];
extern char gHtmlColorNames_61[12];
extern char gHtmlColorNames_62[8];
extern char gHtmlColorNames_63[8];
extern char gHtmlColorNames_64[8];
extern char gHtmlColorNames_65[16];
extern char gHtmlColorNames_66[16];
extern char gHtmlColorNames_67[16];
extern char gHtmlColorNames_68[16];
extern char gHtmlColorNames_69[16];
extern char gHtmlColorNames_70[16];
extern char gHtmlColorNames_71[16];
extern char gHtmlColorNames_72[152];
extern char gHtmlColorNames_81[12];
extern char gHtmlColorNames_82[8];
extern char gHtmlColorNames_83[16];
extern char gHtmlColorNames_84[8];
extern char gHtmlColorNames_85[8];
extern char gHtmlColorNames_86[16];
extern char gHtmlColorNames_87[112];
extern char gHtmlColorNames_93[32];
extern char gHtmlColorNames_94[16];
extern char gHtmlColorNames_95[16];
extern char gHtmlColorNames_96[16];
extern char gHtmlColorNames_97[16];
extern char gHtmlColorNames_98[16];
extern char gHtmlColorNames_99[16];
extern char gHtmlColorNames_100[16];
extern char gHtmlColorNames_101[8];
extern char gHtmlColorNames_102[8];
extern char gHtmlColorNames_103[8];
extern char gHtmlColorNames_104[12];
extern char gHtmlColorNames_105[8];
extern char gHtmlColorNames_106[16];
extern char gHtmlColorNames_107[72];
extern char gHtmlColorNames_112[12];
extern char gHtmlColorNames_113[12];
extern char gHtmlColorNames_114[8];
extern char gHtmlColorNames_115[8];
extern char gHtmlColorNames_116[8];
extern char gHtmlColorNames_117[16];
extern char gHtmlColorNames_118[8];
extern char gHtmlColorNames_119[8];
extern char gHtmlColorNames_120[16];
extern char gHtmlColorNames_121[16];
extern char gHtmlColorNames_122[16];
extern char gHtmlColorNames_123[16];
extern char gHtmlColorNames_124[8];
extern char gHtmlColorNames_125[12];
extern char gHtmlColorNames_126[12];
extern char gHtmlColorNames_127[12];
extern char gHtmlColorNames_128[8];
extern char gHtmlColorNames_129[8];
extern char gHtmlColorNames_130[8];
extern char gHtmlColorNames_131[16];
extern char gHtmlColorNames_132[16];
extern char gHtmlColorNames_133[8];
extern char gHtmlColorNames_134[12];
extern char gHtmlColorNames_135[12];
extern char gHtmlColorNames_136[8];
extern char gHtmlColorNames_137[8];
extern char gHtmlColorNames_138[8];
extern char gHtmlColorNames_139[8];
extern char gHtmlColorNames_140[12];
extern char gHtmlColorNames_141[8];
extern char gHtmlColorNames_142[8];
extern char gHtmlColorNames_143[8];
extern char gHtmlColorNames_144[16];
extern char gHtmlColorNames_145[8];
extern char gHtmlColorNames_146[12];
extern char gHtmlHash[8];
#pragma rodata off

/* A number: the decimal digits of s (other characters are skipped). */
s32 Html_ParseNumber(char *str)
{
    u8 *pos = (u8 *)str;
    s32 len;
    s32 i;
    s32 n;

    len = strlen(str);
    n = 0;
    for (i = 0; i < len; pos++, i++) {
        if (*pos <= '9' && *pos >= '0') {
            n *= 10;
            n += *pos - '0';
        }
    }
    return n;
}

/* A length: "N" pixels, or "N%" of whole (of the page's 584 when whole is
 * 0). */
s32 Html_ParseLength(char *str, s32 whole)
{
    s32 len;
    s32 i;
    s32 n;

    len = strlen(str);
    n = 0;
    if ((u8)str[len - 1] != '%') {
        for (i = 0; i < len; str++, i++) {
            if (*(u8 *)str <= '9' && *(u8 *)str >= '0') {
                n *= 10;
                n += *(u8 *)str - '0';
            }
        }
    } else {
        for (i = 0; i < len - 1; str++, i++) {
            if (*(u8 *)str <= '9' && *(u8 *)str >= '0') {
                n *= 10;
                n += *(u8 *)str - '0';
            }
        }
        if (whole != 0) {
            n = whole * n / 100;
        } else {
            n = n * PAGE_VIEW_W / 100;
        }
    }
    return n;
}

/* A colour: "#RRGGBB" or a colour name (gHtmlColorNames); -1 when unknown. */
s32 Html_ParseColor(char *str)
{
    char buf[256];
    s32 j;
    s32 rgb = 0;
    s32 len;
    s32 i;
    u8 digit;
    HtmlColor *names;
    HtmlColor *entry;

    len = strlen(str);
    if (strncmp(str, gHtmlHash, 1) == 0) {
        str++;
        for (i = 1; i < len; str++, i++) {
            digit = gHexDigitValues[(u8)*str];
            if (digit) {
                rgb *= 16;
                rgb += digit - 1;
            }
        }
        return rgb;
    }
    len = strlen(str);
    for (j = 0; j < len; j++) {
        buf[j] = gToUpper[(u8)str[j]];
    }
    buf[j] = 0;
    names = gHtmlColorNames;
    for (i = 0; i < HTML_COLOR_NAMES; i++) {
        if (strncmp(buf, names[i].name, names[i].size) == 0) {
            return (names[i].r << 16) + (names[i].g << 8) + names[i].b;
        }
    }
    return -1;
}
