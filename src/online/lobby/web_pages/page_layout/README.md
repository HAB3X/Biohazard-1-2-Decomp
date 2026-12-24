# Page layout

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **page layout**

**This folder:** Laying out the page: lines of text, inputs, tables and their cells, the page's size.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cell_contents.c](cell_contents.c)

| Function | What it does |
|---|---|
| `Layout_CellChainEnd` | Answers the number of the first cell of a ROWSPAN chain, found by following each cell's link to the one above |
| `Layout_RowSpanCell` | Fills a cell of a row that a cell above reaches down into (ROWSPAN): it takes that cell's place, width and span, and is closed at once |
| `Layout_CellColSpan` | After a cell with COLSPAN: fills the cells it covers in its row (each carries it on) |
| `Layout_BeforeOpen` | Runs before &lt;TABLE>, &lt;TR>, &lt;TH> or &lt;TD> (kind) to keep the table whole when a page leaves tags out: it closes what the new one cannot be inside, and opens a ... |
| `Layout_BeforeClose` | Runs before &lt;/TABLE>, &lt;/TR>, &lt;/TH> or &lt;/TD> (kind): closes what is still open inside it, and adds a missing &lt;TR> or &lt;TD>, so an empty table or row still has a ... |
| `Html_CloseTables` | Closes every table, row and cell still open (at the page's end or on an error) |
| `Layout_DrawCellBox` | Draws a cell's box and its background (the picture or colour on the stack of backgrounds) |
| `Layout_CellSkipSpaces` | Skips the spaces at text while the cell's line is still empty and the cell is not &lt;PRE> (text kept as typed) |
| `Layout_CellRule` | Lays out an &lt;HR> (a line across) in a cell; on the measuring pass it widens the cell |
| `Layout_CellWrapBefore` | Before something w wide in a cell (a picture, a box): starts a new line unless it fits (or the cell is NOWRAP), and moves \*xPtr, \*yPtr to where it goes |
| `Layout_CellSelectEnd` | Lays out the box of a drop-down list (&lt;/SELECT>) in a cell; on the measuring pass it widens the cell |
| `Layout_CellImage` | Lays out an &lt;IMG> picture in a cell and draws it; on the measuring pass it widens the cell |
| `Layout_CellPlaceRun` | Places the run of words just laid out at the cell's pen |
| `Layout_CellBreakLine` | Starts a new line in a cell |
| `Layout_CellText` | Lays words out in a cell: from the cell's pen, starting a new line when the cell's width is reached |

### [cell_widths.c](cell_widths.c)

| Function | What it does |
|---|---|
| `Layout_CellAbove` | The cell of the row above in the same column that spans down into this row (ROWSPAN >= 2), or NULL |
| `Layout_MergeColumns` | Merges a row's column edges into the table's (both n long): a fixed (WIDTH) edge wins, and the columns after a moved edge move with it |
| `Layout_MeasureColumns` | From a table's first row, on the pass given by measure: works out the column widths from what is in the cells, sets each cell's place and width, and returns ... |
| `Layout_CellInput` | Places a form field w wide in the current table cell: while the page is measured, adds the field's box to the cell's widest and narrowest widths; after that, ... |
| `Layout_SpreadColumns` | MH2's Layout_SpreadColumns: gives a table's spare width to its columns by their widest and narrowest content |

### [centring_and_page_height.c](centring_and_page_height.c)

| Function | What it does |
|---|---|
| `set_MAX_Y_SIZE` | set_MAX_Y_SIZE: keeps track of how tall a lobby web page is, so it can be scrolled |
| `get_center_data` | get_center_data: works out how far to move a line of a web page to the right so it sits in the middle |

### [inputs_and_lists.c](inputs_and_lists.c)

| Function | What it does |
|---|---|
| `Layout_PenNewLine` | Moves the pen to the start of the next line |
| `Html_MapKeyCode` | The key code (1-4 or 17) an access key gives a link, an input or a map area (the key a page comment set, HtmlState.accessKey), which it clears |
| `Layout_Input` | Lays out and draws an &lt;INPUT> of w characters (w pixels for an image) at x, y; the pen moves past it |
| `Layout_InputEnd` | &lt;INPUT ...>'s ">": the control's width (characters, or pixels for an image) and its layout |
| `Layout_SelectEnd` | Layout_SelectEnd: finishes a drop-down list on a web page |

### [line_of_text.c](line_of_text.c)

| Function | What it does |
|---|---|
| `DispFontSize` | The widths of a full and a half-width character at the current font size, bold or not |
| `next_line` | Goes to the next line; the page stays on the last of its 1000 |
| `next_line_at` | The same, moving \*linePtr with it |
| `wrap_to_next_line` | Wraps to the next line and returns the x it starts at; the second pass keeps the finished line's width, its left edge plus x |
| `wrap_before_item` | Before something w dots wide at (\*xPtr, \*yPtr): in a table, the cell's own version decides; on the drawing pass, moves \*xPtr by the line's left edge and ... |
| `break_text_line` | Breaks the line of text on the page: lays out the buffer and goes to the next line |
| `add_two_byte_char` | Adds the two-byte character at \*src to the line; leaves \*src at its second byte |
| `add_nbsp_char` | Adds a space for &nbsp; to the line and moves the pen by a half-width character |
| `add_one_byte_char` | Adds the one-byte character at \*src to the line, a tab as a space |
| `place_line_text` | Places the text collected for the line, if there is any, and starts the next run where it ends |
| `tagoutprintf3` | Lays out the waiting text; what follows goes on from its end |
| `tagoutprintf4` | Lays out the waiting text and ends the line |
| `tagoutprintf6` | Lays out the waiting text and ends the line unless it is empty |
| `wrap_to_next_line_in_cell` | As wrap_to_next_line, with the pen and the indent of the table cell |
| `place_line_text_in_cell` | As place_line_text, with the pen of the table cell |
| `tagoutprintf_cr_t` | Ends the line in a table cell; an empty one is as high as a character |
| `Layout_TextInCell` | tagoutprintf3 in a table cell: also keeps the height of the cell's text |
| `tagoutprintf4_t` | tagoutprintf4 in a table cell |
| `Layout_TextAndEndNonemptyCellLine` | tagoutprintf6 in a table cell |

### [page_size.c](page_size.c)

| Function | What it does |
|---|---|
| `grow_page_size_to_u16` | grow_page_size_to_u16: the same as grow_page_size, below, with the two numbers first cut to 16 bits |
| `grow_page_size` | grow_page_size: makes a lobby web page big enough to hold something just laid out |
| `Page_IsDataPage` | Page_IsDataPage: says whether the web page just read is one of the four kinds that carry data for the lobby (session, account, server list, result) and not a ... |
| `Page_SetMargins` | Page_SetMargins: sets how much empty space a lobby web page keeps at its four edges |

### [tables_rows_and_cells.c](tables_rows_and_cells.c)

| Function | What it does |
|---|---|
| `set_align_data` | Sets the x offset of the cell's current line: centred for ALIGN=CENTER, inside &lt;CENTER> and in a &lt;TH>, at the right for ALIGN=RIGHT, else 0 |
| `Layout_OpenCell` | Opens a table, row or cell of the kind (1 &lt;TABLE>, 2 &lt;TR>, 3 &lt;TH>, 4 &lt;TD>): the next of cells[], pushed on the cell stack and (measuring) linked as its ... |
| `Layout_TableFromAttrs` | A table takes &lt;TABLE>'s attributes (measuring) |
| `Layout_TableOrigin` | A table's origin: on the page at the pen (centred in &lt;CENTER>), or in its cell, aligned by the cell's ALIGN and VALIGN |
| `start_row_layout` | While measuring, gives a new row its number and its table's settings, &lt;TR>'s attributes and the table's width less its border and spacing |
| `Layout_RowOrigin` | A row's origin: its table's origin and the rows so far |
| `start_cell_layout` | Gives a new cell the next column of its row; while measuring, also the row's settings, with &lt;TD>'s own ALIGN and VALIGN first |
| `Layout_CellSize` | A cell's size from &lt;TD WIDTH HEIGHT COLSPAN ROWSPAN> (measuring), or at least its row's height |
| `Layout_CellOrigin` | A cell's origin in its row |
| `position_cell_pen` | Puts the cell pen at the cell's top left corner, with the cell's width to wrap at; on the drawing pass also works out the cell's VALIGN and ALIGN |
| `find_rowspan_cell_above` | The cell that this cell continues, or NULL: while measuring, the cell in the same column of the row above if its ROWSPAN reaches here; later the one spanPrev ... |
| `open_cells_spanned_from_above` | Opens a cell in the row for each cell above that spans into it, from above on |
| `continue_rowspan_cells` | After the current cell opens: while a cell above spans into its place, makes it that cell's continuation and opens the next one |

### [text_and_images.c](text_and_images.c)

| Function | What it does |
|---|---|
| `Layout_DrawRun` | Draws the pending run of text (gHtml->line) at (x, y) on its line, by what it is (HtmlState.link): plain, struck or underlined text, or a link with its target |
| `Layout_Anchor` | &lt;A NAME=...>: an anchor at the pen's position |
| `Layout_PlaceRun` | Lays out the current run of text (line[]) at the pen |
| `Layout_Rule` | &lt;HR>: a rule of hrSize x hrWidth (the page's width when not given), centred when asked, on a line of its own |
| `Layout_DrawImage` | Draws an &lt;IMG> at x, y on a line (in a link: an image map area); an image with USEMAP places its map |
| `Layout_MapArea` | On the drawing pass, draws an &lt;AREA> of the image map named by &lt;MAP> (HtmlState.mapName) as a link over the image that uses it, with its access key |
| `Layout_Image` | &lt;IMG>'s ">": the image is laid out (a new line when it doesn't fit) and drawn |
| `Layout_Text` | Lays out text (spaces collapsed unless in &lt;PRE>) into runs, breaking lines at the page's width; -1 when there is nothing to lay out |
| `Layout_EndLine` | Ends a line: its width (measuring), the pen to the next line |
| `Html_ClearFontAttrs` | Clears &lt;FONT>'s attributes |
| `Html_PushFont` | Pushes a font (&lt;FONT>, &lt;Hn>, &lt;SMALL>, &lt;BIG>): the colour and size read, or the current ones |
| `Html_PopFont` | Pops a font (&lt;/FONT>, &lt;/Hn>, &lt;/SMALL>, &lt;/BIG>) |

### [text_before_a_tag.c](text_before_a_tag.c)

| Function | What it does |
|---|---|
| `tagoutprintf2` | tagoutprintf2: passes on the plain text read so far when the web page reader comes to a tag |

Made by `tools/signs.py`.
