# Drawing

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **drawing**

**This folder:** Drawing the page and what is around it: shapes, the page's items, scroll bars, the menu, the pointer.

## How it works

- Builds and draws a web page: starts an empty page, then keeps what the tags ask for, such as the background colour (BODY BGCOLOR), the base address (BASE HREF) and a page that moves on by itself after some seconds (META refresh).
- The text, tables and pictures are drawn each frame from what the reader kept.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [adding_page_items.c](adding_page_items.c)

| Function | What it does |
|---|---|
| `Html_NewPage` | Starts a new, empty page: the page reader calls it when it starts reading a page that is not inside a web-page frame, and the old page's objects go |
| `stockMetaRefresh` | A page that moves on by itself (HTML's &lt;META> refresh): keeps the address url and opens it after secs seconds (30 frames each; 0 waits one second) |
| `stockBgColor` | Sets the page's background colour (HTML's &lt;BODY BGCOLOR>) |
| `stockBaseURL` | Keeps the page's base address (HTML's &lt;BASE HREF>): links that give only part of an address are read from it |
| `Draw_Cmd` | Adds one object to the page: a text, link, box, button, list, picture, table or form part (kind, one of PageObjKind) |
| `Draw_Title` | Adds the page's title at the bottom left of the screen (16, 428 pixels), cut to 60 letters (a longer title ends in " ...") |
| `Draw_Text` | Adds a run of text in the given colour and size |
| `Draw_LinkText` | Adds a link: its text, and href, the address it opens |
| `Draw_Submit` | Adds a form's send button, with its label |
| `Draw_Reset` | Adds a form's clear button, with its label |
| `Draw_InputImage` | Adds a form's picture button (name, picture address, caption) |
| `Draw_PageButton` | Adds a page button, with its label: the button the page reader puts at the bottom left of some portal pages (page kinds 1, 2 and 4), 20 pixels tall |
| `Draw_TextInput` | Adds a text box: its name, what it shows and its letter limit (maxlen, at most 255 letters) |
| `Draw_PasswordInput` | Adds a password box, as Draw_TextInput does a text box |
| `Draw_SelectBegin` | Starts a drop-down list (its name) |
| `Draw_Option` | Adds one option of the open list: its text, its value and whether it is chosen |
| `Draw_SelectEnd` | Ends the open list and gives it its box on the page |
| `Draw_Rule` | Adds a straight line across the page |
| `Draw_Radio` | Adds an option button (only one of a group can be on), 20 by 20 pixels: on or off, name, value, access key |
| `Draw_Checkbox` | Adds a tick box, 20 by 20 pixels: ticked or not, name, value, access key |
| `stockBgImage` | Sets the page's background picture; an empty name gives none |
| `Draw_Image` | Adds a picture (its address and caption) |
| `Draw_ImageMap` | Adds a picture with links on it, or one linked area of it (picture address, link, caption) |
| `Draw_Anchor` | Adds a named place on the page (kept as "#name") that links can scroll to |
| `Draw_Cell` | Adds a table cell: its background picture, then its fill inside the border, then the border (colour bcolor) |
| `Draw_Table` | Adds a table: its background picture, then the table itself |
| `Draw_StruckText` | Adds crossed-out text (with href when it is a link) |
| `Draw_UnderlinedText` | Adds underlined text (with href when it is a link) |
| `Draw_FormBegin` | Starts a form: the address it sends to (action) and whether it sends by POST (post 1: the answers go in the body of the request, not in the address) |
| `Draw_Hidden` | Adds a form's hidden value (a name and value the form sends without showing) |
| `set_csv_block_kind` | Sets the kind of the page's data block (HTML's &lt;CSV>: the data a portal page hands the game) and keeps the kind before it |
| `Page_SetStyle` | Sets the page's look: its style marks (PAGE_STYLE_\*), its message and its mode, then its margins |
| `Disp_Start_PullDown` | Starts a drop-down list (HTML's &lt;SELECT>), with no option measured yet |
| `IsSpace` | Answers whether letter c is white space |
| `add_dropdown_option_text` | Adds one option of a drop-down list: skips the white space at the start of its text, notes the longest text of the list, cuts the spaces and tabs at the end ... |
| `Disp_Title` | The end of the page's title (HTML's &lt;/TITLE>): the text read so far becomes the title, added on the drawing pass outside a web-page frame |
| `pushTableImage` | Puts a table's or cell's background picture on the stack (the list of the tables and cells open now, newest on top), on the drawing pass |
| `pullTableImage` | Takes the newest background picture off the stack of open tables and cells |
| `Disp_TABLE_Line` | Adds the box of a table or cell as the page reader closes it, taking its background picture off the stack |

### [bars_menu_and_pointer.c](bars_menu_and_pointer.c)

| Function | What it does |
|---|---|
| `BsHScrlBarTrans` | Draws layer 2's objects: the scroll bars and the status line |
| `DlgVScroll_Create` | Makes the scroll bar at the page's right edge (mode 1): 16 by 380 pixels, 624 pixels across less the right margin, below the top margin |
| `DlgVScroll_Update` | The right scroll bar's step, each frame: its look follows the bar's state (dlgVScrollState) |
| `BsVScrlBarTrans` | Draws layer 2's objects, as BsHScrlBarTrans does |
| `DlgHScroll_Create` | Makes the scroll bar at the page's bottom edge (mode 1): 584 by 16 pixels, from the left margin, 412 pixels down less the bottom margin |
| `DlgHScroll_Update` | The bottom scroll bar's step, each frame: its look follows the bar's state (dlgHScrollState) |
| `BsTitleBarTrans` | Draws layer 2's objects, as BsHScrlBarTrans does |
| `DlgStatus_Create` | Makes the status line under the bottom bar (mode 1): the strip that shows the page's title, its address, or the text of what the pointer is on |
| `DlgStatus_Update` | The status line's step, each frame: its look follows the line's state (dlgStatusState) |
| `BsToolMenuTrans` | Draws layer 3's objects: the page's menu |
| `DlgMenu_Create` | Makes the page's menu (mode 1): 200 by 150 pixels, its top left corner at 200, 150 |
| `DlgMenu_Update` | The menu's step, each frame: its look follows the menu's state (dlgMenuState) |
| `Browser_OpenKeyboard` | Opens the soft keyboard on a box's text, with room for the given number of letters (at most 255), in the keyboard layout the box asks for (its third value, ... |
| `Browser_RunKeyboard` | A frame of the soft keyboard, for whatever form text is being typed: draws it (letters 22 by 22 pixels, the keyboard at 64, 300) and moves it on |
| `BsSoftKbdTrans` | Draws layer 4's objects: the soft keyboard |
| `DlgInput_Create` | Makes the soft keyboard's object (mode 1) |
| `DlgInput_Update` | The soft keyboard's step, each frame: its look follows the keyboard's state (dlgInputState) |
| `BsCursorTrans` | Draws layer 8's objects: the pointer |
| `DlgPointer_Create` | Makes the pointer (mode 1): 20 by 20 pixels at 150, 100, shown |
| `DlgPointer_Update` | The pointer's step, each frame: its look follows the pointer's state (dlgPointerState) |
| `DlgPointer_Draw` | Draws the pointer, or the focus (the frame round the link or box the player will pick) |
| `BsDialogTrans` | Draws layer 6's objects: the dialog box |
| `DlgBox_Create` | Makes the dialog box (mode 1): 213 by 128 pixels, its top left corner at 213, 128 |
| `DlgInput_Draw` | Draws the soft keyboard's text box and, when the keyboard closes, takes what was typed: into the page's text or password box, or, for a sign-up field, into the ... |

### [border_and_fade.c](border_and_fade.c)

| Function | What it does |
|---|---|
| `draw_page_frame_and_fade` | Draws the frame around the page every frame the browser shows a page (from its steps, such as Browser_CloseAllDialogs): plain borders, or the title bar, the ... |

### [dialog_boxes.c](dialog_boxes.c)

| Function | What it does |
|---|---|
| `BrowserDlg_DrawMsgBox` | Draws the message box of the network save and of the kept login |
| `BrowserDlg_DrawYesNo` | Draws the registration's yes/no box: its question (text 0 of string table 7) and the two buttons, Yes and No (texts 1 and 2), 84 by 32 pixels each, with the ... |
| `BrowserDlg_DrawOk` | Draws the registration's one-button box: its text (text 3 of string table 7) and the OK button (text 4) |
| `BrowserDlg_DrawQuestion` | Draws a yes/no box of the registration that asks text 5 (dialog kind 9) or text 6 (kind 10) of string table 7, with the buttons of texts 1 and 2 |
| `BrowserDlg_DrawPortalTop` | Draws the leave dialog |
| `Page_TileImage` | Tiles a page picture (texture slot texSlot) over a page object's rectangle, from its top left corner, row by row, as the background of a table or cell ... |

### [draw_list.c](draw_list.c)

| Function | What it does |
|---|---|
| `TransReset` | TransReset: empties the list of things the lobby's web page viewer draws each frame (room for 128 drawing functions: each draws one layer of the screen, such ... |
| `TransSet` | TransSet: adds a drawing function to that list, unless it is already on it or the list is full (128) |

### [one_line_of_text.c](one_line_of_text.c)

| Function | What it does |
|---|---|
| `Page_DrawTextLine` | Draws one line of text at (x, y) on the 640 by 448 screen, every frame its box or bar is up (dialog boxes, the status bar) |
| `Prim_Sprite` | Draws part of the current picture (from texel u0, v0 to u1, v1; a texel is one pixel of the picture) into the screen rectangle at x, y of size w, h (in pixels ... |

### [page_background.c](page_background.c)

| Function | What it does |
|---|---|
| `DlgBackImg_Update` | Finds the page's background image and takes its picture and size once it has loaded, every frame while a page is up |
| `DlgBackImg_Draw` | Draws the page's background every frame: first the browser's own backdrop (page picture 1, 256 by 224 pixels, stretched over the whole 640 by 448 screen), then ... |

### [page_layers.c](page_layers.c)

| Function | What it does |
|---|---|
| `BsBgImgTrans` | BsBgImgTrans: draws the back layer of the lobby's web page viewer: the page's background picture |
| `DlgBackImg_Create` | DlgBackImg_Create: makes the page viewer's background piece, the object that shows the web page's background picture behind the page |
| `BsPageObjTrans` | BsPageObjTrans: draws the second layer: the things on the page (text, pictures, links) |
| `DlgPage_Create` | DlgPage_Create: makes the page viewer's page piece, the object that draws the page's text, pictures and links |
| `DlgPage_Update` | DlgPage_Update: each frame, keeps the page's piece shown, or frees it (BOBJ_STATE_FREE) when the viewer has asked for the page to go |

### [page_objects_and_small_menu.c](page_objects_and_small_menu.c)

| Function | What it does |
|---|---|
| `DlgPage_Draw` | Draws the web page the player is looking at, every frame: first every item's background (from item 499 down to 1, so the first items' backgrounds end on top), ... |
| `DlgMenu_Draw` | Draws the lobby web browser's small menu: a window 200 dots wide and 110 high with three choices (back to the page, leave, close; lines 0 to 2 of the browser's ... |

### [queueing_the_passes.c](queueing_the_passes.c)

| Function | What it does |
|---|---|
| `MoveAndTransSet` | MoveAndTransSet: decides what the lobby's web page viewer draws this frame, and in which order |

### [rectangles_and_sprites.c](rectangles_and_sprites.c)

| Function | What it does |
|---|---|
| `Prim_DrawRect` | Prim_DrawRect: fills a rectangle on the lobby's web page with one colour (a table cell's background, a rule) |
| `Prim_DrawSprite` | Prim_DrawSprite: draws a picture, or a part of one, on the lobby's web page |

### [shapes.c](shapes.c)

| Function | What it does |
|---|---|
| `BsDrawTriangle` | Draws a flat triangle of one colour (no picture) through three points, in screen pixels |
| `run_browser_draw_callbacks` | Draws the browser each frame (Browser_RunFrame calls it): sets the drawing settings it uses, runs each drawing function on the frame's draw list in turn (the ... |
| `Draw_RectClipped` | Draws a filled rectangle of one colour from its top left to its bottom right corner, each corner first kept on the 640 by 448 screen |
| `Draw_TriClipped` | Draws a filled triangle of one colour through three points, unless it is off the screen: nothing is drawn when the third point is left of or above the screen, ... |
| `Page_DrawMark` | Draws one small mark from the browser's first picture at (x, y): the pointer (its active look when over something it can act on; both 3 pixels up and left of ... |
| `Page_DrawWidget` | Draws one piece of the browser's look at (x, y), w wide and h high, cut from the browser's pictures and tinted by color (0: no tint): the status bar, a text ... |
| `Page_DrawImage` | Draws a loaded page picture whole at (x, y), stretched to w by h, in screen pixels |
| `drawDialogMenu` | Draws a dialog box's frame: four 32-pixel corners, with the edges and the middle stretched between them |
| `Draw_VLineClipped` | Draws a vertical line one pixel wide: keeps the rectangle on the screen (chopLine) and, unless it is off it, draws it one pixel wider and taller |
| `Draw_HLineClipped` | Draws a horizontal line one pixel high: keeps the rectangle from (x0, y0) to (x1, y1) on the screen (chopLine) and, unless it is off it, draws it one pixel ... |
| `Page_DrawFrame` | Draws a frame, thickness pixels thick, around a rectangle, kept inside the page view (the page's margins and its 584 by 380 view); nothing is drawn when the ... |
| `Page_DrawThinFrame` | Draws a one-pixel frame around a rectangle, its corners kept inside the page's margins |
| `chopLine` | Keeps a rectangle (its corners at \*x0, \*y0 and \*x1, \*y1) on the 640 by 448 screen, moving its edges in place |
| `drawScreenFilter` | Darkens the whole screen with a half see-through black rectangle, to dim the page behind a dialog (draw_page_frame_and_fade calls it) |
| `Page_DrawObjBack` | Draws a page object's background, before the objects themselves (DlgPage_Draw calls it for each object, last to first), when it lies on the page view: a ... |
| `Page_DrawObj` | Draws one page object when it lies on the page view (text may start up to 40 pixels above it), and notes whether it was drawn (visible) |
| `Page_DrawDropList` | Draws an open drop-down list (the select object at listObjIdx) while the player picks from it, every frame the list is open |

### [text_colours.c](text_colours.c)

| Function | What it does |
|---|---|
| `Browser_InitTextColors` | Browser_InitTextColors: sets up the colours of a lobby web page's text |
| `Browser_ColorSlot` | Browser_ColorSlot: finds the font colour set for a colour a web page asks for, making one if needed |

### [windows_and_scroll_bars.c](windows_and_scroll_bars.c)

| Function | What it does |
|---|---|
| `DlgBox_Update` | Picks the dialog box's state and rectangle from the kind of box asked for (NetBrowserWork.dlgBoxKind, BDLG_KIND_\*): the loading mark, in the middle or small at ... |
| `PulseWindow` | The dialog box's pulse: glow runs up to 255 and back down by GLOW_STEP a frame, glowDir giving the direction, so the box's edge brightens and dims |
| `PulseWindowClamped` | The loading mark's pulse in File 2: as PulseWindow, but glow never passes 255 or 0 |
| `DlgBox_Draw` | Draws the dialog box by its state (BDLG_BOX_\*): nothing when hidden; the pulsing loading mark (states 1 and 2, a strip of the page texture, always at the same ... |
| `DlgVScroll_Draw` | Draws the vertical scroll bar at the view's right edge: its two arrows (each drawn pressed while held), its track and, when the page can scroll, its thumb, ... |
| `DlgStatus_Draw` | Draws the bar under the page (when the page has a status bar): the page item's title, or the word for "address" and the page's current address, or the item's ... |
| `DlgHScroll_Draw` | Draws the horizontal scroll bar under the view: its two arrows (each drawn pressed while held), its 584-pixel track and, when the page can scroll sideways, its ... |

### [work_objects.c](work_objects.c)

| Function | What it does |
|---|---|
| `BrowserWork_InitFreeList` | Links all 512 slots into the free chain, first to last |
| `BrowserWork_TakeFree` | Takes the first slot off the free chain and answers it; 0 when none is left |
| `PageObj_ReturnToPool` | Clears slot w and puts it back at the front of the free chain |
| `PageObj_Alloc` | Takes a free slot for a new object on layer and puts it on that layer's list: at the front, or at the end when atTail is not 0 |
| `PageObj_Free` | Takes object obj off its layer's list, joining its neighbours up, and gives its slot back to the free chain |
| `BsWorkMove` | Runs one step (its task) of every active object on layer, front to back |
| `PageObj_DrawLayer` | Draws (its trans) every object on layer that is set to show, front to back |

### [work_objects_of_the_page.c](work_objects_of_the_page.c)

| Function | What it does |
|---|---|
| `Page_AllocObjs` | Page_AllocObjs: gets a blank page ready in the lobby's web page viewer |

Made by `tools/signs.py`.
