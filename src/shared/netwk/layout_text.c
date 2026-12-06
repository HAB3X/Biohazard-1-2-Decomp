/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_text.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Html_ClearFontAttrs font_data_clear
#define Layout_FlushBlock tagoutprintf6
#define Layout_PenNewLine pos_cr

#define Layout_Input func_00583720
#define Layout_CellInput func_00588490
#define gHtml D_0023C0A8
#define Layout_WrapBefore tag_button_x_over_check
#define Draw_TextInput stockTextField
#define Draw_PasswordInput stockPassField
#define Draw_Submit stockSendButton
#define Draw_Reset stockResetButton
#define Draw_Radio stockRadioButton
#define Draw_Checkbox stockCheckBox
#define Draw_Hidden stockHiddenField
#define Layout_SelectEnd Disp_End_PullDown
#define Layout_Wrap tagprintf_cr2
#define Layout_CenterOffset get_center_data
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

void Layout_InputEnd(void);

void Layout_SelectBegin(void);

void Layout_Option(u8 *text);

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

/* Lays out and draws an <INPUT> of w characters (w pixels for an image) at
 * x, y; the pen moves past it. */
void Layout_Input(u16 x, u16 y, u16 *runX, u16 *penX, u16 w)
{
    HtmlLine *line;
    u16 pw = 0;
    u8 key;

    line = &gHtml->lines[gHtml->lineNo];
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        if (gHtml->input.type != HTML_INPUT_IMAGE) {
            if (line->h < 20) {
                line->h = 20;
            }
        } else if (line->h < gHtml->input.height) {
            line->h = gHtml->input.height;
        }
    }
    switch (gHtml->input.type) {
    case HTML_INPUT_TEXT:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_TextInput(x, y + line->h - 20, x + pw, y + line->h, (u8 *) gHtml->input.name, (u8 *) gHtml->input.value,
                          gHtml->input.maxLength, key);
        }
        break;
    case HTML_INPUT_PASSWORD:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_PasswordInput(x, y + line->h - 20, x + pw, y + line->h, (u8 *) gHtml->input.name, (u8 *) gHtml->input.value,
                          gHtml->input.maxLength, key);
        }
        break;
    case HTML_INPUT_SUBMIT:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Submit(x, y + line->h - 20, x + pw, y + line->h, (u8 *) gHtml->input.value);
        }
        break;
    case HTML_INPUT_RESET:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Reset(x, y + line->h - 20, x + pw, y + line->h, (u8 *) gHtml->input.value);
        }
        break;
    case HTML_INPUT_RADIO:
        pw = 20;
        Layout_WrapBefore(&x, &y, 20, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_Radio(x, y + line->h - 20, gHtml->input.checked, (u8 *) gHtml->input.name,
                          (u8 *) gHtml->input.value, key);
        }
        break;
    case HTML_INPUT_CHECKBOX:
        pw = 20;
        Layout_WrapBefore(&x, &y, 20, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_Checkbox(x, y + line->h - 20, gHtml->input.checked, (u8 *) gHtml->input.name,
                          (u8 *) gHtml->input.value, key);
        }
        break;
    case HTML_INPUT_HIDDEN:
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Hidden((u8 *) gHtml->input.name, (u8 *) gHtml->input.value);
        }
        break;
    case HTML_INPUT_IMAGE:
        pw = w;
        Layout_WrapBefore(&x, &y, w, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_InputImage(x, y + line->h - gHtml->input.height, x + pw, y + line->h, (u8 *) gHtml->input.name,
                          (u8 *) gHtml->input.src, (u8 *) gHtml->input.alt);
        }
        break;
    }
    *runX = *penX = *runX + pw;
}

/* <INPUT ...>'s ">": the control's width (characters, or pixels for an image) and its layout. A hidden field is
   handed to the page's form (Draw_Hidden) and then, as in the image case, takes the picture's width. */
void Layout_InputEnd(void) {
    u16 w = 0;

    switch (gHtml->input.type) {
    case HTML_INPUT_TEXT:
    case HTML_INPUT_PASSWORD:
        if (gHtml->input.size) {
            w = gHtml->input.size;
        } else {
            w = 16;
        }
        break;
    case HTML_INPUT_SUBMIT:
    case HTML_INPUT_RESET:
    case HTML_INPUT_RADIO:
    case HTML_INPUT_CHECKBOX:
        if (gHtml->input.size) {
            w = gHtml->input.size;
        } else {
            w = strlen(gHtml->input.value);
        }
        break;
    case HTML_INPUT_HIDDEN:
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Hidden((u8 *) gHtml->input.name, (u8 *) gHtml->input.value);
        }
        /* falls through */
    case HTML_INPUT_IMAGE:
        w = gHtml->input.width;
        break;
    default:
        return;
    }
    if (gHtml->tableDepth != 0) {
        Layout_CellInput(w);
        return;
    }
    Layout_Input(gHtml->indent + gHtml->pen.runX, gHtml->pen.runY, &gHtml->pen.runX,
                  &gHtml->pen.x, w);
    if (gHtml->measure == HTML_PASS_MEASURE) {
        Html_MaxU16(&gHtml->pageWidth, gHtml->pen.left + gHtml->pen.x);
    }
}

/* </SELECT>: the list's box (8 pixels a character of the longest option,
 * plus 24) is laid out and drawn. */
void Layout_SelectEnd(void)
{
    HtmlLine *line;
    u16 x2;
    u16 x;
    u16 off;
    u16 rx;

    if (gHtml->tableDepth != 0) {
        Layout_CellSelectEnd();
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    rx = gHtml->pen.runX;
    x = gHtml->indent + rx;
    if (rx != 0 && gHtml->width < x + (gHtml->selectWidth * 8 + 24)) {
        x = Layout_Wrap(&line, x);
    } else {
        x += gHtml->pen.left;
    }
    gHtml->pen.x += gHtml->selectWidth * 8 + 24;
    x2 = gHtml->pen.x + (gHtml->indent + gHtml->pen.left);
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        off = Layout_CenterOffset(line);
        Draw_SelectEnd(x + off, gHtml->pen.runY + line->h - 20, x2 + off, gHtml->pen.runY + line->h);
    }
    gHtml->pen.runX = gHtml->pen.x;
    gHtml->pen.lineUsed = 1;
    if (gHtml->measure == HTML_PASS_LAYOUT && line->h < 20) {
        line->h = 20;
    }
}
