# Loading and cache

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **loading and cache**

**This folder:** Getting pages: addresses, the request queue, the history and the cache, the browser's memory.

## How it works

- Web addresses and loading: what kind of address a link is, refusing kinds the browser does not open, and comparing addresses with lists.
- It also keeps the request queue, the history of pages and the cache, and hands out the browser's own memory.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [address_schemes.c](address_schemes.c)

| Function | What it does |
|---|---|
| `_my_tolower` | _my_tolower: changes the capital letters A to Z in a text to small letters |
| `Url_FindScheme` | Url_FindScheme: tells whether a web address starts with a kind the browser refuses, in capitals or not |
| `bs_url_cmp_list` | bs_url_cmp_list: finds which text in a list a web address starts with |
| `BsUrlSchemeGet` | BsUrlSchemeGet: says which kind of address a web address is (Bs: lobby web browser) |

### [addresses.c](addresses.c)

| Function | What it does |
|---|---|
| `BsUrlCompare_SS` | Compares two web addresses (URLs), as strncmp does over an address's longest length (BROWSER_URL_LEN): 0 when they are the same |
| `BsUrlCopy_SS` | Copies a web address, cut to BROWSER_URL_LEN - 1 letters and always ended with a 0 byte |
| `Browser_SetUrl` | Points the browser work's address at url (its callers pass gBrowserWork), so the browser loads that page next |
| `BsUrlBaseSet` | Sets the base address that a page's relative links (ones without the server's name) are read against |
| `Url_ClearBase` | Clears the base address (256 bytes), so relative links go against the page's own address again |
| `bs_url_end` | Answers the end of an address's path: its '?' (the start of the page's questions to the server), its '#' (a place on the page) or its end |
| `Url_FindLastSlash` | Answers the last '/' before end, or NULL when there is none from start on: the end of an address's folder |
| `bs_url_slash` | Answers the first '/' from pos up to end, or NULL. Name: from Monster Hunter 1's decomp (mh1-xbox) |
| `bs_url_slash_slash` | Answers the first "//" from pos up to end, or NULL. Name: from Monster Hunter 1's decomp (mh1-xbox) |
| `bs_url_dot_slash` | Answers the first "/./" ("this folder") from pos up to end, or NULL. Name: from Monster Hunter 1's decomp (mh1-xbox) |
| `bs_url_dot_dot_slash` | bs_url_dot_dot_slash: looks for "/../" in a web address |
| `BsUrlParse` | Tidies a link's address in place before the browser follows it: makes the page's base address (from &lt;BASE HREF>) whole against base (or against "http:///", ... |
| `bs_url_extension` | Answers the last '.' of the address's last part (the file name's extension, as in ".png"), looking back from p, or NULL when the last part has none |
| `bs_url_path` | Answers where the path of address p starts: after "file://" for a file address, else at the first '/' after the "//" (past the server's name); NULL when there ... |
| `Url_ExtToContentType` | Answers what kind of file url names, by its extension, upper or lower case: URL_TYPE_HTML (".htm", ".html", a page), _PNG, _BMP (pictures), _MMBBIN, or ... |
| `Url_ResolveRelative` | Makes url whole in place: a relative url gets base's folder (or base's server, for a url starting with '/') in front; a folder (isBase, no file name) and a ... |

### [asking_for_a_page.c](asking_for_a_page.c)

| Function | What it does |
|---|---|
| `Browser_PostLogin` | Browser_PostLogin: signs the player in to the game's online service through the lobby's web page viewer |
| `SetNextURL` | SetNextURL: sets the address of the web page the viewer is to load next |
| `return_to_start_address` | return_to_start_address: when the viewer's very first page failed to load, tries the starting address again |
| `retry_page_load` | retry_page_load: tries once more to read the data of a page that failed |

### [browser_dialog_tables_f1.c](browser_dialog_tables_f1.c)

**File 1 only.**

### [browser_dialog_tables_f2.c](browser_dialog_tables_f2.c)

**File 2 only.**

### [browser_memory.c](browser_memory.c)

| Function | What it does |
|---|---|
| `Browser_SetWorkArea` | Makes work the browser's work area: clears it and points the browser's other parts (its state, its address work, the account's edit copy) at their places ... |
| `BsStrtblGet` | Answers text idx of fixed-text table kind: 2 the error pages, 3 the menu labels, 4 the status bar, 5 the login dialog, 6 the connection errors, 7 the ... |
| `Browser_InitHeap` | Sets up the browser's heap over the first 0x1A000 bytes (104 KB) of its work area and clears them |
| `BrowserHeap_FindFreeCell` | Answers the first of the 512 cells not in use, for a new block; 0 when all are in use |
| `_inet_mem_get_this_cell` | Answers the heap cell of the block at address id, following the chain from the start; 0 when no block starts there |
| `BsMemAlloc` | Hands out a block of size bytes from the browser's heap: answers its address, or 0 when size is 0, no gap is big enough or no cell is free |
| `BsMemFree` | Gives back the block at address id: its cell is cleared and taken out of the chain |

### [conn_error_tables_f1.c](conn_error_tables_f1.c)

**File 1 only.**

### [conn_error_tables_f2.c](conn_error_tables_f2.c)

**File 2 only.**

### [history_and_cache.c](history_and_cache.c)

| Function | What it does |
|---|---|
| `bs_request_queue_add` | Takes the first free node of a list without moving it, writes the address name into it and marks it taken (BNODE_TAKEN) |
| `reset_browser_request_slot` | Takes a finished request off the queue and empties it for the next one |
| `bs_route_queue_add` | Takes the last node of a list (a free one, or else the oldest page), moves it to the front, writes the address name into it and marks it taken |
| `bs_route_queue_forward` | Returns the node in front of node in the list (in the history: the next newer page), or node itself when it is the first |
| `bs_route_queue_back` | Returns the node after node when there is one and it is in use (in the history: the next older page), else node itself |
| `NameList_DropFirst` | Frees the first node of a list: moves it to the end of the chain and clears its name, its status and its tag |
| `bs_route_queue_free_after` | Frees every node in front of cur (in the history: the pages newer than cur, the forward history), and returns cur |
| `bs_page_status_flag_set` | Turns one yes/no mark (bit: the mark's value, such as BTAG_POSTED or BTAG_SJIS) in a node's tag on when on is not 0, else off |
| `bs_page_status_flag_get` | Answers whether one of the marks in flag is on in the tag (not 0 when it is, 0 when none is) |
| `bs_cache_queue_check` | Looks in a cache (pages or pictures) for the node in use with the address name, and moves it to the front, so the front is always the most recently used |
| `bs_cache_queue_get_last` | Returns the last node in use of a cache (the least recently used), or NULL when the cache holds nothing |
| `NameCache_Release` | Frees a node of a cache: moves it to the end of the chain and clears its name, its status and its tag |
| `bs_cache_queue_get` | Takes the first free node of a cache, moves it to the front, writes the address name into it and marks it taken (BNODE_TAKEN) |
| `bs_route_commit` | Moves the history once a page has loaded (or failed in a way that still counts): forward and back move the page shown one step; a reload gives it the request's ... |
| `BsRouteForward` | Queues the load of the next newer page of the history (the browser's forward button), or a reload of the page shown when there is none |
| `BsRouteForwardCheck` | Answers 1 when the history has a page newer than the one shown (forward can be used), 0 when it does not |
| `BrowserHist_Back` | Queues the load of the next older page of the history (the browser's back button), or a reload of the page shown when there is none |
| `BrowserHist_CanBack` | Answers 1 when the history has a page older than the one shown (back can be used), 0 when it does not |
| `bs_route_current_page_status` | Returns the tag of the page shown |
| `BrowserReq_Reload` | Queues a reload of the page shown, with the next load number and the page's marks |
| `PageCache_Free` | Frees a node of the page cache and clears its page (32,768 bytes, 32 KB) |
| `ImgCache_Free` | Frees a node of the picture cache and the picture made from it (its texture: the picture as the graphics chip draws it) |
| `ImgCache_Clear` | Frees every picture of the cache |
| `BsRouteReloadCheck` | Answers 0 when the page shown came from a form the player sent (posted), since a form is not sent again; else 1 |
| `clear_form_query` | Empties the form's text to send (its name=value list) |
| `ImgCache_FreeUsed` | Frees every picture in a picture cache, the least recently used first |
| `bs_request_set_task_core` | Fills in the request the HTTP code sends to the server for a page or a picture (HTTP is how web pages are fetched): the address, the proxy settings and the two ... |
| `BsRequestCancelHtml` | Puts the history back where it was before a page that failed to load |
| `BrowserForm_Add` | Adds name=value to the form's text to send, with an & between entries |
| `BrowserReq_Image` | Queues the load of a picture of the page shown |
| `PageCache_Get` | Finds or makes the page cache node for url |
| `ImgCache_MakeTexture` | Makes the texture of a picture just loaded (PNG or BMP) |
| `BrowserReq_Post` | Queues the sending of a form, with the next load number and the posted mark, so the answer page is never fetched again from the history |
| `BrowserReq_TakeHttpResult` | Takes the answer to a request once the HTTP code has finished with it (used is 2), and turns the HTTP code's error number (HTTP_ERR_\* in capcom/nethttp.h) into ... |
| `ImgCache_Get` | Finds or makes the picture cache node for name |

### [request_queue.c](request_queue.c)

| Function | What it does |
|---|---|
| `bs_request_queue_free_node` | Takes node off the queue that starts at head, clears it (its address, 256 bytes) and puts it back at the queue's end, where it is free again |
| `BsRouteCurrent` | Answers the address of the page the lobby's browser shows now; new requests resolve their addresses against it |
| `BrowserReq_Page` | Queues the load of the page at \*url: a page request, tagged with the next page number and the current page as its referer (the page it came from) |
| `start_page_request` | Starts a queued page request: resolves its address against the current page, takes the page's cache node and, unless the page is cached already, an HTTP ... |
| `bs_request_set_task_image` | Starts a queued picture request, as start_page_request does a page's |
| `BrowserReq_UpdateAll` | Runs the request queue for a frame: steps each running request and takes what came of it, and starts the queued ones while an HTTP request is free |
| `BsRequestCheck` | Takes the result of the request for \*url once it has ended |
| `BsRequestCancelAll` | Cancels every request: running ones are told to stop; queued and finished ones fail with result 7 |

### [resizing_a_memory_block.c](resizing_a_memory_block.c)

| Function | What it does |
|---|---|
| `BsMemRealloc` | BsMemRealloc: changes the size of a piece of memory the lobby's web page viewer is using |

### [setting_up_the_lists.c](setting_up_the_lists.c)

| Function | What it does |
|---|---|
| `BrowserCache_Init` | BrowserCache_Init: empties the lobby web page viewer's memory of pages when the viewer opens (Browser_Start calls it as the browser starts) |

### [text_encodings.c](text_encodings.c)

| Function | What it does |
|---|---|
| `percent_encode_text` | Writes every byte of text s into d in percent form (%XX; "A" becomes "%41"), ending it with a 0 byte |
| `sjis_pair_to_euc_row_cell` | Turns one two-byte Shift-JIS character into its EUC-JP code: it works out the character's row and cell in the Japanese character table (94 rows of 94 cells) ... |
| `euc2sjis_sub` | Turns one two-byte EUC-JP character into its Shift-JIS code (the reverse of sjis_pair_to_euc_row_cell) |
| `sjis_string_to_euc_in_place` | Rewrites text s from Shift-JIS to EUC-JP where it lies |
| `euc_string_to_sjis_in_place` | Rewrites text s from EUC-JP to Shift-JIS where it lies |

Made by `tools/signs.py`.
