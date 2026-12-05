/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_cells.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Layout_BeforeOpen chack_TableTagClose
#define zcalloc _zlib_calloc
#define Layout_CellAbove check_upTD_rowspan2

#define Layout_CellInput func_00588490
#define Layout_Input func_00583720
#define gHtml D_0023C0A8
#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/arena.h"
#include "mh2/browser.h"
#include "mh2/libc.h"

#pragma optimization_level 4

static inline void Html_MaxU16(u16 *dst, s32 value) {
    if (*dst < value) {
        *dst = value;
    }
}

void Layout_CellPenStart(HtmlCell *cell, HtmlCell *parent);

u8 Layout_CellChainEnd(HtmlCell *cell);

s32 Layout_RowSpanCell(HtmlCell *cell, HtmlCell *row, HtmlCell *prev);

HtmlCell *Layout_CellSpanAbove(HtmlCell *cell);

/* The cell of the row above in the same column that spans down into this
 * row (ROWSPAN >= 2), or NULL. */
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

s32 Layout_RowSpanCells(HtmlCell *prev, HtmlCell *row);

s32 Layout_CellSpanNext(void);

s32 Layout_CellColSpan(HtmlCell *cell);

s32 Layout_BeforeOpen(u8 **cur, u8 *text, u8 kind);

s32 Layout_BeforeClose(u8 **cur, u8 *text, u8 kind);

s32 Html_CloseTables(u8 **cur, u8 *text);

void Layout_SpreadColumns(HtmlCell *table, HtmlCol *minCols, HtmlCol *maxCols, s32 n);

/* Merges a row's column edges into the table's (both n long): a fixed
 * (WIDTH) edge wins, and the columns after a moved edge move with it. */
// src: MH2 0x0074EDD0
void Layout_MergeColumns(HtmlCol *acc, HtmlCol *row, s32 n) {
    s32 i;
    s32 j;
    u16 shift;

    for (i = 0; i < n; i++) {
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

u16 Layout_MeasureColumns(HtmlCell *row, s32 measure);

void Layout_DrawCell(HtmlCell *cell);

void Layout_DrawCellBox(HtmlCell *cell);

u8 *Layout_CellSkipSpaces(u8 *text);

void Layout_CellRule(s32 center);

void Layout_CellWrapBefore(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr);

void Layout_CellSelectEnd(void);

void Layout_CellImage(void);

void Layout_CellPlaceRun(HtmlLine *line);

u16 Layout_CellWrap(HtmlCell *cell, HtmlLine **linePtr, u16 x);

void Layout_CellBreakLine(HtmlLine **linePtr);

s32 Layout_CellText(u8 *text, HtmlLine **linePtr);

void Layout_CellFlushRun(HtmlLine *line);

void Layout_CellEndLine(HtmlLine **linePtr);

void Layout_CellFlush(u8 *text);

void Layout_CellFlushBreak(u8 *text);

void Layout_CellFlushBlock(u8 *text);

extern Arena gImgHeap;
extern ArenaBlk gImgBlocks[IMG_HEAP_RECS];
extern BrowserWork *gBrowserWork;

void Img_InitHeap(void);

void *zcalloc(void *opaque, u32 items, u32 size);

/* Layout_InputEnd in a cell: an <INPUT> of w characters (measuring: widens
 * the cell). */
void Layout_CellInput(u16 w)
{
    u16 base = 0;
    u16 x;
    HtmlCell *cell;
    u16 boxW = 0;
    u16 ind;

    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        x = cell->indent + gHtml->cellPen.runX;
        /* FAKEMATCH: base is already 0, so this test and its store change
         * nothing, and the compiler drops them. The branch they leave makes
         * it keep base in a register instead of folding the 0, and read
         * gHtml again for runY and &cellPen.x, as the game's code does. The
         * other cell functions set base from the cell's valignY here; this
         * one's real value isn't known. */
        if (gHtml->measure == HTML_PASS_DRAW) {
            base = 0;
        }
        Layout_Input(x, base + gHtml->cellPen.runY, &gHtml->cellPen.runX, &gHtml->cellPen.x, w);
        return;
    }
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
