/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_text.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Html_ClearFontAttrs font_data_clear
#define Layout_FlushBlock tagoutprintf6
#define Layout_PenNewLine pos_cr

#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/browser.h"

#pragma optimization_level 4

void *memset(void *dst, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
s32 strlen(const char *s);

s32 strcmp(const char *a, const char *b);

s32 Html_ParseColor(char *s);

static inline void Html_MaxU16(u16 *dst, s32 value) {
    if (*dst < value) {
        *dst = value;
    }
}

void Layout_DrawRun(u16 x, u16 y, HtmlLine *line);

u16 Layout_CenterOffset(HtmlLine *line);

void Layout_Anchor(char *name);

void Layout_PlaceRun(HtmlLine *line);

void Layout_NextLine(void);

void Layout_NextLineEntry(HtmlLine **linePtr);

void Layout_Rule(s32 center);


/* Moves the pen to the start of the next line. */
// src: MH2 0x0074A520
// src: MH1 0x00602E40
void Layout_PenNewLine(HtmlPen *pen, HtmlLine **linePtr) {
    pen->x = 0;
    pen->y += (*linePtr)->h;
    pen->runX = pen->x;
    pen->runY = pen->y;
    pen->lineUsed = 0;
}

u16 Layout_Wrap(HtmlLine **linePtr, u16 x);

void Layout_WrapBefore(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr);


/* The key code (1-4 or 17) an access key gives a link, an input or a
 * map area (the key a page comment set, HtmlState.accessKey), which it
 * clears. */
// src: MH2 0x0074A720
// src: MH1 0x00603020
u8 Html_MapKeyCode(u8 *key) {
    u8 keyCode = 0;

    switch (*key) {
    case 8:
        keyCode = 3;
        break;
    case 11:
        keyCode = 2;
        break;
    case 9:
    case 10:
        keyCode = 1;
        break;
    case 40:
        keyCode = 4;
        break;
    case 44:
        keyCode = 1;
        break;
    case 45:
        keyCode = 2;
        break;
    case 46:
        keyCode = 3;
        break;
    case 47:
        keyCode = 17;
        break;
    }
    *key = 0;
    return keyCode;
}

void Layout_Input(u16 x, u16 y, u16 *runX, u16 *penX, u16 w);

void Layout_InputEnd(void);

void Layout_SelectBegin(void);

void Layout_Option(u8 *text);

void Layout_SelectEnd(void);

void Layout_DrawImage(u16 x, u16 y, HtmlLine *line);

#pragma explicit_zero_data on
extern const char gHtmlMapNoSrc[1];
#pragma explicit_zero_data reset

void Layout_MapArea(void);

void Html_ClearImgAttrs(void);

void Layout_Image(void);

void Layout_BreakLine(HtmlLine **linePtr);

void Layout_AddWideChar(u8 **src, HtmlPen *pen);

void Layout_AddNbsp(u8 **src, HtmlPen *pen);

void Layout_AddChar(u8 **src, HtmlPen *pen);

s32 Layout_Text(u8 *text, HtmlLine **linePtr);

void Layout_FlushRun(HtmlLine *line);

void Layout_EndLine(HtmlLine **linePtr);

#pragma optimization_level 3

void Layout_TextFull(u8 *text);
#pragma optimization_level reset

void Layout_Flush(u8 *text);

void Layout_FlushBreak(u8 *text);

void Layout_FlushBlock(u8 *text);

void Html_ClearInputAttrs(void);

void Html_ClearFontAttrs(void);

void Html_PushFont(void);

void Html_PopFont(void);

void Html_ApplyBody(void);

void Html_SetTitle(u8 *text);

