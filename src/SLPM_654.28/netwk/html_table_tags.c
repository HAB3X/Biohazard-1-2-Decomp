/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_table_tags.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Layout_BeforeOpen chack_TableTagClose
#define Layout_OpenCell SetTableData
#define Html_TagTableEnd tagAct_310
#define Html_ClearTableAttrs init_table_data
#define Layout_FlushBlock tagoutprintf6
#define Html_TagTable tagAct_318
#define Html_TagTableAttrs tagAct_050

#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/browser.h"
#include "mh2/libc.h"

s32 Html_ParseColor(char *s);

extern HtmlKeyword gHtmlAlignKeywords[4];
extern HtmlKeyword gHtmlValignKeywords[4];
extern char gHtmlRefresh[];

s32 Html_TagMeta(u8 **cur, u8 *text);

static inline void Html_MaxU16(u16 *dst, s32 value) {
    if (*dst < value) {
        *dst = value;
    }
}

s32 Html_AttrMetaHttpEquiv(u8 **cur, u8 *text);

s32 Html_AttrMetaContent(u8 **cur, u8 *text);

s32 Html_AttrMetaUrl(u8 **cur, u8 *text);

s32 Html_TagMetaEnd(u8 **cur, u8 *text);

s32 Html_TagPre(u8 **cur, u8 *text);

s32 Html_TagEndPre(u8 **cur, u8 *text);

s32 Html_TagDiv(u8 **cur, u8 *text);

s32 Html_AttrDivAlign(u8 **cur, u8 *text);

s32 Html_TagEndDiv(u8 **cur, u8 *text);

s32 Html_TagSmall(u8 **cur, u8 *text);

s32 Html_TagBig(u8 **cur, u8 *text);

s32 Html_EntityLt(u8 **cur, u8 *text);

s32 Html_EntityGt(u8 **cur, u8 *text);

s32 Html_EntityQuot(u8 **cur, u8 *text);

s32 Html_EntityAmp(u8 **cur, u8 *text);

s32 Html_EntityNbsp(u8 **cur, u8 *text);

s32 Html_EntityApos(u8 **cur, u8 *text);


/* <TABLE ...> */
// src: MH2 0x00747480
// src: MH1 0x005FFFC0
s32 Html_TagTableAttrs(u8 **cur, u8 *text) {
    if (Layout_BeforeOpen(cur, text, HTML_CELL_TABLE) < 0) {
        return -1;
    }
    Layout_FlushBlock(text);
    Html_ClearTableAttrs();
    return -(Layout_OpenCell(HTML_CELL_TABLE) < 0);
}


/* <TABLE> */
// src: MH2 0x007474E0
// src: MH1 0x00600020
s32 Html_TagTable(u8 **cur, u8 *text) {
    if (Layout_BeforeOpen(cur, text, HTML_CELL_TABLE) < 0) {
        return -1;
    }
    Layout_FlushBlock(text);
    Html_ClearTableAttrs();
    if (Layout_OpenCell(HTML_CELL_TABLE) < 0) {
        return -1;
    }
    Html_TagTableEnd(cur, text);
    return 0;
}

void Html_TagTableEnd(u8 **cur, u8 *text);

s32 Html_AttrTableBorder(u8 **cur, u8 *text);

s32 Html_AttrTableCellpadding(u8 **cur, u8 *text);

s32 Html_AttrTableCellspacing(u8 **cur, u8 *text);

s32 Html_AttrTableWidth(u8 **cur, u8 *text);

s32 Html_AttrTableHeight(u8 **cur, u8 *text);

s32 Html_AttrTableBgcolor(u8 **cur, u8 *text);

s32 Html_AttrTableBordercolor(u8 **cur, u8 *text);

s32 Html_AttrTableBackground(u8 **cur, u8 *text);

s32 Html_TagEndTable(u8 **cur, u8 *text);

s32 Html_TagTrAttrs(u8 **cur, u8 *text);

s32 Html_TagTr(u8 **cur, u8 *text);

s32 Html_TagTrEnd(u8 **cur, u8 *text);

s32 Html_AttrTrAlign(u8 **cur, u8 *text);

s32 Html_AttrTrValign(u8 **cur, u8 *text);

s32 Html_AttrTrBgcolor(u8 **cur, u8 *text);

s32 Html_TagEndTr(u8 **cur, u8 *text);

s32 Html_TagThAttrs(u8 **cur, u8 *text);

s32 Html_TagTh(u8 **cur, u8 *text);

s32 Html_TagTdAttrs(u8 **cur, u8 *text);

s32 Html_TagTd(u8 **cur, u8 *text);

s32 Html_TagTdEnd(u8 **cur, u8 *text);

s32 Html_AttrTdAlign(u8 **cur, u8 *text);

s32 Html_AttrTdValign(u8 **cur, u8 *text);

s32 Html_AttrTdWidth(u8 **cur, u8 *text);

s32 Html_AttrTdHeight(u8 **cur, u8 *text);

s32 Html_AttrTdRowspan(u8 **cur, u8 *text);

s32 Html_AttrTdColspan(u8 **cur, u8 *text);

s32 Html_AttrTdBgcolor(u8 **cur, u8 *text);

s32 Html_AttrTdNowrap(u8 **cur, u8 *text);

s32 Html_AttrTdBackground(u8 **cur, u8 *text);

s32 Html_TagEndTd(u8 **cur, u8 *text);

extern char D_00839E68[];
extern char gHtmlAlignKeywords_4[];
extern char gHtmlAlignKeywords_3[];
extern char gHtmlValignKeywords_2[];
extern char gHtmlValignKeywords_3[];
extern char gHtmlAlignKeywords_0[];
extern HtmlKeyword gHtmlAlignKeywords[4];
extern HtmlKeyword gHtmlValignKeywords[4];

#pragma rodata on
extern char D_00839E68[8];
extern char gHtmlAlignKeywords_4[8];
extern char gHtmlAlignKeywords_3[8];
extern char gHtmlValignKeywords_2[8];
extern char gHtmlValignKeywords_3[8];
#pragma rodata off
