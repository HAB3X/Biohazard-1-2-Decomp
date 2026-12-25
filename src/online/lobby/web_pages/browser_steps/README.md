# Browser steps

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **browser steps**

**This folder:** The browser's steps: starting, each frame, waiting for a page, leaving.

## How it works

- The browser's steps: what it does next, one step a frame, in numbered modes (mode 1 asks for a page, then fetches it).
- Following a link, sending a form or going back sends the browser to the fetch step again.
- Empty steps keep running every frame once the browser or a dialog has finished.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [changing_step.c](changing_step.c)

| Function | What it does |
|---|---|
| `BsRetValOnly` | The browser's "nothing more" mode (BMODE_DONE): an empty step that runs every frame once the browser has finished |
| `Dialog_EmptyStep` | The dialogs' "stopped" step (DLG_STEP_STOPPED): an empty step that runs every frame after the portal fails |
| `Browser_ResetToModeOne` | Sends the browser back to the start of its page steps (mode 1, step 0: ask for the page), with no page object in use and the page's timed reload stopped |
| `To_BodyMain_RcvSrc` | Sends the browser to the step that fetches a page (mode 1, step 1), when the player follows a link, sends a form, goes back or reloads |
| `To_BodyMain_ActDsp` | Sends the browser to the step that shows the page and takes the player's input (mode 1, step 5), once the page and its images are in (PAGE_LOAD_DONE), with no ... |
| `To_QuitMain_Init` | Sends the browser to its end steps (mode 2, step 0) when the player leaves it or a page fails |
| `empty_network_screen_step` | An empty step in the network settings screens' step lists; it runs every frame while that screen waits |
| `Net_LoadOverlay` | Leaves File 1's network screens for another part of the program (an overlay, a block of code loaded over the screens): mode 0 the web browser (overlay 5, ... |

### [clearing_the_page.c](clearing_the_page.c)

| Function | What it does |
|---|---|
| `Page_New` | Page_New: clears the lobby's web page viewer before a new page is loaded |
| `BsSetRenderState` | BsSetRenderState: sets one of the drawing settings for the web page viewer, but only the two the viewer is allowed to change (the lights, RS_LIGHTING, and the ... |

### [frame.c](frame.c)

| Function | What it does |
|---|---|
| `close_browser_and_restore_font` | Closes the browser: frees the cached pictures, ends the web download, and loads the lobby's font (font file 7) again |
| `Browser_StartLeaving` | When the player asks to leave the browser, once: stops the requests still under way and waits for them in a step chosen by how far the page has loaded (asked ... |
| `Browser_RunFrame` | One frame of the browser: reads the controller, runs the downloads, checks the connection, runs the current top mode's step and draws |
| `Page_WaitPostThenLeave` | Waits until the browser's request has been answered, then quits the browser and moves it to its end mode (2) |
| `Browser_Timers` | Counts down the browser's timers, one a frame: the page's style wait, the page's own reload delay (a web page can ask to load another address after a time; it ... |
| `Page_CreateFrame` | Loads the browser's pictures (sets 3 and 4) and sets up each part drawn around the page: the backing, the page, the two scroll bars, the status line, the menu, ... |
| `BsQuitMain` | The browser's end mode, each frame (30 a second) while the browser closes: runs the current step of closing it, then keeps the background black (render state ... |

### [leaving.c](leaving.c)

| Function | What it does |
|---|---|
| `BsQuit01_Push1` | End step 1: steps and draws every layer of the browser (background, page, bars, menu, keyboard, dialog box, pointer) once more, so its objects can close, then ... |
| `free_page_objects_on_quit` | End step 2: frees the page's objects, in order until the first empty place, then goes on to step 3 |
| `release_page_for_quit` | End step 3 (File 1): lets go of the page's pictures and every work object, and gives the result "done" (BROWSER_DONE) |
| `To_ReqCancelWait` | Cancels every request the browser has running and goes to step `step`, which waits until they have stopped |
| `Browser_LeaveWithResult` | Leaves the browser with result (BROWSER_\*) for the game: the browser's mode becomes "done" (BMODE_DONE) at its first step |

### [page_has_arrived.c](page_has_arrived.c)

| Function | What it does |
|---|---|
| `Page_ClampScroll` | Keeps a scroll position (pos) at most the furthest the page can scroll (max); a position within that is pulled back by a few pixels (back: 20 across, 40 down), ... |
| `lay_out_arrived_page` | Page step 4: runs once the page has been read |

### [page_steps.c](page_steps.c)

| Function | What it does |
|---|---|
| `BsNormalMode` | One frame of the lobby's web browser (the game's own viewer for the online service's web pages) in its normal mode: empties the list of things to draw, runs ... |
| `BsInitMain` | Runs the browser's start's current step (from the table gBrowserStartSteps) |
| `Page_FreeObjs` | Gives back every object (a link, a picture, a form box) the last page made, up to the first empty place in the list, and empties those places |
| `Browser_TakeStartUrl` | A start step: clears the browser's result, copies the first page's address (gBrowserStartUrl), marks whether it is one of the KDDI account pages (KDDI is the ... |
| `Browser_StartFirstPage` | A start step: sets up the page's frame (scroll bars and status line shown), asks for the first page, clears the six login boxes (17 bytes each) and fills in ... |
| `Browser_RunLobbyStep` | Mode 1 (running a page): runs the page's current step (from gBrowserLobbySteps), then the picture loader (Loading_Request) |
| `Page_RequestStep` | Page step 0: asks for the page |
| `Page_ParseStep` | Page step 2: reads the page that came (its HTML, the text that describes a web page) and marks whether its address is one of the disc's or the game's own index ... |
| `run_shown_page` | Page step 5: runs a page that is on screen |
| `Browser_CloseAllDialogs` | End step 0, when the browser closes: marks every box around the page (background, page, status line, scroll bars, menu, keyboard, message box, pointer) to ... |

### [posting_to_the_server.c](posting_to_the_server.c)

| Function | What it does |
|---|---|
| `skip_post_step_one` | skip_post_step_one: step 1 of sending a form to the server: nothing to do but go on to the next step |
| `skip_post_step_two` | skip_post_step_two: step 2: nothing to do but go on |
| `skip_post_step_three` | skip_post_step_three: step 3: nothing to do but go on |
| `skip_post_step_four` | skip_post_step_four: step 4: nothing to do but go on |
| `wait_for_post_answer` | wait_for_post_answer: step 5: waits for the server's answer to the form that was sent, then ends the sending |
| `wait_for_last_post_answer` | wait_for_last_post_answer: step 6: waits for the last answer, then closes the viewer as "failed". File 2 also notes that no answer is awaited any more ... |

### [starting.c](starting.c)

| Function | What it does |
|---|---|
| `Browser_Start` | Starts the web browser, once each time it opens (the player opens a portal or lobby page) |

### [waiting_for_requests_to_end.c](waiting_for_requests_to_end.c)

| Function | What it does |
|---|---|
| `wait_for_cancel_then_show_page` | Page step 6: waits until what was stopped has ended, then shows the page again: the page's request (until its answer comes or fails), the reading of its HTML ... |
| `wait_for_cancel_then_go_in_history` | Page step 7: once the page and its pictures are in, goes back (histDir 1) or forward (2) in the page history |
| `end_wait_and_reset_browser` | Page step 8: once the page and its pictures are in, sends the browser back to the start of its normal mode |
| `end_wait_and_request_url` | Page step 9: once the page and its pictures are in, asks for the page at the address kept in gBrowserState->url, and waits for it |
| `end_wait_and_reload_page` | Page step 10: once the page and its pictures are in, loads the page again |
| `wait_for_cancel_then_quit_one` | Page step 11: once the page and its pictures are in, leaves the browser with end type 1 (bs_end_type, which the screen that opened it reads) |
| `wait_for_cancel_then_quit_two` | Page step 12: once the page and its pictures are in, leaves the browser with end type 2 |
| `wait_for_answer_then_show_error` | Page step 13: once the request has its answer, puts up the network error box over the page, with its cursor on the second choice, and goes back to step 5 (the ... |
| `wait_for_cancel_then_show_error` | Page step 14: once the page and its pictures are in, puts up the network error box over the page, with its cursor on the second choice, and goes back to step 5 |

### [waiting_for_requests_to_end_f2.c](waiting_for_requests_to_end_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `wait_for_cancel_then_quit_one` | wait_for_cancel_then_quit_one: a step of closing the lobby's web page viewer |
| `wait_for_cancel_then_quit_two` | wait_for_cancel_then_quit_two: the same step after the page's cancel link, noting the way it ended as 2 (closed with cancel) |

### [waiting_for_the_page.c](waiting_for_the_page.c)

| Function | What it does |
|---|---|
| `Browser_WaitForPage` | Page step 1: runs every frame while the player waits for a page; the loading box shows |
| `BsBody03_PrsSrc` | Page step 3: runs every frame while the page that arrived is read (parsed: its HTML text turned into the boxes and words to draw) |

### [watching_the_connection.c](watching_the_connection.c)

| Function | What it does |
|---|---|
| `Browser_CheckConnection` | Browser_CheckConnection: watches for the internet connection dropping while the lobby's web page viewer is open |

Made by `tools/signs.py`.
