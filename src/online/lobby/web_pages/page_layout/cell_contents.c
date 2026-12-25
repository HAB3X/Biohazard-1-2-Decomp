/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > page layout > cell_contents.c */
/* NETWK.BIN: the built-in web browser's layout of what is inside a table's cells (table_tags.c has the tags
   themselves), and the opening and closing of cells when a page leaves tags out. A cell's pen is the place where its
   next word goes. A ROWSPAN cell reaches down over several rows, a COLSPAN cell across several columns; the cells it
   covers are kept as a chain (spanPrev, spanNext) that carries it on. Words used: the measuring pass finds each cell's
   least width (minW, its longest word) and widest (maxW, all on one line); the layout and drawing passes then place and
   draw (parser.c). Sizes are in dots on the screen.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_cells.c.

   The names are those projects'; a #define gives the one the game's symbol lists use.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define Layout_RowSpanCell check_rowspan_sub
#define Layout_OpenCell SetTableData
#define Layout_BeforeOpen chack_TableTagClose
#define Html_TagTableEnd finish_table_tag
#define Html_ClearTableAttrs init_table_data
#define Html_ClearTrAttrs init_tr_data
#define Html_TagTrEnd finish_row_tag
#define Html_ClearTdAttrs init_td_data
#define Html_TagTdEnd finish_cell_tag
#define Layout_RowSpanCells open_cells_spanned_from_above
#define Layout_PopBackground pullTableImage
#define gCharClass D_005E4A10
#define Html_NoteBottom set_MAX_Y_SIZE
#define Layout_CellAlign set_align_data
#define Layout_NextLine next_line
#define Layout_CellWrap wrap_to_next_line_in_cell
#define Layout_CellWrapBefore tag_button_x_over_check_t
#define Layout_CellPlaceRun Disp_Text_t
#define Layout_NextLineEntry next_line_at
#define Layout_PenNewLine pos_cr
#define Layout_AddChar add_one_byte_char
#define Layout_AddNbsp add_nbsp_char
#define Layout_AddWideChar add_two_byte_char
#define Layout_CellText tagprintf_t

#include "capcom/html.h"
#include "html_math.h"
#include "capcom/browser.h"
#include "cell_contents_decls.h"

s32 Layout_RowSpanCells(HtmlCell *prev, HtmlCell *row);

/* Answers the number of the first (top) cell of a ROWSPAN chain, found by following each cell's link to the one
   above. Runs while a row of a page's table is laid out (Layout_RowSpanCell calls it). The "End" in the name is the
   chain's top end. Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074D4F0
u8 Layout_CellChainEnd(HtmlCell *cell) {
    u16 i;

    while ((i = cell->spanPrev) != 0) {
        cell = &gHtml->cells[i];
    }
    return cell->index;
}

/* Fills a cell of a row that a cell above reaches down into (ROWSPAN): it takes that cell's place, width and span, and
   is closed at once. Returns 0, or -1 when no table is open. Runs on every pass as the browser lays out a table row
   that sits under a ROWSPAN cell (open_cells_spanned_from_above and continue_rowspan_cells call it).
   Name: from Monster Hunter 2's decomp; the game's symbol lists call it check_rowspan_sub (the #define at the top).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074D540
s32 Layout_RowSpanCell(HtmlCell *cell, HtmlCell *row, HtmlCell *prev) {
    u8 end;
    HtmlCell *first;

    /* Measuring: join the chain, one row less to go. */
    if (gHtml->measure == HTML_PASS_MEASURE) {
        cell->rowSpan = prev->rowSpan - 1;
        cell->colSpan = prev->colSpan;
        cell->spanFirst = prev->spanFirst;
        cell->spanLast = prev->spanLast;
        cell->spanPrev = prev->index;
        prev->spanNext = cell->index;
    }
    cell->spanH = prev->spanH;
    end = Layout_CellChainEnd(cell);
    cell->w = prev->w;
    if (gHtml->measure == HTML_PASS_MEASURE) {
        cell->h = 0;
        cell->innerH = 0;
        cell->cellCount = 0;
        cell->minW = prev->minW;
        cell->sizeFlags = prev->sizeFlags;
    } else if (gHtml->measure == HTML_PASS_LAYOUT) {
        /* Laying out: the last row of the span grows to reach the span's bottom; the row is as tall as the cell. */
        if (cell->rowSpan == 1) {
            s32 cellBottom = cell->h + (cell->padding + (row->y + row->penY));
            s32 spanBottom = gHtml->cells[end].y + cell->spanH;
            if (cellBottom < spanBottom) {
                cell->h += (u16)(spanBottom - cellBottom);
            }
        }
        if (row->h < cell->h + cell->padding * 2) {
            row->h = cell->h + cell->padding * 2;
        } else {
            cell->h = row->h - cell->padding * 2;
        }
    } else if (gHtml->measure == HTML_PASS_DRAW) {
        if (row->h < cell->h + cell->padding * 2) {
            row->h = cell->h + cell->padding * 2;
        } else {
            cell->h = row->h - cell->padding * 2;
        }
    }
    /* Under the cell above; the row's next cell goes to the right. */
    cell->x = prev->x;
    cell->y = cell->padding + (row->y + row->penY);
    cell->penX = 0;
    cell->penY = 0;
    if (cell->colSpan == 0) {
        row->penX += (u16)(cell->spacing + (cell->w + cell->padding * 2));
        if (gHtml->measure == HTML_PASS_MEASURE) {
            row->minW += (u16)(cell->spacing + (cell->w + cell->padding * 2));
            row->cellCount++;
        }
    } else if (cell->spanLast != 0) {
        gHtml->spanCell = cell->spanFirst;
        first = &gHtml->cells[gHtml->spanCell];
        row->penX += (u16)(first->spacing + (first->w + first->padding * 2));
        if (gHtml->measure == HTML_PASS_MEASURE) {
            row->minW += (u16)(first->spacing + (first->w + first->padding * 2));
            row->cellCount++;
        }
    }
    /* Closed at once. */
    cell->open = 0;
    if (gHtml->tableDepth != 0) {
        gHtml->tableDepth--;
    } else {
        return -1;
    }
    return 0;
}

/* After a cell with COLSPAN: fills the cells it covers in its row (each carries it on). Returns 0, or -1 on an error.
   Runs on every pass when a cell's </TD> is read (Html_TagEndTd calls it), so a cell spread over several columns
   leaves no gap on the page.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074DC40
s32 Layout_CellColSpan(HtmlCell *cell) {
    HtmlCell *first;
    HtmlCell *row;
    s32 i;

    if (cell->colSpan != 0) {
        cell->spanFirst = gHtml->spanCell = gHtml->curCell;
        first = &gHtml->cells[gHtml->spanCell];
        /* One stand-in cell for each further column the cell covers. */
        for (i = 0; i < first->colSpan - 1; i++) {
            if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                return -1;
            }
            cell = &gHtml->cells[gHtml->curCell];
            row = cell->parent;
            if (row == NULL) {
                return -1;
            }
            /* Measuring: the stand-in copies the spanning cell's span, spacing and height, with no width of its own. */
            if (gHtml->measure == HTML_PASS_MEASURE) {
                cell->colNo = row->colNo;
                cell->rowNo = row->rowNo;
                cell->spanFirst = gHtml->spanCell;
                cell->colSpan = first->colSpan;
                cell->rowSpan = first->rowSpan;
                cell->border = row->border;
                cell->spacing = row->spacing;
                cell->padding = row->padding;
                cell->cellCount = 0;
                cell->minW = 0;
                cell->w = 0;
                cell->h = first->h;
                cell->innerH = first->innerH;
                cell->sizeFlags = first->sizeFlags;
            }
            /* Place it at the row's pen, then close it again: back to the row. */
            row->colNo++;
            cell->x = cell->padding + (row->x + row->penX);
            cell->y = cell->padding + (row->y + row->penY);
            cell->penX = 0;
            cell->penY = 0;
            gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
            cell = &gHtml->cells[gHtml->curCell];
            row = cell->parent;
            if (row == NULL) {
                return -1;
            }
            if (gHtml->tableDepth != 0) {
                gHtml->tableDepth--;
            } else {
                return -1;
            }
        }
        /* The last stand-in ends the span; the row's pen moves on by the spanning cell's whole width. */
        if (gHtml->measure == HTML_PASS_MEASURE) {
            cell->spanLast = 1;
        }
        row->penX += (u16)(first->spacing + (first->w + first->padding * 2));
        if (gHtml->measure == HTML_PASS_MEASURE) {
            row->minW += (u16)(first->spacing + (first->w + first->padding * 2));
            row->cellCount++;
        }
    }
    return 0;
}

/* Runs before <TABLE>, <TR>, <TH> or <TD> (kind) to keep the table whole when a page leaves tags out: it closes what
   the new one cannot be inside, and opens a missing <TABLE> or <TR>. Returns 0, or -1 on an error. Runs on every pass
   when one of those tags is read (the table tag handlers in table_tags.c call it), so a page with missing tags still
   shows its tables.
   i below is the number of the newest open cell: 0 when no table is open, 1 for the page's first table (the first
   cell a page opens is always a table). In both cases nothing is closed.
   Name: from Monster Hunter 2's decomp; the game's symbol lists call it chack_TableTagClose (the #define at the top).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074DF60
s32 Layout_BeforeOpen(u8 **cur, u8 *text, u8 kind) {
    HtmlCell *cell;
    u16 i;

    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    i = gHtml->curCell;
    cell = &gHtml->cells[i];
    switch (kind) {
    case HTML_CELL_TABLE:
        /* A new table: close an open table or row first (none open, or only the first table: nothing to close). */
        if (i < 2) {
            return 0;
        }
        if (cell->kind == HTML_CELL_TABLE) {
            if (cell->open) {
                Html_TagEndTable(cur, text);
            }
        } else if (cell->kind == HTML_CELL_TR) {
            if (cell->open) {
                Html_TagEndTr(cur, text);
            }
            Html_TagEndTable(cur, text);
        }
        break;
    case HTML_CELL_TR:
        /* A new row: open a table when none is open; close an open row or cell first. */
        if (i == 0) {
            Html_ClearTableAttrs();
            if (Layout_OpenCell(HTML_CELL_TABLE) < 0) {
                return -1;
            }
            Html_TagTableEnd(cur, text);
        } else if (i < 2) {
            /* Only the page's first table is open: nothing to close. */
            return 0;
        }
        if (cell->kind == HTML_CELL_TR) {
            if (cell->open) {
                Html_TagEndTr(cur, text);
            }
        } else if (cell->kind == HTML_CELL_TH || cell->kind == HTML_CELL_TD) {
            if (cell->open) {
                Html_TagEndTd(cur, text);
            }
            Html_TagEndTr(cur, text);
        }
        break;
    case HTML_CELL_TH:
        /* A new cell: open a table and a row when missing; close an open cell first. */
    case HTML_CELL_TD:
        if (i == 0) {
            Html_ClearTableAttrs();
            if (Layout_OpenCell(HTML_CELL_TABLE) < 0) {
                return -1;
            }
            Html_TagTableEnd(cur, text);
        }
        if (cell->kind == HTML_CELL_TABLE) {
            Html_ClearTrAttrs();
            if (Layout_OpenCell(HTML_CELL_TR) < 0) {
                return -1;
            }
            Html_TagTrEnd(cur, text);
        } else if (cell->kind == HTML_CELL_TH || cell->kind == HTML_CELL_TD) {
            if (cell->open) {
                Html_TagEndTd(cur, text);
            }
        }
        break;
    }
    return 0;
}

/* Runs before </TABLE>, </TR>, </TH> or </TD> (kind): closes what is still open inside it, and adds a missing <TR> or
   <TD>, so an empty table or row still has a cell. Returns 0, or -1 on an error. Runs on every pass when one of those
   end tags is read (Html_TagEndTable, Html_TagEndTr, Html_TagEndTd call it), so the player sees whole tables even when
   a page's maker left tags out.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074E230
s32 Layout_BeforeClose(u8 **cur, u8 *text, u8 kind) {
    HtmlCell *cell;
    HtmlCell *prev;

    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    switch (kind) {
    case HTML_CELL_TABLE:
        /* Closing a table: add a row and a cell to an empty one, then close the cell and row. */
        if (cell->kind == HTML_CELL_TABLE && cell->first == NULL) {
            Html_ClearTrAttrs();
            if (Layout_OpenCell(HTML_CELL_TR) < 0) {
                return -1;
            }
            Html_TagTrEnd(cur, text);
            Html_ClearTdAttrs();
            if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                return -1;
            }
            Html_TagTdEnd(cur, text);
        }
        if (cell->kind == HTML_CELL_TR && cell->first == NULL) {
            Html_ClearTdAttrs();
            if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                return -1;
            }
            Html_TagTdEnd(cur, text);
            gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
            cell = &gHtml->cells[gHtml->curCell];
        }
        if (cell->kind == HTML_CELL_TH || cell->kind == HTML_CELL_TD) {
            Html_TagEndTd(cur, text);
            gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
            cell = &gHtml->cells[gHtml->curCell];
        }
        if (cell->kind == HTML_CELL_TR) {
            Html_TagEndTr(cur, text);
        }
        break;
    case HTML_CELL_TR:
        /* Closing a row: in an empty table add a row (<TR>); in a table that has rows and is still open, close the
           table. Then carry on cells from the row above (ROWSPAN), and close an open cell. */
        if (cell->kind == HTML_CELL_TABLE) {
            if (cell->first == NULL) {
                Html_ClearTrAttrs();
                if (Layout_OpenCell(HTML_CELL_TR) < 0) {
                    return -1;
                }
                Html_TagTrEnd(cur, text);
                gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
                cell = &gHtml->cells[gHtml->curCell];
            } else if (cell->open) {
                Html_TagEndTable(cur, text);
            }
        }
        if (cell->kind == HTML_CELL_TR && (prev = Layout_CellAbove(cell)) != NULL) {
            if (Layout_RowSpanCells(prev, cell) < 0) {
                return -1;
            }
            gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
            cell = &gHtml->cells[gHtml->curCell];
        }
        if (cell->kind == HTML_CELL_TH || cell->kind == HTML_CELL_TD) {
            Html_TagEndTd(cur, text);
        }
        break;
    case HTML_CELL_TH:
        /* Closing a cell: add a row and cell to an empty table, close a table that has rows and is still open, add a
           cell to an empty row. */
    case HTML_CELL_TD:
        if (cell->kind == HTML_CELL_TABLE) {
            if (cell->first == NULL) {
                Html_ClearTrAttrs();
                if (Layout_OpenCell(HTML_CELL_TR) < 0) {
                    return -1;
                }
                Html_TagTrEnd(cur, text);
                Html_ClearTdAttrs();
                if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                    return -1;
                }
                Html_TagTdEnd(cur, text);
            } else if (cell->open) {
                Html_TagEndTable(cur, text);
            }
        } else if (cell->kind == HTML_CELL_TR) {
            Html_ClearTdAttrs();
            if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                return -1;
            }
            Html_TagTdEnd(cur, text);
        }
        break;
    }
    return 0;
}

/* Closes every table, row and cell still open (at the page's end or on an error). Returns 0, or -1 on an error.
   Runs on every pass when the page's text ends (Html_ReadQuotedText calls it).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074E760
s32 Html_CloseTables(u8 **cur, u8 *text) {
    u8 depth;

    while ((depth = gHtml->tableDepth) != 0) {
        gHtml->curCell = gHtml->cellStack[depth];
        switch (gHtml->cells[gHtml->curCell].kind) {
        case HTML_CELL_TABLE:
            if (Html_TagEndTable(cur, text) < 0) {
                return -1;
            }
            break;
        case HTML_CELL_TR:
            if (Html_TagEndTr(cur, text) < 0) {
                return -1;
            }
            break;
        case HTML_CELL_TH:
        case HTML_CELL_TD:
            if (Html_TagEndTd(cur, text) < 0) {
                return -1;
            }
            break;
        default:
            return -1;
        }
    }
    return 0;
}

/* Draws a cell's box and its background: the picture or colour on top of the list of backgrounds (bgStack, one for
   each open table and cell, the newest on top). It draws only on the drawing pass and not in a frame (a page shown
   inside another). A cell with no width or height draws nothing but still takes its background off the list. Runs
   when a cell's </TD> is read (Html_TagEndTd calls it); the player sees the cell's box and colour.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074F6C0
void Layout_DrawCellBox(HtmlCell *cell) {
    HtmlCell *parent;
    u16 bottom;
    s32 color;
    u8 border;
    char *background;

    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        if (cell->w != 0 && cell->h != 0) {
            parent = cell->parent;
            if (parent != NULL && parent->parent != NULL) {
                border = parent->parent->border != 0;
                if (cell->rowSpan == 0) {
                    bottom = cell->padding + (cell->y + cell->h);
                } else {
                    bottom = cell->padding + (cell->y + cell->spanH);
                }
                color = cell->bgColor;
                if (color < 0) {
                    color = parent->bgColor;
                }
                background = Layout_PopBackground();
                Draw_Table(cell->x - cell->padding, cell->y - cell->padding,
                           cell->padding + (cell->x + cell->w), bottom, cell->depth, color, border,
                           (u8 *)background);
            }
        } else {
            Layout_PopBackground();
        }
    }
}

/* Skips the spaces at text while the cell's line is still empty and the cell is not <PRE> (text kept as typed). Returns
   where the words start. Runs as a cell's words are laid out (Layout_CellText calls it), so a line never starts with
   a space.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074F800
u8 *Layout_CellSkipSpaces(u8 *text) {
    u8 byte;

    if (gHtml->cellPen.lineUsed == 0 && !(gHtml->cells[gHtml->curCell].flags & HTML_FLAG_PRE)) {
        while (!(byte = *text) == 0 && (gCharClass[byte] & HTML_CHAR_BLANK)) {
            text++;
        }
    }
    return text;
}

/* Lays out an <HR> (a line across) in a cell; on the measuring pass it widens the cell. Runs when an <HR> inside a
   table is read (Layout_Rule calls it); the player sees a line across the cell, with 10 dots of room above and below.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074F890
void Layout_CellRule(s32 center) {
    HtmlCell *cell;
    HtmlLine *line;
    u16 x;
    u16 *w;
    u16 y;
    u16 ind;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        /* The line's width: none given is the whole view on the layout pass and the cell's room on the drawing pass;
           at least 2 dots. */
        x = gHtml->cellPen.runX + (cell->indent + gHtml->cellPen.left);
        w = &gHtml->hrWidth;
        if (*w == 0) {
            if (gHtml->measure != HTML_PASS_DRAW) {
                *w = PAGE_VIEW_W;
            } else {
                *w = gHtml->cellPen.wrapW - cell->indent;
            }
        } else if (*w < 2) {
            *w = 2;
        }
        /* 10 dots of room above, the line (drawn only on the drawing pass, not in a frame), 10 dots below. */
        gHtml->cellPen.runY += 10;
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            if (center != 0) {
                x += cell->alignX;
            }
            y = gHtml->cellPen.runY + (cell->valignY + gHtml->cellPen.h);
            Draw_Rule(x, y, x + gHtml->hrWidth, y + gHtml->hrSize);
        }
        gHtml->cellPen.runY += gHtml->hrSize + 10;
        gHtml->cellPen.y = gHtml->cellPen.runY;
        Html_NoteBottom(&gHtml->cellPen);
        /* Laying out: the line's entry is as wide as the rule and as tall as it plus the 20 dots of room. */
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            line->w = x + gHtml->hrWidth;
            line->h = gHtml->hrSize + 20;
            cell->textH = gHtml->cellPen.y;
        }
        /* Forget the rule's thickness and go on to a new line. */
        gHtml->hrSize = 0;
        Layout_CellAlign(cell);
        Layout_NextLine();
        Layout_CellAlign(cell);
        return;
    }
    /* Measuring: the cell is at least as wide as the rule. */
    ind = cell->indent;
    Html_MaxU16(&cell->minW, ind + gHtml->hrWidth);
    Html_MaxU16(&cell->maxW, ind + gHtml->hrWidth);
}

/* Before something w dots wide in a cell (a picture, a box): starts a new line unless it fits (or the cell is NOWRAP),
   and moves the place it is given (xPtr and yPtr, across and down) to where it goes. On the measuring pass it widens
   the cell. Runs when a form box is laid out in a table cell (wrap_before_item calls it for Layout_Input).
   Name: from Monster Hunter 2's decomp; the game's symbol lists call it tag_button_x_over_check_t (the #define).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074FB70
void Layout_CellWrapBefore(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr) {
    s32 width = w;
    u16 x;
    u16 end;
    HtmlCell *cell;
    u16 base = 0;

    x = *xPtr;
    end = x + width;
    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        if (gHtml->measure == HTML_PASS_DRAW) {
            *xPtr = x + cell->alignX;
            x = *xPtr;
            end = x + width;
        }
        if (!(cell->flags & HTML_FLAG_NOWRAP)) {
            if (gHtml->cellPen.x != 0 && gHtml->cellPen.wrapW < end) {
                *xPtr = Layout_CellWrap(cell, linePtr, x);
                if (gHtml->measure == HTML_PASS_DRAW) {
                    base = cell->valignY;
                }
                *yPtr = gHtml->cellPen.runY + (base + gHtml->cellPen.h);
            } else {
                *xPtr += gHtml->cellPen.left;
                *yPtr += gHtml->cellPen.h + cell->valignY;
            }
        } else {
            *xPtr += gHtml->cellPen.left;
            *yPtr += gHtml->cellPen.h + cell->valignY;
        }
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            cell->textH = gHtml->cellPen.y;
        }
    } else if (!(cell->flags & HTML_FLAG_NOWRAP) && cell->minW < end) {
        cell->minW = end;
    }
}

/* Lays out the box of a drop-down list (</SELECT>) in a cell; on the measuring pass it widens the cell. Runs when a
   </SELECT> inside a table is read (Layout_SelectEnd calls it); the player sees the list's box. The box is 8 dots for
   each letter of its widest choice (selectWidth) plus 24 dots for its edges and arrow, and 20 dots tall.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074FFA0
void Layout_CellSelectEnd(void) {
    HtmlLine *line;
    HtmlCell *cell;
    u16 x;
    u16 runStart;
    u16 off;
    u16 y;
    u16 ind;
    s32 bottom;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        /* A new line first when the box would not fit (unless the cell is NOWRAP). */
        runStart = gHtml->cellPen.runX;
        x = cell->indent + runStart;
        if (!(cell->flags & HTML_FLAG_NOWRAP)) {
            if (runStart != 0 && gHtml->cellPen.wrapW < x + (gHtml->selectWidth * 8 + 24)) {
                x = Layout_CellWrap(cell, &line, x);
            } else {
                x += gHtml->cellPen.left;
            }
        } else {
            x += gHtml->cellPen.left;
        }
        /* The pen moves past the box; the drawing pass draws it (not in a frame). */
        gHtml->cellPen.x += gHtml->selectWidth * 8 + 24;
        gHtml->cellPenX += gHtml->selectWidth * 8 + 24;
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            off = cell->alignX;
            x += off;
            y = gHtml->cellPen.h + (cell->valignY + gHtml->cellPen.runY);
            bottom = y + line->h;
            Draw_SelectEnd(x, bottom - 20, off + (gHtml->cellPen.x + (cell->indent + gHtml->cellPen.left)), bottom);
        }
        /* Laying out: the line is at least the box's 20 dots tall. */
        gHtml->cellPen.runX = gHtml->cellPen.x;
        gHtml->cellPen.lineUsed = 1;
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            if (line->h < 20) {
                line->h = 20;
            }
            cell->textH = gHtml->cellPen.y;
        }
    } else {
        /* Measuring: the cell's widest grows by the box; its least width is at least the box (all of the line in a
           NOWRAP cell). */
        ind = cell->indent;
        gHtml->cellPenX += gHtml->selectWidth * 8 + 24;
        gHtml->cellPen.lineUsed = 1;
        if (cell->maxW < ind + gHtml->cellPenX) {
            cell->maxW = ind + gHtml->cellPenX;
        }
        if (cell->flags & HTML_FLAG_NOWRAP) {
            if (cell->minW < cell->maxW) {
                cell->minW = cell->maxW;
            }
        } else if (cell->minW < ind + gHtml->selectWidth * 8 + 24) {
            cell->minW = ind + gHtml->selectWidth * 8 + 24;
        }
    }
}

/* Lays out an <IMG> picture in a cell and draws it; on the measuring pass it widens the cell. Runs when an <IMG> inside
   a table is read (Layout_Image calls it); the player sees the picture in the cell.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007502F0
void Layout_CellImage(void) {
    HtmlLine *line;
    HtmlCell *cell;
    u16 base = 0;
    u16 x;
    u16 ind;
    u16 runStart;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        /* A new line first when the picture would not fit (unless the cell is NOWRAP). */
        runStart = gHtml->cellPen.runX;
        x = cell->indent + runStart;
        if (!(cell->flags & HTML_FLAG_NOWRAP)) {
            if (runStart != 0 && gHtml->cellPen.wrapW < x + gHtml->imgWidth) {
                x = Layout_CellWrap(cell, &line, x);
            } else {
                x += gHtml->cellPen.left;
            }
        } else {
            x += gHtml->cellPen.left;
        }
        /* Drawing: move it for the cell's alignment. Then place (and on the drawing pass draw) it, and move the pen
           past it. */
        if (gHtml->measure == HTML_PASS_DRAW) {
            x += cell->alignX;
            base = cell->valignY;
        }
        Layout_DrawImage(x, gHtml->cellPen.runY + (base + gHtml->cellPen.h), line);
        gHtml->cellPen.runX = gHtml->cellPen.x = gHtml->cellPen.runX + gHtml->imgWidth;
        gHtml->cellPenX += gHtml->imgWidth;
        gHtml->cellPen.lineUsed += gHtml->imgWidth;
        /* Laying out: the line is at least as wide as the pen went and as tall as the picture. */
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            Html_MaxU16(&line->w, gHtml->cellPen.x);
            if (line->h < gHtml->imgHeight) {
                line->h = gHtml->imgHeight;
            }
            cell->textH = gHtml->cellPen.y;
        }
    } else {
        /* Measuring: the cell's widest grows by the picture; its least width is at least the picture (all of the line
           in a NOWRAP cell). */
        ind = cell->indent;
        gHtml->cellPenX += gHtml->imgWidth;
        gHtml->cellPen.lineUsed += gHtml->imgWidth;
        if (cell->maxW < ind + gHtml->cellPenX) {
            cell->maxW = ind + gHtml->cellPenX;
        }
        if (cell->flags & HTML_FLAG_NOWRAP) {
            if (cell->minW < cell->maxW) {
                cell->minW = cell->maxW;
            }
        } else if (cell->minW < ind + gHtml->imgWidth) {
            cell->minW = ind + gHtml->imgWidth;
        }
    }
}

/* Draws the run of words just laid out (the words of one line waiting in gHtml->line) at the cell's pen, moved for
   the cell's alignment. It does something only on the drawing pass. Runs each time a line in a table cell ends
   (Layout_CellBreakLine calls it); the player sees the line's words.
   Name: from Monster Hunter 2's decomp; the game's symbol lists call it Disp_Text_t (the #define at the top).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00750610
void Layout_CellPlaceRun(HtmlLine *line) {
    HtmlCell *cell;
    u16 x;

    if (gHtml->measure == HTML_PASS_DRAW) {
        cell = &gHtml->cells[gHtml->curCell];
        x = gHtml->cellPen.runX + (cell->indent + gHtml->cellPen.left);
        Layout_CellAlign(cell);
        x += cell->alignX;
        Layout_DrawRun(x, gHtml->cellPen.runY + (cell->valignY + gHtml->cellPen.h), line);
    }
}

/* Starts a new line in a cell: first draws the words waiting for the line (Layout_CellPlaceRun), then moves the pen to
   the next line. Runs when a cell's words reach its width (Layout_CellText calls it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007507D0
void Layout_CellBreakLine(HtmlLine **linePtr) {
    HtmlCell *cell;

    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*linePtr)->w = gHtml->cellPen.x;
    }
    gHtml->pen.runW = gHtml->cellPen.x - gHtml->cellPen.runX;
    gHtml->line[gHtml->lineLen] = 0;
    Layout_CellPlaceRun(*linePtr);
    gHtml->lineLen = 0;
    Layout_PenNewLine(&gHtml->cellPen, linePtr);
    Layout_NextLineEntry(linePtr);
    Html_NoteBottom(&gHtml->cellPen);
    Layout_CellAlign(cell);
}

/* Lays words out in a cell: from the cell's pen, starting a new line when the cell's width is reached. On the measuring
   pass it only notes the cell's least and widest widths; in a <PRE> or NOWRAP cell the least width becomes the widest,
   as its lines never break. Returns -1 on the layout and drawing passes when there is nothing to lay out, else 0
   (measuring always returns 0). Two spaces in a row count as one outside <PRE>. Runs for the text of each table cell
   (tagoutprintf3, tagoutprintf4_t and the other text writers call it); the player sees the cell's words.
   Name: from Monster Hunter 2's decomp; the game's symbol lists call it tagprintf_t (the #define at the top).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007508E0
s32 Layout_CellText(u8 *text, HtmlLine **linePtr) {
    HtmlCell *cell;
    u8 *pos;
    u8 space;
    u16 indent;

    cell = &gHtml->cells[gHtml->curCell];
    pos = Layout_CellSkipSpaces(text);
    space = 0;
    indent = cell->indent;
    /* Laying out and drawing: each letter in turn, a new line when it would not fit. */
    if (gHtml->measure != HTML_PASS_MEASURE) {
        if (*pos == 0) {
            return -1;
        }
        gHtml->paragraph = 0;
        for (; *pos != 0; pos++) {
            if (*pos == ' ' || *pos == '\t') {
                if (space != 0 && !(cell->flags & HTML_FLAG_PRE)) {
                    continue;
                }
            }
            if (*pos == ' ' || *pos == '\t') {
                space = 1;
            } else {
                space = 0;
            }
            /* A Japanese letter (two bytes, a whole letter wide). */
            if (gCharClass[*pos] & HTML_CHAR_SJIS_LEAD) {
                if (cell->flags == 0 && gHtml->cellPen.wrapW < gHtml->charW + (indent + gHtml->cellPen.x)) {
                    Layout_CellBreakLine(linePtr);
                }
                Layout_AddWideChar(&pos, &gHtml->cellPen);
                gHtml->cellPen.lineUsed += gHtml->charW;
            } else if (*pos == HTML_CHAR_NBSP) {
                /* A space that must not start a new line. */
                if (gHtml->cellPen.wrapW < gHtml->halfW + (indent + gHtml->cellPen.x)) {
                    Layout_CellBreakLine(linePtr);
                }
                Layout_AddNbsp(&pos, &gHtml->cellPen);
                gHtml->cellPen.lineUsed += gHtml->halfW;
            } else {
                /* Any other letter (half as wide). */
                if (cell->flags == 0 && gHtml->cellPen.wrapW < gHtml->halfW + (indent + gHtml->cellPen.x)) {
                    Layout_CellBreakLine(linePtr);
                    pos = Layout_CellSkipSpaces(pos);
                    if (*pos == 0) {
                        break;
                    }
                }
                Layout_AddChar(&pos, &gHtml->cellPen);
                gHtml->cellPen.lineUsed += gHtml->halfW;
            }
            if (gHtml->measure == HTML_PASS_LAYOUT) {
                Html_MaxU16(&(*linePtr)->h, gHtml->charW);
            }
        }
    } else {
        /* Measuring: the widest letter is the least width; all of them on one line the widest. */
        for (; *pos != 0; pos++) {
            if (*pos == ' ' || *pos == '\t') {
                if (space != 0 && !(cell->flags & HTML_FLAG_PRE)) {
                    continue;
                }
            }
            if (*pos == ' ' || *pos == '\t') {
                space = 1;
            } else {
                space = 0;
            }
            if (gCharClass[*pos] & HTML_CHAR_SJIS_LEAD) {
                if (cell->flags == 0) {
                    Html_MaxU16(&cell->minW, indent + gHtml->charW);
                }
                gHtml->cellPenX += gHtml->charW;
                gHtml->cellPen.lineUsed += gHtml->charW;
                pos++;
            } else {
                if (cell->flags == 0) {
                    Html_MaxU16(&cell->minW, indent + gHtml->halfW);
                }
                gHtml->cellPenX += gHtml->halfW;
                gHtml->cellPen.lineUsed += gHtml->halfW;
            }
        }
        Html_MaxU16(&cell->maxW, indent + gHtml->cellPenX);
        if (cell->flags != 0) {
            Html_MaxU16(&cell->minW, cell->maxW);
        }
    }
    return 0;
}
