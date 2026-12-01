/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_link_font_select_tags.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Html_ClearFontAttrs font_data_clear
#define Html_TagEndFont tagAct_033
#define Html_TagFontAttrs tagAct_032
#define Layout_Flush tagoutprintf3

#include "mh2/common.h"
#include "mh2/html.h"

void *memset(void *dst, s32 c, u32 n);
char *strcpy(char *dst, const char *src);
s32 strlen(const u8 *s);

extern char gHtmlFontSizeDefault[];

void Html_CloseOption(u8 *text);

s32 Html_TagOption(u8 **cur, u8 *text);

s32 Html_TagOptionAttrs(u8 **cur, u8 *text);

s32 Html_AttrOptionValue(u8 **cur, u8 *text);

s32 Html_AttrOptionSelected(u8 **cur, u8 *text);

s32 Html_TagEndOption(u8 **cur, u8 *text);

s32 Html_TagA(u8 **cur, u8 *text);

s32 Html_AttrAHref(u8 **cur, u8 *text);

s32 Html_AttrAName(u8 **cur, u8 *text);

s32 Html_TagAEnd(u8 **cur, u8 *text);

s32 Html_TagEndA(u8 **cur, u8 *text);

s32 Html_TagHr(u8 **cur, u8 *text);

s32 Html_TagHrAttrs(u8 **cur, u8 *text);

s32 Html_TagHrEnd(u8 **cur, u8 *text);

s32 Html_AttrHrSize(u8 **cur, u8 *text);

s32 Html_AttrHrWidth(u8 **cur, u8 *text);

s32 Html_TagFont(u8 **cur, u8 *text);


/* <FONT ...> */
// src: MH2 0x007468A0
// src: MH1 0x005FF550
s32 Html_TagFontAttrs(u8 **cur, u8 *text) {
    Html_ClearFontAttrs();
    Layout_Flush(text);
    return 0;
}

s32 Html_AttrFontColor(u8 **cur, u8 *text);

s32 Html_AttrFontSize(u8 **cur, u8 *text);

s32 Html_TagFontEnd(u8 **cur, u8 *text);


/* </FONT>, </SMALL>, </BIG> */
// src: MH2 0x00746950
// src: MH1-SYM lobby 0x005FF600
s32 Html_TagEndFont(u8 **cur, u8 *text) {
    Layout_Flush(text);
    Html_PopFont();
    return 0;
}

s32 Html_TagSelect(u8 **cur, u8 *text);

s32 Html_TagSelectAttrs(u8 **cur, u8 *text);

s32 Html_AttrSelectName(u8 **cur, u8 *text);

s32 Html_TagSelectEnd(u8 **cur, u8 *text);

s32 Html_TagEndSelect(u8 **cur, u8 *text);

