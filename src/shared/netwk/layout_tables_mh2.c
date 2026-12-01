/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_tables.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Layout_OpenCell SetTableData
#define Layout_OpenCell SetTableData
#define Layout_TableFromAttrs set_TABLE_data_1st
#define Layout_TableOrigin set_TABLE_position
#define gHtml D_0023C0A8

#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/libc.h"

#pragma optimization_level 4

void Html_ClearTableAttrs(void);

void Html_ClearTrAttrs(void);

void Html_ClearTdAttrs(void);

void Layout_CellValign(HtmlCell *cell);

void Layout_CellAlign(HtmlCell *cell);


/* Opens a table, row or cell of the kind (1 <TABLE>, 2 <TR>, 3 <TH>, 4
 * <TD>): the next of cells[], pushed on the cell stack and (measuring)
 * linked as its parent's last child. -1: no room, or nested too deep. */
// src: MH2 0x0074C8B0
s32 Layout_OpenCell(s32 kind) {
    HtmlCell *cell;

    if (gHtml->cellCount >= HTML_CELLS - 1) {
        return -1;
    }
    gHtml->curCell = ++gHtml->cellCount;
    cell = &gHtml->cells[gHtml->curCell];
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

void Layout_PushBackground(char *background);

char *Layout_PopBackground(void);


/* A table takes <TABLE>'s attributes (measuring). */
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


/* A table's origin: on the page at the pen (centred in <CENTER>), or in its
 * cell, aligned by the cell's ALIGN and VALIGN. */
// src: MH2 0x0074CCD0
s32 Layout_TableOrigin(HtmlCell *table) {
    HtmlCell *parent;
    u16 parentW;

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

void Layout_RowFromTable(HtmlCell *row, HtmlCell *table);

void Layout_RowOrigin(HtmlCell *row, HtmlCell *table);

void Layout_CellFromRow(HtmlCell *cell, HtmlCell *row);


/* A cell's size from <TD WIDTH HEIGHT COLSPAN ROWSPAN> (measuring), or at
 * least its row's height. */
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

void Layout_CellOrigin(HtmlCell *cell, HtmlCell *row);
