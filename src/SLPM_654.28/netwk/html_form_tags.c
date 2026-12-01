/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_form_tags.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gHtml D_0023C0A8
#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/browser.h"
#include "mh2/libc.h"

extern HtmlKeyword gInputTypeKeywords[];
extern char gHtmlMethodPost[];

s32 Html_TagForm(u8 **cur, u8 *text);

s32 Html_AttrFormAction(u8 **cur, u8 *text);

s32 Html_AttrFormMethod(u8 **cur, u8 *text);

s32 Html_TagFormEnd(u8 **cur, u8 *text);

s32 Html_TagInput(u8 **cur, u8 *text);

s32 Html_AttrInputType(u8 **cur, u8 *text);

s32 Html_AttrInputName(u8 **cur, u8 *text);

s32 Html_AttrInputValue(u8 **cur, u8 *text);

s32 Html_AttrInputSize(u8 **cur, u8 *text);

s32 Html_AttrInputMaxlength(u8 **cur, u8 *text);


/* <INPUT CHECKED> */
// src: MH2 0x00746280
s32 Html_AttrInputChecked(u8 **cur, u8 *text) {
    gHtml->input.checked = 1;
    return 0;
}


/* <INPUT ...>'s ">" */
// src: MH2 0x007462A0
s32 Html_TagInputEnd(u8 **cur, u8 *text) {
    Layout_InputEnd();
    return 0;
}

s32 Html_AttrInputSrc(u8 **cur, u8 *text);

s32 Html_AttrInputWidth(u8 **cur, u8 *text);

s32 Html_AttrInputHeight(u8 **cur, u8 *text);

s32 Html_AttrInputAlt(u8 **cur, u8 *text);

extern u32 D_00839D98[];
extern char gInputTypeKeywords_1[];
extern char gInputTypeKeywords_2[];
extern char gInputTypeKeywords_3[];
extern char gInputTypeKeywords_4[];
extern char gInputTypeKeywords_5[];
extern char gInputTypeKeywords_6[];
extern char gInputTypeKeywords_7[];
extern char gInputTypeKeywords_8[];
extern HtmlKeyword gInputTypeKeywords[10];

#pragma rodata on
extern char gInputTypeKeywords_1[16];
extern char gInputTypeKeywords_2[8];
extern char gInputTypeKeywords_3[8];
extern char gInputTypeKeywords_4[8];
extern char gInputTypeKeywords_5[12];
extern char gInputTypeKeywords_6[8];
extern char gInputTypeKeywords_7[8];
extern char gInputTypeKeywords_8[8];
extern char gHtmlAlignKeywords_0[8];
#pragma rodata off
