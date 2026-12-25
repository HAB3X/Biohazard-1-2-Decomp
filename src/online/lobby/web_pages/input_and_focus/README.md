# Input and focus

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **input and focus**

**This folder:** The pad, the pointer and the keyboard on a page: scrolling, the item with the focus, going back.

## How it works

- Moving the pointer or the focus (the field or link that is chosen) on a page, the back and forward history, and the values the account pages hand back.
- Going back with nowhere to go shows the same page again.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [account_form_texts.c](account_form_texts.c)

| Function | What it does |
|---|---|
| `AccountForm_SetText` | Stores one text an account page handed back (from its list of values, Html_Csv) in its field of gBrowserAccount: kind picks the field (1, 2, 4 to 18; 3, 19 and ... |

### [back_forward_and_reload.c](back_forward_and_reload.c)

| Function | What it does |
|---|---|
| `Page_Navigate` | Moves the pointer or the focus on a lobby web page |
| `historyForward` | Opens the next page in the history (after the player went back), or shows this page again when there is none |
| `Browser_GoBack` | Goes back in the history: opens the page before, or shows this page again when there is nowhere to go |
| `Page_ReloadOrShow` | Asks the server for the page again, when the page may be reloaded and no style wait is running; with nothing to ask for, shows the page as it is |
| `Page_ScrollInput` | Scrolls a lobby web page that has the right scroll bar (PAGE_STYLE_VSCROLL) |
| `Page_DragScroll` | Drags a scroll bar's thumb (the bar's movable block) with the pointer while confirm is held |

### [choosing_an_item.c](choosing_an_item.c)

| Function | What it does |
|---|---|
| `PageObj_Activate` | PageObj_Activate: tries to put the pointer of the lobby's web page viewer on one thing on the page |

### [drawing_the_focus.c](drawing_the_focus.c)

| Function | What it does |
|---|---|
| `Page_DrawFocus` | Marks the item the player has picked on a lobby web page, every frame while the pointer is drawn: an image button gets its skin picture (by its shape, in the ... |

### [item_under_the_pointer.c](item_under_the_pointer.c)

| Function | What it does |
|---|---|
| `Page_PointAt` | Page_PointAt: works out what the pointer of the lobby's web page viewer is resting on |

### [links_and_forms.c](links_and_forms.c)

| Function | What it does |
|---|---|
| `Select_ListClick` | A click while drop-down list i is open |
| `Link_Follow` | Follows the link the player clicked (page object i; its address is in s1) |
| `Form_Submit` | Sends the form that holds the button the player pressed (page object number button) |
| `Portal_HandleData` | Acts on the answer of a portal data page, by its kind (BrowserState.pageMode, the &lt;CSV> block's kind), once its result is "OK": - a session answer (1 ... |

### [list_cursor_and_entries.c](list_cursor_and_entries.c)

| Function | What it does |
|---|---|
| `List_MoveCursor` | Moves a page dialog's chosen line (BrowserSub.dlgCursor) back or on from the pad, the stick or the arrow keys, keeps it between 1 and the line count (arg0) and ... |
| `parse_list_entry_fields` | Reads lobby server entry n's name (12 letters at most) and text (244 bytes at most) from a comma-separated record ("id,name,value"), then sets the entry's ... |
| `Html_Csv` | Reads the quoted texts of a page's &lt;CSV> block (the reader is on "&lt;CSV>") into the account form's store, by the block's kind: the session's or the account's ... |

### [moving_the_focus.c](moving_the_focus.c)

| Function | What it does |
|---|---|
| `Page_ScrollToItem` | Page_ScrollToItem: moves the pointer of the lobby's web page viewer to a link or box on the page, scrolling the page if that thing is off screen |

### [pointer_and_keys_f2.c](pointer_and_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `close_open_select_list` | Closes the open select list: puts the pointer 10 pixels below the top of the list's field and plays the cancel sound |
| `Select_Down` | Moves the open list's cursor down a row |
| `Select_Up` | Moves the open list's cursor up a row; at the first row shown, the list scrolls back instead, until its first choice |
| `check_pointer_move_allowed` | Answers -1 when a key or button has already moved the choice this frame: Enter or an arrow key was down last frame, an arrow key is down now, a direction ... |

### [reading_the_pad.c](reading_the_pad.c)

| Function | What it does |
|---|---|
| `Browser_ReadPad` | Browser_ReadPad: reads the controller for the lobby's web browser (the pages from Capcom's server that the online lobby shows) (Pad: controller) |

### [scrolling_and_pointer.c](scrolling_and_pointer.c)

| Function | What it does |
|---|---|
| `reset_pointer_and_dialog` | Puts the pointer at (150, 100) with no drag and no dialog open |
| `Page_PointerScroll` | A click (confirm) of the pointer on the page's scroll bars, when no drop-down list is open |
| `Page_Clamp` | Keeps the view inside the page (it cannot scroll past the top, the bottom or the sides) and the pointer inside the screen's margins (x to 630, y to 438) |
| `ScrollXY` | Scrolls the page by (dx, dy) screen dots and closes any open drop-down list |
| `move_page_by_pad` | A move by the scroll bars' arrows (BMOVE_\*): scrolls the page by (dx, dy) pixels, or an open drop-down list by dy lines |
| `Page_Click` | A click (confirm or Enter) of the pointer on the page itself, below the scroll bars |
| `Form_Reset` | A form's reset button: finds the form the button belongs to (the last form start before it) and empties every text and password box of that form |

Made by `tools/signs.py`.
