# Chat

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **chat**

**This folder:** Chat.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [chat_data_request_f2.c](chat_data_request_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyReq_ChatData` | LobbyReq_ChatData: sends some bytes of chat data to another player through the lobby server (the server's command number 0xF7); what the bytes hold is up to ... |

### [chat_line_f2.c](chat_line_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SendChat` | Sends the typed line as a chat message, to where the first byte of the lobby's work (gNetFront) says |
| `run_chat_line` | Runs the lobby's chat line every frame on the lobby's screens (the plaza menu, a room's member list, the member screen) |
| `ChatLog_SpawnLineObjs` | Makes the chat log's row widgets (small objects that each draw one row's button picture, update_chat_row_markers) when a room's detail screen is built ... |

### [chat_window.c](chat_window.c)

| Function | What it does |
|---|---|
| `Chat_ReadScrollKeys` | Reads the scroll-down keys of the chat and message lists: down on the pad or the down arrow key (USB key 0x51) gives 1 line, Page Down (USB key 0x4E) gives 5 |
| `IsLead0` | Answers 1 when byte c starts a two-byte Japanese letter (Shift-JIS: 0x80 to 0x9F or 0xE0 to 0xFF) |
| `ChatLog_AddMessage` | Adds a chat message to the window, unless PlayerList_MarkSeen says to leave this sender out: a line of at most 66 letters counting the sender's name, the rest ... |
| `clear_chat_log` | Empties the chat log (all 3,912 bytes) |
| `ChatLog_SetLineColour` | Sets the text colour for one line of the chat log: kind 0 the sender's mark, kind 1 the name (the player's own stands out in colour 0x15), kind 2 the message ... |
| `Chat_CanSend` | Answers whether the text can be sent: 0 when it holds only full-width spaces (or nothing), else 1, after masking its banned words (mask_dictionary_terms) |
| `update_chat_row_markers` | Widget callback that shows the row's button picture beside it (lower for the second kind) while the pad hint is on; hidden when the row is empty |
| `Text_CensorEntry` | Clears a text (size bytes) that starts with a full-width space; masks the banned words of any other |
| `mask_dictionary_terms` | Looks through the text for each word of the banned-word list (D_00218300) and replaces a match with full-width asterisks when it stands alone: at the start of ... |

### [chat_window_f1.c](chat_window_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsLead0` | IsLead0: says whether a byte is the first half of a two-byte Japanese letter (Shift JIS: 0x80 to 0x9F, or 0xE0 and above) |
| `ChatLog_AddMessage` | ChatLog_AddMessage: adds a line of chat to the lobby's chat window |
| `alloc_chat_row_marker_cbs` | alloc_chat_row_marker_cbs: makes the small marks drawn beside the rows of the chat window: 10 of them for kind 0, 5 for any other kind |

### [chat_window_draw_f1.c](chat_window_draw_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ChatWindow_DrawRows` | Draws the chat window's rows every frame on the lobby screens that show it (MemberList_DrawTexts, MemberList_DrawWidgets) |

### [chat_window_draw_f2.c](chat_window_draw_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ChatWindow_DrawRowsF2` | Draws the chat window's rows every frame on the lobby screens that show it (MemberList_DrawTexts, PlazaMenu_DrawPlayerCounts) |

### [lb_mix.c](lb_mix.c)

| Function | What it does |
|---|---|
| `Lb_mix_init_member` | Lb_mix_init_member: closes the lobby's chat window and empties its lines (Lb: lobby code from Monster Hunter) |

### [pl78.c](pl78.c)

| Function | What it does |
|---|---|
| `clr_move_work` | Clears the game's set work (clr_set_work), its per-frame drawing jobs and its shell work (clr_shell_work), then goes to the front end (go_to_front_end) |
| `Text_DecodeInverted` | Copies text src, stored with every bit flipped, into dst as readable text, ending it with a 0 byte |
| `Map_FindLabel` | Finds the map file's label with number id among its 127 labels and answers it as readable text (in D_0068C850) |
| `Prim_ScrollSprite` | Draws a strip 512 texture pixels wide of the current picture into the rectangle at s's x, y, w and h, starting u texture pixels in, so moving u each frame ... |

### [rule_choice_requests.c](rule_choice_requests.c)

| Function | What it does |
|---|---|
| `RoomRule_RequestChoiceName` | RoomRule_RequestChoiceName: asks the lobby server for the name of one choice of a room's rule (a rule such as "difficulty" has choices such as "easy" and ... |
| `RoomRule_RequestChoiceValues` | RoomRule_RequestChoiceValues: asks the lobby server for the settings behind one choice of a room's rule (the server's "rule control" question, number 0x660E); ... |

Made by `tools/signs.py`.
