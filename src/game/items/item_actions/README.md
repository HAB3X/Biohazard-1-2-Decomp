# Item actions

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **item actions**

**This folder:** Giving, taking and swapping items between characters and the room.

## How it works

- **In the game:** the item screen's actions (use, equip, combine, give, drop) and what happens when items change hands.
- **How:** `item_actions.c` builds the list of actions an item offers and moves the screen's cursors; picking up the chosen item puts it in a free slot, or combines it with or swaps it for one already carried (`item_actions_take_confirmed.c`). A character can also let go of everything it carries.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [char_swap_item_with_player_f1.c](char_swap_item_with_player_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_SwapItemWithPlayer` | Swaps an item between two characters, or with the room (owner 0): tells the game who holds which now, tidies both bags, counts the swap for the results and ... |

### [char_swap_item_with_player_f2.c](char_swap_item_with_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_SwapItemWithPlayer` | Swaps an item with another player's, tells the game who holds which now, tidies both bags, and shows the words |

### [item_actions.c](item_actions.c)

| Function | What it does |
|---|---|
| `Item_CopyRejectionText` | The message that tells the player why an item cannot be used, copied into a text area the game keeps for it (D_0070E550): the second message for the Leech ... |
| `Item_GetWeaponKind` | The weapon kind (its row of the weapon table gWeapons) of the item in slot i; 0 for an item that is no weapon |
| `Char_GetHeldWeaponKind` | The weapon (row of gWeapons) in o's hand; 0 when the hand is empty |
| `Char_TakeOutItem` | Takes the item in slot out of character o's slots (one of the four, or an extra one), leaving the place empty |
| `Char_LetGoOfItem` | Character o stops carrying the item in slot: it leaves o's slots, and if o held it in either hand it is put away and the hand is empty again (no weapon) |
| `Char_FindItemSlot` | Finds the item id among the items character o carries: first the four slots, then the 32 extra ones |
| `Char_GetItemPlace` | Where character o keeps the item in slot: 0-3 one of its four slots; 128 plus n (0x80 + n: the top bit marks an extra place) for extra place n; 0xFF when o ... |
| `Char_GetItemRoom` | How many of character o's four slots are free |
| `Char_ExtraRoomForItem` | How many free extra places character o has for the item in slot item: Yoko's rucksack (extra slots 1-4) takes any item; Cindy's herb case has three places for ... |
| `ItemMenu_LoadActions` | Fills the item screen's list of actions (the eight places gItemCursor[8] to [15]) for the chosen item: the item's action group (the byte item.h names loadKind, ... |
| `ItemMenu_RunSelected` | Runs the action the player chose on the item screen: the action's own function, found in the game's table of action functions (D_006D8B30), gets character o ... |
| `func_005C2370` | An item screen action that does nothing and is over at once: always 1 |
| `ItemMenu_RunCombine` | The item menu's "combine" choice: with one item picked, pressing the confirm button on a second item mixes or loads the two |
| `ItemAction_ShowText` | The item screen's "check" action: shows the item's description text for 120 frames (4 seconds at 30 a second) |
| `Item_UseAtSpotWithServer` | Using an item on something in the room in an online game of File 1, where the server decides whether the use counts |
| `ItemMenu_UseSelected` | The item screen's "use" action: uses the chosen item on character o or on someone near, unless o is too busy to use an item now |
| `func_005C3950` | An empty function: does nothing |
| `ItemMenu_MoveCursor` | Moves one of the item screen's cursors one place when the player pushes left (back) or right (on), and plays the cursor sound when it moved |
| `Item_SwapRoomItemAndLog` | Character o swaps an item it carries (held) for an item lying in the room (item), as when the player picks something up with full hands |
| `Item_RemoveFromRoomForActor` | Takes the item in slot out of the room on behalf of character o (as when a used item is gone) |
| `remove_bank_item` | Takes item id out of the list of items a downed player left behind (each player has one list of 8 items; group is the player's number counted from 1) and puts ... |
| `ItemPosition_Record` | Marks where an item lies, for the map screen: when the item in slot has a map kind and nobody carries it, its room and floor position go into the list of ... |
| `remove_resource_position_marker` | Takes the item in slot off the map screen's marked places, when nobody carries it or character o does |
| `ItemMenu_RowHasValue` | Whether action value is one of the eight actions in list number row of the item screen's action lists (D_006D8AB0) |

### [item_actions_f1.c](item_actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `remap_item_content` | Character o's gun in slot breaks (ItemSlot_BreakGun): if o held it, it is put away and the hand is empty |
| `report_item_transfer` | Counts an item that changed hands, for the player's file and the results screen: when character o took item from player owner (number + 1) who was not down ... |

### [item_actions_f2.c](item_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005C5A20` | The message that tells the player why an item cannot be used, copied into a text area the game keeps for it (D_00755C40): the second text for the scenario ... |
| `Char_GetItemPlace` | Where character o keeps the item in slot: 0-3 one of its four slots; 128 plus n (0x80 + n: the top bit marks an extra place) for extra place n; 0xFF when o ... |
| `func_005C6CD0` | An item screen action that does nothing and is over at once: always 1 |
| `func_005C8220` | The item screen's "use" check in File 2: refused (1) while character a is too busy to use an item, and for the scenario item 0x2CF4 (put down as 0x2CF7 in ... |
| `func_005C8A00` | An empty function (it reads the character's type and does nothing with it) |
| `Item_RemoveFromRoomForActor` | Takes the item in slot out of the room on behalf of character a (as when a used item is gone) |
| `remove_bank_item` | Takes item id out of the list of items a downed player left (bank: which player's list, counted from 1) and puts the list back in order |
| `remap_item_content` | Character a's gun in slot id breaks (ItemSlot_BreakGun), unless a carries the lucky coin: if a held it, it is put away and the hand is empty |

### [item_actions_4.c](item_actions_4.c)

| Function | What it does |
|---|---|
| `ItemScreen_UseOnCharacter` | The item screen's "use" on a character: character o uses the item in slot on character p (itself or a partner), sets the note 0x10 ("used an item on someone") ... |
| `Char_StartItemStep2F` | The item screen's "equip" action: character o takes the chosen item into its hand (it starts the "take in hand" step, step 0x2F of action 1, the normal ... |

### [item_actions_give_and_take.c](item_actions_give_and_take.c)

| Function | What it does |
|---|---|
| `Item_PickUpFromRoom` | Player o picks up the item in slot item |

### [item_actions_pre_use.c](item_actions_pre_use.c)

| Function | What it does |
|---|---|
| `StartAction` | Starts step number sub of action 1 (the normal actions: walking, using items and the like) for character o and tells the other players' machines |
| `Char_DrawItemForUse` | The item screen's "load" action: character o takes the weapon in hand (the "take in hand" step, 0x2F, which plays the take-in-hand motion, motion 23 or 0x17) ... |

### [item_actions_slots.c](item_actions_slots.c)

| Function | What it does |
|---|---|
| `Char_AddItem` | Puts the item in slot into the first free one of character o's four slots, then tidies them |
| `Char_AddExtraItem` | Puts the item in slot into character p's extra places: Yoko's rucksack takes any item (first free of places 1-4); Cindy's herb case takes herbs, each in its ... |
| `Char_TidyItems` | Puts character p's items back in order, as the item screen shows them |
| `ItemSlot_LacksFlag1` | Whether the item in slot cannot be taken into the hand: 1 when its row lacks flag 1 (the weapon mark), so it cannot; 0 when it has it, so it can |

### [item_actions_take_confirmed.c](item_actions_take_confirmed.c)

| Function | What it does |
|---|---|
| `Item_TakeConfirmed` | Character o takes the room item it chose to pick up (o->pickUpItem), after the player confirmed |
| `take_from_owner` | Takes the item away from the player who had it (owner: their number + 1): out of a downed player's left-behind list, or out of their slots |
| `Item_CombineRoomAndHeld` | Combines the room item item with the carried item held (owner: the player who had the room item, number + 1) |

### [item_actions_use_and_drop.c](item_actions_use_and_drop.c)

| Function | What it does |
|---|---|
| `Char_DropHeldItems` | Character o lets go of all its items, as when it goes down: the item in hand is put away, and the first time only its four item places (and Yoko's rucksack) go ... |
| `ItemMenu_CloseStatus` | Closes the status screen and clears the "player busy with a screen" mark (gGame.unk1E[0]: while it holds a player's number + 1, room scripts treat that player ... |
| `Char_UseItem` | Character o uses item with other (as when ammunition fills a weapon): the count moves between them |
| `func_005C41A0` | Lets player o move again once the map screen closes |

### [item_select_use_action_f2.c](item_select_use_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_SelectUseAction` | Starts the action that goes with the item in the hand: a shot, a throw, a blow, loading, or something special to the character |

### [item_use_prompt.c](item_use_prompt.c)

| Function | What it does |
|---|---|
| `Job_StepStoryFlagQuestion` | Asks the player a yes-or-no question, and on a yes sets a story flag |

### [item_use_selected_f1.c](item_use_selected_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Item_UsePickedSlot` | Uses the item in slot `slot` on the one who holds it, or gives it to the character nearest to that one, who turns to it first |

### [item_use_selected_f2.c](item_use_selected_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_UsePickedSlot` | Uses the item in slot `slot` on the one who holds it, or gives it to the character nearest to that one, who turns to it first |

### [menu_run_pick_up_question_f1.c](menu_run_pick_up_question_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Menu_RunPickUpQuestion` | Runs the question that comes up when a character reaches for an item, one frame at a time |

### [report_item_transfer_f2.c](report_item_transfer_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_ReportTransferF2` | Notes in the game's record of the play that an item changed hands |

### [use_at_spot_and_swing_f2.c](use_at_spot_and_swing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_UseAtSpotWithServer` | Runs the use of an item at a spot, asking the server first when we play together |
| `Task_MoveItemAlongKeyCurves` | Moves an item in the room along two curves, how it turns and how high it is, while its owner's motion runs |

Made by `tools/signs.py`.
