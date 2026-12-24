# Drawing

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **drawing**

**This folder:** Drawing the page and what is around it: shapes, the page's items, scroll bars, the menu, the pointer.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [adding_page_items.c](adding_page_items.c)

| Function | What it does |
|---|---|
| `Html_NewPage` | Starts a new page |
| `stockMetaRefresh` | &lt;META>'s refresh: goes to url after secs seconds, counted in 30 frames each; 0 waits one second |
| `stockBgColor` | The page's background colour; black on a page shown plain |
| `stockBaseURL` | &lt;BASE HREF>'s address: keeps it and has relative links read against it |
| `Draw_Cmd` | Makes a page object of kind `kind` (enum PageObjKind) from one of the HTML layout's draw commands: the first free slot of gBrowserWork->obj (none free: the ... |
| `Draw_Title` | The page's title, at the bottom left, cut to PAGE_TITLE_MAX characters (its end replaced by " ...") |
| `Draw_Text` | A run of text in the given colour and size (nothing for a lone space, single- or double-byte) |
| `Draw_LinkText` | A link: its text, and href, where it goes |
| `Draw_Submit` | A form's submit button, with its label |
| `Draw_Reset` | A form's reset button, with its label |
| `Draw_InputImage` | A form's image button (name, image src, alt text); nothing for an empty box or a hidden page |
| `Draw_PageButton` | A page button, with its label |
| `Draw_TextInput` | A text box: name, value and maxlen |
| `Draw_PasswordInput` | A password box, as the text box above |
| `Draw_SelectBegin` | A drop-down list's start (its name) |
| `Draw_Option` | One option of the list: its text, its value and whether it is selected |
| `Draw_SelectEnd` | The list's end: its box on the page |
| `Draw_Rule` | A horizontal rule |
| `Draw_Radio` | A radio button, 20 by 20 pixels: checked, name, value, access key |
| `Draw_Checkbox` | A check box, 20 by 20 pixels: checked, name, value, access key |
| `stockBgImage` | The page's background image; none for an empty name, and nothing at all on a hidden page |
| `Draw_Image` | An image (src, alt text); nothing for an empty box or a hidden page |
| `Draw_ImageMap` | An image map, or one area of it (src, href, alt text; key is the access key code, with the bit 0x80 for a map's area) |
| `Draw_Anchor` | A named place in the page, kept as "#name" |
| `Draw_Cell` | A table cell: its background image, then its fill inside the border and the border itself (bcolor) |
| `Draw_Table` | A table: its background image, then the table itself |
| `Draw_StruckText` | Struck-out text (with href when it is a link) |
| `Draw_UnderlinedText` | Underlined text (with href when it is a link) |
| `Draw_FormBegin` | A form's start: its action and whether it posts |
| `Draw_Hidden` | A form's hidden value (name, value) |
| `set_csv_block_kind` | Sets the kind of the page's &lt;CSV> block, keeping the one before; kinds 1, 2, 4 and 5 show the page plain |
| `Page_SetStyle` | Sets the page's style flags (PAGE_STYLE_\*), its message and its mode, then its margins; no reload for 30 frames |
| `Disp_Start_PullDown` | Starts a &lt;SELECT>'s list, with no option measured yet; drawn on the drawing pass outside a frame |
| `IsSpace` | Tells whether c is white space, by the character class table: bit 1 of a character's class |
| `add_dropdown_option_text` | Skips the white space at the start of an option's text and cuts it off at the end, remembers the longest text of the list and, when this is the drawing pass ... |
| `Disp_Title` | &lt;/TITLE>: the text read so far is the page's title; shown on the drawing pass outside a frame |
| `pushTableImage` | Puts a background on the stack of the open tables and cells, on the drawing pass; the 16th and later ones share the last entry |
| `pullTableImage` | Takes a background off the stack of the open tables and cells |
| `Disp_TABLE_Line` | Draws the box of a table or cell with the background on top of the stack; only on the drawing pass and outside a frame |

### [bars_menu_and_pointer.c](bars_menu_and_pointer.c)

| Function | What it does |
|---|---|
| `BsHScrlBarTrans` | Draws layer 2's objects: the scroll bars and the status line |
| `DlgVScroll_Create` | Makes the bar at the page's right edge (mode 1): 16 by 380, below the top margin |
| `DlgVScroll_Update` | The right bar's step: its look follows the state dlgVScrollState; 3 and 4, a press, go back to 2 on the fourth frame |
| `BsVScrlBarTrans` | Draws layer 2's objects, as BsHScrlBarTrans does |
| `DlgHScroll_Create` | Makes the bar at the page's bottom edge (mode 1): 584 by 16 |
| `DlgHScroll_Update` | The bottom bar's step, as DlgVScroll_Update with dlgHScrollState |
| `BsTitleBarTrans` | Draws layer 2's objects, as BsHScrlBarTrans does |
| `DlgStatus_Create` | Makes the line under the bottom bar (mode 1), as wide as the screen less its margins |
| `DlgStatus_Update` | The line's step: its look follows the state dlgStatusState |
| `BsToolMenuTrans` | Draws layer 3's objects: the menu |
| `DlgMenu_Create` | Makes the menu (mode 1): 200 by 150 at 200, 150 |
| `DlgMenu_Update` | The menu's step: its look follows the state dlgMenuState |
| `Browser_OpenKeyboard` | Starts typing on msg with room for len characters (at most 255), and keeps a copy of it as the soft keyboard's text: an empty one when msg is too long |
| `Browser_RunKeyboard` | A frame of the soft keyboard, for whatever form text is being typed: draws and steps it, and on its answer ends it and returns the typed text (1 accepted; -1 ... |
| `BsSoftKbdTrans` | Draws layer 4's objects: the soft keyboard |
| `DlgInput_Create` | Makes the soft keyboard's object (mode 1) |
| `DlgInput_Update` | The soft keyboard's step: its look follows the state dlgInputState |
| `BsCursorTrans` | Draws layer 8's objects: the pointer |
| `DlgPointer_Create` | Makes the pointer (mode 1): 20 by 20 at 150, 100 |
| `DlgPointer_Update` | The pointer's step: its look follows the state dlgPointerState |
| `DlgPointer_Draw` | Draws the pointer, or the focus |
| `BsDialogTrans` | Draws the dialog box's layer of page objects |
| `DlgBox_Create` | Makes the dialog box (mode 1): 213 by 128 at 213, 128 |
| `DlgInput_Draw` | Draws the text box of the keyboard dialog and, when the keyboard closes, takes what was typed: into the page's text or password box, or, for a registration ... |

### [border_and_fade.c](border_and_fade.c)

| Function | What it does |
|---|---|
| `draw_page_frame_and_fade` | Draws the frame around the page: plain borders, or the title bar and its buttons, then any fade |

### [dialog_boxes.c](dialog_boxes.c)

| Function | What it does |
|---|---|
| `BrowserDlg_DrawMsgBox` | The message box of the network save and of the kept login: it asks (dialog kind 4 or 6 in BDLG_MODE_CHOICE, with the chosen line lit), then shows the result or ... |
| `BrowserDlg_DrawYesNo` | The yes/no box of the registration: its question (text 0) and the two buttons, Yes and No (texts 1 and 2) |
| `BrowserDlg_DrawOk` | The one-button box of the registration: its text (3) and the OK button (4) |
| `BrowserDlg_DrawQuestion` | A yes/no box of the registration that asks text 5 (dialog kind 9) or text 6 (kind 10), with the buttons of texts 1 and 2 |
| `BrowserDlg_DrawPortalTop` | The leave dialog |
| `Page_TileImage` | Tiles the page texture in slot texSlot over the object's rectangle, from its top left corner, row by row; the tiles of the last column and row are cut to the ... |

### [draw_list.c](draw_list.c)

| Function | What it does |
|---|---|
| `TransReset` | TransReset: empties the list of things the lobby's web page viewer draws each frame (room for 128 drawing functions) |
| `TransSet` | TransSet: adds a drawing function to that list, unless it is already on it or the list is full (128) |

### [one_line_of_text.c](one_line_of_text.c)

| Function | What it does |
|---|---|
| `Page_DrawTextLine` | Draws one line of text at (x, y) in half the brightness of the colour (0xAARRGGBB; the alpha is replaced), at the given size |
| `Prim_Sprite` | Draws a part of the current texture (u0, v0 to u1, v1) in the rectangle at (x, y) of size w, h, at the far plane (zMax), x scaled to the screen's width; always ... |

### [page_background.c](page_background.c)

| Function | What it does |
|---|---|
| `DlgBackImg_Update` | Looks through the page's objects for its background image and takes its size once it has loaded |
| `DlgBackImg_Draw` | Draws the page's background: the plain picture first, unless the page's style has none, then the image tiled over the screen |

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
| `DlgPage_Draw` | The page's draw task: draws the items' backgrounds from the last one, then the items in order, shading the chosen one |
| `DlgMenu_Draw` | DlgMenu_Draw: draws the small menu of the lobby's web browser |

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
| `BsDrawTriangle` | Draws a flat triangle of one colour (no picture) through three points |
| `run_browser_draw_callbacks` | Draws the browser each frame: sets the drawing settings it uses (see-through blending on, no depth), runs each of its gDrawCallbackCount drawing functions in ... |
| `Draw_RectClipped` | Draws a filled rectangle of one colour from its top left to its bottom right corner, each corner first kept on the 640 by 448 screen |
| `Draw_TriClipped` | Draws a filled triangle of one colour through three points, unless it is off the screen: nothing is drawn when the third point is left of or above the screen, ... |
| `Page_DrawMark` | Draws one small mark from the browser's first picture at (x, y): the pointer (its active look when over something it can act on; both 3 pixels up and left of ... |
| `Page_DrawWidget` | Draws one piece of the browser's look at (x, y), w wide and h high, cut from the browser's pictures and tinted by color (0: no tint): the status bar, a text ... |
| `Page_DrawImage` | Draws a loaded page picture whole at (x, y), stretched to w by h |
| `drawDialogMenu` | Draws a dialog box's frame: four 32-pixel corners, with the edges and the middle stretched between them |
| `Draw_VLineClipped` | Draws a vertical line one pixel wide: keeps the rectangle on the screen (chopLine) and, unless it is off it, draws it one pixel wider and taller |
| `Draw_HLineClipped` | Draws a horizontal line one pixel high: keeps the rectangle from (x0, y0) to (x1, y1) on the screen (chopLine) and, unless it is off it, draws it one pixel ... |
| `Page_DrawFrame` | Draws a frame, thickness pixels thick, around a rectangle, kept inside the page view (the page's margins and its 584 by 380 view); nothing is drawn when the ... |
| `Page_DrawThinFrame` | Draws a one-pixel frame around a rectangle, its corners kept inside the page's margins |
| `chopLine` | Keeps a rectangle (its corners at \*x0, \*y0 and \*x1, \*y1) on the 640 by 448 screen, moving its edges in place |
| `drawScreenFilter` | Darkens the whole screen with a half see-through black rectangle, to dim the page behind a dialog (draw_page_frame_and_fade calls it) |
| `Page_DrawObjBack` | Draws a page object's background, before the objects themselves (DlgPage_Draw calls it for each object, last to first), when it lies on the page view: a ... |
| `Page_DrawObj` | Draws one page object when it lies on the page view (text may start up to 40 pixels above it), and notes whether it was drawn (visible) |
| `Page_DrawDropList` | Draws an open drop-down list (the select object at listObjIdx) while the player picks from it |

### [text_colours.c](text_colours.c)

| Function | What it does |
|---|---|
| `Browser_InitTextColors` | Browser_InitTextColors: sets up the colours of a lobby web page's text |
| `Browser_ColorSlot` | Browser_ColorSlot: finds the font colour set for a colour a web page asks for, making one if needed |

### [windows_and_scroll_bars.c](windows_and_scroll_bars.c)

| Function | What it does |
|---|---|
| `DlgBox_Update` | Picks the dialog box object's state and rectangle from the kind of box asked for (NetBrowserWork.dlgBoxKind, BDLG_KIND_\*): the loading mark, in the middle or ... |
| `PulseWindow` | The dialog box's pulse: glow runs up to 255 and back down in steps of GLOW_STEP, glowDir giving the direction |
| `PulseWindowClamped` | The loading mark's pulse in File 2: as PulseWindow, but glow never passes 255 or 0 |
| `DlgBox_Draw` | Draws the dialog box by its state (BDLG_BOX_\*): nothing when hidden; the pulsing loading mark (states 1 and 2, a texture strip, shown in 600-frame rounds); the ... |
| `DlgVScroll_Draw` | Draws the vertical scroll bar: its two arrows, its track and, when the page can scroll, its thumb |
| `DlgStatus_Draw` | Draws the bar under the page (when the page has a status bar): the page item's title, or the word for "address" and the page's current address, or the item's ... |
| `DlgHScroll_Draw` | Draws the horizontal scroll bar: its two arrows, its track and, when the page can scroll, its thumb |

### [work_objects.c](work_objects.c)

| Function | What it does |
|---|---|
| `BrowserWork_InitFreeList` | Strings the browser's work objects into the free list |
| `BrowserWork_TakeFree` | Takes the first work object off the browser's free list; NULL when none is left |
| `PageObj_ReturnToPool` | Clears work object w and puts it back on the browser's free list |
| `PageObj_Alloc` | Takes a free work object and puts it on layer's list, at the front or (atTail != 0) at the end |
| `PageObj_Free` | Takes work object w off its layer's list and gives it back to the free list |
| `BsWorkMove` | Runs the step of every active work object of a layer |
| `PageObj_DrawLayer` | Draws every visible work object of a layer |

### [work_objects_of_the_page.c](work_objects_of_the_page.c)

| Function | What it does |
|---|---|
| `Page_AllocObjs` | Page_AllocObjs: gets a blank page ready in the lobby's web page viewer |

Made by `tools/signs.py`.
