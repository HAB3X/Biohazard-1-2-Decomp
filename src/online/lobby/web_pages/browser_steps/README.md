# Browser steps

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **browser steps**

**This folder:** The browser's steps: starting, each frame, waiting for a page, leaving.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [changing_step.c](changing_step.c)

| Function | What it does |
|---|---|
| `BsRetValOnly` | Empty |
| `Dialog_EmptyStep` | Empty |
| `Browser_ResetToModeOne` | Sends the browser to mode 1, step 0, with no object in use |
| `To_BodyMain_RcvSrc` | Sends the browser to the step that receives a page's source (mode 1, step 1) |
| `To_BodyMain_ActDsp` | Sends the browser to the step that shows the page (mode 1, step 5) |
| `To_QuitMain_Init` | Sends the browser to its end (mode 2), with mode telling why |
| `empty_network_screen_step` | Empty |
| `Net_LoadOverlay` | Leaves the network screens for overlay 5 (mode 0) or 4 (mode 1) once func_0058E1D0 is 0; returns 1 when done |

### [clearing_the_page.c](clearing_the_page.c)

| Function | What it does |
|---|---|
| `Page_New` | Page_New: clears the lobby's web page viewer before a new page is loaded |
| `BsSetRenderState` | BsSetRenderState: sets one of the drawing settings for the web page viewer, but only the two the viewer is allowed to change (the lights, RS_LIGHTING, and the ... |

### [frame.c](frame.c)

| Function | What it does |
|---|---|
| `close_browser_and_restore_font` | Closes the browser: frees the cached pictures, ends the web download, and loads the font and text list the lobby uses |
| `Browser_StartLeaving` | On a request to leave the browser, once: cancels the requests and waits for them in a step picked by how far the page has loaded (asked for: 15; images: 12), ... |
| `Browser_RunFrame` | One frame of the browser: reads the pad, runs the downloads and the leave request, runs the current screen's step and draws; returns the browser's result |
| `Page_WaitPostThenLeave` | Waits for the browser's answer, then quits the browser and moves it to its last stage |
| `Browser_Timers` | Counts down the page's style wait, its META refresh delay (while the menu, input and box states allow) and the timer of the last move |
| `Page_CreateFrame` | Loads the browser's pictures and sets up each of its drawing parts |
| `BsQuitMain` | The browser's end mode: runs the current step of closing the browser, then sets the render state |

### [leaving.c](leaving.c)

| Function | What it does |
|---|---|
| `BsQuit01_Push1` | Moves and draws every layer once more, so that its objects can close |
| `free_page_objects_on_quit` | Frees the page's objects |
| `release_page_for_quit` | Releases the page's textures and all the work objects and ends with result 1 |
| `To_ReqCancelWait` | Cancels all requests and goes to step step, which waits until they are |
| `Browser_LeaveWithResult` | Leaves the browser with a result (BROWSER_\*) |

### [page_has_arrived.c](page_has_arrived.c)

| Function | What it does |
|---|---|
| `Page_ClampScroll` | Keeps a scroll position at most max; one within it is pulled back by back pixels |
| `lay_out_arrived_page` | Takes the fetch result, then lays the new page out and scrolls to the anchor its address named |

### [page_steps.c](page_steps.c)

| Function | What it does |
|---|---|
| `BsNormalMode` | One frame of the lobby's web browser (the game's own viewer for the online service's web pages) in its normal mode: empties the list of things to draw, runs ... |
| `BsInitMain` | Runs the browser's start's current step (from the table gBrowserStartSteps) |
| `Page_FreeObjs` | Gives back every object (a link, a picture, a form box) the last page made, up to the first empty place in the list, and empties those places |
| `Browser_TakeStartUrl` | A start step: copies the first page's address (gBrowserStartUrl), marks whether it is one of the KDDI account pages (the session or the next address; the ... |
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
| `Browser_Start` | Clears the browser's work and loads its first pictures |

### [waiting_for_requests_to_end.c](waiting_for_requests_to_end.c)

| Function | What it does |
|---|---|
| `wait_for_cancel_then_show_page` | Keeps the browser moving until what was stopped has ended, then shows the page again: the page's request, the reading of its HTML (dropped at once) or the ... |
| `wait_for_cancel_then_go_in_history` | Goes back (histDir 1) or forward (2) in the page history |
| `end_wait_and_reset_browser` | Sends the browser back to the start of its normal mode |
| `end_wait_and_request_url` | Asks for the page at the address kept in gBrowserState->url |
| `end_wait_and_reload_page` | Loads the page again |
| `wait_for_cancel_then_quit_one` | Ends the browser, with end type 1 |
| `wait_for_cancel_then_quit_two` | Ends the browser, with end type 2 |
| `wait_for_answer_then_show_error` | Once the request has its answer, puts up the network error dialog over the page |
| `wait_for_cancel_then_show_error` | Puts up the network error dialog over the page |

### [waiting_for_requests_to_end_f2.c](waiting_for_requests_to_end_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `wait_for_cancel_then_quit_one` | wait_for_cancel_then_quit_one: a step of closing the lobby's web page viewer |
| `wait_for_cancel_then_quit_two` | wait_for_cancel_then_quit_two: the same step after the page's cancel link, noting the way it ended as 2 (closed with cancel) |

### [waiting_for_the_page.c](waiting_for_the_page.c)

| Function | What it does |
|---|---|
| `Browser_WaitForPage` | One frame of waiting for the requested page: asks CheckHTMLSource what has arrived and acts on its answer |
| `BsBody03_PrsSrc` | One frame of reading the page: runs a step of the HTML parser (run_html_parser_slice) and moves on by what it reports |

### [watching_the_connection.c](watching_the_connection.c)

| Function | What it does |
|---|---|
| `Browser_CheckConnection` | Browser_CheckConnection: watches for the internet connection dropping while the lobby's web page viewer is open |

Made by `tools/signs.py`.
