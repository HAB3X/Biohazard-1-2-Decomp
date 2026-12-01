/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_table_tags.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Html_TagTableEnd tagAct_310
#define Html_LookupKeyword get_input_type
#define Html_NoteBottom set_MAX_Y_SIZE
#define Html_ReadAttrValue get_tag_in_parameter
#define Html_SetCharWidths DispFontSize
#define Layout_CellAlign set_align_data
#define Layout_DrawCell Disp_TABLE_Line
#define Layout_FlushBlock tagoutprintf6
#define Layout_FlushBreak tagoutprintf4
#define Layout_NextLine ck_line_no_add
#define gHtml D_0023C0A8
#define gHtmlAlignKeywords tr_align_dat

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


/* <PRE> */
// src: MH2 0x00746C30
s32 Html_TagPre(u8 **cur, u8 *text) {
    Layout_FlushBreak(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].flags |= HTML_FLAG_PRE;
    } else {
        gHtml->flags |= HTML_FLAG_PRE;
    }
    gHtml->pre = 1;
    Layout_FlushBreak(text);
    return 0;
}


/* </PRE> */
// src: MH2 0x00746CE0
s32 Html_TagEndPre(u8 **cur, u8 *text) {
    Layout_FlushBreak(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].flags &= ~HTML_FLAG_PRE;
    } else {
        gHtml->flags &= ~HTML_FLAG_PRE;
    }
    gHtml->pre = 0;
    return 0;
}

s32 Html_TagDiv(u8 **cur, u8 *text);


/* <DIV ALIGN=...> */
// src: MH2 0x00746DE0
s32 Html_AttrDivAlign(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];
    HtmlState *html;
    HtmlCell *cell;
    u8 packed;
    u8 depth;

    Html_ReadAttrValue(cur, buf, HTML_ATTR_MAX);
    html = gHtml;
    if (html->divDepth <= HTML_DIV_DEPTH_MAX) {
        html->divAlign[html->divDepth - 1] = Html_LookupKeyword(buf, gHtmlAlignKeywords, sizeof(gHtmlAlignKeywords));
        if (gHtml->divAlign[gHtml->divDepth - 1] == HTML_ALIGN_CENTER) {
            if (gHtml->tableDepth != 0) {
                cell = &gHtml->cells[gHtml->curCell];
                packed = cell->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != HTML_DIV_CENTER_DEPTH) {
                    depth += HTML_DIV_CENTER_STEP;
                    cell->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
                Layout_CellAlign(cell);
            } else {
                HtmlState *state = gHtml;
                packed = state->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != HTML_DIV_CENTER_DEPTH) {
                    depth += HTML_DIV_CENTER_STEP;
                    state->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            }
        }
    }
    return 0;
}


/* </DIV> */
// src: MH2 0x00746F30
s32 Html_TagEndDiv(u8 **cur, u8 *text) {
    HtmlCell *cell;
    u8 packed;
    u8 depth;
    u8 divLevel;

    if (gHtml->divDepth > 0) {
        gHtml->divDepth--;
        divLevel = gHtml->divDepth;
        if (divLevel < HTML_DIV_DEPTH_MAX && gHtml->divAlign[divLevel] == HTML_ALIGN_CENTER) {
            if (gHtml->tableDepth != 0) {
                cell = &gHtml->cells[gHtml->curCell];
                packed = cell->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != 0) {
                    depth -= HTML_DIV_CENTER_STEP;
                    cell->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            } else {
                HtmlState *html = gHtml;
                packed = html->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != 0) {
                    depth -= HTML_DIV_CENTER_STEP;
                    html->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            }
        }
    } else if (gHtml->tableDepth != 0) {
        cell = &gHtml->cells[gHtml->curCell];
        cell->center &= HTML_CENTER_DEPTH;
    } else {
        gHtml->center &= HTML_CENTER_DEPTH;
    }
    return 0;
}

s32 Html_TagSmall(u8 **cur, u8 *text);

s32 Html_TagBig(u8 **cur, u8 *text);

s32 Html_EntityLt(u8 **cur, u8 *text);

s32 Html_EntityGt(u8 **cur, u8 *text);

s32 Html_EntityQuot(u8 **cur, u8 *text);

s32 Html_EntityAmp(u8 **cur, u8 *text);

s32 Html_EntityNbsp(u8 **cur, u8 *text);

s32 Html_EntityApos(u8 **cur, u8 *text);

s32 Html_TagTableAttrs(u8 **cur, u8 *text);

s32 Html_TagTable(u8 **cur, u8 *text);

void Html_TagTableEnd(u8 **cur, u8 *text);

s32 Html_AttrTableBorder(u8 **cur, u8 *text);

s32 Html_AttrTableCellpadding(u8 **cur, u8 *text);

s32 Html_AttrTableCellspacing(u8 **cur, u8 *text);

s32 Html_AttrTableWidth(u8 **cur, u8 *text);

s32 Html_AttrTableHeight(u8 **cur, u8 *text);

s32 Html_AttrTableBgcolor(u8 **cur, u8 *text);

s32 Html_AttrTableBordercolor(u8 **cur, u8 *text);

s32 Html_AttrTableBackground(u8 **cur, u8 *text);


/* </TABLE> */
// src: MH2 0x00747960
s32 Html_TagEndTable(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *parent;
    s32 n;
    u16 w;

    if (gHtml->tableDepth == 0) {
        return 0;
    }
    if (Layout_BeforeClose(cur, text, 1) < 0) {
        return -1;
    }
    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    parent = cell->parent;
    if (cell->first != NULL) {
        w = Layout_MeasureColumns(cell->first, -10);
        n = cell->spacing + (w + cell->border * 2);
        if (cell->w < n) {
            cell->w = n;
        }
    }
    cell->open = 0;
    gHtml->textLen = 0;
    *text = 0;
    n = cell->border + (cell->innerH + cell->spacing);
    if (cell->h < n) {
        cell->h = n;
    }
    if (gHtml->tableDepth <= 1) {
        if (gHtml->tableDepth != 0) {
            gHtml->tableDepth--;
        }
        if (gHtml->tableDepth == 0) {
            if (gHtml->measure == HTML_PASS_LAYOUT) {
                gHtml->lines[gHtml->lineNo].w = cell->x + cell->w;
                gHtml->lines[gHtml->lineNo].h = cell->y + cell->h;
            } else if (gHtml->measure == HTML_PASS_MEASURE) {
                n = cell->x + cell->w;
                Html_MaxU16(&gHtml->pageWidth, n);
            }
            gHtml->pen.y += cell->h;
            gHtml->pen.runY = gHtml->pen.y;
            Html_NoteBottom(&gHtml->pen);
            Layout_NextLine();
            if (gHtml->flags != 0) {
                gHtml->pre = 1;
            }
        }
    } else {
        if (parent == NULL) {
            return -1;
        }
        parent->innerH += cell->h;
        parent->penY += cell->h;
        if (gHtml->measure == HTML_PASS_MEASURE) {
            n = cell->w + parent->indent;
            if (parent->minW < n) {
                parent->minW = n;
            }
            parent->cellCount++;
        }
        if (gHtml->tableDepth != 0) {
            gHtml->tableDepth--;
        }
        if (parent->flags & HTML_FLAG_PRE) {
            gHtml->pre = 1;
        }
    }
    Layout_DrawCell(cell);
    if (gHtml->tableDepth >= 2) {
        gHtml->cellPenX = 0;
        gHtml->cellPen.left = parent->x;
        gHtml->cellPen.h = parent->y;
        gHtml->cellPen.x = 0;
        gHtml->cellPen.runX = 0;
        gHtml->cellPen.lineUsed = 0;
        gHtml->cellPen.runY = gHtml->cellPen.y = parent->penY;
        gHtml->cellPen.wrapW = parent->minW;
    }
    return 0;
}

s32 Html_TagTrAttrs(u8 **cur, u8 *text);

s32 Html_TagTr(u8 **cur, u8 *text);

s32 Html_TagTrEnd(u8 **cur, u8 *text);

s32 Html_AttrTrAlign(u8 **cur, u8 *text);

s32 Html_AttrTrValign(u8 **cur, u8 *text);

s32 Html_AttrTrBgcolor(u8 **cur, u8 *text);


/* </TR> */
// src: MH2 0x007480D0
s32 Html_TagEndTr(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *parent;
    s32 n;

    if (gHtml->tableDepth == 0) {
        return 0;
    }
    if (Layout_BeforeClose(cur, text, 2) < 0) {
        return -1;
    }
    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    parent = cell->parent;
    if (parent == NULL) {
        return -1;
    }
    cell->open = 0;
    gHtml->textLen = 0;
    *text = 0;
    parent->penY += cell->spacing + cell->h;
    parent->innerH = parent->penY;
    n = cell->minW - cell->spacing;
    if (cell->w < n) {
        cell->w = n;
    }
    n = cell->w + cell->border * 2 + cell->spacing * 2;
    if (parent->w < n) {
        parent->w = n;
    }
    if (gHtml->measure == HTML_PASS_MEASURE) {
        n = cell->x + cell->w;
        Html_MaxU16(&gHtml->pageWidth, n);
    }
    if (gHtml->tableDepth != 0) {
        gHtml->tableDepth--;
    }
    return 0;
}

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


/* </TD>, </TH> */
// src: MH2 0x00748AC0
s32 Html_TagEndTd(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *parent;
    s32 n;

    if (gHtml->tableDepth == 0) {
        return 0;
    }
    if (Layout_BeforeClose(cur, text, HTML_CELL_TD) < 0) {
        return -1;
    }
    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    parent = cell->parent;
    if (parent == NULL) {
        return -1;
    }
    Html_SetCharWidths(cell->bold);
    cell->open = 0;
    Layout_FlushBlock(text);
    gHtml->cells[gHtml->curCell].flags &= ~HTML_FLAG_PRE;
    gHtml->pre = 0;
    gHtml->cells[gHtml->curCell].bold = 0;
    if (gHtml->measure == HTML_PASS_MEASURE && cell->colSpan) {
        n = (cell->colSpan - 1) * (cell->spacing + cell->padding * 2);
        if (cell->minW < n) {
            cell->minW = n;
        }
    }
    if (cell->w < cell->minW) {
        cell->w = cell->minW;
    }
    if (cell->rowSpan == 0) {
        Html_MaxU16(&cell->h, gHtml->cellPen.runY);
        if (cell->h < cell->innerH) {
            cell->h = cell->innerH;
        }
    } else if (gHtml->measure != HTML_PASS_DRAW) {
        cell->spanH = gHtml->cellPen.runY;
    }
    cell->textH = gHtml->cellPen.runY;
    n = cell->h + cell->padding * 2;
    if (parent->h < n) {
        parent->h = n;
    }
    if (cell->colSpan == 0) {
        parent->penX += cell->spacing + (cell->w + cell->padding * 2);
        if (gHtml->measure == HTML_PASS_MEASURE) {
            parent->minW += cell->spacing + (cell->w + cell->padding * 2);
            parent->cellCount++;
        }
    }
    if (gHtml->measure == HTML_PASS_MEASURE) {
        parent->maxW += cell->spacing + (cell->maxW + cell->padding * 2);
    }
    Layout_DrawCellBox(cell);
    if (gHtml->measure == HTML_PASS_MEASURE) {
        Html_MaxU16(&gHtml->pageWidth, cell->x + cell->w);
    }
    if (gHtml->tableDepth != 0) {
        gHtml->tableDepth--;
    } else {
        return -1;
    }
    if (Layout_CellColSpan(cell) < 0) {
        return -1;
    }
    Layout_CellAlign(cell);
    Layout_NextLine();
    Layout_CellAlign(cell);
    return 0;
}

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
