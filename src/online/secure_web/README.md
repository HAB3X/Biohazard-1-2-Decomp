# Secure web

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **secure web**

**This folder:** Fetching secure web pages: the game's side of it. The rest of it is in libraries/.

## How it works

- Fetching web pages over HTTPS (secure web) for the login and account pages.
- A transfer runs as numbered states, one a frame; Sony's libhttp calls back when a connection opens and when a request is sent.
- A page may arrive as EUC text; it is turned into Shift-JIS, the form the game draws.
- The servers need very old encryption settings (docs/NETWORK.md); the encryption library is in libraries/rsa.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cp_http.c](cp_http.c)

| Function | What it does |
|---|---|
| `HttpTaskInitialize` | Starts the browser's fetching when the browser opens (Browser_Start calls it): clears the header lists and the transfer slot, starts libhttp (Sony's web ... |
| `HttpTaskPull` | Hands out the free transfer slot, cleared and set to run the states from state 0 |
| `HttpTaskPullCheck` | Says whether the transfer slot is free (1) or in use (0) |
| `http_test_proc` | Runs a transfer for one frame: calls the handler of its state, from the table of state handlers (jtbl_00719EF0, in state order, 0 to 20) |
| `Http_StoreOptionResult` | One of the two functions libhttp calls with an answer: the one it calls when opening a connection finishes (state 3 hands it over as libhttp's option 0x17, 23) |
| `func_00712A90` | The other function libhttp calls with an answer: the one it calls when sending a request finishes (state 3 hands it over as libhttp's option 0xA, 10) |
| `is_sjis` | Checks whether a page is already in Shift-JIS (the Japanese text form the game draws) rather than EUC (another form servers send): looks for a byte that starts ... |
| `http_test_09` | State 9, after a page arrives: frees the password lists, the headers, the libhttp client and the parsed addresses, then goes to state 10 |
| `http_test_18` | State 18: reads a room file named by its number (the address from its 10th character) into the page buffer, then goes on |
| `http_test_10` | State 10: the transfer finished |
| `http_test_12` | State 12: the transfer failed |
| `http_test_15` | State 15: a transfer through the lobby server finished |
| `http_test_17` | State 17: a transfer through the lobby server failed |
| `http_test_11` | State 11, after an error: frees what the transfer had set up, as far as error_stage says it got (each stage runs on into the one below), turns libhttp's error ... |
| `http_test_00` | State 0: picks where the page comes from by the start of its address (BsUrlSchemeGet): 1 a file on the disc, 4 one of the three pages kept in memory, 6 a room ... |
| `http_test_07` | State 7, once the answer's head arrives: closes the connection and reads the status the server sent |
| `http_test_08` | State 8: answers the server's or the proxy's password challenge, Basic (name and password as they are) or Digest (a scrambled proof), then goes back to state 3 ... |
| `http_test_03` | State 3: sets the request up |
| `http_test_13` | State 13: fetches the page through the lobby server instead: sends the address, or for a POST the address and each form field (split at '&'), scrambled with ... |
| `http_test_14` | State 14: waits for the lobby server's answer |
| `func_00714A40` | Takes in one part of the lobby server's answer to state 13 (the lobby client calls it as each part comes, lobby_client_cnet_small.c) |
| `http_test_04` | State 4: opens the connection |
| `http_test_05` | State 5: sends the request |

### [lb_dr2.c](lb_dr2.c)

| Function | What it does |
|---|---|
| `http_test_06` | State 6 of a web transfer: copies the reply's body into the transfer's buffer (cut to fit, with an end marker), and turns Japanese text sent as EUC into ... |
| `http_test_01` | State 1 of a web transfer: reads (parses) the web address, and the proxy addresses (a go-between server) the flags ask for (flag value 1 the normal proxy, ... |

### [lb_t.c](lb_t.c)

| Function | What it does |
|---|---|
| `get_CA_size` | get_CA_size: gives the size of the security certificate built into the game |

### [lb_z07.c](lb_z07.c)

| Function | What it does |
|---|---|
| `HttpTaskCleanup` | HttpTaskCleanup: switches off the two Sony libraries that fetch web pages (the secure one, then the plain one) |

### [lb_z08.c](lb_z08.c)

| Function | What it does |
|---|---|
| `http_test_02` | http_test_02: step 2 of fetching a web page for the lobby: makes the "client", the object Sony's web library does a fetch with |

### [lb_z09.c](lb_z09.c)

| Function | What it does |
|---|---|
| `http_test_16` | http_test_16: one step of fetching a web page for the lobby, the step taken when the fetch is given up early (the name is Monster Hunter's: an ordinary step, ... |

### [lb_z10.c](lb_z10.c)

| Function | What it does |
|---|---|
| `http_test_19` | http_test_19: step 19 of fetching a web page for the lobby: nothing to do but go on to the next step |
| `http_test_20` | http_test_20: step 20, the last: marks the fetch as finished (its "in use" value goes to 2: done), so the page can be shown |

### [lb_z121.c](lb_z121.c)

| Function | What it does |
|---|---|
| `HttpTaskPush` | HttpTaskPush: gives back the notes of one finished web-page fetch, so they can be used for the next: "push" puts them back on the pile of free notes (the name ... |

### [nethttp_table_data_f1.c](nethttp_table_data_f1.c)

**File 1 only.**

### [nethttp_table_data_f2.c](nethttp_table_data_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
