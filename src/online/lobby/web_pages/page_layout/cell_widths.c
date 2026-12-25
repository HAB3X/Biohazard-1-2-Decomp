/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > page layout > cell_widths.c */
/* NETWK.BIN: the widths of a web page table's columns. The lobby shows some screens as web pages (HTML: text with tags
   such as <TABLE>, <TR> for a row and <TD> for a cell). Before it draws a table, the page reader measures what is in
   each cell (its narrowest width, where text breaks at every space, and its widest, with no breaks), works out where
   each column's edge goes, and shares any room left over between the columns. Widths and places are in screen dots. A
   column edge with HTML_SIZE_WIDTH set comes from a WIDTH the page gave, and does not move; one with HTML_SIZE_SPANNED
   is inside a cell that spans several columns (COLSPAN).

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_cells.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_math.h"
#include "capcom/arena.h"
#include "capcom/browser.h"
#include "capcom/libc.h"

void Layout_SpreadColumns(HtmlCell *table, HtmlCol *minCols, HtmlCol *maxCols, s32 n);

/* Code note (match:): the original used other compiler settings for this one function (the pragma lines). */
#pragma push
#pragma optimization_level 4
/* Answers the cell of the row above, in the same column, when it spans down into this row (ROWSPAN 2 or more), else
   0 (none). The page reader uses it on every pass when a table row ends (Layout_BeforeClose and
   open_cells_spanned_from_above call it). Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074D9C0
// src: MH1 0x00606000
HtmlCell *Layout_CellAbove(HtmlCell *cell) {
    HtmlCell *walk;
    u8 col;

    if (cell->above == NULL) {
        return NULL;
    }
    walk = cell->above->first;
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
    return NULL;
}

/* Merges one row's column edges (row) into the table's (acc), both n long, so every edge ends up where the widest row
   needs it. A fixed edge (marked HTML_SIZE_WIDTH: from a WIDTH the page gave) wins: when the two disagree, the columns
   after the moved edge move with it. A row's edge inside a COLSPAN cell (marked HTML_SIZE_SPANNED) is never moved right
   to meet the table's: the spanning cell's last edge carries the width. Layout_MeasureColumns calls it for each row,
   once for the narrowest widths and once for the widest, when a table ends (</TABLE>). Name: from
   Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0074EDD0
void Layout_MergeColumns(HtmlCol *acc, HtmlCol *row, s32 n) {
    s32 i;
    s32 j;
    u16 shift;

    for (i = 0; i < n; i++) {
        /* The table's edge is fixed. If the row's is fixed too, the one further left moves right to the other, and
           everything after it with it. */
        if (acc[i].flags & HTML_SIZE_WIDTH) {
            if (row[i].flags & HTML_SIZE_WIDTH) {
                if (acc[i].x < row[i].x) {
                    shift = row[i].x - acc[i].x;
                    for (j = i; j < n; j++) {
                        acc[j].x += shift;
                    }
                } else if (row[i].x < acc[i].x && !(row[i].flags & HTML_SIZE_SPANNED)) {
                    shift = acc[i].x - row[i].x;
                    for (j = i; j < n; j++) {
                        row[j].x += shift;
                    }
                }
            } else {
                /* The table's edge is fixed, the row's is not: move the row's edge to it, back (stopping at the row's
                   next fixed edge) or on (with everything after it). */
                if (acc[i].x < row[i].x) {
                    shift = row[i].x - acc[i].x;
                    for (j = i; j < n; j++) {
                        if (row[j].flags & HTML_SIZE_WIDTH) {
                            break;
                        }
                        row[j].x -= shift;
                    }
                } else if (row[i].x < acc[i].x && !(row[i].flags & HTML_SIZE_SPANNED)) {
                    shift = acc[i].x - row[i].x;
                    for (j = i; j < n; j++) {
                        row[j].x += shift;
                    }
                }
            }
        } else {
            /* The row's edge is fixed, the table's is not: move the table's edge to it, push the edges after it along
               (up to the next fixed one, which then moves everything after it), and take the row's flags. */
            if (row[i].flags & HTML_SIZE_WIDTH) {
                if (acc[i].x < row[i].x) {
                    acc[i].x += (u16)(row[i].x - acc[i].x);
                    for (j = i + 1; j < n; j++) {
                        if (acc[j].x >= acc[j - 1].x) {
                            break;
                        }
                        if (acc[j].flags & HTML_SIZE_WIDTH) {
                            shift = acc[j - 1].x - acc[j].x;
                            for (; j < n; j++) {
                                acc[j].x += shift;
                            }
                            break;
                        }
                        acc[j].x = acc[j - 1].x;
                    }
                    acc[i].flags = row[i].flags;
                } else if (row[i].x < acc[i].x) {
                    shift = acc[i].x - row[i].x;
                    for (j = i; j < n; j++) {
                        if (acc[j].flags & HTML_SIZE_WIDTH) {
                            break;
                        }
                        acc[j].x -= shift;
                    }
                    acc[i].flags = row[i].flags;
                }
            } else {
                /* Neither is fixed: the one further left moves right to the other, with everything after it. */
                if (acc[i].x < row[i].x) {
                    shift = row[i].x - acc[i].x;
                    for (j = i; j < n; j++) {
                        acc[j].x += shift;
                    }
                } else if (row[i].x < acc[i].x && !(row[i].flags & HTML_SIZE_SPANNED)) {
                    shift = acc[i].x - row[i].x;
                    for (j = i; j < n; j++) {
                        row[j].x += shift;
                    }
                }
            }
        }
    }
}

/* Works out a table's column widths, from its first row (row) on the pass given by measure: measures every row's cells,
   merges them into the narrowest and widest edge lists, shares the table's room between the columns, then gives each
   cell its place and width. Answers the columns' total width in dots, or 0 when this is not the right pass, row is not
   the first row, the table has more than HTML_COLS (32) columns, or a spanning cell reaches past the row's last cell.
   Runs when the page reader reads a table's </TABLE> (Html_TagEndTable calls it); the player sees the table's
   columns line up.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u16 Layout_MeasureColumns(HtmlCell *row, s32 measure) {
    HtmlCol minCols[HTML_COLS];
    HtmlCol maxCols[HTML_COLS];
    HtmlCol rowMin[HTML_COLS];
    HtmlCol rowMax[HTML_COLS];
    HtmlCell *curRow;
    s32 n;
    u16 xmin;
    u16 spanMin;
    u16 xmax;
    u16 spanMax;
    HtmlCell *cell;
    s32 i;
    s32 k;
    u16 wmin;
    u16 wmax;
    u16 x;

    if (gHtml->measure != measure) {
        return 0;
    }
    if (row->rowNo != 0) {
        return 0;
    }
    memset(minCols, 0, sizeof(minCols));
    memset(maxCols, 0, sizeof(maxCols));
    /* Every row: the edges its cells need at their narrowest (rowMin) and widest (rowMax). Each cell adds its gap
       (spacing plus padding on both sides). */
    curRow = row;
    n = 0;
    do {
        memset(rowMin, 0, sizeof(rowMin));
        memset(rowMax, 0, sizeof(rowMax));
        i = 0;
        xmin = xmax = 0;
        cell = curRow->first;
        if (cell != NULL) {
            do {
                /* A cell spanning several columns: share its width out evenly, marking the inner edges as spanned. */
                if (cell->colSpan > 1) {
                    wmin = wmax = 0;
                    spanMin = cell->minW;
                    spanMax = cell->maxW;
                    if (spanMin) {
                        wmin = (cell->minW - (cell->colSpan - 1) * (cell->spacing + cell->padding * 2)) / cell->colSpan;
                    }
                    if (spanMax) {
                        wmax = (spanMax - (cell->colSpan - 1) * (cell->spacing + cell->padding * 2)) / cell->colSpan;
                    }
                    if (wmin > wmax || (cell->sizeFlags & HTML_SIZE_WIDTH)) {
                        wmax = wmin;
                        spanMax = spanMin;
                    }
                    spanMin += xmin;
                    spanMax += xmax;
                    for (k = 0; k < cell->colSpan - 1; k++) {
                        xmin += (u16)(wmin + (row->spacing + row->padding * 2));
                        xmax += (u16)(wmax + (row->spacing + row->padding * 2));
                        rowMin[i].x = xmin;
                        rowMin[i].flags = HTML_SIZE_SPANNED;
                        rowMax[i].x = xmax;
                        rowMax[i].flags = cell->sizeFlags | HTML_SIZE_SPANNED;
                        cell = cell->next;
                        if (cell == NULL) {
                            return 0;
                        }
                        if (++i >= HTML_COLS) {
                            return 0;
                        }
                    }
                    xmin = spanMin + (row->spacing + row->padding * 2);
                    rowMin[i].x = xmin;
                    rowMin[i].flags = cell->sizeFlags;
                    xmax = spanMax + (row->spacing + row->padding * 2);
                    rowMax[i].x = xmax;
                    rowMax[i].flags = cell->sizeFlags;
                } else {
                    /* A one-column cell: its narrowest and widest edges (a fixed width uses its narrowest for both).
                       The narrowest edge is marked fixed (HTML_SIZE_WIDTH): a cell can never be narrower than its
                       longest word, so the merge only pushes that edge right, never back. */
                    wmin = cell->minW + (row->spacing + row->padding * 2);
                    wmax = cell->maxW + (row->spacing + row->padding * 2);
                    if (wmin > wmax || (cell->sizeFlags & HTML_SIZE_WIDTH)) {
                        wmax = wmin;
                    }
                    xmin += wmin;
                    xmax += wmax;
                    rowMin[i].x = xmin;
                    rowMin[i].flags = HTML_SIZE_WIDTH;
                    rowMax[i].x = xmax;
                    rowMax[i].flags = cell->sizeFlags;
                }
                if (++i >= HTML_COLS) {
                    return 0;
                }
                cell = cell->next;
            } while (cell != NULL);
        }
        /* Keep the most columns any row has, and merge this row into the table's edges. */
        if (n < i) {
            n = i;
        }
        Layout_MergeColumns(minCols, rowMin, n);
        Layout_MergeColumns(maxCols, rowMax, n);
        curRow = curRow->next;
    } while (curRow != NULL);
    /* Share the table's spare room between the columns. */
    Layout_SpreadColumns(row->parent, minCols, maxCols, n);
    /* Every row again: give each cell its place and width from the final edges (a spanning cell takes all its
       columns). */
    curRow = row;
    do {
        i = 0;
        x = 0;
        cell = curRow->first;
        if (cell != NULL) {
            xmin = cell->x;
            do {
                if (cell->colSpan) {
                    i += cell->colSpan - 1;
                }
                cell->x = xmin;
                cell->w = minCols[i].x - x - (row->spacing + row->padding * 2);
                xmin += (u16)(minCols[i].x - x);
                x = minCols[i].x;
                if (cell->colSpan) {
                    for (k = 0; k < cell->colSpan - 1; k++) {
                        if (cell->next == NULL) {
                            break;
                        }
                        cell = cell->next;
                    }
                }
                cell = cell->next;
                i++;
            } while (cell != NULL);
        }
        curRow = curRow->next;
    } while (curRow != NULL);
    return minCols[n - 1].x;
}

/* Places a form field (a text box, button, tick box or picture button) w wide in the current table cell. While the page
   is measured it adds the field's box to the cell's widest and narrowest widths; on the later passes it lays the field
   out (Layout_Input). Text and password boxes are w letters of 8 dots plus 8 (at least 8 letters); submit and reset
   buttons the same (at least 2); radio buttons and tick boxes 20 dots; a picture button w dots. Runs on every pass when
   the page reader reaches a form field inside a table (Layout_InputEnd calls it); the player sees the field in its
   cell. Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Layout_CellInput(u16 w) {
    u16 base = 0;
    u16 x;
    HtmlCell *cell;
    u16 boxW = 0;
    u16 ind;

    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        x = cell->indent + gHtml->cellPen.runX;
        /* Code note (FAKEMATCH, a stand-in that is not the original's code): base is already 0, so this test changes
         * nothing in the game. It is kept only so the program comes out the same as the original. The other cell
         * functions take base from the cell's up-and-down alignment (valignY) here; what the original had is not
         * known. */
        if (gHtml->measure == HTML_PASS_DRAW) {
            base = 0;
        }
        Layout_Input(x, base + gHtml->cellPen.runY, &gHtml->cellPen.runX, &gHtml->cellPen.x, w);
        return;
    }
    /* Measuring: the field's width in dots, by its kind. */
    ind = cell->indent;
    switch (gHtml->input.type) {
    case HTML_INPUT_TEXT:
    case HTML_INPUT_PASSWORD:
        if (w < 8) {
            w = 8;
        }
        boxW = w * 8 + 8;
        break;
    case HTML_INPUT_SUBMIT:
    case HTML_INPUT_RESET:
        if (w < 2) {
            w = 2;
        }
        boxW = w * 8 + 8;
        break;
    case HTML_INPUT_RADIO:
    case HTML_INPUT_CHECKBOX:
        boxW = 20;
        break;
    case HTML_INPUT_IMAGE:
        boxW = w;
        break;
    }
    /* Add it to the line, and grow the cell's widest and narrowest widths to hold it (with NOWRAP, the cell never
       breaks the line, so its narrowest is its widest). */
    gHtml->cellPenX += boxW;
    gHtml->cellPen.lineUsed = 1;
    if (cell->maxW < ind + gHtml->cellPenX) {
        cell->maxW = ind + gHtml->cellPenX;
    }
    if (cell->flags & HTML_FLAG_NOWRAP) {
        if (cell->minW < cell->maxW) {
            cell->minW = cell->maxW;
        }
    } else if (cell->minW < ind + boxW) {
        cell->minW = ind + boxW;
    }
}

/* Gives a table's spare room to its columns. The table is as wide as its WIDTH, else as its widest content. Each column
   gets a share of the room past the narrowest widths, by how wide it would like to be, up to that wide; what is left
   after that goes round again, and last to every column that may grow. minCols then holds the final edges. Name: from
   Monster Hunter 2's decomp.
   Called while the lobby's web browser lays out a table.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Layout_SpreadColumns(HtmlCell *table, HtmlCol *minCols, HtmlCol *maxCols, s32 n) {
    u16 widest;
    u16 least;
    u8 cnt;
    u16 room;
    u16 minW[HTML_COLS];
    u16 share;
    u16 used;
    u16 prevMax;
    u16 given;
    u16 maxW[HTML_COLS];
    u16 total;
    u16 prevMin;
    s32 i;

    /* The room inside the table's border and spacing. With no room past the narrowest widths, stop. */
    total = 0;
    if (!(table->sizeFlags & HTML_SIZE_WIDTH)) {
        table->w = maxCols[n - 1].x + (table->border + table->spacing) * 2;
    }
    room = table->w - (table->border + table->spacing) * 2;
    if (minCols[n - 1].x == 0) {
        return;
    }
    least = minCols[n - 1].x - table->spacing;
    if (room <= least) {
        return;
    }
    share = room - least;
    room = share;
    /* Each column's narrowest and widest width (from the edge lists). */
    prevMin = prevMax = 0;
    for (i = 0; i < n; i++) {
        if (prevMin < minCols[i].x) {
            minW[i] = minCols[i].x - prevMin;
        } else {
            minW[i] = 0;
        }
        prevMin = minCols[i].x;
        if (prevMax < maxCols[i].x) {
            maxW[i] = maxCols[i].x - prevMax;
        } else {
            maxW[i] = 0;
        }
        prevMax = maxCols[i].x;
    }
    for (i = 0; i < n; i++) {
        if (minW[i] <= maxW[i]) {
            total += maxW[i];
        }
    }
    if (total == 0) {
        total = n;
    }
    /* The first share: by each column's widest width (total adds up the widest widths), never past it. */
    cnt = 0;
    used = given = 0;
    for (i = 0; i < n; i++) {
        widest = maxW[i];
        if (minW[i] <= widest) {
            share = room - (total - widest) * room / total;
            /* Code note: the new width is written to minW[i] each time, as in the original, so the program comes out
               the same (here and in the loop below). */
            if (widest <= share + minW[i]) {
                used += (u16)(share + minW[i] - widest);
                minW[i] = widest;
            } else if (share != 0) {
                minW[i] += share;
                cnt++;
                given += widest;
            }
        }
    }
    /* Room left over: share it again between the columns that are still short. */
    while (used != 0 && cnt != 0) {
        total = given;
        room = used;
        if (total == 0) {
            total = cnt;
        }
        cnt = 0;
        used = 0;
        given = 0;
        for (i = 0; i < n; i++) {
            widest = maxW[i];
            if (minW[i] < widest) {
                share = room - (total - widest) * room / total;
                if (widest <= share + minW[i]) {
                    used += (u16)(share + minW[i] - widest);
                    minW[i] = widest;
                } else if (share != 0) {
                    minW[i] += share;
                    cnt++;
                    given += widest;
                }
            }
        }
    }
    /* Still room left: give it to every column that may grow (no HTML_SIZE_NO_GROW), by width. */
    if (used != 0) {
        total = 0;
        for (i = 0; i < n; i++) {
            if (!(maxCols[i].flags & HTML_SIZE_NO_GROW)) {
                total += maxW[i];
            }
        }
        if (total == 0) {
            total = n;
        }
        for (i = 0; i < n; i++) {
            if (!(maxCols[i].flags & HTML_SIZE_NO_GROW)) {
                minW[i] += (u16)(used - (total - maxW[i]) * used / total);
            }
        }
    }
    /* Turn the widths back into edges. */
    for (i = 0, total = 0; i < n; i++) {
        total += minW[i];
        minCols[i].x = total;
    }
}

#pragma pop
