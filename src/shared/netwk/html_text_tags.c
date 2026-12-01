/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_text_tags.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Html_SetCharWidths DispFontSize
#define Layout_Flush tagoutprintf3
#define gHtml D_0023C0A8

#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/browser.h"
#include "mh2/libc.h"

extern u8 gHtmlHeadingSizes[];
extern char gHtmlBlack[];
extern char gHtmlBlue[];


/* "#0000FF": the default link colour */

/* <!--, <HTML ...>, <MAP ...> and ends that do nothing. */
// src: MH2 0x00744E80
s32 Html_TagIgnore(u8 **cur, u8 *text) {
    return 0;
}

s32 Html_TagHtml(u8 **cur, u8 *text);

s32 Html_TagEndHtml(u8 **cur, u8 *text);

s32 Html_TagBr(u8 **cur, u8 *text);

s32 Html_TagDropText(u8 **cur, u8 *text);

s32 Html_TagEndTitle(u8 **cur, u8 *text);

s32 Html_AttrBaseHref(u8 **cur, u8 *text);

s32 Html_TagB(u8 **cur, u8 *text);


/* </B>, </STRONG> */
// src: MH2 0x007450D0
s32 Html_TagEndB(u8 **cur, u8 *text) {
    u16 i;

    Layout_Flush(text);
    if (gHtml->tableDepth != 0) {
        i = gHtml->curCell;
        if (gHtml->cells[i].kind == HTML_CELL_TH) {
            return 0;
        }
        gHtml->cells[i].bold = 0;
    } else {
        gHtml->bold = 0;
    }
    Html_SetCharWidths(0);
    return 0;
}

s32 Html_TagU(u8 **cur, u8 *text);

s32 Html_TagEndU(u8 **cur, u8 *text);

s32 Html_TagS(u8 **cur, u8 *text);

s32 Html_TagEndS(u8 **cur, u8 *text);

s32 Html_TagCenter(u8 **cur, u8 *text);

s32 Html_TagEndCenter(u8 **cur, u8 *text);

s32 Html_TagH(u8 **cur, u8 *text);

s32 Html_TagEndH(u8 **cur, u8 *text);

s32 Html_TagDl(u8 **cur, u8 *text);

s32 Html_TagEndForm(u8 **cur, u8 *text);

s32 Html_TagP(u8 **cur, u8 *text);

s32 Html_TagEndP(u8 **cur, u8 *text);

s32 Html_TagEndDl(u8 **cur, u8 *text);

s32 Html_TagDd(u8 **cur, u8 *text);

s32 Html_TagDt(u8 **cur, u8 *text);

s32 Html_TagFlush(u8 **cur, u8 *text);

