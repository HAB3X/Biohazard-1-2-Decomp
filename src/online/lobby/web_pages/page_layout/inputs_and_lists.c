/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > page layout > inputs_and_lists.c */
/* NETWK.BIN: lays out a web page's form inputs (text boxes, buttons, check boxes) and drop-down lists. The online lobby
   shows pages from Capcom's server (sign-up forms, news) with a small web browser; it goes over a page three times
   (measure, lay out, draw), and a control is drawn only on the draw pass. Places and sizes are screen dots; the page's
   letters are 8 dots wide. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_text.c. The names are
   that project's; a #define gives the one the game's symbol lists use.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define Layout_PenNewLine pos_cr
#define Layout_WrapBefore wrap_before_item
#define Draw_TextInput stockTextField
#define Draw_PasswordInput stockPassField
#define Draw_Submit stockSendButton
#define Draw_Reset stockResetButton
#define Draw_Radio stockRadioButton
#define Draw_Checkbox stockCheckBox
#define Draw_Hidden stockHiddenField
#define Layout_SelectEnd Disp_End_PullDown
#define Layout_Wrap wrap_to_next_line
#define Layout_CenterOffset get_center_data

#include "capcom/html.h"
#include "html_math.h"
#include "capcom/browser.h"
#include "sce.h"

void Layout_WrapBefore(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr);

/* Code note (match:): the original used other compiler settings for these functions (the pragma lines). */

#pragma push
#pragma optimization_level 4
/* Moves the page's pen (where the next thing goes) to the start of the next line, below the line just ended. The layout
   runs it at a line break.
   Name: from Monster Hunter 2's decomp; the symbol lists call it pos_cr, from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074A520
// src: MH1 0x00602E40
void Layout_PenNewLine(HtmlPen *pen, HtmlLine **linePtr) {
    pen->x = 0;
    pen->y += (*linePtr)->h;
    pen->runX = pen->x;
    pen->runY = pen->y;
    pen->lineUsed = 0;
}

/* Answers the field mark (1 to 4, or 17) for the page keyword that the last page comment set (gHtml->accessKey, a
   number from gPageCommentKeywords in parser.c), and clears that keyword. The mark goes with a link, a form box or a
   map area, so the browser knows which box is which: 1 to 3 are the log-in boxes (Draw_TextInput keeps them to 16
   letters). The keywords: 9 INPUT-IDS, 10 INPUT-ID and 44 CHG-IMG-BUTTON-1 give 1; 11 INPUT-PWD and 45
   CHG-IMG-BUTTON-2 give 2; 8 INPUT-PWS and 46 CHG-IMG-BUTTON-3 give 3; 40 INPUT-SFIELD gives 4; 47 CHG-IMG-BUTTON-4
   gives 17; any other 0 (no mark). Runs on the drawing pass for each box, picture link and map area
   (Layout_Input, Layout_DrawImage, Layout_MapArea call it).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
    case 9:                         /* US File 1 and File 2's US and PAL discs give this key no code */
        break;
#else
    case 9:
#endif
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

/* Lays out and draws an <INPUT> of w letters (w dots for an image) at (x, y); the pen moves past it. A text, password,
   submit or reset box is 8 dots a letter plus 8 (2 letters at least) and 20 dots high; a radio button or check box is
   20 dots square; a hidden field only goes to the form. A control that does not fit goes to the next line. Runs when
   the page reader reaches the end of <INPUT ...> (Layout_InputEnd).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Layout_Input(u16 x, u16 y, u16 *runX, u16 *penX, u16 w) {
    HtmlLine *line;
    u16 pw = 0;
    u8 key;

    line = &gHtml->lines[gHtml->lineNo];
    /* On the layout pass, make the line at least as tall as the control. */
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        if (gHtml->input.type != HTML_INPUT_IMAGE) {
            if (line->h < 20) {
                line->h = 20;
            }
        } else if (line->h < gHtml->input.height) {
            line->h = gHtml->input.height;
        }
    }
    /* By the kind of input: its width, a move to the next line if it does not fit, and on the draw pass the control
       itself (with its access key). */
    switch (gHtml->input.type) {
    case HTML_INPUT_TEXT:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_TextInput(x, y + line->h - 20, x + pw, y + line->h, (u8 *)gHtml->input.name,
                           (u8 *)gHtml->input.value, gHtml->input.maxLength, key);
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
            Draw_PasswordInput(x, y + line->h - 20, x + pw, y + line->h, (u8 *)gHtml->input.name,
                               (u8 *)gHtml->input.value, gHtml->input.maxLength, key);
        }
        break;
    case HTML_INPUT_SUBMIT:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Submit(x, y + line->h - 20, x + pw, y + line->h, (u8 *)gHtml->input.value);
        }
        break;
    case HTML_INPUT_RESET:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Reset(x, y + line->h - 20, x + pw, y + line->h, (u8 *)gHtml->input.value);
        }
        break;
    case HTML_INPUT_RADIO:
        pw = 20;
        Layout_WrapBefore(&x, &y, 20, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_Radio(x, y + line->h - 20, gHtml->input.checked, (u8 *)gHtml->input.name,
                          (u8 *)gHtml->input.value, key);
        }
        break;
    case HTML_INPUT_CHECKBOX:
        pw = 20;
        Layout_WrapBefore(&x, &y, 20, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_Checkbox(x, y + line->h - 20, gHtml->input.checked, (u8 *)gHtml->input.name,
                          (u8 *)gHtml->input.value, key);
        }
        break;
    case HTML_INPUT_HIDDEN:
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Hidden((u8 *)gHtml->input.name, (u8 *)gHtml->input.value);
        }
        break;
    case HTML_INPUT_IMAGE:
        pw = w;
        Layout_WrapBefore(&x, &y, w, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_InputImage(x, y + line->h - gHtml->input.height, x + pw, y + line->h, (u8 *)gHtml->input.name,
                          (u8 *)gHtml->input.src, (u8 *)gHtml->input.alt);
        }
        break;
    }
    /* The pen moves past the control. */
    *runX = *penX = *runX + pw;
}

/* The ">" that ends <INPUT ...>: works out the control's width (its SIZE in letters, else 16 for a text box or the
   value's length for a button; the picture's width for an image) and lays it out, in a table cell or on the page. A
   hidden field is handed to the page's form (Draw_Hidden) and then, as in the image case, takes the picture's width.
   Runs when the page reader reaches it.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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
            Draw_Hidden((u8 *)gHtml->input.name, (u8 *)gHtml->input.value);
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

/* Finishes a drop-down list (the box the player opens to pick one choice) when the page reader reaches </SELECT>. The
   closed box is as wide as the longest choice (8 dots a letter) plus 24 dots, and 20 dots high; when it does not fit on
   the rest of the line, it goes to the next line. It is drawn only on the draw pass, and a list inside a table is left
   to Layout_CellSelectEnd.
   Name: from Monster Hunter 2's decomp; the symbol lists call it Disp_End_PullDown, from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Layout_SelectEnd(void) {
    HtmlLine *line;
    u16 x2;
    u16 x;
    u16 off;
    u16 rx;

    /* In a table: the cell's own layout does it. */
    if (gHtml->tableDepth != 0) {
        Layout_CellSelectEnd();
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    rx = gHtml->pen.runX;
    x = gHtml->indent + rx;
    /* Not the line's first thing and too wide for the rest: next line. */
    if (rx != 0 && gHtml->width < x + (gHtml->selectWidth * 8 + 24)) {
        x = Layout_Wrap(&line, x);
    } else {
        x += gHtml->pen.left;
    }
    gHtml->pen.x += gHtml->selectWidth * 8 + 24;
    x2 = gHtml->pen.x + (gHtml->indent + gHtml->pen.left);
    /* Draw the box on the draw pass, centred as the line is. */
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

#pragma pop
