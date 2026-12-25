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
| `Layout_CellAbove` | Answers the cell of the row above, in the same column, when it spans down into this row (ROWSPAN 2 or more), else NULL. The page reader uses it while it lays ... |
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
| `Html_MapKeyCode` | Answers the key code (1 to 4, or 17) that the access key a page comment set (HtmlState.accessKey) gives a link, an input or a map area, and clears it: 9, 10 ... |
| `Layout_Input` | Lays out and draws an &lt;INPUT> of w letters (w dots for an image) at (x, y); the pen moves past it |
| `Layout_InputEnd` | The ">" that ends &lt;INPUT ...>: works out the control's width (its SIZE in letters, else 16 for a text box or the value's length for a button; the picture's ... |
| `Layout_SelectEnd` | Finishes a drop-down list (the box the player opens to pick one choice) when the page reader reaches &lt;/SELECT>. The closed box is as wide as the longest choice ... |

### [line_of_text.c](line_of_text.c)

| Function | What it does |
|---|---|
| `DispFontSize` | Sets the widths of a full and a half-width character at the current font size, bold or not |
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
| `set_align_data` | Sets how far in a cell's current line of text starts: centred for ALIGN=CENTER, inside &lt;CENTER> and in a &lt;TH>, at the right for ALIGN=RIGHT, else at the left |
| `Layout_OpenCell` | Opens a table, row or cell of the given kind (1 &lt;TABLE>, 2 &lt;TR>, 3 &lt;TH>, 4 &lt;TD>): takes the next entry of the cell list, puts it on the stack of open cells ... |
| `Layout_TableFromAttrs` | While measuring, gives a table its &lt;TABLE> attributes: width, height, border, spacing between cells and padding inside them (at least 2 with a border); a table ... |
| `Layout_TableOrigin` | Places a table: a top-level table at the page's pen (centred inside &lt;CENTER>), a nested one inside its cell, moved by the cell's ALIGN and VALIGN on the ... |
| `start_row_layout` | While measuring, gives a new row its number and its table's settings, &lt;TR>'s attributes, and the table's width less its border and spacing |
| `Layout_RowOrigin` | Places a row: its table's place and pen, plus the spacing |
| `start_cell_layout` | Gives a new cell the next column of its row; while measuring, also the row's settings, with the cell's own ALIGN and VALIGN first |
| `Layout_CellSize` | Sizes a cell: while measuring, from &lt;TD WIDTH HEIGHT COLSPAN ROWSPAN> (a ROWSPAN cell's height is shared among its rows); on the drawing pass, at least its ... |
| `Layout_CellOrigin` | Places a cell in its row, inside its padding |
| `position_cell_pen` | Puts the cell's pen at its top left corner, with the cell's width to wrap text at; on the drawing pass also works out how far its text moves down (VALIGN) and ... |
| `find_rowspan_cell_above` | Finds the cell this cell continues, or NULL: while measuring, the cell in the same column of the row above when its ROWSPAN reaches here; on the drawing pass, ... |
| `open_cells_spanned_from_above` | For each cell above that spans into this row, opens a cell in the row to continue it |
| `continue_rowspan_cells` | After a cell opens: while a cell above spans into its place, makes it that cell's continuation and opens the next one |

### [text_and_images.c](text_and_images.c)

| Function | What it does |
|---|---|
| `Layout_DrawRun` | Draws the waiting run of text (gHtml->line) at x, y on its line, by what it is: plain, struck through or underlined text, or a link (to a place on the page or ... |
| `Layout_Anchor` | &lt;A NAME=...>: on the drawing pass, marks the place name at the pen, so a link can jump there |
| `Layout_PlaceRun` | On the drawing pass, draws the current run of text at the pen (centred when the line is) |
| `Layout_Rule` | &lt;HR>: a rule (a line across) hrSize dots thick and hrWidth wide (the page's width when not given, at least 2), centred when center is set, on a line of its own ... |
| `Layout_DrawImage` | On the drawing pass, draws an &lt;IMG> at x, y on its line: a plain picture (one with USEMAP also keeps its place for its image map's areas), or, in a link, a ... |
| `Layout_MapArea` | On the drawing pass, draws an &lt;AREA> of the image map named by &lt;MAP> (gHtml->mapName) as a link over the picture that uses that map (of the 16 kept), with its ... |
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
