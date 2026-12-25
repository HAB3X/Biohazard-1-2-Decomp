# Html tags

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **html tags**

**This folder:** What each HTML tag does, one file per kind of tag.

## How it works

- What the browser does with each HTML tag and its settings (attributes): a function per setting, such as ALT in an AREA tag or COLOR in a FONT tag.
- Values are read as text or numbers (an AREA's four comma-separated numbers) and kept for the layout.
- Many functions still have numbered names (tagAct_ and a number).

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [area_coordinates.c](area_coordinates.c)

| Function | What it does |
|---|---|
| `read_area_coords_attribute` | read_area_coords_attribute: reads four numbers separated by commas from a tag of a lobby web page, such as "10,20,110,60": the corners of a part of the page ... |

### [attribute_readers_f1.c](attribute_readers_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `read_image_alt_attribute` | read_image_alt_attribute: the lobby's screens are small web pages, read tag by tag |
| `tagAct_714` | tagAct_714: handles ALT="..." in an &lt;AREA> tag (a part of a picture that can be chosen): its text is kept (tagAct: web page, handle HTML tag) |
| `tagAct_191` | tagAct_191: handles COLOR="..." in a &lt;FONT> tag: the colour's name or number is kept as text for the layout to read (tagAct: web page, handle HTML tag) |

### [character_entities_f1.c](character_entities_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `add_less_than_entity` | add_less_than_entity: the page reader found "&lt;" in a lobby web page: adds the character "&lt;" to the text being collected |
| `add_greater_than_entity` | add_greater_than_entity: the same for "&gt;": adds ">". Name: worked out from what it does |
| `add_quote_entity` | add_quote_entity: the same for "&quot;": adds a double quote mark |
| `add_ampersand_entity` | add_ampersand_entity: the same for "&amp;": adds "&". Name: worked out from what it does |
| `add_nbsp_entity` | add_nbsp_entity: the same for "&nbsp;": adds a space that a line may not be broken at |

### [character_entities_f2.c](character_entities_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `add_less_than_entity` | add_less_than_entity: the page reader found "&lt;" in a lobby web page: adds the character "&lt;" to the text being collected |
| `add_greater_than_entity` | add_greater_than_entity: the same for "&gt;": adds ">". Name: worked out from what it does |
| `add_quote_entity` | add_quote_entity: the same for "&quot;": adds a double quote mark |
| `add_ampersand_entity` | add_ampersand_entity: the same for "&amp;": adds "&". Name: worked out from what it does |
| `add_nbsp_entity` | add_nbsp_entity: the same for "&nbsp;": adds a space that a line may not be broken at |
| `add_apostrophe_entity` | add_apostrophe_entity: the same for "&#039;": adds an apostrophe |

### [document_tags.c](document_tags.c)

| Function | What it does |
|---|---|
| `tagAct_000` | Does nothing: the handler for tags the browser skips (&lt;!-- comments, &lt;HTML ...>, &lt;MAP ...> and some ends) |
| `start_html_tag` | &lt;HTML>, or the ">" of &lt;HTML ...>: starts the page at its top left, with no text yet, black text ("#000000", lit_457_006677A0) and blue links ("#0000FF", ... |
| `tagAct_040` | &lt;/HTML> and &lt;/BODY>: lays out the text still waiting |
| `discard_text_read` | &lt;HEAD>, &lt;/HEAD>, &lt;TITLE>, &lt;BASE>, &lt;BODY ...>, and the ends of &lt;SCRIPT>, &lt;STYLE>, &lt;DIV ...> and &lt;OPTION ...>: drops the text read so far, so it is not shown |
| `tagAct_210` | &lt;/TITLE>: shows the text read as the page's title (in the browser's title line), through Disp_Title |
| `read_base_href_attribute` | &lt;BASE HREF=...>: on the drawing pass, outside a web-page frame, keeps the address the page's links start from |
| `tagAct_125` | &lt;BODY>: drops the text read so far and sets the page's normal font and colours |
| `tagAct_120` | The ">" of &lt;BODY ...>: sets the page's font and the colours its settings gave |
| `read_meta_content_attribute` | CONTENT=... in &lt;META ...>, when the tag is a refresh: the seconds to wait before the next page loads |
| `tagAct_304` | URL=... in &lt;META ...>, when the tag is a refresh: the next page's address |
| `finish_meta_tag` | The ">" of &lt;META ...>: when the tag is a refresh outside a web-page frame, asks for the next page after its wait |
| `apply_body_settings` | Sets the page's font (normal size, bold as before) and the colours of its text, background and links, from what &lt;BODY> gave (a colour that cannot be read keeps ... |
| `tagAct_121` | BGCOLOR=... in &lt;BODY ...>: keeps the page's background colour (as text) for the tag's end |
| `tagAct_122` | BACKGROUND=... in &lt;BODY ...>: keeps the name of the page's background picture |
| `tagAct_123` | TEXT=... in &lt;BODY ...>: keeps the colour of the page's text (as text) |
| `tagAct_124` | LINK=... in &lt;BODY ...>: keeps the colour of the page's links (as text) |
| `tagAct_300` | &lt;META ...>: clears the refresh settings before its settings are read |
| `read_meta_http_equiv_attribute` | HTTP-EQUIV=... in &lt;META ...>: marks the tag as a refresh when the value starts with REFRESH. Name: worked out from what it does |

### [end_of_a_link.c](end_of_a_link.c)

| Function | What it does |
|---|---|
| `tagAct_170` | tagAct_170: handles the closing ">" of an &lt;A ...> tag (the start of a link) in a lobby web page (tagAct: web page, handle HTML tag) |
| `end_link_tag` | end_link_tag: handles &lt;/A>, the end of a link in a lobby web page |

### [form_tags.c](form_tags.c)

| Function | What it does |
|---|---|
| `end_form_tag` | &lt;/FORM>: ends the line, as &lt;/DL> does (inside a table only when the innermost part open is a cell) |
| `finish_form_tag` | The ">" that ends &lt;FORM ...>: on the drawing pass, outside a web-page frame, starts the form with its address and its way of sending (stockActionURL) |
| `tagAct_034` | &lt;INPUT ...>: ends the text before it and clears the field's attributes, ready for the ones that follow |
| `tagAct_144` | &lt;INPUT SIZE=n>: the field's width in letters; 16 when n is 0 |
| `read_input_maxlength_attribute` | &lt;INPUT MAXLENGTH=n>: the most letters the field takes; 256 when n is missing, 0 or more than 256 |
| `Option_tag_close_check` | Ends the &lt;OPTION> that is open, if any: its text becomes an entry of the list |
| `start_option_tag` | &lt;OPTION>: ends the one before it and opens a new entry without a value |
| `start_option_with_attributes_tag` | &lt;OPTION ...>: ends the one before it and opens a new entry, ready for its attributes |
| `Html_AttrOptionSelected` | &lt;OPTION SELECTED>: marks the entry as the one the list starts on |
| `tagAct_202` | &lt;/OPTION>: the entry's text becomes an entry of the list |
| `tagAct_203` | &lt;SELECT>: ends the text before it and starts a drop-down list without a name |
| `tagAct_037` | &lt;SELECT ...>: ends the text before it and clears the list's attributes |
| `tagAct_200` | The ">" that ends &lt;SELECT ...>: starts the drop-down list |
| `tagAct_201` | &lt;/SELECT>: ends the last entry and the list |
| `reset_input_record` | Clears &lt;INPUT>'s attributes to their starting values: 256 letters at the most, 30 by 30 dots |
| `tagAct_133` | &lt;FORM ...>: ends the line before the form and clears the form's attributes |
| `tagAct_130` | &lt;FORM ACTION=...>: keeps the address the form is sent to |
| `read_form_method_attribute` | &lt;FORM METHOD=...>: the form sends its fields by POST (inside the request, not in its address) when the value starts with POST. Runs when the lobby's web ... |
| `tagAct_141` | &lt;INPUT TYPE=...>: looks the kind of field up in the table of 72 kinds (text, password, button, radio and so on) |
| `tagAct_142` | &lt;INPUT NAME=...>: keeps the field's name, which is sent with its value |
| `tagAct_1401` | &lt;INPUT SRC=...>: keeps the name of an image button's picture |
| `tagAct_1402` | &lt;INPUT WIDTH=...>: keeps an image button's width in dots |
| `tagAct_1403` | &lt;INPUT HEIGHT=...>: keeps an image button's height in dots |
| `tagAct_160` | &lt;OPTION VALUE=...>: keeps the value the entry sends |
| `tagAct_150` | &lt;SELECT NAME=...>: keeps the drop-down list's name |
| `read_input_value_attribute` | &lt;INPUT VALUE=...>: keeps the field's starting value, with its entities (such as &amp;) turned into letters |
| `read_input_alt_attribute` | &lt;INPUT ALT=...>: keeps an image button's stand-in text, with its entities turned into letters |

### [input_checked_f1.c](input_checked_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `read_input_checked_attribute` | read_input_checked_attribute: the lobby's screens are small web pages, read tag by tag |
| `tagAct_140` | tagAct_140: handles the closing ">" of an &lt;INPUT ...> tag in a lobby web page: the input box is complete, so it is added to the page's layout (tagAct: web ... |

### [input_checked_f2.c](input_checked_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `read_input_checked_attribute` | read_input_checked_attribute: the lobby's screens are small web pages, read tag by tag |

### [line_and_paragraph_tags.c](line_and_paragraph_tags.c)

| Function | What it does |
|---|---|
| `tagAct_047` | &lt;BR>: ends the line |
| `start_center_tag` | &lt;CENTER>: lays out the text so far and centres what follows, in the table cell or on the page |
| `tagAct_044` | &lt;/CENTER>: lays out the text so far and takes one &lt;CENTER> back |
| `start_definition_list_tag` | &lt;DL>: ends the text before it, with an empty line unless the line above is one |
| `start_paragraph_tag` | &lt;P>: as &lt;DL>, unless a paragraph is open; opens one |
| `end_paragraph_tag` | &lt;/P>: closes the paragraph, then as &lt;DL>. Runs when the lobby's web browser reads that tag in a page |
| `end_definition_list_tag` | &lt;/DL>: ends the text before it and the indent of &lt;DD>. Runs when the lobby's web browser reads that tag in a page |
| `start_definition_tag` | &lt;DD>: ends the text before it and indents what follows by 60 dots |
| `start_term_tag` | &lt;DT>: ends the indent of &lt;DD> and the text before it |
| `start_rule_tag` | &lt;HR>: a rule 4 dots thick across the page |
| `start_rule_with_attributes_tag` | &lt;HR ...>: the same thickness and width until its attributes say otherwise |
| `finish_rule_tag` | &lt;HR ...>'s ">": draws the rule, centred when a WIDTH was given |
| `read_rule_size_attribute` | &lt;HR SIZE=...>: 4 dots at the least |
| `tagAct_182` | &lt;HR WIDTH=...>: 2 dots at the least |
| `Html_TagPre` | &lt;PRE>: starts pre-formatted text, shown exactly as written in the page (its spaces and line ends kept, not folded into one space) |
| `Html_TagEndPre` | &lt;/PRE>: ends pre-formatted text |
| `tagAct_604` | &lt;DIV>: one deeper, with no ALIGN yet; the text so far is laid out |
| `Html_AttrDivAlign` | The ALIGN setting of &lt;DIV>: keeps the division's alignment (up to 16 divisions inside each other), and for CENTER adds one to the centring count of the table ... |
| `Html_TagEndDiv` | &lt;/DIV>: closes the innermost division; when it was centred, takes one off the centring count of the table cell or the page |
| `lay_out_text_for_tag` | &lt;/DT>, &lt;/DD>, &lt;SCRIPT> and &lt;STYLE>: lays out the text read so far, without ending the line |

### [link_and_image_tags.c](link_and_image_tags.c)

| Function | What it does |
|---|---|
| `start_image_tag` | &lt;IMG> with no settings: lays out the text before it, then the picture at once, at the standard 30 by 30 dots |
| `tagAct_103` | The ">" of &lt;IMG ...>: lays out the picture with the settings read |
| `tagAct_700` | NAME=... in &lt;MAP ...>: keeps the image map's name, for the areas that follow |
| `tagAct_701` | &lt;/MAP>: the image map ends; its name is cleared |
| `Html_TagAreaEnd` | The ">" of &lt;AREA ...>: when its shape is a rectangle (RECT, in any letter case), adds it to the image map as a link |
| `tagAct_031` | &lt;A ...>: a link starts; lays out the text before it |
| `read_link_href_attribute` | HREF=... in &lt;A ...>: where the link goes: a place in this page when it starts with "#", else another page |
| `tagAct_172` | NAME=... in &lt;A ...>: marks a place in the page that links can go to |
| `reset_image_record` | Clears a picture's settings before they are read: 30 by 30 dots until WIDTH and HEIGHT say otherwise, and no source, text or map |
| `start_image_with_attributes_tag` | &lt;IMG ...> with settings: lays out the text before it and clears the picture's settings before they are read |
| `tagAct_100` | SRC=... in &lt;IMG ...>: keeps the picture's name |
| `tagAct_101` | WIDTH=... in &lt;IMG ...>: keeps the width the picture is drawn at (dots) |
| `tagAct_102` | HEIGHT=... in &lt;IMG ...>: keeps the height the picture is drawn at (dots) |
| `tagAct_106` | USEMAP=... in &lt;IMG ...>: keeps the name of the image map the picture uses |
| `tagAct_710` | &lt;AREA ...>: clears the area's settings before they are read |
| `tagAct_711` | SHAPE=... in &lt;AREA ...>: keeps the shape of the area (only RECT is used) |
| `tagAct_713` | HREF=... in &lt;AREA ...>: keeps the address the area leads to |

### [table_tags.c](table_tags.c)

| Function | What it does |
|---|---|
| `start_table_with_attributes_tag` | Handles &lt;TABLE ...> (a table with attributes): starts a new table; its attributes follow |
| `start_table_tag` | Handles &lt;TABLE> with no attributes: starts a new table at once |
| `finish_table_tag` | Handles the ">" that ends a &lt;TABLE ...> tag: sets the new table up from the attributes read and places it |
| `read_table_border_attribute` | Reads &lt;TABLE BORDER=n> (measuring pass): the frame round the table, one dot wider than given unless it is 0 |
| `read_table_bordercolor_attribute` | Reads &lt;TABLE BORDERCOLOR=...> (measuring pass): the colour of the table's frame |
| `Html_TagEndTable` | Handles &lt;/TABLE>: closes the table |
| `start_row_with_attributes_tag` | Handles &lt;TR ...>: starts a row |
| `start_row_tag` | Handles &lt;TR> with no attributes: starts a row as start_row_with_attributes_tag does, but sets the row up at once (finish_row_tag) on every pass, with no jump ... |
| `finish_row_tag` | Handles the ">" that ends a &lt;TR ...> tag: sets the new row up from its table and places it; on the measuring pass it also keeps where its cells start in the ... |
| `read_row_bgcolor_attribute` | Reads &lt;TR BGCOLOR=...>: the row's background colour, kept as the colour of the row's cells (the cell settings, tdAttr), which each cell of the row then takes |
| `Html_TagEndTr` | Handles &lt;/TR>: closes the row |
| `tagAct_052` | Handles &lt;TH ...>: starts a heading cell, in bold |
| `start_heading_cell_tag` | Handles &lt;TH> with no attributes: starts a heading cell (bold text) as tagAct_052 does, then finishes the cell at once (finish_cell_tag), since no settings ... |
| `tagAct_053` | Handles &lt;TD ...>: starts a cell |
| `start_cell_tag` | Handles &lt;TD> with no attributes: starts a cell as tagAct_053 does, then finishes the cell at once (finish_cell_tag), since no settings follow |
| `finish_cell_tag` | Handles the ">" that ends a &lt;TD ...> or &lt;TH ...> tag: lays the new cell out in its row (with its BACKGROUND picture on the drawing pass), carries on the cells ... |
| `read_cell_nowrap_attribute` | Reads &lt;TD NOWRAP> or &lt;TH NOWRAP> (measuring pass): the cell's words stay on one line |
| `Html_TagEndTd` | Handles &lt;/TD> and &lt;/TH>: closes the cell |
| `init_table_data` | Clears &lt;TABLE>'s attributes for the next table: no colours, 2 dots between cells |
| `init_tr_data` | Clears &lt;TR>'s attributes for the next row: no alignment, no colour |
| `init_td_data` | Clears &lt;TD>'s and &lt;TH>'s attributes for the next cell: no colour, words wrap onto new lines |
| `set_cell_valign_offset` | Sets how far down the cell its words start: at the top for VALIGN=TOP (2) and in a &lt;PRE> cell, at the bottom for BOTTOM (3), else in the middle (1) |
| `read_table_cellpadding_attribute` | Reads &lt;TABLE CELLPADDING=n> (measuring pass): the space inside each cell, round its words |
| `read_table_cellspacing_attribute` | Reads &lt;TABLE CELLSPACING=n> (measuring pass): the space between cells |
| `read_table_width_attribute` | Reads &lt;TABLE WIDTH=...> (measuring pass): dots, or a percentage of the width of the cell the table is in |
| `read_table_height_attribute` | Reads &lt;TABLE HEIGHT=...> (measuring pass): the table's height |
| `read_table_bgcolor_attribute` | Reads &lt;TABLE BGCOLOR=...> (measuring pass): the table's background colour; an empty value keeps the one before |
| `tagAct_321` | Reads &lt;TR ALIGN=...>: how the row's words line up across (left, centre, right), from the table of alignments |
| `tagAct_322` | Reads &lt;TR VALIGN=...>: how the row's words line up from top to bottom, from the table of alignments |
| `read_cell_width_attribute` | Reads &lt;TD WIDTH=...> (measuring pass): dots, or a percentage of the table's width |
| `read_cell_height_attribute` | Reads &lt;TD HEIGHT=...> (measuring pass): the cell's height |
| `read_cell_rowspan_attribute` | Reads &lt;TD ROWSPAN=n> (measuring pass): how many rows the cell reaches down over; 1 counts as none |
| `read_cell_bgcolor_attribute` | Reads &lt;TD BGCOLOR=...> (measuring pass): the cell's background colour; an empty value keeps the one before |
| `tagAct_319` | Reads &lt;TABLE BACKGROUND=...>: keeps the name of the table's background picture |
| `read_cell_colspan_attribute` | Reads &lt;TD COLSPAN=n> (measuring pass): how many columns the cell reaches across; 1 counts as none |
| `tagAct_3401` | Reads &lt;TD BACKGROUND=...>: keeps the name of the cell's background picture |
| `read_cell_align_attribute` | Reads &lt;TD ALIGN=...> or &lt;TH ALIGN=...> (measuring pass): how the cell's words line up across |
| `read_cell_valign_attribute` | Reads &lt;TD VALIGN=...> or &lt;TH VALIGN=...> (measuring pass): how the cell's words line up from top to bottom |

### [text_tags.c](text_tags.c)

| Function | What it does |
|---|---|
| `start_bold_tag` | &lt;B> and &lt;STRONG>: text is bold from here, in the open table cell or on the page |
| `Html_TagEndB` | &lt;/B> and &lt;/STRONG>: text is no longer bold (a table's heading cell, &lt;TH>, stays bold) |
| `tagAct_042` | &lt;H1> to &lt;H6>: a heading |
| `tagAct_193` | &lt;FONT> with nothing in it: back to the normal font size, 3 (the text "3", lit_1389_006677C0) |
| `start_font_with_attributes_tag` | &lt;FONT ...> with settings: lays out the text before it and starts a new font; its settings (colour, size) are read next |
| `finish_font_tag` | The ">" that ends &lt;FONT ...>: takes the colour and size just read into use |
| `tagAct_033` | &lt;/FONT>, &lt;/SMALL> and &lt;/BIG>: back to the font used before |
| `tagAct_602` | &lt;SMALL>: the font one size smaller (1 at the least) |
| `tagAct_603` | &lt;BIG>: the font one size bigger (7 at the most) |
| `tagAct_028` | &lt;U>: what follows is underlined |
| `tagAct_029` | &lt;/U>: stops underlining |
| `tagAct_038` | &lt;STRIKE>: what follows is struck out (a line through it) |
| `tagAct_039` | &lt;/STRIKE>: stops striking out |
| `end_heading_tag` | &lt;/H1> to &lt;/H6>: lays out the heading, ends its line and goes back to the font used before it |
| `tagAct_192` | SIZE=... inside &lt;FONT ...>: keeps the size's text, used when the tag ends |

Made by `tools/signs.py`.
