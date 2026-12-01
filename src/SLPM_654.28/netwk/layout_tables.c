/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_tables.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Layout_OpenCell SetTableData
#define Html_ClearTableAttrs init_table_data
#define Layout_CellOrigin set_TH_TD_position
#define Layout_RowOrigin set_TR_position

#include "mh2/common.h"
#include "mh2/html.h"
#include "mh2/libc.h"

#pragma optimization_level 4

void Html_ClearTableAttrs(void);

void Html_ClearTrAttrs(void);

void Html_ClearTdAttrs(void);

void Layout_CellValign(HtmlCell *cell);

void Layout_CellAlign(HtmlCell *cell);

s32 Layout_OpenCell(s32 kind);

void Layout_PushBackground(char *background);

char *Layout_PopBackground(void);

void Layout_TableFromAttrs(HtmlCell *table);

s32 Layout_TableOrigin(HtmlCell *table);

void Layout_RowFromTable(HtmlCell *row, HtmlCell *table);


/* A row's origin: its table's origin and the rows so far. */
// src: MH2 0x0074D110
// src: MH1 0x006057D0
void Layout_RowOrigin(HtmlCell *row, HtmlCell *table) {
    row->x = row->spacing + (table->x + table->penX);
    row->y = row->spacing + (table->y + table->penY);
    row->penX = 0;
    row->penY = 0;
}

void Layout_CellFromRow(HtmlCell *cell, HtmlCell *row);

void Layout_CellSize(HtmlCell *cell, HtmlCell *row);


/* A cell's origin in its row. */
// src: MH2 0x0074D3B0
// src: MH1 0x00605A40
void Layout_CellOrigin(HtmlCell *cell, HtmlCell *row) {
    cell->x = cell->padding + (row->x + row->penX);
    cell->y = cell->padding + (row->y + row->penY);
    cell->penX = 0;
    cell->penY = 0;
}
