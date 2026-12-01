/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/html_form_tags.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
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
s32 Html_AttrInputSrc(u8 **cur, u8 *text);
s32 Html_AttrInputWidth(u8 **cur, u8 *text);
s32 Html_AttrInputHeight(u8 **cur, u8 *text);
s32 Html_AttrInputAlt(u8 **cur, u8 *text);
#pragma rodata on
#pragma rodata off

s32 func_00580F60(u8 **cur, u8 *text);

/* <INPUT CHECKED> */
// src: MH2 0x00746280
s32 func_00580F60(u8 **cur, u8 *text) {
    gHtml->input.checked = 1;
    return 0;
}
