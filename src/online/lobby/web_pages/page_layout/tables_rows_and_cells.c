/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > page layout > tables_rows_and_cells.c */
/* NETWK.BIN: where a lobby web page's tables, rows and cells go (an HTML table: <TABLE> holds rows <TR>, a row holds
   cells <TD> or heading cells <TH>), and the cells that span several rows (ROWSPAN). The page is laid out in three
   passes: the measuring pass works out the tables' sizes, the layout pass measures again with those sizes known, and
   the drawing pass places and draws. A cell's pen is where its next
   text goes. Places and sizes are in pixels; the page is 584 pixels wide.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_tables.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_dd11.c, src/lobby/f/lb_dd12.c, src/lobby/f/lb_dd13.c,
   src/lobby/f/lb_dr2.c, src/lobby/f/lb_z97.c, src/lobby/f/lb_s26.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define Layout_OpenCell SetTableData
#define Layout_TableFromAttrs set_TABLE_data_1st
#define Layout_TableOrigin set_TABLE_position
#define Layout_RowOrigin set_TR_position
#define Layout_CellOrigin set_TH_TD_position

#include "capcom/html.h"
#include "capcom/common_9.h"
#include "online_lobby_web_pages_html_tags_decls.h"
#include "tables_rows_and_cells_decls.h"

/* Sets how far in a cell's current line of text starts: centred for ALIGN=CENTER, inside <CENTER> and in a <TH>, at the
   right for ALIGN=RIGHT, else at the left. A <PRE> cell (text kept as typed) always starts at the left; otherwise only
   the drawing pass sets it. Runs for each line of a cell. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00604F20
void set_align_data(HtmlCell *cell) {
    HtmlLine *line;
    s32 room;

    if (cell->flags & HTML_FLAG_PRE) {
        cell->alignX = 0;
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    if (gHtml->measure == HTML_PASS_DRAW) {
        cell->alignX = 0;
        room = gHtml->cellPen.wrapW - cell->indent;
        if (line->w < room) {
            if (cell->align == HTML_ALIGN_CENTER || cell->center != 0 || cell->kind == HTML_CELL_TH) {
                cell->alignX = (room - line->w) / 2;
            } else if (cell->align == HTML_ALIGN_RIGHT) {
                cell->alignX = room - line->w;
            }
        }
    }
}

/* Code note (match:): the original used other compiler settings for these functions (the pragma lines). */
#pragma push
#pragma optimization_level 4
/* Opens a table, row or cell of the given kind (1 <TABLE>, 2 <TR>, 3 <TH>, 4 <TD>): takes the next entry of the cell
   list, puts it last on the list of open cells (cellStack, the newest last) and, while measuring, adds it after the
   other cells inside the one around it (its parent: a row's table, a cell's row). Runs on every pass when the page
   reader meets one of those tags. Out: 0, or -1 when the list is full or tables are nested too deep. Name: from
   Monster Hunter 2's decomp; the symbol lists call it SetTableData.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074C8B0
s32 Layout_OpenCell(s32 kind) {
    HtmlCell *cell;

    /* Take the next cell; refuse when the list is full. */
    if (gHtml->cellCount >= HTML_CELLS - 1) {
        return -1;
    }
    gHtml->curCell = ++gHtml->cellCount;
    cell = &gHtml->cells[gHtml->curCell];
    /* One level deeper; refuse past the deepest nesting allowed. */
    gHtml->tableDepth++;
    if (gHtml->tableDepth >= HTML_TABLE_DEPTH) {
        gHtml->tableDepth = HTML_TABLE_DEPTH - 1;
        gHtml->maxDepth = HTML_TABLE_DEPTH;
        return -1;
    }
    if (gHtml->maxDepth < gHtml->tableDepth) {
        gHtml->maxDepth = gHtml->tableDepth;
    }
    gHtml->cellStack[gHtml->tableDepth] = gHtml->curCell;
    cell->open = 1;
    /* While measuring: note its level, number, parent and kind, and link it after its parent's last child. */
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    cell->depth = gHtml->tableDepth;
    cell->index = gHtml->curCell;
    cell->parent = &gHtml->cells[gHtml->cellStack[gHtml->tableDepth - 1]];
    cell->kind = kind;
    cell->above = cell->parent->last;
    cell->next = NULL;
    cell->parent->last = cell;
    if (cell->above != NULL) {
        cell->above->next = cell;
    }
    if (cell->parent->first == NULL) {
        cell->parent->first = cell;
    }
    return 0;
}

/* While measuring, gives a table the settings written in its <TABLE> tag: width, height, border, spacing between cells
   and padding inside them (at least 2 dots with a border); a table is never narrower than its borders and spacing.
   Runs when a <TABLE> tag has been read (finish_table_tag calls it). Name: from Monster
   Hunter 2's decomp; the symbol lists call it set_TABLE_data_1st.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074CBA0
void Layout_TableFromAttrs(HtmlCell *table) {
    if (gHtml->measure == HTML_PASS_MEASURE) {
        table->colNo = 0;
        table->rowNo = 0;
        table->w = gHtml->tableAttr.width;
        table->h = gHtml->tableAttr.height;
        table->widthAttr = gHtml->tableAttr.width;
        if (gHtml->tableAttr.width) {
            table->sizeFlags |= HTML_SIZE_FIXED;
        }
        if (gHtml->tableAttr.height) {
            table->sizeFlags |= HTML_SIZE_HEIGHT;
        }
        table->border = gHtml->tableAttr.border;
        if (gHtml->tableAttr.border != 0) {
            u16 *paddingPtr = &gHtml->tableAttr.cellPadding;
            if (*paddingPtr < 2) {
                *paddingPtr = 2;
            }
        }
        table->spacing = gHtml->tableAttr.cellSpacing;
        table->padding = gHtml->tableAttr.cellPadding;
        table->cellCount = 0;
        table->minW = gHtml->tableAttr.width;
        {
            s32 n = (table->border + table->spacing) * 2;
            if (table->w < n) {
                table->w = n;
            }
        }
    }
}

/* Places a table: a top-level table at the page's pen (centred inside <CENTER>), a nested one inside its cell, moved by
   the cell's ALIGN and VALIGN on the drawing pass. Out: 0, or -1 for a nested table with no cell. Runs on every pass
   when a <TABLE> tag has been read (finish_table_tag calls it). Name: from Monster
   Hunter 2's decomp; the symbol lists call it set_TABLE_position.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074CCD0
s32 Layout_TableOrigin(HtmlCell *table) {
    HtmlCell *parent;
    u16 parentW;

    /* A table on the page itself. */
    if (gHtml->tableDepth == 1) {
        if (gHtml->measure == HTML_PASS_MEASURE) {
            table->bgColor = gHtml->tableAttr.bgColor;
            table->borderColor = gHtml->tableAttr.borderColor;
        }
        table->x = gHtml->pen.runX + gHtml->indent;
        table->y = gHtml->pen.runY;
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->center != 0) {
            table->x += (gHtml->width - gHtml->indent - table->w) / 2;
        }
        table->penX = table->border;
        table->penY = table->border;
    } else {
        /* A table inside a cell: at the cell's pen. */
        parent = table->parent;
        if (parent == NULL) {
            return -1;
        }
        if (gHtml->measure == HTML_PASS_MEASURE) {
            table->bgColor = gHtml->tableAttr.bgColor;
            table->borderColor = gHtml->tableAttr.borderColor;
        }
        table->align = parent->align;
        table->valign = parent->valign;
        parent->penY = gHtml->cellPen.y;
        table->x = parent->indent + (parent->x + parent->penX);
        table->y = parent->y + parent->penY;
        if (gHtml->measure == HTML_PASS_DRAW) {
            parentW = parent->widthAttr ? parent->widthAttr : parent->w;
            if (table->w < parentW) {
                /* Across: centred, at the right, or centred inside <CENTER>. */
                switch (table->align) {
                case HTML_ALIGN_CENTER:
                    table->x += (parentW - table->indent - table->w) / 2;
                    break;
                case HTML_ALIGN_RIGHT:
                    table->x += parentW - table->indent - table->w;
                    break;
                default:
                    if (parent->center) {
                        table->x += (parentW - table->indent - table->w) / 2;
                    }
                    break;
                }
            }
            /* Down, by the cell's VALIGN (its whole spanned height for a ROWSPAN cell): BOTTOM at the bottom; MIDDLE
               does not move it, and any other value (none or TOP) centres it, as the code reads. */
            if (table->textH < parent->h) {
                if (parent->rowSpan == 0) {
                    switch (table->valign) {
                    case HTML_VALIGN_MIDDLE:
                        break;
                    case HTML_VALIGN_BOTTOM:
                        table->y += parent->h - parent->textH;
                        break;
                    default:
                        table->y += (parent->h - parent->textH) / 2;
                        break;
                    }
                } else {
                    switch (table->valign) {
                    case HTML_VALIGN_MIDDLE:
                        break;
                    case HTML_VALIGN_BOTTOM:
                        table->y += parent->spanH - parent->textH;
                        break;
                    default:
                        table->y += (parent->spanH - parent->textH) / 2;
                        break;
                    }
                }
            }
        }
        table->penX = table->border;
        table->penY = table->border;
    }
    return 0;
}

#pragma pop

/* While measuring, gives a new row its number, its table's border and spacing, the colour and alignment written in its
   <TR> tag (the reader keeps them with a cell's settings, tdAttr), and the table's width less its border and spacing.
   Runs when a <TR> tag has been read (finish_row_tag calls it). Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00605730
void start_row_layout(HtmlCell *row, HtmlCell *table) {
    if (gHtml->measure == HTML_PASS_MEASURE) {
        row->colNo = table->colNo;
        row->rowNo = table->rowNo++;
        row->border = table->border;
        row->spacing = table->spacing;
        row->padding = table->padding;
        row->bgColor = gHtml->tdAttr.bgColor;
        row->align = gHtml->tdAttr.align;
        row->valign = gHtml->tdAttr.valign;
        row->sizeFlags = table->sizeFlags;
        row->cellCount = 0;
        row->minW = 0;
        row->w = table->w - (row->border + row->spacing) * 2;
    }
}

/* Places a row: its table's place and pen, plus the spacing. Runs on every pass when a <TR> tag has been read
   (finish_row_tag calls it). Name: from Monster Hunter 2's decomp; the symbol lists
   call it set_TR_position.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074D110
// src: MH1 0x006057D0
void Layout_RowOrigin(HtmlCell *row, HtmlCell *table) {
    row->x = row->spacing + (table->x + table->penX);
    row->y = row->spacing + (table->y + table->penY);
    row->penX = 0;
    row->penY = 0;
}

/* Gives a new cell the next column of its row; while measuring, also the row's settings, the NOWRAP setting, and the
   cell's own colour, with its own ALIGN and VALIGN first. Runs on every pass when a <TD> or <TH> tag has been read
   (finish_cell_tag calls it, and the ROWSPAN functions below). Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00605810
void start_cell_layout(HtmlCell *cell, HtmlCell *row) {
    if (gHtml->measure == HTML_PASS_MEASURE) {
        cell->colNo = row->colNo;
        cell->rowNo = row->rowNo;
        cell->border = row->border;
        cell->spacing = row->spacing;
        cell->padding = row->padding;
        cell->flags |= gHtml->nowrap;
        cell->bgColor = gHtml->tdAttr.bgColor;
        if (gHtml->tdAttr.align) {
            cell->align = gHtml->tdAttr.align;
        } else {
            cell->align = row->align;
        }
        if (gHtml->tdAttr.valign) {
            cell->valign = gHtml->tdAttr.valign;
        } else {
            cell->valign = row->valign;
        }
        cell->cellCount = 0;
        cell->minW = gHtml->tdAttr.width;
    }
    row->colNo++;
}

/* Sizes a cell: while measuring, from <TD WIDTH HEIGHT COLSPAN ROWSPAN> (a ROWSPAN cell's height is shared among its
   rows); on the later passes (layout and drawing), at least its row's height. Runs when a <TD> or <TH> tag has been
   read (finish_cell_tag calls it). Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074D230
void Layout_CellSize(HtmlCell *cell, HtmlCell *row) {
    s32 n;

    if (gHtml->measure == HTML_PASS_MEASURE) {
        cell->colSpan = gHtml->tdAttr.colSpan;
        cell->rowSpan = gHtml->tdAttr.rowSpan;
        cell->w = gHtml->tdAttr.width;
        cell->widthAttr = gHtml->tdAttr.width;
        if (cell->rowSpan == 0 || gHtml->tdAttr.height == 0) {
            cell->h = gHtml->tdAttr.height;
        } else {
            n = (cell->rowSpan - 1) * (cell->spacing + cell->padding * 2);
            if (gHtml->tdAttr.height < n) {
                cell->h = 0;
            } else {
                cell->h = (gHtml->tdAttr.height - n) / cell->rowSpan;
            }
        }
        if (gHtml->tdAttr.width != 0) {
            cell->sizeFlags |= HTML_SIZE_FIXED;
        }
        if (gHtml->tdAttr.height != 0) {
            cell->sizeFlags |= HTML_SIZE_HEIGHT;
        }
        if (cell->colSpan) {
            n = (u16)(cell->colSpan * (cell->spacing + cell->padding * 2));
            if (cell->w < n) {
                cell->w = n;
            }
        }
    } else {
        n = row->h - cell->padding * 2;
        if (cell->h < n) {
            cell->h = n;
        }
    }
}


/* Places a cell in its row, inside its padding. Runs on every pass when a <TD> or <TH> tag has been read
   (finish_cell_tag calls it). Name: from Monster Hunter 2's decomp; the symbol lists call it
   set_TH_TD_position.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074D3B0
// src: MH1 0x00605A40
void Layout_CellOrigin(HtmlCell *cell, HtmlCell *row) {
    cell->x = cell->padding + (row->x + row->penX);
    cell->y = cell->padding + (row->y + row->penY);
    cell->penX = 0;
    cell->penY = 0;
}

/* Puts the cell's pen at its top left corner, with the cell's width to wrap text at; on the drawing pass also works out
   how far its text moves down (VALIGN) and across (ALIGN). Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called while the lobby's web browser lays out a table cell.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00605A80
void position_cell_pen(HtmlCell *cell, HtmlCell *row) {
    gHtml->cellPen.left = cell->x;
    gHtml->cellPen.h = cell->y;
    gHtml->cellPen.x = 0;
    gHtml->cellPen.runX = 0;
    gHtml->cellPen.y = 0;
    gHtml->cellPen.runY = 0;
    gHtml->cellPen.wrapW = cell->w;
    gHtml->cellPen.lineUsed = 0;
    gHtml->cellPenX = 0;
    cell->alignX = 0;
    cell->valignY = 0;
    if (gHtml->measure == HTML_PASS_DRAW) {
        set_cell_valign_offset(cell);
        set_align_data(cell);
    }
}

/* Finds the cell this cell continues, or 0 (none): while measuring, the cell in the same column of the row above when
   its ROWSPAN reaches here; on the drawing pass, the one spanPrev names. Runs when a cell's tag has been read
   (continue_rowspan_cells calls it). Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00605F10
HtmlCell *find_rowspan_cell_above(HtmlCell *cell) {
    HtmlCell *walk;
    u8 col;
    u16 i;

    if (gHtml->measure == HTML_PASS_MEASURE) {
        walk = cell->parent;
        if (walk == NULL) {
            return NULL;
        }
        if (walk->rowNo == 0) {
            return NULL;
        }
        walk = walk->above;
        if (walk == NULL) {
            return NULL;
        }
        walk = walk->first;
        if (walk == NULL) {
            return NULL;
        }
        col = cell->colNo;
        do {
            if (walk->colNo == col) {
                return (walk->rowSpan > 1) ? walk : NULL;
            }
            walk = walk->next;
        } while (walk != NULL);
    } else if ((i = cell->spanPrev) != 0) {
        return &gHtml->cells[i];
    }
    return NULL;
}

/* For each cell above that spans into this row, opens a cell in the row to continue it. Out: 0, or -1 when a cell has
   no row or there is no room for more. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called while the lobby's web browser lays out a table row.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00606070
s32 open_cells_spanned_from_above(HtmlCell *above, HtmlCell *row) {
    HtmlCell *cell;
    HtmlCell *parent;

    do {
        init_td_data();
        if (SetTableData(HTML_CELL_TD) < 0) {
            return -1;
        }
        cell = &gHtml->cells[gHtml->curCell];
        parent = cell->parent;
        if (parent == NULL) {
            return -1;
        }
        gHtml->paragraph = 1;
        start_cell_layout(cell, parent);
        if (check_rowspan_sub(cell, parent, above) < 0) {
            return -1;
        }
    } while ((above = Layout_CellAbove(row)) != NULL);
    return 0;
}

/* After a cell opens: while a cell above spans into its place, makes it that cell's continuation and opens the next
   one. Out: 0, or -1 when a cell has no row or there is no room for more. Name: from Monster Hunter 1's decomp
   (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00606160
s32 continue_rowspan_cells(void) {
    HtmlCell *cell;
    HtmlCell *row;
    HtmlCell *above;

    cell = &gHtml->cells[gHtml->curCell];
    row = cell->parent;
    if (row == NULL) {
        return -1;
    }
    above = find_rowspan_cell_above(cell);
    if (above == NULL) {
        return 0;
    }
    do {
        if (check_rowspan_sub(cell, row, above) < 0) {
            return -1;
        }
        if (SetTableData(HTML_CELL_TD) < 0) {
            return -1;
        }
        cell = &gHtml->cells[gHtml->curCell];
        row = cell->parent;
        if (row == NULL) {
            return -1;
        }
        start_cell_layout(cell, row);
    } while ((above = find_rowspan_cell_above(cell)) != NULL);
    return 0;
}
