# Reading html

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **reading html**

**This folder:** Reading a page's HTML: the parser, the attributes of a tag, the characters written by name.

## How it works

- Reads a page's HTML text tag by tag, ready for the tags and the layout.
- Turns the codes for special characters back into letters, and reads quoted values up to a set length.
- The reading can be stopped part-way when the player leaves the page.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [clearing_and_stopping.c](clearing_and_stopping.c)

| Function | What it does |
|---|---|
| `BsParseInitialize` | BsParseInitialize: gets the web page reader ready for a new page (Bs: lobby web browser) |
| `BsParseCancel` | BsParseCancel: stops the web page reader part-way through a page (the player left the page before it finished loading) (Bs: lobby web browser) |

### [entities_in_text.c](entities_in_text.c)

| Function | What it does |
|---|---|
| `check_special_character` | check_special_character: turns the codes a web page uses for special characters back into the characters |

### [parser.c](parser.c)

| Function | What it does |
|---|---|
| `Html_ReadQuotedText` | Reads the next text in double quotes ("...") from the page into dst (at most max letters, line breaks dropped) and moves the reading place past the closing ... |
| `lookup_keyword` | Looks up the word at text (in capitals, up to '>' or 30 letters) in the keyword table tbl (size bytes long) |
| `Html_GameStyle` | Reads a &lt;GAME-STYLE> list: entries like "MOUSE=ON" that say what the page lets the player do (use the pointer, scroll, go back or forward, cancel, reload) |
| `Html_ParseTag` | At a '&lt;' or '&' (or inside a tag), looks the text up in the list of tags the reader knows at this point (the current mode's tag set: one list for the page's ... |
| `Html_Comment` | Reads a comment in the page |
| `start_parse_pass` | Sets the reader and the layout up for one pass over the page (HTML_PASS_\*): everything back to the start, with black text and blue links on white |
| `Html_ParseSome` | Reads the page from where it is until the page's end (returns 0) or until maxTags tags have been handled (returns 1, so a big page is read over several ... |
| `Html_Parse` | Lays out and draws a page in steps (gHtmlParseStep), at most maxTags tags a call |
| `restart_html_parse` | Sends Html_Parse back to its first step for the next page |

### [starting_and_running.c](starting_and_running.c)

| Function | What it does |
|---|---|
| `BsParseStart` | BsParseStart: starts reading a web page for the lobby's viewer, unless one is already being read (Bs: lobby web browser) |
| `run_html_parser_slice` | run_html_parser_slice: reads a little more of the web page being loaded, without holding the game up |

### [tag_attributes.c](tag_attributes.c)

| Function | What it does |
|---|---|
| `get_tag_in_parameter` | Copies an attribute's value (the text after its '=') into buf, at most size bytes, keeping two-byte Japanese letters (Shift-JIS) whole |
| `get_tag_in_parameter2` | Copies an attribute's value into buf in capitals, at most size bytes, for keywords (ALIGN=center becomes CENTER) |
| `get_tag_in_parameter3` | Copies the value of &lt;META CONTENT=...> into buf, at most size bytes: it ends at '"' or ';' (CONTENT="5; URL=..." keeps "5", the wait before the page's timed ... |
| `get_numeric_parameter5` | Turns a colour attribute into one number, 0xRRGGBB (red, green, blue, 0 to 255 each): "#RRGGBB" in hex, or a colour name from gHtmlColorNames (in any case) |
| `get_numeric_parameter2` | Turns an attribute's text into a whole number from its digits (other characters are skipped, so "1a2" is 12) |
| `Html_ParseLength` | Turns a width or height attribute into pixels: "N" is N pixels; "N%" is N per cent of whole (of the page's width, 584 pixels, when whole is 0) |
| `Html_ParseFontSize` | Turns &lt;FONT SIZE=...> into a text size from 1 to 7: "+N" or "-N" counts from 3 (held to 7 and to 1); a bare digit is taken as it is (0, 8 and 9 too); anything ... |
| `Html_SkipSpaces` | Skips spaces and tabs at pos, but only at the start of a line and when no text flag (such as PRE, text kept as typed) is set, so a line never starts with blanks |
| `Html_LookupKeyword` | Finds a keyword's value: puts word in capitals and looks it up in table (size bytes of entries) |

Made by `tools/signs.py`.
