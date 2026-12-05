/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_parse.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Html_ResetLoadStep parsetag_ready
#define Layout_FlushBreak tagoutprintf4
#define Layout_TextFull tagoutprintf2
#define gHtml D_0023C0A8
#define gHtmlParseStep D_0023C0AC

#define Html_Parse func_0057E370
#define Html_Reset parsetag_init
#define Draw_PageButton stockSpButton
#define Page_ExtendU16 stockDrawEndpoint
#define Page_SetKind func_00570F10
#define gHtmlLabelInit D_0023B600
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

s32 Html_ReadQuotedText(char *dst, s32 max);

s32 Html_ReadQuotedRaw(char *dst, s32 max);

u8 Html_PageKeyword(u8 *text, HtmlKeyword *tbl, u32 size);

void Html_GameStyle(void);

void Lbs_ParseRow(u8 idx, u8 *field);

void Mem_Swap(void *first, void *second, s32 n);

void Lbs_Sort(void);

#define CSV_ITEM_LEN 256

void Html_Csv(u8 kind);

s32 Html_ParseTag(u8 **cur, HtmlTagSet *set, u8 *text);

void Html_Comment(void);

void Html_Reset(s8 measure);


/* Runs the parser from cur until the page's end (returns 0) or until
 * maxTags tags were handled (1); -1 on an error. Text between tags (in
 * <PRE> with its tabs and newlines) collects in text[], which is laid out
 * when it nears its 128 bytes. */
extern char D_005F41F8[];
// src: MH2 0x00744490
s32 Html_ParseSome(u16 maxTags) {
    HtmlTagSet *set;
    s32 kind;
    s32 result;
    u8 ch;

    gHtml->tagCount = 0;
    while (*gHtml->cur != 0) {
        if (gHtml->inComment) {
            Html_Comment();
            gHtml->commentEnd = (char *)strstr(gHtml->cur, D_005F41F8 /* "-->" */);
            if (gHtml->commentEnd != NULL) {
                gHtml->inComment = 0;
                gHtml->cur = (u8 *)gHtml->commentEnd + 3;
            } else {
                gHtml->cur += strlen((char *)gHtml->cur);
            }
        } else {
            set = &gHtmlModeTags[gHtml->mode];
            kind = set->collectText;
            result = Html_ParseTag(&gHtml->cur, set, gHtml->text);
            if (result != 0) {
                if (result < 0) {
                    Html_CloseTables(&gHtml->cur, gHtml->text);
                    return -1;
                }
                if (kind == 1) {
                    ch = *gHtml->cur;
                    if (ch != '\r') {
                        if (gHtml->pre) {
                            if (ch == '\n') {
                                Layout_FlushBreak(gHtml->text);
                            } else if (ch == '\t') {
                                /* a tab: four HTML_CHAR_NBSP spaces, if text[] has room */
                                if (gHtml->textLen > HTML_TEXT_FULL - 3) {
                                    Layout_TextFull(gHtml->text);
                                }
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen] = 0;
                            } else {
                                if (gHtml->textLen > HTML_TEXT_FULL) {
                                    Layout_TextFull(gHtml->text);
                                }
                                gHtml->text[gHtml->textLen++] = *gHtml->cur;
                                gHtml->text[gHtml->textLen] = 0;
                            }
                        } else if (ch != '\n') {
                            if (gHtml->textLen > HTML_TEXT_FULL) {
                                Layout_TextFull(gHtml->text);
                            }
                            gHtml->text[gHtml->textLen++] = *gHtml->cur;
                            gHtml->text[gHtml->textLen] = 0;
                        }
                    }
                }
                gHtml->cur++;
            }
        }
        if (gHtml->tagCount >= maxTags) {
            return 1;
        }
    }
    Html_CloseTables(&gHtml->cur, gHtml->text);
    return 0;
}


/* Sends Html_Parse back to its first step for the next page. */
// src: MH2 0x00744D70
void Html_ResetLoadStep(void) {
    gHtmlParseStep = 0;
}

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
extern HtmlKeyword gGameStyleKeywords[12];
extern HtmlKeyword gPageCommentKeywords[43];
extern HtmlLabel gHtmlLabelInit;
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
/* Lays out and draws the page in steps (gHtmlParseStep: 0 start, 1 the
 * measuring pass, 2 the second pass, 3 the page's frame, 4 the drawing
 * pass), at most maxTags tags per call. Returns 0 while measuring, 1
 * while drawing, 2 when done (or with no page). At the end of the drawing
 * pass it draws the page button, gives the page's kind (Page_SetKind) and
 * sorts the lobby servers the page listed. */
s32 Html_Parse(u8 *page, u16 maxTags, u8 inFrame)
{
    HtmlLabel label;
    u16 extra;
    u16 labelWidth;

    if (page == NULL) {
        return 2;
    }
    switch (gHtmlParseStep) {
    case 0:
        gHtml = (HtmlState *)((u8 *)D_0023C08C + 0x1A000);
        memset(gHtml, 0, sizeof(HtmlState));
        gHtml->pageWidth = PAGE_VIEW_W;   /* the narrowest page */
        gHtml->width = PAGE_VIEW_W;
        gHtml->cur = page;
        Html_Reset(HTML_PASS_MEASURE);
        gHtml->inFrame = inFrame;
        gHtml->pageStyle = HTML_PAGE_STYLE_DEFAULT;
        gHtmlParseStep = 1;
    case 1:
        if (Html_ParseSome(maxTags) > 0) {
            return 0;
        }
        if (gHtml->pageWidth < PAGE_VIEW_W) {
            gHtml->pageWidth = PAGE_VIEW_W;
        }
        memset(gHtml->lines, 0, sizeof(gHtml->lines));
        gHtml->bottom = 380;      /* 380: the page's least height */
        gHtml->width = gHtml->pageWidth;
        gHtmlParseStep = 2;
        gHtml->cur = page;
        Html_Reset(HTML_PASS_LAYOUT);
    case 2:
        if (Html_ParseSome(maxTags) > 0) {
            return 0;
        }
        gHtmlParseStep = 3;
        gHtml->cur = page;
        Html_Reset(HTML_PASS_DRAW);
        return 1;
    case 3:
        if (gHtml->inFrame == 0) {
            Html_NewPage();
            Page_SetStyle(gHtml->pageStyle, (char *)gHtml->backUrl, gHtml->frontLabel, gHtml->scroll);
        }
        gHtmlParseStep = 4;
    case 4:
        label = gHtmlLabelInit;
        extra = 0;
        if (Html_ParseSome(maxTags) > 0) {
            return 1;
        }
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->pageButton != 0 && gHtml->inFrame == 0) {
            labelWidth = strlen(label.s) * 8 + 8;
            Draw_PageButton(16, gHtml->bottom, labelWidth + 16, gHtml->bottom + 20, (u8 *)label.s);
            extra = 40;
        }
        if (gHtml->inFrame == 0) {
            Page_ExtendU16(gHtml->width, gHtml->bottom + extra);
        }
        if (gHtml->measure == HTML_PASS_DRAW) {
            switch (gHtml->pageKind) {
            case PAGE_KW_CRS_TOP:
                Page_SetKind(PAGE_KIND_TOP);
                break;
            case PAGE_KW_CRS_MENU:
                Page_SetKind(PAGE_KIND_MENU);
                break;
            case PAGE_KW_INP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_FORM);
                break;
            case PAGE_KW_COMP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_DONE);
                break;
            case PAGE_KW_INP_PWCHANGE:
                Page_SetKind(PAGE_KIND_PASSWORD_FORM);
                break;
            case PAGE_KW_CMP_PWCHANGE:
                Page_SetKind(PAGE_KIND_PASSWORD_DONE);
                break;
            case PAGE_KW_TOP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_TOP);
                break;
            case PAGE_KW_COMP_LOGIN:
                Page_SetKind(PAGE_KIND_LOGIN_DONE);
                break;
            case PAGE_KW_KEICAN_MMBB:
                Page_SetKind(PAGE_KIND_MMBB_KEICAN);
                break;
            case PAGE_KW_CANCAN_MMBB:
                Page_SetKind(PAGE_KIND_MMBB_CANCAN);
                break;
            }
        }
        break;
    }
    return 2;
}
