# Web pages

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **web pages**

**This folder:** The small web browser that shows the lobby's pages.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [browser_steps/](browser_steps) | The browser's steps: starting, each frame, waiting for a page, leaving | 55 |
| [dialogs/](dialogs) | The browser's dialog boxes and its error pages | 21 |
| [drawing/](drawing) | Drawing the page and what is around it: shapes, the page's items, scroll bars, the menu, the pointer | 120 |
| [html_tags/](html_tags) | What each HTML tag does, one file per kind of tag | 155 |
| [input_and_focus/](input_and_focus) | The pad, the pointer and the keyboard on a page: scrolling, the item with the focus, going back | 30 |
| [loading_and_cache/](loading_and_cache) | Getting pages: addresses, the request queue, the history and the cache, the browser's memory | 81 |
| [page_layout/](page_layout) | Laying out the page: lines of text, inputs, tables and their cells, the page's size | 76 |
| [pictures/](pictures) | Unpacking a page's PNG and BMP pictures and making textures of them | 34 |
| [reading_html/](reading_html) | Reading a page's HTML: the parser, the attributes of a tag, the characters written by name | 23 |

## Files here

### [browser_dialog_steps_f2.c](browser_dialog_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `BsPoster_NextStep` | Moves the web browser on to its next step |
| `Browser_AddressAction` | What the browser's address window does once the player has typed an address: while the page's pictures load it checks them; when the page is ready it asks the ... |
| `Browser_OpenAccount` | When the browser is closing to try again (the try-again mark, D_0024B324, is set) and the account page has an address, it opens that page and sends the ... |
| `Browser_LeaveRetry` | Leaves the page: frees its pictures and the browser's work, notes the page is being left, and picks the end step by the page (0 the first page, 5 the portal) |
| `Browser_SetupDialog` | Waits until the page's address request is ready, then forgets the next address, closes every part of the browser's window and goes back to loading |
| `Browser_IsDialogIdle` | Answers 1 while the browser has no page to load (its page step is 0), else 0 |
| `Browser_Leave` | Leaves the web browser with answer 1, or -0x64 (-100, try again) when the browser's mode (D_0024AEF8) is 3 |
| `Browser_ClearMode` | Clears the browser's mode (D_0024AEF8: the lobby reload sets 1 while the browser still has work) |

### [tag_actions_f2.c](tag_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ignore_tag` | ignore_tag: handles a tag of a lobby web page that the reader does nothing with |
| `read_image_alt_attribute` | read_image_alt_attribute: handles ALT="..." in an &lt;IMG> (picture) tag: the text to show in place of the picture is kept, with codes such as &amp; turned into ... |
| `tagAct_714` | tagAct_714: handles ALT="..." in an &lt;AREA> tag (a part of a picture that can be chosen): its text is kept (tagAct: web page, handle HTML tag) |
| `ignore_tag_end` | ignore_tag_end: handles a closing tag the reader does nothing with |
| `tagAct_191` | tagAct_191: handles COLOR="..." in a &lt;FONT> tag: the colour's name or number is kept as text for the layout to read (tagAct: web page, handle HTML tag) |

Made by `tools/signs.py`.
