/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_parse.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gCharClass D_005E3EA0
#define gToUpper D_005E3FA0

#define Html_GameStyle func_0057C8E0
#define Html_ReadQuotedText func_0057C680
#define gGameStyleKeywords D_005E3CF0
#define Html_LookupKeyword get_input_type
#define gPageCommentKeywords D_005E3D50
#define Form_SetLoginId func_00570E90
#define Html_Csv func_0057CF70
#define gHtml D_0023C0A8
#include "mh2/common.h"
#include "mh2/browser.h"
#include "mh2/html.h"
#include "mh2/lobby_globals.h"
#include "mh2/hw_regs.h"
#include "mh2/render_state.h"
#include "mh2/syswork.h"

#pragma optimization_level 4

s32 strncmp(const void *a, const void *b, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
void *memset(void *dst, s32 c, u32 n);
u32 strlen(const void *s);
s32 strcmp(const void *a, const void *b);
s32 atoi(const char *s);
void Mmbb_SetField(s8 which, s8 idx, char *value);

u8 *strstr(const void *s, const void *sub);

extern HtmlKeyword gGameStyleKeywords[12];
extern HtmlKeyword gPageCommentKeywords[43];
extern u8 gMmbbPass2Shown;
char *strncpy(char *dst, const char *src, u32 n);
void *strcpy(char *dst, const char *src);
s32 Html_ParseColor(const char *s);
void Page_SetStyle(u16 flags, char *msg, u8 mode, u8 scroll);
void Page_ExtendU16(u16 x, u16 y);

extern HtmlTagSet gHtmlModeTags[];
extern u8 gHtmlParseStep;
#define HTML_ENTITY_COUNT 9
extern char gHtmlEntityChars[];
extern char gHtmlAmpersand[];

typedef struct HtmlLabel {
    char s[7];
} HtmlLabel;
extern HtmlLabel gHtmlLabelInit;

#pragma rodata on
extern char gGameStyleKeywords_0[8];
extern char gGameStyleKeywords_1[8];
extern char gGameStyleKeywords_2[8];
extern char gGameStyleKeywords_3[8];
extern char gGameStyleKeywords_4[8];
extern char gGameStyleKeywords_5[8];
extern char gGameStyleKeywords_6[8];
extern char gGameStyleKeywords_7[8];
extern char gGameStyleKeywords_8[8];
extern char gGameStyleKeywords_9[12];
extern char gGameStyleKeywords_10[8];
extern char gGameStyleKeywords_11[16];
extern char gPageCommentKeywords_0[16];
extern char gPageCommentKeywords_1[16];
extern char gPageCommentKeywords_2[16];
extern char gPageCommentKeywords_3[16];
extern char gPageCommentKeywords_4[16];
extern char gPageCommentKeywords_5[16];
extern char gPageCommentKeywords_6[16];
extern char gPageCommentKeywords_7[16];
extern char gPageCommentKeywords_8[16];
extern char gPageCommentKeywords_9[16];
extern char gPageCommentKeywords_10[16];
extern char gPageCommentKeywords_11[16];
extern char gPageCommentKeywords_12[16];
extern char gPageCommentKeywords_14[24];
extern u32 gPageCommentKeywords_15[3];
extern char gPageCommentKeywords_16[8];
extern char gPageCommentKeywords_17[16];
extern char gPageCommentKeywords_18[32];
extern char gPageCommentKeywords_19[32];
extern char gPageCommentKeywords_20[32];
extern char gPageCommentKeywords_21[32];
extern char gPageCommentKeywords_22[32];
extern char gPageCommentKeywords_23[32];
extern char gPageCommentKeywords_24[32];
extern char gPageCommentKeywords_25[32];
extern char gPageCommentKeywords_26[32];
extern char gPageCommentKeywords_27[32];
extern char gPageCommentKeywords_28[32];
extern char gPageCommentKeywords_29[32];
extern char gPageCommentKeywords_30[32];
extern char gPageCommentKeywords_31[16];
extern char gPageCommentKeywords_32[16];
extern char gPageCommentKeywords_33[16];
extern char gPageCommentKeywords_34[16];
extern char gPageCommentKeywords_35[16];
extern char gPageCommentKeywords_36[32];
extern char gPageCommentKeywords_37[32];
extern char gPageCommentKeywords_38[32];
extern char gPageCommentKeywords_39[24];
extern char gPageCommentKeywords_40[12];
extern char gPageCommentKeywords_41[32];
extern char gPageCommentKeywords_42[16];
#pragma rodata off

s32 Html_ReadQuoted(char *dst, s32 max, s32 skipNewlines);

s32 Html_ReadQuotedRaw(char *dst, s32 max);

/* Html_PageKeyword: the value of the keyword at s (upper-cased, up to '>')
 * in a table of size bytes; 0 when none. */
/* The next quoted item into dst (at most max characters, CR and LF dropped), moving the parse position past its
   closing quote; 0 when read, 1 at a tag, -1 at the page's end. */
void rescache2_release_by_handle(s32);

extern u8 *D_0023C08C;
/* Releases the cached resources the page holds (the count at 0x609C0, their handles from 0x607C0). */
void func_005763A0(void) {
    s32 i;

    for (i = 0; i < *(s8 *)(D_0023C08C + 0x609C0); i++) {
        if (*(s32 *)(D_0023C08C + i * 4 + 0x607C0) != 0) {
            rescache2_release_by_handle(*(s32 *)(D_0023C08C + i * 4 + 0x607C0));
            *(s32 *)(D_0023C08C + i * 4 + 0x607C0) = 0;
        }
    }
    *(s8 *)(D_0023C08C + 0x609C0) = 0;
}

// src: MH2 html_parse.c Html_ReadQuoted
s32 Html_ReadQuotedText(char *dst, s32 max) {
    u8 *src;
    s32 state = 1;
    s32 count;
    s32 ch;

    src = gHtml->cur;
    count = 0;

    while ((ch = *src) != 0) {
        switch (state) {
        case 1:
            if (ch == '"') {
                state = 2;
            } else if (ch == '<') {
                return 1;
            }
            break;
        case 2:
            if (ch == '"') {
                *dst = 0;
                gHtml->cur = src + 1;
                return 0;
            }
            if (ch == '\r') {
                src++;
            }
            if (*src == '\n') {
                src++;
            }
            *dst++ = *src;
            count++;
            if (max < count + 1) {
                *dst = 0;
                state = 3;
            }
            break;
        case 3:
            if (ch == '"') {
                gHtml->cur = src + 1;
                return 0;
            }
            break;
        }
        src++;
    }
    return -1;
}

// src: MH2 0x00742450
u8 Html_PageKeyword(u8 *text, HtmlKeyword *tbl, u32 size) {
    u8 buf[32];
    u16 k;
    u16 count;
    u8 ch;

    for (k = 0; k < 30; k++) {
        ch = text[k];
        if (ch == 0) {
            break;
        }
        if (gCharClass[ch] & HTML_CHAR_SJIS_LEAD) {
            buf[k] = ch;
            k++;
            buf[k] = text[k];
        } else {
            if (ch == '>') {
                break;
            }
            buf[k] = gToUpper[ch];
        }
    }
    buf[k] = 0;
    count = size / HTML_KEYWORD_SIZE;
    for (k = 0; k < count; k++) {
        if (strncmp(buf, tbl[k].name, tbl[k].size - 1) == 0) {
            return tbl[k].value;
        }
    }
    return 0;
}

void Lbs_ParseRow(u8 idx, u8 *field);

void Mem_Swap(void *first, void *second, s32 n);

void Lbs_Sort(void);

#define CSV_ITEM_LEN 256

void Html_Csv(u8 kind);

void Html_Reset(s8 measure);

s32 Html_ParseSome(u16 maxTags);

s32 Html_Parse(u8 *page, u16 maxTags, u8 inFrame);

void Html_ResetLoadStep(void);

void Html_DecodeEntities(char *str);

extern char gGameStyleKeywords_0[];
extern char gGameStyleKeywords_1[];
extern char gGameStyleKeywords_2[];
extern char gGameStyleKeywords_3[];
extern char gGameStyleKeywords_4[];
extern char gGameStyleKeywords_5[];
extern char gGameStyleKeywords_6[];
extern char gGameStyleKeywords_7[];
extern char gGameStyleKeywords_8[];
extern char gGameStyleKeywords_9[];
extern char gGameStyleKeywords_10[];
extern char gGameStyleKeywords_11[];
extern char gPageCommentKeywords_1[];
extern char gPageCommentKeywords_2[];
extern char gPageCommentKeywords_3[];
extern char gPageCommentKeywords_4[];
extern char gPageCommentKeywords_5[];
extern char gPageCommentKeywords_6[];
extern char gPageCommentKeywords_7[];
extern char gPageCommentKeywords_8[];
extern char D_00839908[];
extern char gHtmlModeTags_0_1[];
extern char gHtmlModeTags_0_2[];
extern char gHtmlModeTags_0_3[];
extern char gHtmlModeTags_0_4[];
extern char gHtmlModeTags_0_5[];
extern char gHtmlModeTags_0_6[];
extern char gHtmlModeTags_0_7[];
extern char gHtmlModeTags_0_8[];
extern char gHtmlModeTags_0_9[];
extern char gHtmlModeTags_0_10[];
extern char gHtmlModeTags_0_11[];
extern char gHtmlModeTags_2_1[];
extern char gHtmlModeTags_2_2[];
extern char gHtmlModeTags_2_3[];
extern char gHtmlModeTags_2_4[];
extern char gHtmlModeTags_2_5[];
extern char gHtmlModeTags_2_6[];
extern char gHtmlModeTags_2_7[];
extern char gHtmlModeTags_2_8[];
extern char gHtmlModeTags_2_9[];
extern char gHtmlModeTags_2_10[];
extern char gHtmlModeTags_2_11[];
extern char gHtmlModeTags_2_12[];
extern char gHtmlModeTags_2_13[];
extern char gHtmlModeTags_2_14[];
extern char gHtmlModeTags_2_15[];
extern char gHtmlModeTags_2_16[];
extern char gHtmlModeTags_2_17[];
extern char gHtmlModeTags_2_18[];
extern char gHtmlModeTags_2_19[];
extern char gHtmlModeTags_2_20[];
extern char gHtmlModeTags_2_21[];
extern char gHtmlModeTags_2_22[];
extern char gHtmlModeTags_2_23[];
extern char gHtmlModeTags_2_24[];
extern char gHtmlModeTags_2_25[];
extern char gHtmlModeTags_2_26[];
extern char gHtmlModeTags_2_27[];
extern char gHtmlModeTags_2_28[];
extern char gHtmlModeTags_2_29[];
extern char gHtmlModeTags_2_30[];
extern char gHtmlModeTags_2_31[];
extern char gHtmlModeTags_2_32[];
extern char gHtmlModeTags_2_33[];
extern char gHtmlModeTags_2_34[];
extern char gHtmlModeTags_2_35[];
extern char gHtmlModeTags_2_36[];
extern char gHtmlModeTags_2_37[];
extern char gHtmlModeTags_2_38[];
extern char gHtmlModeTags_2_39[];
extern char gHtmlModeTags_2_40[];
extern char gHtmlModeTags_2_41[];
extern char gHtmlModeTags_2_42[];
extern char gHtmlModeTags_2_43[];
extern char gHtmlModeTags_2_44[];
extern char gHtmlModeTags_2_45[];
extern char gHtmlModeTags_2_46[];
extern char gHtmlModeTags_2_47[];
extern char gHtmlModeTags_2_48[];
extern char gHtmlModeTags_2_49[];
extern char gHtmlModeTags_2_50[];
extern char gHtmlModeTags_2_51[];
extern char gHtmlModeTags_2_52[];
extern char gHtmlModeTags_2_53[];
extern char gHtmlModeTags_2_54[];
extern char gHtmlModeTags_2_55[];
extern char gHtmlModeTags_2_56[];
extern char gHtmlModeTags_2_57[];
extern char gHtmlModeTags_2_58[];
extern char gHtmlModeTags_2_59[];
extern char gHtmlModeTags_2_60[];
extern char gHtmlModeTags_2_61[];
extern char gHtmlModeTags_2_62[];
extern char gHtmlModeTags_2_63[];
extern char gHtmlModeTags_2_64[];
extern char gHtmlModeTags_2_65[];
extern char gHtmlModeTags_2_66[];
extern char gHtmlModeTags_2_67[];
extern char gHtmlModeTags_2_68[];
extern char gHtmlModeTags_2_69[];
extern char gHtmlModeTags_2_70[];
extern char gHtmlModeTags_2_71[];
extern char gHtmlModeTags_2_72[];
extern char gHtmlModeTags_2_73[];
extern char gHtmlModeTags_2_74[];
extern char gHtmlModeTags_2_75[];
extern char gHtmlModeTags_2_76[];
extern char gHtmlModeTags_2_308[];
extern char gHtmlModeTags_2_78[];
extern char gHtmlModeTags_2_79[];
extern char gHtmlModeTags_2_80[];
extern char gHtmlModeTags_2_81[];
extern char gHtmlModeTags_2_82[];
extern char gHtmlModeTags_2_83[];
extern char gHtmlModeTags_2_84[];
extern char gHtmlModeTags_2_85[];
extern char gHtmlModeTags_2_86[];
extern char gHtmlModeTags_2_87[];
extern char gHtmlModeTags_2_88[];
extern char gHtmlModeTags_24_1[];
extern char gHtmlModeTags_24_2[];
extern char D_00839CB8[];
extern char D_00839CC0[];
extern char D_00839CC8[];
extern char gHtmlModeTags_22_2[];
extern char gHtmlModeTags_21_2[];
extern char D_00839CF0[];
extern char gHtmlModeTags_14_1[];
extern char gHtmlModeTags_14_2[];
extern char gHtmlModeTags_14_3[];
extern char gHtmlModeTags_14_4[];
extern char D_00839D30[];
extern char D_00839D38[];
extern char D_00839D40[];
extern char D_00839D48[];
extern char D_00839D58[];
extern char D_00839D60[];
extern char D_00839D68[];
extern char D_00839D70[];
extern char gHtmlModeTags_13_1[];
extern char gHtmlModeTags_13_2[];
extern char gHtmlModeTags_13_3[];
extern char D_00839D98[];
extern char gHtmlModeTags_4_4[];
extern char gHtmlModeTags_5_1[];
extern char gHtmlModeTags_5_2[];
extern char gHtmlModeTags_6_1[];
extern char D_00839DC0[];
extern char gHtmlModeTags_7_1[];
extern char D_00839DD0[];
extern char gHtmlModeTags_7_5[];
extern char gHtmlModeTags_7_6[];
extern char D_00839DF0[];
extern char gHtmlModeTags_9_2[];
extern char gHtmlModeTags_12_5[];
extern u8 gHtmlHeadingSizes[16];
extern u8 gFullCharWidths[2][8];
extern u8 gHalfCharWidths[2][8];
extern HtmlTag gHtmlModeTags_0[12];
extern HtmlTag gHtmlModeTags_2[89];
extern HtmlTag gHtmlModeTags_24[5];
extern HtmlTag gHtmlModeTags_23[2];
extern HtmlTag gHtmlModeTags_22[3];
extern HtmlTag gHtmlModeTags_21[3];
extern HtmlTag gHtmlModeTags_20[2];
extern HtmlTag gHtmlModeTags_19[1];
extern HtmlTag gHtmlModeTags_18[1];
extern HtmlTag gHtmlModeTags_14[9];
extern HtmlTag gHtmlModeTags_15[4];
extern HtmlTag gHtmlModeTags_16[10];
extern HtmlTag gHtmlModeTags_17[10];
extern HtmlTag gHtmlModeTags_3[2];
extern HtmlTag gHtmlModeTags_13[4];
extern HtmlTag gHtmlModeTags_4[5];
extern HtmlTag gHtmlModeTags_5[3];
extern HtmlTag gHtmlModeTags_6[3];
extern HtmlTag gHtmlModeTags_7[11];
extern HtmlTag gHtmlModeTags_8[2];
extern HtmlTag gHtmlModeTags_9[3];
extern HtmlTag gHtmlModeTags_10[3];
extern HtmlTag gHtmlModeTags_11[3];
extern HtmlTag gHtmlModeTags_12[6];
extern HtmlTagSet gHtmlModeTags[25];

#pragma rodata on
extern char D_00839908[8];
extern char gHtmlModeTags_0_1[8];
extern char gHtmlModeTags_0_2[8];
extern char gHtmlModeTags_0_3[8];
extern char gHtmlModeTags_0_4[8];
extern char gHtmlModeTags_0_5[8];
extern char gHtmlModeTags_0_6[8];
extern char gHtmlModeTags_0_7[8];
extern char gHtmlModeTags_0_8[8];
extern char gHtmlModeTags_0_9[8];
extern char gHtmlModeTags_0_10[8];
extern char gHtmlModeTags_0_11[8];
extern char gHtmlModeTags_2_1[8];
extern char gHtmlModeTags_2_2[8];
extern char gHtmlModeTags_2_3[8];
extern char gHtmlModeTags_2_4[8];
extern char gHtmlModeTags_2_5[8];
extern char gHtmlModeTags_2_6[8];
extern char gHtmlModeTags_2_7[8];
extern char gHtmlModeTags_2_8[8];
extern char gHtmlModeTags_2_9[8];
extern char gHtmlModeTags_2_10[8];
extern char gHtmlModeTags_2_11[8];
extern char gHtmlModeTags_2_12[16];
extern char gHtmlModeTags_2_13[8];
extern char gHtmlModeTags_2_14[8];
extern char gHtmlModeTags_2_15[8];
extern char gHtmlModeTags_2_16[8];
extern char gHtmlModeTags_2_17[8];
extern char gHtmlModeTags_2_18[8];
extern char gHtmlModeTags_2_19[16];
extern char gHtmlModeTags_2_20[16];
extern char gHtmlModeTags_2_21[8];
extern char gHtmlModeTags_2_22[8];
extern char gHtmlModeTags_2_23[8];
extern char gHtmlModeTags_2_24[8];
extern char gHtmlModeTags_2_25[8];
extern char gHtmlModeTags_2_26[8];
extern char gHtmlModeTags_2_27[8];
extern char gHtmlModeTags_2_28[8];
extern char gHtmlModeTags_2_29[8];
extern char gHtmlModeTags_2_30[8];
extern char gHtmlModeTags_2_31[8];
extern char gHtmlModeTags_2_32[8];
extern char gHtmlModeTags_2_33[8];
extern char gHtmlModeTags_2_34[8];
extern char gHtmlModeTags_2_35[8];
extern char gHtmlModeTags_2_36[8];
extern char gHtmlModeTags_2_37[16];
extern char gHtmlModeTags_2_38[16];
extern char gHtmlModeTags_2_39[16];
extern char gHtmlModeTags_2_40[16];
extern char gHtmlModeTags_2_41[16];
extern char gHtmlModeTags_2_42[16];
extern char gHtmlModeTags_2_43[8];
extern char gHtmlModeTags_2_44[12];
extern char gHtmlModeTags_2_45[12];
extern char gHtmlModeTags_2_46[8];
extern char gHtmlModeTags_2_47[8];
extern char gHtmlModeTags_2_48[8];
extern char gHtmlModeTags_2_49[8];
extern char gHtmlModeTags_2_50[12];
extern char gHtmlModeTags_2_51[12];
extern char gHtmlModeTags_2_52[8];
extern char gHtmlModeTags_2_53[8];
extern char gHtmlModeTags_2_54[8];
extern char gHtmlModeTags_2_55[8];
extern char gHtmlModeTags_2_56[8];
extern char gHtmlModeTags_2_57[8];
extern char gHtmlModeTags_2_58[8];
extern char gHtmlModeTags_2_59[8];
extern char gHtmlModeTags_2_60[8];
extern char gHtmlModeTags_2_61[8];
extern char gHtmlModeTags_2_62[8];
extern char gHtmlModeTags_2_63[8];
extern char gHtmlModeTags_2_64[8];
extern char gHtmlModeTags_2_65[8];
extern char gHtmlModeTags_2_66[8];
extern char gHtmlModeTags_2_67[8];
extern char gHtmlModeTags_2_68[8];
extern char gHtmlModeTags_2_69[8];
extern char gHtmlModeTags_2_70[8];
extern char gHtmlModeTags_2_71[8];
extern char gHtmlModeTags_2_72[8];
extern char gHtmlModeTags_2_73[8];
extern char gHtmlModeTags_2_74[8];
extern char gHtmlModeTags_2_75[16];
extern char gHtmlModeTags_2_76[8];
extern char gHtmlModeTags_2_308[8];
extern char gHtmlModeTags_2_78[8];
extern char gHtmlModeTags_2_79[8];
extern char gHtmlModeTags_2_80[8];
extern char gHtmlModeTags_2_81[12];
extern char gHtmlModeTags_2_82[8];
extern char gHtmlModeTags_2_83[8];
extern char gHtmlModeTags_2_84[8];
extern char gHtmlModeTags_2_85[8];
extern char gHtmlModeTags_2_86[8];
extern char gHtmlModeTags_2_87[8];
extern char gHtmlModeTags_2_88[8];
extern char gHtmlTagClose[8];
extern char gHtmlModeTags_24_1[8];
extern char gHtmlModeTags_24_2[8];
extern char D_00839CB8[8];
extern char D_00839CC0[8];
extern char D_00839CC8[8];
extern char gHtmlModeTags_22_2[16];
extern char gHtmlModeTags_21_2[16];
extern char D_00839CF0[8];
extern char gHtmlModeTags_14_1[12];
extern char gHtmlModeTags_14_2[8];
extern char gHtmlModeTags_14_3[16];
extern char gHtmlModeTags_14_4[16];
extern char D_00839D30[8];
extern char D_00839D38[8];
extern char D_00839D40[8];
extern char D_00839D48[12];
extern char D_00839D58[8];
extern char D_00839D60[8];
extern char D_00839D68[8];
extern char D_00839D70[8];
extern char gHtmlModeTags_13_1[12];
extern char gHtmlModeTags_13_2[8];
extern char gHtmlModeTags_13_3[8];
extern char D_00839D98[8];
extern char gHtmlModeTags_4_4[8];
extern char gHtmlModeTags_5_1[8];
extern char gHtmlModeTags_5_2[8];
extern char gHtmlModeTags_6_1[8];
extern char D_00839DC0[8];
extern char gHtmlModeTags_7_1[8];
extern char D_00839DD0[8];
extern char gHtmlModeTags_7_5[12];
extern char gHtmlModeTags_7_6[8];
extern char D_00839DF0[8];
extern char gHtmlModeTags_9_2[12];
extern char gHtmlModeTags_12_5[8];
#pragma rodata off

extern u8 *D_0023C08C;
extern char D_005F4150[], D_005F4158[], D_005F4160[];
/* Reads a <GAME-STYLE> list, "KEYWORD=ON" ... (enum GameStyleKeyword):
 * what the page lets the player do (HtmlState.pageStyle, a PAGE_STYLE_*
 * bit per keyword), the page's exit number (EXIT=..:n), the back link
 * (BACK=ON:url, or BACK=ON;url;url... chosen by the exit number), the
 * scroll and front label settings. */
void Html_GameStyle(void)
{
    char buf[272];
    u8 kind;
    u8 *eq;
    u8 turnOn;
    u8 *url;
    s32 i;
    u8 ch;

    gHtml->cur += 12;   /* past "<GAME-STYLE>" */
    for (;;) {
        memset(buf, 0, sizeof(buf));
        if (Html_ReadQuotedText(buf, sizeof(buf)) != 0) {
            return;
        }
        kind = Html_LookupKeyword(buf, gGameStyleKeywords, sizeof(gGameStyleKeywords));
        eq = strstr(buf, D_005F4150);
        if (eq == NULL) {
            continue;
        }
        turnOn = 0;
        eq[1] = gToUpper[eq[1]];
        eq[2] = gToUpper[eq[2]];
        if (strncmp(eq + 1, D_005F4158, strlen(D_005F4158)) == 0) {
            turnOn = 1;
        }
        switch (kind) {
        case GAME_STYLE_MOUSE:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_POINTER) | turnOn;
            break;
        case GAME_STYLE_SCROLL:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_VSCROLL) | (turnOn << 1);
            gHtml->scroll = 0;
            if (turnOn == 1 && eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    gHtml->scroll = ch - '0';
                }
            } else if (turnOn == 0 && eq[4] == ':') {
                ch = eq[5];
                if (ch >= '0' && ch <= '9') {
                    gHtml->scroll = ch - '0';
                }
            }
            break;
        case GAME_STYLE_TITLE:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_STATUS_BAR) | (turnOn << 2);
            break;
        case GAME_STYLE_BACK:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_BACK) | (turnOn << 3);
            memset(gHtml->backUrl, 0, sizeof(gHtml->backUrl));
            if (turnOn != 0) {
                if (eq[3] == ':') {
                    memcpy(gHtml->backUrl, eq + 4, 255);
                } else if (eq[3] == ';') {
                    url = eq + 4;
                    for (i = 0; i < (*((u8 *)D_0023C08C + 0x4F8B9)); i++) {
                        eq = strstr(url, D_005F4160);
                        if (eq == NULL) {
                            return;
                        }
                        url = eq + 1;
                    }
                    for (i = 0; i < 255; i++) {
                        ch = url[i];
                        if (ch == ';' || ch == 0) {
                            break;
                        }
                        gHtml->backUrl[i] = ch;
                    }
                }
            } else if (eq[4] == ':') {
                memcpy(gHtml->backUrl, eq + 5, 255);
            }
            break;
        case GAME_STYLE_FORWARD:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_FORWARD) | (turnOn << 4);
            break;
        case GAME_STYLE_CANCEL:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_CANCEL) | (turnOn << 5);
            break;
        case GAME_STYLE_RELOAD:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_RELOAD) | (turnOn << 6);
            break;
        case GAME_STYLE_LINK_U:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_UNDERLINE_LINKS) | (turnOn << 7);
            break;
        case GAME_STYLE_X_SHOW:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_MSG_ICON) | (turnOn << 8);
            break;
        case GAME_STYLE_CHOICE_MV:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_NO_MSG_ICON) | (turnOn << 9);
            break;
        case GAME_STYLE_EXIT:
            (*((u8 *)D_0023C08C + 0x4F8B9)) = 0;
            if (eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    (*((u8 *)D_0023C08C + 0x4F8B9)) = ch - '0';
                }
            }
            break;
        case GAME_STYLE_FRONT_LABEL:
            gHtml->frontLabel = 0;
            if (eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    gHtml->frontLabel = ch - '0';
                }
            }
            break;
        }
    }
}

/* Html_ParseTag: at a '<' or '&' (or inside a tag), looks the upper-cased
 * text up in the tag set: moves *cur past the tag's name, sets the mode
 * (or the comment flag) and calls the tag's handler. 0 when a tag was
 * handled (or an unknown tag skipped), 1 when the text is not a tag, -1
 * on an error. */
s32 Html_ParseTag(u8 **cur, HtmlTagSet *set, u8 *text)
{
    u8 name[16];
    HtmlTag *tag;
    s32 i;
    s32 k;
    u8 *end;

    switch (gHtml->parseState) {
    case 0:
        if (**cur != '<' && **cur != '&') {
            break;
        }
        gHtml->parseState = 1;
    case 1:
        tag = set->tags;
        for (k = 0; k < 13 && (*cur)[k] != 0; k++) {
            name[k] = gToUpper[(*cur)[k]];
        }
        for (i = 0; i < set->count; i++, tag++) {
            if (strncmp(name, tag->name, tag->size - 1) == 0) {
                gHtml->tagCount++;
                if (tag->next != 0) {
                    gHtml->mode = tag->next;
                } else {
                    gHtml->inComment = 1;
                }
                *cur += tag->size - 1;
                if (tag->handler(cur, text) < 0) {
                    return -1;
                }
                {
                    HtmlState *html = gHtml;
                    s32 nextMode = html->mode;

                    if (nextMode == 2 || nextMode == 18) { /* the body, and mode 18 */
                        html->parseState = 0;
                    } else {
                        html->parseState = 2;
                    }
                }
                return 0;
            }
        }
        gHtml->parseState = 0;
        if (i == set->count && **cur != '&') {
            end = strstr(*cur, ">");
            if (end != NULL) {
                *cur = end + 1;
                return 0;
            }
            *cur += strlen((char *)*cur);
        }
        break;
    default:
        tag = set->tags;
        for (k = 0; k < 13 && (*cur)[k] != 0; k++) {
            name[k] = gToUpper[(*cur)[k]];
        }
        for (i = 0; i < set->count; i++, tag++) {
            if (strncmp(name, tag->name, tag->size - 1) == 0) {
                if (tag->next != 0) {
                    gHtml->mode = tag->next;
                } else {
                    gHtml->inComment = 1;
                }
                *cur += tag->size - 1;
                if (tag->handler(cur, text) < 0) {
                    return -1;
                }
                if (gHtml->mode == 2) {
                    gHtml->parseState = 0;
                }
                return 0;
            }
        }
        break;
    }
    return 1;
}

extern char D_005F41D0[];
extern char D_005F41E0[];
extern char D_005F41F8[];
extern char D_005F4200[];
extern char D_005F4210[];
/* Reads a comment of the page. <!--MMBB-FLAG-PASS-n-->: with 2 (and
 * gMmbbPass2Shown clear, as it always is) the page skips to
 * <!--/MMBB-FLAG-PASS-->. On the second measuring pass (measure 1), a
 * <GAME-STYLE> before the comment's end; on the drawing pass, the page
 * keyword at the comment's start (PAGE_KW_*: the page's kind in pageKind,
 * an access key in accessKey, the <CSV> kind in csvKind) and, with a
 * <CSV> kind, a <CSV> block before the comment's end. */
void Html_Comment(void)
{
    char id[16];
    s32 skip = 0;
    u8 *pos;
    u8 keyword;
    s32 ch;

    pos = gHtml->cur;
    if (*pos == 'M' && strncmp(pos, D_005F41D0, 14) == 0) {
        gHtml->cur += 14;   /* past D_005F41D0 */
        pos = gHtml->cur;
        switch (pos[1]) {
        case '1':
            skip = 0;
            break;
        case '2':
            skip = 1;
            break;
        case '3':
            skip = 1;
            break;
        }
        if (skip) {
            pos = strstr(pos, D_005F41E0);
            if (pos != NULL) {
                gHtml->cur = pos + 19;  /* at the D_005F41F8 that ends the comment */
            }
        }
    } else if (gHtml->measure == HTML_PASS_LAYOUT) {
        while ((ch = *(pos = gHtml->cur)) != 0) {
            if (ch == '-') {
                if (strncmp(pos, D_005F41F8, 3) == 0) {
                    return;
                }
            } else if (ch == '<') {
                if (strncmp(pos, D_005F4200, 12) == 0) {
                    Html_GameStyle();
                }
                break;
            }
            gHtml->cur++;
        }
    } else if (gHtml->measure == HTML_PASS_DRAW) {
        keyword = Html_PageKeyword(gHtml->cur, gPageCommentKeywords, 0x150);
        switch (keyword) {
        case PAGE_KW_TOP_SIGNUP:
        case 2:
        case PAGE_KW_COMP_SIGNUP:
            gHtml->pageButton = 1;
        case PAGE_KW_INP_SIGNUP:
        case 5:
        case PAGE_KW_INP_PWCHANGE:
        case PAGE_KW_CMP_PWCHANGE:
        case PAGE_KW_CRS_TOP:
        case PAGE_KW_COMP_LOGIN:
        case PAGE_KW_KEICAN_MMBB:
        case PAGE_KW_CANCAN_MMBB:
            gHtml->pageKind = keyword;
            break;
        case 8:     /* the access keys */
        case 10:
        case 11:
        case 40:
        case 44:
        case 45:
        case 46:
        case 47:
            gHtml->accessKey = keyword;
            break;
        case PAGE_KW_LOGIN_ID:
            if (gHtml->pageKind == PAGE_KW_COMP_SIGNUP) {
                gHtml->accessKey = keyword;
                strncpy(id, (char *)gHtml->cur + gPageCommentKeywords[8].size + 2, 10);
                id[10] = 0;
                Form_SetLoginId((u8 *) id);
            }
            break;
        case PAGE_KW_PAGE_BUTTON:
            gHtml->pageButton = 1;
            break;
        case PAGE_KW_CSV_SESSION:
        case PAGE_KW_CSV_ACCOUNT:
        case PAGE_KW_CSV_SERVERS:
        case PAGE_KW_CSV_RESULT:
            gHtml->csvKind = keyword - (PAGE_KW_CSV_SESSION - CSV_KIND_SESSION);
            break;
        case PAGE_KW_CRS_MENU:
            gHtml->csvKind = CSV_KIND_MENU;
            gHtml->pageKind = keyword;
            break;
        case 20:  /* 20-32: nothing */
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
            break;
        case PAGE_KW_CSV_PORTAL:
            gHtml->csvKind = CSV_KIND_PORTAL;
            gHtml->pageKind = keyword;
            break;
        case PAGE_KW_CSV_ADD_USER:
            if (gHtml->csvKind == CSV_KIND_SESSION) {
                gHtml->csvKind = CSV_KIND_ACCOUNT;
            }
            break;
        case PAGE_KW_CSV_ARM:
            gHtml->csvArmed = 1;
            break;
        case PAGE_KW_NONE:
            if (gHtml->csvKind == CSV_KIND_NONE) {
                break;
            }
            while ((ch = *(pos = gHtml->cur)) != 0) {
                if (ch == '-') {
                    if (strncmp(pos, D_005F41F8, 3) == 0) {
                        return;
                    }
                } else if (ch == '<') {
                    if (strncmp(pos, D_005F4210, 5) == 0) {
                        Html_Csv(gHtml->csvKind);
                    }
                    break;
                }
                gHtml->cur++;
            }
            break;
        }
    }
}
