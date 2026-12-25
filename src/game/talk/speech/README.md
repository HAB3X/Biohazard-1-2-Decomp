# Speech

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [talk](..) > **speech**

**This folder:** Choosing, saying and showing spoken lines.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [bits_in_719628_and_index_lookup.c](bits_in_719628_and_index_lookup.c)

| Function | What it does |
|---|---|
| `TimerRunningBit_Set` | Switches flag n on |
| `TimerRunningBit_Clear` | Switches flag n off |
| `Room_GetSpeechVariant` | Which variant of the scene the current room uses |

### [draw_text_bank_and_apply_flags.c](draw_text_bank_and_apply_flags.c)

| Function | What it does |
|---|---|
| `Text_DrawBankAndApplyFlags` | Shows entry b of text bank a (text bank mode (0 the message pack gMsgPack, 1 the main load buffer, 2 one interaction prompt)) at x c, y d, lines 22 (0x16) ... |

### [speech.c](speech.c)

| Function | What it does |
|---|---|
| `Talk_CheckInput` | Answers 1 when our player p asks for an ad-lib (a spoken line, "talk" command) this frame, and notes which: control bit 0x2000 gives the fifth one, a push of ... |
| `Talk_Update` | Every frame of play (Game_UpdateFrame): runs the ad-libs |
| `Talk_FindTalker` | Answers which of the two characters speaking now (which bit 1: channel 1's speaker, bit 2: channel 0's) is talking to listener model: a 1 looks for one talking ... |
| `Identity_S32` | Gives back the number it is handed |
| `Talk_GetEntry` | Answers talk entry i of character who from the room's speech data, or NULL when it has none: who 8 is the non-player characters' own list |
| `Talk_CheckEntry` | Checks whether character p may say talk entry e now: its four conditions (TalkCond_Check), joined by "and" or "or" as e->ops say; not blocked by its limit ... |
| `Talk_RunKind3` | Every frame (from Talk_Update), checks our own character's automatic lines (kind 3, up to 5000 entries) and records each that may be said now in the line ... |
| `Talk_FindListener` | Picks who character p talks to: the nearest shown player or non-player character in its room, less than 100 game units away and within 135 degrees each side of ... |
| `Talk_GetReplyLimit` | For our own player: the limit number of the talk entry asked for (D_0071956A, its unkA); 0x63 (99) for anyone else or when none is asked for |
| `Talk_PickReply` | For a player character: picks the first reply line (kind 6) it may say now and marks it to be said |
| `Talk_ChooseSpeech` | Takes the first line picked this frame (kinds 0 to 4; kind 3 not for non-player characters) that is within its limit and whose listener can hear (not status ... |
| `Talk_Answer` | Character p answers o when o's last line was to p (or to everyone): checks the kind-4 lines that o's line lists as its replies and chooses one (any other pick ... |
| `Talk_AnswerLast` | Answers 1 when character p answers someone who just spoke to it: our own player answers the last speaker, other players answer our player, non-player ... |
| `Talk_UpdateChar` | Every frame, for each character and non-player character (from Talk_Update): counts its talk timers down, and when it asks to talk picks what to say: a reply ... |
| `return_without_actor_spk_trigger_side` | Does nothing |
| `Talk_SayPicked` | Every frame after the choice (from Talk_Update): when character p chose a line, starts it as a speech (Talk_StartSpeech) |
| `Speech_Alloc` | Answers a free speech (of 16) marked in use and reset, or NULL when all are in use |
| `Talk_ApplyFlags` | Sets or clears the eight talk flags that a line (kind) lists in the speech data (top bit set: set the flag, else clear it; 0xFFFF: none) |
| `Talk_StartSpeech` | Starts character p's chosen line as a speech you see on screen: only when p is within 800 game units of our player and, in another room, within 200 game units ... |
| `Talk_FindLine` | Answers where line n of a speech's text starts (lines end with a new-line byte) |
| `Talk_GetLineLength` | Answers how many bytes a line of text has, up to its end (a 0, new-line or return byte) |
| `check_code` | Answers 0 when byte c is the first byte of a two-byte Japanese letter (Shift-JIS: 0x80 to 0x9F or 0xE0 to 0xFF), else 1 |
| `Speech_Queue` | Puts a live speech in its channel's queue of 16, kept with the longest-running first (by timer, in frames) |
| `Speech_UpdateAll` | Every frame (from Talk_Update), unless a message scene is playing (D_0048BF88, cleared by MsgPlay_End) or the game holds speeches (gGame.unkBD, bit 4 of ... |
| `Talk_CountSaid` | Every frame (from Talk_Update): for each of the 512 talk entries, counts the frames it has been going (30 a second); 0 once it stops |
| `Talk_IsSpeaker` | Answers 1 when one of the two speaking now (channel 1's or channel 0's speaker) is character id (by 0) or the non-player character with model id (by not 0) |
| `Talk_FindHistorySlot` | Finds line id in the line history (D_00717B20, 1000 entries), or puts it in the first free (negative) entry |

Drafts that do not match the game yet: `Speech_Update`.

### [speech_f1.c](speech_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CurveTask_StepSlotMatrix` | A room-part curve task, every frame while it lives: moves a room part (a model slot's matrix in the room, D_00470090 from 0xB20) along ten channels of keys: ... |
| `bind_actor_or_common_spk_subtables` | Notes where speech file p for speech slot slot is (kind 0: its two line tables, at the offsets held at 0x10 and 0x14; any other kind: the file itself) and ... |
| `Talk_PickLeastUsedIdleLine` | Offers line id as the idle line to say next (kind 3, the automatic lines): it replaces the current pick (D_007195A4) when it has been said fewer times than ... |

### [speech_f2.c](speech_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S32` | Gives back the number it is handed; Talk_GetEntryF2 adds the line's offset through it so the code rebuilds the same |
| `Script_LookupRoomTalkByte` | Answers the current room's byte in row gWorldState.speechRow of a table in the room script (the list of row places at 0x60, ending in -1); -1 when there is no ... |
| `Talk_ResetAll` | Resets the talk state: clears the talk table, the auxiliary record pool, marks the 32 speech history keys and the 1000 pool slots unused, zeroes both counters ... |
| `Talk_ResetKeepTable` | File 2's reset_scene_auxiliary_work_pools: Talk_ResetAll without clearing the talk work |
| `Talk_PickReactionSound` | Picks a sound id for a character: one of six from 0xB8 when its 0xBC8 is set (and not 0x5B), one of three from 0x29 when value is set (and not 0x5B), else one ... |
| `Talk_AfterLine` | File 2's Talk_SayPicked, every frame after the choice: when the character chose a line (unkDD0), starts it (Talk_StartSpeech); when our own player says one, it ... |
| `Talk_ScanIdleEntries` | File 2's Talk_RunKind3, every frame: checks our own character's automatic lines (kind 3, up to 3000 entries) and offers each that may be said now as the idle ... |

### [speech_2_f2.c](speech_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ClearBytes` | Sets n bytes at dst to 0 (nothing when dst is NULL) |
| `Raised` | Adds rise to height; the curve steps add a channel offset to a room part's height through it so the code rebuilds the same |
| `Task_ShowTimedSpeechText` | A line of timed text at the bottom of the screen (the lock-pick and item messages and the like; TimedText_Request starts it as a task, which then runs every ... |
| `SceneCurve_StepSlotMatrix` | A room-part curve task, every frame while it lives: moves a room part (a model slot's matrix in the room, D_00470090 from 0xB20) along ten channels of keys: ... |
| `Talk_RegisterPack` | File 2's bind_actor_or_common_spk_subtables: notes where speech file p for speech slot slot is (kind 0: its two line tables, at the offsets held at 0x10 and ... |
| `func_00693D30` | Does nothing: File 2's return_without_actor_spk_trigger_side, an empty hook Talk_AfterLine calls with 1 or 2 |
| `Talk_PickLeastUsedIdleLine` | Offers line id as the idle line to say next (kind 3, the automatic lines): it replaces the current pick (D_007195A4) when it has been said fewer times than ... |

### [speech_5_f1.c](speech_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Raised` | Adds rise to height; the curve step adds a channel offset to a room part's height through it so the code rebuilds the same |
| `SceneCurve_StepSlotMatrix` | A room-part curve task, every frame while it lives: moves a room part (a model slot's matrix in the room, D_00470090 from 0xB20) along ten channels of keys: ... |

Drafts that do not match the game yet: `SlotTask_TurnSlotMatrix`.

### [spk_text_and_history.c](spk_text_and_history.c)

| Function | What it does |
|---|---|
| `Task_ShowTimedSpeechText` | A line of timed text at the bottom of the screen (the lock-pick and item messages and the like; TimedText_Request starts it as a task, which then runs every ... |
| `Talk_ResetTables` | Clears all talk state when a session starts (Game_InitSession): the talk work gTalkWork, the speeches, the 32 idle picks, the 1000-entry line history and each ... |
| `reset_scene_auxiliary_work_pools` | Talk_ResetTables without clearing gTalkWork: the speeches, idle picks, line history and each player's talk members |
| `zero_scene_auxiliary_sixteen_record_pool` | Clears the 16 speeches (D_00718B40) and both channels' queues |
| `copy_spk_history_key_to_pending` | Puts the idle line picked this frame (D_007195A4) in the kind-3 pick slot (D_00719590, gTalkWork's pickedByKind[3]) so it can be said |
| `increment_selected_spk_history_counter` | Counts one more use (up to 9999) in the line history of the idle line in the kind-3 pick slot |
| `remove_text_bank_messages` | Takes the lines of entry n of a text bank (mode as Text_DrawBankAndApplyFlags) off the screen, or (mode 2) the one interaction prompt n |
| `draw_text_bank_entries` | Puts every line of entry d->n of a text bank (mode 0 or 1) on screen, each d->dy below the last, or (mode 2) the one interaction prompt; answers the entry's ... |

### [talk_choice_conditions_f2.c](talk_choice_conditions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Talk_CheckEntryConditions` | Joins the six conditions of a line of talk with and / or, and notes the line for its slot when it may be said: not one that is used up or was answered too often |

### [talk_start_and_choose_f2.c](talk_start_and_choose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S32` | Returns its argument unchanged |
| `Talk_ApplyFlags` | Sets and clears the talk bits that go with line `kind`, up to eight of them |
| `Talk_Silence` | Forgets what the character was about to say |
| `Talk_GetEntryF2` | The talk entry for speaker `kind` (8: the room's own) and line `index`, from the second table when `second` is set; NULL when there is none |
| `Talk_StartSpeech` | Starts the speech that the character has picked, when it is near enough to ours to be heard |
| `Talk_CheckInput` | Reads the right stick: which of four ways to talk our character is to use |
| `Talk_UpdateChar` | Runs the talk of one character: its timers, whom it talks to, and an answer, or a line of its own that fits |
| `Talk_ChooseSpeechF2` | Chooses a line of the kinds that were found, the first kind first, and marks it as said |

### [talk_update_f2.c](talk_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Talk_Update` | Once a frame: what our characters say by the buttons and the others by what was sent, then the next line of every character and NPC |

Made by `tools/signs.py`.
