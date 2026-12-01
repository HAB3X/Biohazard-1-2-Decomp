/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_image_tags.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Html_ClearImgAttrs Init_Image
#define Html_TagImg tagAct_105
#define Layout_Flush tagoutprintf3

#include "mh2/common.h"
#include "mh2/html.h"

void *memset(void *dst, s32 c, u32 n);
s32 strcmp(const char *a, const char *b);

extern char gHtmlShapeRect[];


/* "RECT" */

/* <IMG>: laid out at once */
// src: MH2 0x00745830
// src: MH1 0x005FE5A0
s32 Html_TagImg(u8 **cur, u8 *text) {
    Layout_Flush(text);
    Html_ClearImgAttrs();
    Layout_Image();
    return 0;
}

s32 Html_TagImgAttrs(u8 **cur, u8 *text);

s32 Html_AttrImgSrc(u8 **cur, u8 *text);

s32 Html_AttrImgWidth(u8 **cur, u8 *text);

s32 Html_AttrImgHeight(u8 **cur, u8 *text);

s32 Html_AttrImgAlt(u8 **cur, u8 *text);

s32 Html_AttrImgUsemap(u8 **cur, u8 *text);

s32 Html_TagImgEnd(u8 **cur, u8 *text);

s32 Html_AttrMapName(u8 **cur, u8 *text);

s32 Html_TagEndMap(u8 **cur, u8 *text);

s32 Html_TagArea(u8 **cur, u8 *text);

s32 Html_AttrAreaShape(u8 **cur, u8 *text);

s32 Html_AttrAreaCoords(u8 **cur, u8 *text);

s32 Html_AttrAreaHref(u8 **cur, u8 *text);

s32 Html_AttrAreaAlt(u8 **cur, u8 *text);

s32 Html_TagAreaEnd(u8 **cur, u8 *text);
