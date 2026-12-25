# Page layout

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **page layout**

**This folder:** Laying out the page: lines of text, inputs, tables and their cells, the page's size.

## How it works

- Lays a page out: places text, pictures and tables in rows and cells.
- Cells that reach across columns (COLSPAN) or down rows (ROWSPAN) fill the cells they cover; the layout keeps a table whole when a page leaves out closing tags.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cell_contents.c](cell_contents.c)

| Function | What it does |
|---|---|
| `Layout_CellChainEnd` | Answers the number of the first (top) cell of a ROWSPAN chain, found by following each cell's link to the one above |
| `Layout_RowSpanCell` | Fills a cell of a row that a cell above reaches down into (ROWSPAN): it takes that cell's place, width and span, and is closed at once |
| `Layout_CellColSpan` | After a cell with COLSPAN: fills the cells it covers in its row (each carries it on) |
| `Layout_BeforeOpen` | Runs before &lt;TABLE>, &lt;TR>, &lt;TH> or &lt;TD> (kind) to keep the table whole when a page leaves tags out: it closes what the new one cannot be inside, and opens a ... |
| `Layout_BeforeClose` | Runs before &lt;/TABLE>, &lt;/TR>, &lt;/TH> or &lt;/TD> (kind): closes what is still open inside it, and adds a missing &lt;TR> or &lt;TD>, so an empty table or row still has a ... |
| `Html_CloseTables` | Closes every table, row and cell still open (at the page's end or on an error) |
| `Layout_DrawCellBox` | Draws a cell's box and its background: the picture or colour on top of the list of backgrounds (bgStack, one for each open table and cell, the newest on top) |
| `Layout_CellSkipSpaces` | Skips the spaces at text while the cell's line is still empty and the cell is not &lt;PRE> (text kept as typed) |
| `Layout_CellRule` | Lays out an &lt;HR> (a line across) in a cell; on the measuring pass it widens the cell |
| `Layout_CellWrapBefore` | Before something w dots wide in a cell (a picture, a box): starts a new line unless it fits (or the cell is NOWRAP), and moves the place it is given (xPtr and ... |
| `Layout_CellSelectEnd` | Lays out the box of a drop-down list (&lt;/SELECT>) in a cell; on the measuring pass it widens the cell |
| `Layout_CellImage` | Lays out an &lt;IMG> picture in a cell and draws it; on the measuring pass it widens the cell |
| `Layout_CellPlaceRun` | Draws the run of words just laid out (the words of one line waiting in gHtml->line) at the cell's pen, moved for the cell's alignment |
| `Layout_CellBreakLine` | Starts a new line in a cell: first draws the words waiting for the line (Layout_CellPlaceRun), then moves the pen to the next line |
| `Layout_CellText` | Lays words out in a cell: from the cell's pen, starting a new line when the cell's width is reached |

### [cell_widths.c](cell_widths.c)

| Function | What it does |
|---|---|
| `Layout_CellAbove` | Answers the cell of the row above, in the same column, when it spans down into this row (ROWSPAN 2 or more), else 0 (none) |
| `Layout_MergeColumns` | Merges one row's column edges (row) into the table's (acc), both n long, so every edge ends up where the widest row needs it |
| `Layout_MeasureColumns` | Works out a table's column widths, from its first row (row) on the pass given by measure: measures every row's cells, merges them into the narrowest and widest ... |
| `Layout_CellInput` | Places a form field (a text box, button, tick box or picture button) w wide in the current table cell |
| `Layout_SpreadColumns` | Gives a table's spare room to its columns |

### [centring_and_page_height.c](centring_and_page_height.c)

| Function | What it does |
|---|---|
| `set_MAX_Y_SIZE` | set_MAX_Y_SIZE: keeps track of how tall a lobby web page is, so it can be scrolled |
| `get_center_data` | get_center_data: works out how far to move a line of a web page to the right so it sits in the middle |

### [inputs_and_lists.c](inputs_and_lists.c)

| Function | What it does |
|---|---|
| `Layout_PenNewLine` | Moves the page's pen (where the next thing goes) to the start of the next line, below the line just ended |
| `Html_MapKeyCode` | Answers the field mark (1 to 4, or 17) for the page keyword that the last page comment set (gHtml->accessKey, a number from gPageCommentKeywords in parser.c), ... |
| `Layout_Input` | Lays out and draws an &lt;INPUT> of w letters (w dots for an image) at (x, y); the pen moves past it |
| `Layout_InputEnd` | The ">" that ends &lt;INPUT ...>: works out the control's width (its SIZE in letters, else 16 for a text box or the value's length for a button; the picture's ... |
| `Layout_SelectEnd` | Finishes a drop-down list (the box the player opens to pick one choice) when the page reader reaches &lt;/SELECT>. The closed box is as wide as the longest choice ... |

### [line_of_text.c](line_of_text.c)

| Function | What it does |
|---|---|
| `DispFontSize` | Sets the widths of a full and a half-width character at the current font size, bold or not |
| `next_line` | Goes to the next line; the page stays on the last of its 1000 |
| `next_line_at` | Goes to the next line, as next_line does, and also moves the caller's line entry (linePtr) on to it; on the last of the 1000 lines both stay where they are |
| `wrap_to_next_line` | Wraps to the next line and returns the x (across, in dots) it starts at; the layout pass (the second of the three) keeps the finished line's width, its left ... |
| `wrap_before_item` | Before something w dots wide at the place it is given (xPtr and yPtr, across and down): in a table, the cell's own version decides; on the drawing pass, moves ... |
| `break_text_line` | Breaks the line of text on the page: draws the words waiting for the line (Disp_Text) and goes to the next line |
| `add_two_byte_char` | Adds the two-byte (Japanese) character at the text place src to the line, leaves src at its second byte and moves the pen a full letter's width |
| `add_nbsp_char` | Adds a space for &nbsp; to the line and moves the pen by a half-width character |
| `add_one_byte_char` | Adds the one-byte character at \*src to the line, a tab as a space |
| `place_line_text` | Draws the words collected for the line, if there are any (Disp_Text), and starts the next run of words (the words drawn together in one go) where they end |
| `tagoutprintf3` | Lays out the waiting text; what follows goes on from its end |
| `tagoutprintf4` | Lays out the waiting text and ends the line |
| `tagoutprintf6` | Lays out the waiting text and ends the line unless it is empty |
| `wrap_to_next_line_in_cell` | Wraps to the next line in a table cell and returns the x (across, in dots) it starts at: the layout pass keeps the finished line's width; the pen goes to the ... |
| `place_line_text_in_cell` | Draws the words collected for the line in a table cell, if there are any (Disp_Text_t), and starts the next run of words where they end |
| `tagoutprintf_cr_t` | Ends the line in a table cell; an empty one is as high as a character |
| `Layout_TextInCell` | Lays out the waiting text in a table cell; what follows goes on from its end |
| `tagoutprintf4_t` | Lays out the waiting text in a table cell and ends the line; the layout pass keeps the height of the cell's text |
| `Layout_TextAndEndNonemptyCellLine` | Lays out the waiting text in a table cell and ends the line unless it is empty; the layout pass keeps the height of the cell's text |

### [page_size.c](page_size.c)

| Function | What it does |
|---|---|
| `grow_page_size_to_u16` | grow_page_size_to_u16: the same as grow_page_size, below, with each number first cut to what a 16-bit number holds (0 to 65535; the part above is dropped) |
| `grow_page_size` | grow_page_size: makes a lobby web page big enough to hold something just laid out |
| `Page_IsDataPage` | Page_IsDataPage: says whether the web page just read is one of the four kinds that carry data for the lobby (session, account, server list, result) and not a ... |
| `Page_SetMargins` | Page_SetMargins: sets how much empty space, in dots, a lobby web page keeps at its four edges |

### [tables_rows_and_cells.c](tables_rows_and_cells.c)

| Function | What it does |
|---|---|
| `set_align_data` | Sets how far in a cell's current line of text starts: centred for ALIGN=CENTER, inside &lt;CENTER> and in a &lt;TH>, at the right for ALIGN=RIGHT, else at the left |
| `Layout_OpenCell` | Opens a table, row or cell of the given kind (1 &lt;TABLE>, 2 &lt;TR>, 3 &lt;TH>, 4 &lt;TD>): takes the next entry of the cell list, puts it last on the list of open cells ... |
| `Layout_TableFromAttrs` | While measuring, gives a table the settings written in its &lt;TABLE> tag: width, height, border, spacing between cells and padding inside them (at least 2 dots ... |
| `Layout_TableOrigin` | Places a table: a top-level table at the page's pen (centred inside &lt;CENTER>), a nested one inside its cell, moved by the cell's ALIGN and VALIGN on the ... |
| `start_row_layout` | While measuring, gives a new row its number, its table's border and spacing, the colour and alignment written in its &lt;TR> tag (the reader keeps them with a ... |
| `Layout_RowOrigin` | Places a row: its table's place and pen, plus the spacing |
| `start_cell_layout` | Gives a new cell the next column of its row; while measuring, also the row's settings, the NOWRAP setting, and the cell's own colour, with its own ALIGN and ... |
| `Layout_CellSize` | Sizes a cell: while measuring, from &lt;TD WIDTH HEIGHT COLSPAN ROWSPAN> (a ROWSPAN cell's height is shared among its rows); on the later passes (layout and ... |
| `Layout_CellOrigin` | Places a cell in its row, inside its padding |
| `position_cell_pen` | Puts the cell's pen at its top left corner, with the cell's width to wrap text at; on the drawing pass also works out how far its text moves down (VALIGN) and ... |
| `find_rowspan_cell_above` | Finds the cell this cell continues, or 0 (none): while measuring, the cell in the same column of the row above when its ROWSPAN reaches here; on the drawing ... |
| `open_cells_spanned_from_above` | For each cell above that spans into this row, opens a cell in the row to continue it |
| `continue_rowspan_cells` | After a cell opens: while a cell above spans into its place, makes it that cell's continuation and opens the next one |

### [text_and_images.c](text_and_images.c)

| Function | What it does |
|---|---|
| `Layout_DrawRun` | Draws the words waiting for the line (gHtml->line, the run of text since the last change of style) at x, y on its line, by what they are: plain, struck through ... |
| `Layout_Anchor` | &lt;A NAME=...>: on the drawing pass, marks the place name at the pen, so a link can jump there |
| `Layout_PlaceRun` | On the drawing pass, draws the current run of text at the pen (centred when the line is) |
| `Layout_Rule` | &lt;HR>: a rule (a line across) hrSize dots thick and hrWidth wide (the page's width when not given, at least 2), centred when center is set, on a line of its own ... |
| `Layout_DrawImage` | On the drawing pass, draws an &lt;IMG> at x, y on its line: a plain picture (one with USEMAP also keeps its place for its image map's areas), or, in a link, a ... |
| `Layout_MapArea` | On the drawing pass, draws an &lt;AREA> (a part of a picture you can pick, like a link) of the image map named by the &lt;MAP> tag being read (gHtml->mapName, the ... |
| `Layout_Image` | &lt;IMG>'s end (">"): places the picture at the pen (on a new line when it does not fit), draws it on the drawing pass, moves the pen past it, and grows the line ... |
| `Layout_Text` | Lays out text into the current line, letter by letter, breaking to a new line at the page's width |
| `Layout_EndLine` | Ends a line: measuring, the page is at least as wide as the pen went; laying out, the line keeps its width (and is at least one letter high) |
| `Html_ClearFontAttrs` | Clears the &lt;FONT> tag's colour and size read so far |
| `Html_PushFont` | Pushes a font (&lt;FONT>, &lt;Hn>, &lt;SMALL>, &lt;BIG>): the colour and size the tag gave, else the current ones, onto the stack of 15, and sets the letter widths for it |
| `Html_PopFont` | Pops a font (&lt;/FONT>, &lt;/Hn>, &lt;/SMALL>, &lt;/BIG>): back to the one before (never below the first) and its letter widths |

### [text_before_a_tag.c](text_before_a_tag.c)

| Function | What it does |
|---|---|
| `tagoutprintf2` | tagoutprintf2: passes on the plain text read so far when the web page reader comes to a tag |

Made by `tools/signs.py`.
