# Chat

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **chat**

**This folder:** Chat.

## How it works

- Typing and showing chat between players in the lobby's screens (the plaza menu, a room's member list, the member screen).
- Chat is sent through the lobby server; each message in the window is at most 66 letters on a line, and the log holds 3,912 bytes.
- Japanese letters take two bytes (Shift-JIS); the code checks a byte's value to tell the first half of a two-byte letter.
- Down on the pad or the down arrow key scrolls the list.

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
| `IsLead0` | Answers 1 when the character code c (one byte, a number from 0 to 255) is the first half of a two-byte Japanese letter |
| `ChatLog_AddMessage` | Adds a chat message to the window, unless PlayerList_MarkSeen says to leave this sender out: a line of at most 66 letters counting the sender's name, the rest ... |
| `clear_chat_log` | Empties the chat log (all 3,912 bytes) |
| `ChatLog_SetLineColour` | Sets the text colour for one line of the chat log before a part of it is drawn |
| `Chat_CanSend` | Answers whether the text can be sent: 0 when it holds only full-width spaces (or nothing), else 1, after masking its banned words (mask_dictionary_terms) |
| `update_chat_row_markers` | The task (the code a widget runs every frame) of a chat row's marker widget: while the chat window is up, it shows a button picture just after the sender's ... |
| `Text_CensorEntry` | Clears a text (size bytes) that starts with a full-width space; masks the banned words of any other |
| `mask_dictionary_terms` | Looks through the text for each word of the game's banned-word list (D_00218300, a list of words ending with an empty one) and replaces a match with full-width ... |

### [chat_window_f1.c](chat_window_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsLead0` | IsLead0: says whether a character code (one byte, a number from 0 to 255) is the first half of a two-byte Japanese letter |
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
| `clr_move_work` | Clears up as the player leaves the online part: frees the network screens' pictures (clr_set_work), drops the jobs run every frame (clear_frame_callbacks), ... |
| `Text_DecodeInverted` | Copies text src, stored scrambled, into dst as readable text, ending it with a 0 byte |
| `Map_FindLabel` | Finds the map file's label with number id among its 127 labels and answers it as readable text, in a buffer of the game's kept for this (D_0068C850) |
| `Prim_ScrollSprite` | Draws the network screens' scrolling background strip, every frame (CnfWork_DrawBackground) |

### [rule_choice_requests.c](rule_choice_requests.c)

| Function | What it does |
|---|---|
| `RoomRule_RequestChoiceName` | RoomRule_RequestChoiceName: asks the lobby server for the name of one choice of a room's rule (a rule such as "difficulty" has choices such as "easy" and ... |
| `RoomRule_RequestChoiceValues` | RoomRule_RequestChoiceValues: asks the lobby server for the settings behind one choice of a room's rule (the server's "rule control" question, number 0x660E); ... |

Made by `tools/signs.py`.
