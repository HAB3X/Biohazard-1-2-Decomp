/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > html tags > table_tags.c */
/* NETWK.BIN: the built-in web browser's table tags. A table on a web page is a grid: <TABLE> starts it, <TR> starts
   each row, <TD> each cell and <TH> each heading cell (in bold); </TABLE>, </TR>, </TD> and </TH> end them. Words in a
   tag such as BORDER=1 or WIDTH=50% are its attributes. Each function here is a tag handler: the page reader (parser.c)
   runs it when it meets that tag or attribute, with *cur the place in the page and text the words waiting to be laid
   out. Handlers answer 0 when done and -1 on an error (the page stops). The reader goes over a page three times
   (parser.c): measuring, laying out, drawing. Attributes are read on the measuring pass; the later passes reuse what it
   found. A table, row or cell is an HtmlCell: its place (x, y), size (w, h), the space inside it (padding) and between
   cells (spacing), and its parent (a cell's row, a row's table).

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_table_tags.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_gz06.c, src/lobby/f/lb_gz07.c, src/lobby/f/lb_gz08.c,
   src/lobby/f/lb_s06.c, src/lobby/f/lb_s12.c, src/lobby/f/lb_s21.c, src/lobby/f/lb_z89.c, src/lobby/f/lb_z144.c,
   src/lobby/f/lb_z96.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "html_math.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "lobby_web_pages_page_layout_decls.h"
#include "table_tags_decls.h"

void init_tr_data(void);
s32 finish_row_tag(u8 **cur, u8 *text);
void init_td_data(void);
s32 finish_cell_tag(u8 **cur, u8 *text);

/* Handles <TABLE ...> (a table with attributes): starts a new table; its attributes follow.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00747480
// src: MH1 0x005FFFC0
s32 start_table_with_attributes_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TABLE) < 0) {
        return -1;
    }
    tagoutprintf6(text);
    init_table_data();
    return -(SetTableData(HTML_CELL_TABLE) < 0);
}

/* Handles <TABLE> with no attributes: starts a new table at once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007474E0
// src: MH1 0x00600020
s32 start_table_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TABLE) < 0) {
        return -1;
    }
    tagoutprintf6(text);
    init_table_data();
    if (SetTableData(HTML_CELL_TABLE) < 0) {
        return -1;
    }
    finish_table_tag(cur, text);
    return 0;
}

/* Handles the ">" that ends a <TABLE ...> tag: sets the new table up from the attributes read and places it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x006000A0
void finish_table_tag(u8 **cur, u8 *text) {
    HtmlState *html;
    HtmlCell *table;

    html = gHtml;
    table = &html->cells[html->curCell];
    html->paragraph = 0;
    DispFontSize(table->bold);
    set_TABLE_data_1st(table);
    if (gHtml->measure == HTML_PASS_DRAW) {
        pushTableImage(gHtml->tableAttr.background);
    }
    set_TABLE_position(table);
}

/* Reads <TABLE BORDER=n> (measuring pass): the frame round the table, one dot wider than given unless it is 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00600120
s32 read_table_border_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.border = get_numeric_parameter2(buf);
    if (gHtml->tableAttr.border != 0) {
        gHtml->tableAttr.border++;
    }
    return 0;
}

/* Reads <TABLE BORDERCOLOR=...> (measuring pass): the colour of the table's frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x006003D0
s32 read_table_bordercolor_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.borderColor = get_numeric_parameter5(buf);
    return 0;
}

/* Handles </TABLE>: closes the table. Its size grows to hold its columns and rows; a table inside a cell adds its
   height to that cell, a table on the page moves the page's next line below it. Then it draws the table's frame.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00747960
s32 Html_TagEndTable(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *parent;
    s32 n;
    u16 w;

    if (gHtml->tableDepth == 0) {
        return 0;
    }
    /* Lay out the words still waiting. */
    if (Layout_BeforeClose(cur, text, 1) < 0) {
        return -1;
    }
    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    parent = cell->parent;
    /* The table's width: at least its columns, frame and spacing. */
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
    /* A table on the page itself: the next line goes below it. */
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
            set_MAX_Y_SIZE(&gHtml->pen);
            next_line();
            if (gHtml->flags != 0) {
                gHtml->pre = 1;
            }
        }
    } else {
        /* A table inside a cell: the cell grows by its height. */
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
    /* Draw the frame; inside another table, go back to writing in the cell around it. */
    Disp_TABLE_Line(cell);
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

/* Handles <TR ...>: starts a row. After the measuring pass its attributes are known, so it goes on from its first cell.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00600850
s32 start_row_with_attributes_tag(u8 **cur, u8 *text) {
    u8 *src;

    if (chack_TableTagClose(cur, text, HTML_CELL_TR) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_tr_data();
    if (SetTableData(HTML_CELL_TR) < 0) {
        return -1;
    }
    if (gHtml->measure != HTML_PASS_MEASURE) {
        src = gHtml->cells[gHtml->curCell].src;
        if (src != NULL) {
            *cur = src;
            gHtml->mode = 2;    /* the body's tags */
            finish_row_tag(cur, text);
        }
    }
    return 0;
}

/* Handles <TR> with no attributes: starts a row as start_row_with_attributes_tag does, but sets the row up at once
   (finish_row_tag) on every pass, with no jump back to a kept place in the page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00600930
s32 start_row_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TR) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_tr_data();
    if (SetTableData(HTML_CELL_TR) < 0) {
        return -1;
    }
    finish_row_tag(cur, text);
    return 0;
}

/* Handles the ">" that ends a <TR ...> tag: sets the new row up from its table and places it; on the measuring pass it
   also keeps where its cells start in the page. Returns -1 outside a table.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x006009B0
s32 finish_row_tag(u8 **cur, u8 *text) {
    HtmlCell *row;
    HtmlCell *table;

    row = &gHtml->cells[gHtml->curCell];
    table = row->parent;
    if (table == NULL) {
        return -1;
    }
    gHtml->paragraph = 0;
    row->colNo = 0;
    if (gHtml->measure == HTML_PASS_MEASURE) {
        row->src = *cur;
    }
    start_row_layout(row, table);
    set_TR_position(row, table);
    return 0;
}

/* Reads <TR BGCOLOR=...>: the row's background colour, kept as the colour of the row's cells (the cell settings,
   tdAttr), which each cell of the row then takes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00600AE0
s32 read_row_bgcolor_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if ((u8)buf[0] == 0) {
        return 0;
    }
    gHtml->tdAttr.bgColor = get_numeric_parameter5(buf);
    return 0;
}

/* Handles </TR>: closes the row. The table's next row goes below it, and the table grows to hold the row's width.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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
    /* The table's next row goes below this one. */
    parent->penY += cell->spacing + cell->h;
    parent->innerH = parent->penY;
    /* The row is at least as wide as its cells; the table at least as wide as the row. */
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

/* tagAct_052: tagAct_ stands for web page, handle HTML tag.
   Handles <TH ...>: starts a heading cell, in bold.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00600CE0
s32 tagAct_052(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TH) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    if (SetTableData(HTML_CELL_TH) < 0) {
        return -1;
    }
    gHtml->cells[gHtml->curCell].bold = 1;
    DispFontSize(1);
    return 0;
}

/* Handles <TH> with no attributes: starts a heading cell (bold text) as tagAct_052 does, then finishes the cell at
   once (finish_cell_tag), since no settings follow.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00600D80
s32 start_heading_cell_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TH) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    if (SetTableData(HTML_CELL_TH) < 0) {
        return -1;
    }
    gHtml->cells[gHtml->curCell].bold = 1;
    DispFontSize(1);
    finish_cell_tag(cur, text);
    return 0;
}

/* tagAct_053: tagAct_ stands for web page, handle HTML tag.
   Handles <TD ...>: starts a cell.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00600E40
s32 tagAct_053(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TD) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    return -(SetTableData(HTML_CELL_TD) < 0);
}

/* Handles <TD> with no attributes: starts a cell as tagAct_053 does, then finishes the cell at once
   (finish_cell_tag), since no settings follow.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00600EA0
s32 start_cell_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TD) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    if (SetTableData(HTML_CELL_TD) < 0) {
        return -1;
    }
    finish_cell_tag(cur, text);
    return 0;
}

void set_cell_valign_offset(HtmlCell *cell);

/* Handles the ">" that ends a <TD ...> or <TH ...> tag: lays the new cell out in its row (with its BACKGROUND picture
   on the drawing pass), carries on the cells above that reach down into this row (ROWSPAN), then sizes and places it. A
   ROWSPAN cell's text height covers the cells below that carry it on. Returns -1 outside a row.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 finish_cell_tag(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *row;
    HtmlCell *c;
    u16 k;

    cell = &gHtml->cells[gHtml->curCell];
    row = cell->parent;
    if (row == NULL) {
        return -1;
    }
    gHtml->paragraph = 1;
    start_cell_layout(cell, row);
    /* 0: the drawing pass (HTML_PASS_DRAW), written as a plain number here. */
    if (gHtml->measure == 0) {
        pushTableImage(gHtml->tdAttr.background);
    }
    if (continue_rowspan_cells() < 0) {
        return -1;
    }
    cell = &gHtml->cells[gHtml->curCell];
    row = cell->parent;
    if (row == NULL) {
        return -1;
    }
    cell->innerH = 0;
    Layout_CellSize(cell, row);
    set_TH_TD_position(cell, row);
    position_cell_pen(cell, row);
    /* A cell over several rows: its height is those rows' heights. */
    if (cell->rowSpan != 0) {
        c = cell;
        cell->spanH = cell->parent->h - cell->padding * 2;
        while ((k = c->spanNext) != 0) {
            c = &gHtml->cells[k];
            cell->spanH += cell->spacing + cell->padding * 2;
            cell->spanH += c->parent->h - cell->padding * 2;
        }
        set_cell_valign_offset(cell);
    }
    set_align_data(cell);
    return 0;
}

/* Reads <TD NOWRAP> or <TH NOWRAP> (measuring pass): the cell's words stay on one line.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00601420
s32 read_cell_nowrap_attribute(u8 **cur, u8 *text) {
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->nowrap = HTML_FLAG_NOWRAP;
    return 0;
}

/* Handles </TD> and </TH>: closes the cell. The cell grows to hold its words, the row grows to hold the cell, and the
   row's next cell goes to its right. Then it draws the cell's box.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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
    /* Lay out the words still waiting, back to plain text. */
    DispFontSize(cell->bold);
    cell->open = 0;
    tagoutprintf6(text);
    gHtml->cells[gHtml->curCell].flags &= ~HTML_FLAG_PRE;
    gHtml->pre = 0;
    gHtml->cells[gHtml->curCell].bold = 0;
    /* A cell over several columns (COLSPAN) is at least as wide as the spaces between them. */
    if (gHtml->measure == HTML_PASS_MEASURE && cell->colSpan) {
        n = (cell->colSpan - 1) * (cell->spacing + cell->padding * 2);
        if (cell->minW < n) {
            cell->minW = n;
        }
    }
    if (cell->w < cell->minW) {
        cell->w = cell->minW;
    }
    /* The cell's height: its words' height (a ROWSPAN cell keeps it apart). */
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
    /* The row's next cell goes to the right of this one. */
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
    /* Draw the cell's box, close it and go on to the next line. */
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
    set_align_data(cell);
    next_line();
    set_align_data(cell);
    return 0;
}

/* Clears <TABLE>'s attributes for the next table: no colours, 2 dots between cells.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00604D20
void init_table_data(void) {
    memset(&gHtml->tableAttr, 0, sizeof(gHtml->tableAttr));
    gHtml->tableAttr.borderColor = gHtml->tableAttr.bgColor = -1;
    gHtml->tableAttr.cellSpacing = 2;
}

/* Clears <TR>'s attributes for the next row: no alignment, no colour.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00604D70
void init_tr_data(void) {
    gHtml->tdAttr.align = 0;
    gHtml->tdAttr.valign = 0;
    gHtml->tdAttr.bgColor = -1;
}

/* Clears <TD>'s and <TH>'s attributes for the next cell: no colour, words wrap onto new lines.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00604D90
void init_td_data(void) {
    memset(&gHtml->tdAttr, 0, sizeof(gHtml->tdAttr));
    gHtml->tdAttr.bgColor = -1;
    gHtml->nowrap = 0;
    gHtml->pre = 0;
}

/* Sets how far down the cell its words start: at the top for VALIGN=TOP (2) and in a <PRE> cell, at the bottom for
   BOTTOM (3), else in the middle (1). A ROWSPAN cell has its height in spanH.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00604DE0
void set_cell_valign_offset(HtmlCell *cell) {
    if (cell->flags & HTML_FLAG_PRE) {
        cell->valignY = 0;
        return;
    }
    if (cell->rowSpan == 0) {
        switch (cell->valign) {
        case 3:
            cell->valignY = gHtml->cellPen.y + cell->h - cell->textH;
            return;
        case 2:
            cell->valignY = 0;
            return;
        default:
            cell->valignY = (gHtml->cellPen.y + cell->h - cell->textH) / 2;
            return;
        }
    } else {
        switch (cell->valign) {
        case 3:
            cell->valignY = gHtml->cellPen.y + cell->spanH - cell->textH;
            return;
        case 2:
            cell->valignY = 0;
            return;
        default:
            cell->valignY = (gHtml->cellPen.y + cell->spanH - cell->textH) / 2;
            return;
        }
    }
}

/* Reads <TABLE CELLPADDING=n> (measuring pass): the space inside each cell, round its words.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_table_cellpadding_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.cellPadding = get_numeric_parameter2(value);
    return 0;
}

/* Reads <TABLE CELLSPACING=n> (measuring pass): the space between cells.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_table_cellspacing_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.cellSpacing = get_numeric_parameter2(value);
    return 0;
}

/* Reads <TABLE WIDTH=...> (measuring pass): dots, or a percentage of the width of the cell the table is in.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_table_width_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];
    HtmlCell *parent;
    int parentWidth = 0;

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    parent = gHtml->cells[gHtml->curCell].parent;
    if (parent != NULL) {
        parentWidth = parent->w;
    }
    gHtml->tableAttr.width = Html_ParseLength(value, parentWidth);
    return 0;
}

/* Reads <TABLE HEIGHT=...> (measuring pass): the table's height.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_table_height_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.height = get_numeric_parameter2(value);
    return 0;
}

/* Reads <TABLE BGCOLOR=...> (measuring pass): the table's background colour; an empty value keeps the one before.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_table_bgcolor_attribute(u8 **cur, u8 *text) {
    u8 value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, (char *)value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    if (value[0] == 0) {
        return 0;
    }
    gHtml->tableAttr.bgColor = get_numeric_parameter5((char *)value);
    return 0;
}

/* tagAct_321: tagAct_ stands for web page, handle HTML tag.
   Reads <TR ALIGN=...>: how the row's words line up across (left, centre, right), from the table of alignments.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_321(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->tdAttr.align = Html_LookupKeyword(value, tr_align_dat, 32);
    return 0;
}

/* tagAct_322: tagAct_ stands for web page, handle HTML tag.
   Reads <TR VALIGN=...>: how the row's words line up from top to bottom, from the table of alignments.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_322(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->tdAttr.valign = Html_LookupKeyword(value, tr_valign_dat, 32);
    return 0;
}

/* Reads <TD WIDTH=...> (measuring pass): dots, or a percentage of the table's width.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_cell_width_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];
    HtmlCell *parent;
    int parentWidth = 0;

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    parent = gHtml->cells[gHtml->curCell].parent;
    if (parent != NULL) {
        parentWidth = parent->w;
    }
    gHtml->tdAttr.width = Html_ParseLength(value, parentWidth);
    return 0;
}

/* Reads <TD HEIGHT=...> (measuring pass): the cell's height.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_cell_height_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tdAttr.height = get_numeric_parameter2(value);
    return 0;
}

/* Reads <TD ROWSPAN=n> (measuring pass): how many rows the cell reaches down over; 1 counts as none.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_cell_rowspan_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tdAttr.rowSpan = get_numeric_parameter2(value);
    if (gHtml->tdAttr.rowSpan == 1) {
        gHtml->tdAttr.rowSpan = 0;
    }
    return 0;
}

/* Reads <TD BGCOLOR=...> (measuring pass): the cell's background colour; an empty value keeps the one before.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_cell_bgcolor_attribute(u8 **cur, u8 *text) {
    u8 value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, (char *)value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    if (value[0] == 0) {
        return 0;
    }
    gHtml->tdAttr.bgColor = get_numeric_parameter5((char *)value);
    return 0;
}

/* tagAct_319: tagAct_ stands for web page, handle HTML tag.
   Reads <TABLE BACKGROUND=...>: keeps the name of the table's background picture.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_319(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->tableAttr.background, sizeof(gHtml->tableAttr.background));
    return 0;
}

/* Reads <TD COLSPAN=n> (measuring pass): how many columns the cell reaches across; 1 counts as none.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_cell_colspan_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    /* Only on the measuring pass (-10, HTML_PASS_MEASURE, written as a plain number here). */
    if (gHtml->measure != -0xA) {
        return 0;
    }
    gHtml->tdAttr.colSpan = get_numeric_parameter2(value);
    if (gHtml->tdAttr.colSpan == 1) {
        gHtml->tdAttr.colSpan = 0;
    }
    return 0;
}

/* tagAct_3401: tagAct_ stands for web page, handle HTML tag.
   Reads <TD BACKGROUND=...>: keeps the name of the cell's background picture.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 tagAct_3401(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->tdAttr.background, sizeof(gHtml->tdAttr.background));
    return 0;
}

/* Reads <TD ALIGN=...> or <TH ALIGN=...> (measuring pass): how the cell's words line up across.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_cell_align_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tdAttr.align = Html_LookupKeyword(value, tr_align_dat, 32);
    return 0;
}

/* Reads <TD VALIGN=...> or <TH VALIGN=...> (measuring pass): how the cell's words line up from top to bottom.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 read_cell_valign_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tdAttr.valign = Html_LookupKeyword(value, tr_valign_dat, 32);
    return 0;
}
