/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > page layout > text_and_images.c */
/* NETWK.BIN: how the lobby's web pages place text, rules (<HR>, a line across) and pictures (<IMG>) on the page, and
   the stack of fonts (<FONT>, <Hn>, <SMALL> and <BIG> each push a size and colour; their end tags pop it). The page
   reader goes over a page in passes: measuring (HTML_PASS_MEASURE, the widest line), laying out (HTML_PASS_LAYOUT, each
   line's width and height) and drawing (HTML_PASS_DRAW). The pen is where the next letter goes; places are in screen
   dots. A run is the text since the last change of style; a link run (<A HREF>) is drawn as a link you can pick.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_text.c.

   The names are those projects'; a #define gives the one the game's symbol lists use (Monster Hunter 1's symbol table).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define Layout_Anchor Set_AnchorName
#define Layout_CellAlign set_align_data
#define Layout_CenterOffset get_center_data
#define Layout_PlaceRun Disp_Text
#define Html_NoteBottom set_MAX_Y_SIZE
#define Layout_NextLine next_line
#define Layout_Rule DISP_HR_LINE
#define Layout_Wrap wrap_to_next_line
#define Layout_AddChar add_one_byte_char
#define Layout_AddNbsp add_nbsp_char
#define Layout_AddWideChar add_two_byte_char
#define Layout_BreakLine break_text_line
#define Layout_Text tagprintf
#define gCharClass gAttrCharClass
#define Layout_EndLine tagoutprintf_cr
#define Layout_NextLineEntry next_line_at
#define Layout_PenNewLine pos_cr
#define Layout_Flush tagoutprintf3
#define Html_ClearFontAttrs font_data_clear
#define Html_ParseColor get_numeric_parameter5
#define Html_PushFont font_data_set
#define Html_SetCharWidths DispFontSize

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_math.h"
#include "capcom/browser.h"
#include "collection_f2.h"
#include "sce.h"
#include "lobby_web_pages_page_layout_decls.h"

void Layout_NextLine(void);
void Layout_Flush(u8 *text);
s32 Html_ParseColor(char *s);

/* Code note (match:): the original used other compiler settings for these functions (the pragma lines). */
#pragma push
#pragma optimization_level 4
/* Draws the words waiting for the line (gHtml->line, the run of text since the last change of style) at x, y on its
   line, by what they are: plain, struck through or underlined text, or a link (to a place on the page or to an
   address) in the link colour. Text in an <A NAME> is drawn plain. It draws nothing when the run is empty (outside a
   frame). Runs on the drawing pass each time a run of words is ready, on the page or in a table cell (Layout_PlaceRun
   and Layout_CellPlaceRun call it); the player sees the page's words and links. Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00749AA0
void Layout_DrawRun(u16 x, u16 y, HtmlLine *line) {
    u8 bold;

    if (strlen(gHtml->line) != 0 || gHtml->inFrame != 0) {
        /* Bold comes from the table cell when the text is in a table. */
        if (gHtml->tableDepth != 0) {
            HtmlCell *cell = &gHtml->cells[gHtml->curCell];
            bold = cell->bold;
        } else {
            bold = gHtml->bold;
        }
        switch (gHtml->link) {
        case HTML_LINK_NONE:
            /* Plain text: its font colour; struck or underlined when asked. */
            gHtml->anchor[0] = 0;
            if (gHtml->strike != 0) {
                Draw_StruckText(x, y + line->h - gHtml->charW, gHtml->fontColor[gHtml->fontDepth],
                              gHtml->charW, x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line,
                              (u8 *) gHtml->anchor, bold);
            } else if (gHtml->underline != 0) {
                Draw_UnderlinedText(x, y + line->h - gHtml->charW, gHtml->fontColor[gHtml->fontDepth],
                              gHtml->charW, x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line,
                              (u8 *) gHtml->anchor, bold);
            } else {
                Draw_Text(x, y + line->h - gHtml->charW, gHtml->fontColor[gHtml->fontDepth],
                              gHtml->charW, x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, bold);
            }
            break;
        case HTML_LINK_LOCAL:
            /* A link to a place on the page (its anchor), in the link colour. */
            if (gHtml->strike != 0) {
                Draw_StruckText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->anchor, bold);
            } else if (gHtml->underline != 0) {
                Draw_UnderlinedText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->anchor, bold);
            } else {
                Draw_LinkText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->anchor, bold);
            }
            break;
        case HTML_LINK_URL:
            /* A link to an address (href), in the link colour. */
            if (gHtml->strike != 0) {
                Draw_StruckText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->href, bold);
            } else if (gHtml->underline != 0) {
                Draw_UnderlinedText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->href, bold);
            } else {
                Draw_LinkText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->href, bold);
            }
            break;
        case HTML_LINK_NAME:
            /* Inside <A NAME>: plain text. */
            Draw_Text(x, y + line->h - gHtml->charW, gHtml->fontColor[gHtml->fontDepth],
                          gHtml->charW, x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, bold);
            break;
        }
    }
}

/* <A NAME=...>: on the drawing pass, marks the place name at the pen, so a link can jump there. Name: from the game's
   symbols (Monster Hunter 1's symbol table: Set_AnchorName); Layout_Anchor is Monster Hunter 2's decomp's name.
   Called while the lobby's web browser lays out a page.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00749FE0
void Layout_Anchor(char *name) {
    HtmlCell *cell;
    HtmlLine *line;
    u16 x;
    u16 y;

    if (gHtml->measure == HTML_PASS_DRAW) {
        line = &gHtml->lines[gHtml->lineNo];
        /* The pen's place: on the page (centred when the line is), or in the table cell (with the cell's alignment). */
        if (gHtml->tableDepth == 0) {
            x = gHtml->pen.runX + (gHtml->indent + gHtml->pen.left);
            x += Layout_CenterOffset(line);
            y = gHtml->pen.h + gHtml->pen.runY;
        } else {
            cell = &gHtml->cells[gHtml->curCell];
            x = gHtml->cellPen.runX + (cell->indent + gHtml->cellPen.left);
            Layout_CellAlign(cell);
            x += cell->alignX;
            y = cell->valignY;
            y += gHtml->cellPen.h + gHtml->cellPen.runY;
        }
        if (gHtml->inFrame == 0) {
            Draw_Anchor(x, y + line->h - gHtml->charW, (u8 *) name);
        }
    }
}

/* On the drawing pass, draws the current run of text at the pen (centred when the line is). Runs each time a run of
   words outside a table is ready (break_text_line and place_line_text call it). Name: from the game's
   symbols (Monster Hunter 1's symbol table: Disp_Text); Layout_PlaceRun is Monster Hunter 2's decomp's name.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074A180
void Layout_PlaceRun(HtmlLine *line) {
    u16 x;

    if (gHtml->measure == HTML_PASS_DRAW) {
        x = gHtml->pen.runX + (gHtml->indent + gHtml->pen.left);
        x += Layout_CenterOffset(line);
        Layout_DrawRun(x, gHtml->pen.h + gHtml->pen.runY, line);
    }
}

/* <HR>: a rule (a line across) hrSize dots thick and hrWidth wide (the page's width when not given, at least 2),
   centred when center is set, on a line of its own with 10 dots above and below. In a table, Layout_CellRule does it.
   Called while the lobby's web browser lays out a page.
   Name: from the game's symbols (Monster Hunter 1's symbol table: DISP_HR_LINE); Layout_Rule is Monster Hunter 2's
   decomp's name.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074A2C0
void Layout_Rule(s32 center) {
    HtmlLine *line;
    u16 x;
    s32 room;
    u16 *w;
    s32 y;

    if (gHtml->tableDepth != 0) {
        Layout_CellRule(center);
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    x = gHtml->indent + gHtml->pen.runX;
    w = &gHtml->hrWidth;
    if (*w == 0) {
        if (gHtml->measure != HTML_PASS_DRAW) {
            *w = PAGE_VIEW_W;
        } else {
            *w = gHtml->width;
        }
    } else if (*w < 2) {
        *w = 2;
    }
    /* 10 dots down, then (drawing) the rule; then down past it and 10 more. */
    gHtml->pen.runY += 10;
    if (gHtml->measure == HTML_PASS_DRAW) {
        if (center != 0) {
            room = gHtml->width - gHtml->indent;
            if (line->w < room) {
                x += (room - line->w) / 2;
            }
        }
        if (gHtml->inFrame == 0) {
            y = gHtml->pen.h + gHtml->pen.runY;
            Draw_Rule(x, y, x + gHtml->hrWidth, gHtml->hrSize + y);
        }
    }
    gHtml->pen.runY += gHtml->hrSize + 10;
    gHtml->pen.y = gHtml->pen.runY;
    Html_NoteBottom(&gHtml->pen);
    /* Laying out: the line is as wide as the rule and 20 dots higher. */
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        line->w = x + gHtml->hrWidth;
        line->h = gHtml->hrSize + 20;
    }
    gHtml->hrSize = 0;
    Layout_NextLine();
}

/* On the drawing pass, draws an <IMG> at x, y on its line: a plain picture (one with USEMAP also keeps its place for
   its image map's areas), or, in a link, a picture you can pick (Draw_ImageMap), with its access key (a button that
   picks it). Name: from Monster Hunter 2's decomp.
   Called while the lobby's web browser lays out a page; the player sees the picture.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074B220
void Layout_DrawImage(u16 x, u16 y, HtmlLine *line) {
    s32 key;
    s32 b;
    s32 b2;

    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        switch (gHtml->link) {
        case 0:
            Draw_Image(x, y + line->h - gHtml->imgHeight, x + gHtml->imgWidth, y + line->h,
                          (u8 *) gHtml->imgSrc, (u8 *) gHtml->imgAlt);
            if ((u8)gHtml->imgUsemap[0] != 0) {
                memcpy(gHtml->maps[gHtml->mapCount].usemap, gHtml->imgUsemap, 256);
                gHtml->maps[gHtml->mapCount].x = x;
                gHtml->maps[gHtml->mapCount].y = y + line->h - gHtml->imgHeight;
                gHtml->mapCount++;
            }
            break;
        case 1:
            key = Html_MapKeyCode(&gHtml->accessKey);
            b = y + line->h;
            Draw_ImageMap(x, b - gHtml->imgHeight, x + gHtml->imgWidth, b,
                          (u8 *) gHtml->imgSrc, (u8 *) gHtml->anchor, (u8 *) gHtml->imgAlt, key);
            break;
        case 2:
            key = Html_MapKeyCode(&gHtml->accessKey);
            b2 = y + line->h;
            Draw_ImageMap(x, b2 - gHtml->imgHeight, x + gHtml->imgWidth, b2,
                          (u8 *) gHtml->imgSrc, (u8 *) gHtml->href, (u8 *) gHtml->imgAlt, key);
            break;
        }
    }
}

/* On the drawing pass, draws an <AREA> (a part of a picture you can pick, like a link) of the image map named by the
   <MAP> tag being read (gHtml->mapName, the map's name) as a link over the picture that uses that map (of the 16 kept),
   with its field mark (Html_MapKeyCode). Runs when an <AREA> tag ends (Html_TagAreaEnd calls it). Name: from Monster
   Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074B470
void Layout_MapArea(void) {
    s32 key;
    s32 i;

    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        for (i = 0; i < 16; i++) {
            if (strcmp(&gHtml->maps[i].usemap[1], gHtml->mapName) == 0) {
                key = Html_MapKeyCode(&gHtml->accessKey);
                Draw_ImageMap(gHtml->maps[i].x + gHtml->area.coords[0],
                              gHtml->maps[i].y + gHtml->area.coords[1],
                              gHtml->maps[i].x + gHtml->area.coords[2],
                              gHtml->maps[i].y + gHtml->area.coords[3], (u8 *) gHtmlMapNoSrc,
                              (u8 *) gHtml->area.href, (u8 *) gHtml->area.alt, key | 0x80);
                return;
            }
        }
    }
}

/* <IMG>'s end (">"): places the picture at the pen (on a new line when it does not fit), draws it on the drawing pass,
   moves the pen past it, and grows the line to hold it. In a table, Layout_CellImage does it. Name: from Monster Hunter
   2's decomp.
   Called while the lobby's web browser lays out a page.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074B610
void Layout_Image(void) {
    HtmlLine *line;
    u16 x;

    if (gHtml->tableDepth != 0) {
        Layout_CellImage();
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    x = gHtml->indent + gHtml->pen.runX;
    if (gHtml->measure == HTML_PASS_DRAW) {
        x += Layout_CenterOffset(line);
    }
    if (gHtml->pen.runX != 0 && gHtml->width < x + gHtml->imgWidth) {
        x = Layout_Wrap(&line, x);
        if (gHtml->measure == HTML_PASS_DRAW) {
            x += Layout_CenterOffset(line);
        }
    } else {
        x += gHtml->pen.left;
    }
    if (gHtml->measure == HTML_PASS_MEASURE) {
        Html_MaxU16(&gHtml->pageWidth, x + gHtml->imgWidth);
    }
    Layout_DrawImage(x, gHtml->pen.h + gHtml->pen.runY, line);
    gHtml->pen.runX = gHtml->pen.x = gHtml->pen.runX + gHtml->imgWidth;
    gHtml->pen.lineUsed = 1;
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        Html_MaxU16(&line->w, gHtml->pen.x);
        if (line->h < gHtml->imgHeight) {
            line->h = gHtml->imgHeight;
        }
    }
}

/* Lays out text into the current line, letter by letter, breaking to a new line at the page's width. Runs of spaces
   count as one (except inside <PRE>, where gHtml->flags is set and lines do not break at letters; a no-break space
   still breaks the line at the page's width there). A Shift-JIS letter (a Japanese letter, two bytes, charW wide) and
   the no-break space (halfW wide) each have their own adder. Answers -1 when there is nothing but spaces, else 0. Runs
   for the text of the page outside tables (tagoutprintf3, tagoutprintf4 and tagoutprintf6 call it), on every pass.
   Name: from the game's symbols (Monster Hunter 1's symbol table: tagprintf);
   Layout_Text is Monster Hunter 2's decomp's name.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074BA80
s32 Layout_Text(u8 *text, HtmlLine **linePtr) {
    u8 *src;
    u8 space;
    u16 indent;

    src = Html_SkipSpaces(text);
    space = 0;
    indent = gHtml->indent;
    if (*src == 0) {
        return -1;
    }
    gHtml->paragraph = 0;
    /* Each letter: skip a second space in a row; break the line when the letter would pass the page's width; add it. */
    for (; *src != 0; src++) {
        if (*src == ' ' || *src == '\t') {
            if (space != 0 && gHtml->flags == 0) {
                continue;
            }
        }
        if (*src == ' ' || *src == '\t') {
            space = 1;
        } else {
            space = 0;
        }
        if (gCharClass[*src] & HTML_CHAR_SJIS_LEAD) {
            if (gHtml->flags == 0 && gHtml->width < gHtml->charW + (indent + gHtml->pen.x)) {
                Layout_BreakLine(linePtr);
            }
            Layout_AddWideChar(&src, &gHtml->pen);
        } else if (*src == HTML_CHAR_NBSP) {
            if (gHtml->width < gHtml->halfW + (indent + gHtml->pen.x)) {
                Layout_BreakLine(linePtr);
            }
            Layout_AddNbsp(&src, &gHtml->pen);
        } else {
            if (gHtml->flags == 0 && gHtml->width < gHtml->halfW + (indent + gHtml->pen.x)) {
                Layout_BreakLine(linePtr);
            }
            Layout_AddChar(&src, &gHtml->pen);
        }
        /* Laying out: the line is at least one letter high. */
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            if ((*linePtr)->h < gHtml->charW) {
                (*linePtr)->h = gHtml->charW;
            }
        }
    }
    return 0;
}

/* Ends a line: measuring, the page is at least as wide as the pen went; laying out, the line keeps its width (and is at
   least one letter high). Then the pen goes to the next line. Name: from the game's symbols (Monster Hunter 1's symbol
   table: tagoutprintf_cr); Layout_EndLine is Monster Hunter 2's decomp's name.
   Called while the lobby's web browser lays out a page.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074BD90
void Layout_EndLine(HtmlLine **linePtr) {
    s8 pass = gHtml->measure;

    /* -10 is the measuring pass (HTML_PASS_MEASURE), 1 the layout pass (HTML_PASS_LAYOUT). */
    if (pass == -10) {
        Html_MaxU16(&gHtml->pageWidth, gHtml->pen.x);
    } else if (pass == 1) {
        (*linePtr)->w = gHtml->pen.x;
        if ((*linePtr)->h == 0) {
            (*linePtr)->h = gHtml->charW;
        }
    }
    Layout_PenNewLine(&gHtml->pen, linePtr);
    Layout_NextLineEntry(linePtr);
}

#pragma pop

/* Clears the <FONT> tag's colour and size read so far. Name: from the game's symbols (Monster Hunter 1's symbol table:
   font_data_clear); Html_ClearFontAttrs is Monster Hunter 2's decomp's name.
   Called while the lobby's web browser lays out a page.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074C210
void Html_ClearFontAttrs(void) {
    memset(&gHtml->fontAttr, 0, sizeof(HtmlFontAttr));
}

/* Pushes a font (<FONT>, <Hn>, <SMALL>, <BIG>): the colour and size the tag gave, else the current ones, onto the stack
   of 15, and sets the letter widths for it. Name: from the game's symbols (Monster Hunter 1's symbol table:
   font_data_set); Html_PushFont is Monster Hunter 2's decomp's name.
   Called while the lobby's web browser reads a page.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074C230
void Html_PushFont(void) {
    u8 bold;
    HtmlState *html;
    s32 color;
    char *sizeText;

    if (gHtml->tableDepth != 0) {
        bold = gHtml->cells[gHtml->curCell].bold;
    } else {
        bold = gHtml->bold;
    }
    if (gHtml->fontDepth > 14) {
        gHtml->fontDepth = 14;
    }
    /* The colour: the tag's when it gave one that reads, else the current one. */
    if ((u8)gHtml->fontAttr.color[0] == 0) {
        gHtml->fontColor[gHtml->fontDepth + 1] = gHtml->fontColor[gHtml->fontDepth];
    } else {
        color = Html_ParseColor(gHtml->fontAttr.color);
        if (color < 0) {
            gHtml->fontColor[gHtml->fontDepth + 1] = gHtml->fontColor[gHtml->fontDepth];
        } else {
            gHtml->fontColor[gHtml->fontDepth + 1] = color;
        }
    }
    html = gHtml;
    /* The size: the tag's, else the current one. */
    sizeText = html->fontAttr.size;
    if ((u8)*sizeText == 0) {
        html->fontSize[html->fontDepth + 1] = html->fontSize[html->fontDepth];
    } else {
        html->fontSize[html->fontDepth + 1] = Html_ParseFontSize(sizeText);
    }
    if (gHtml->fontDepth < 14) {
        gHtml->fontDepth++;
    }
    Html_SetCharWidths(bold);
}

/* Pops a font (</FONT>, </Hn>, </SMALL>, </BIG>): back to the one before (never below the first) and its letter widths.
   Called while the lobby's web browser reads a page.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074C3B0
void Html_PopFont(void) {
    u8 bold;

    if (gHtml->tableDepth != 0) {
        bold = gHtml->cells[gHtml->curCell].bold;
    } else {
        bold = gHtml->bold;
    }
    if (gHtml->fontDepth > 0) {
        gHtml->fontDepth--;
    } else {
        gHtml->fontDepth = 0;
    }
    Html_SetCharWidths(bold);
}

/* A text this file uses. */
const char gHtmlMapNoSrc[] = "";
