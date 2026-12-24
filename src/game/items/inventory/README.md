# Inventory

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **inventory**

**This folder:** Carried items: picking up, swapping, using up, sending to other players.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [carried_items_and_combining.c](carried_items_and_combining.c)

| Function | What it does |
|---|---|
| `ItemSlot_RemoveActor` | Takes item slot i's model out of the room, and the area around it where a player can pick it up |
| `ItemSlot_PutAway` | Puts a held item away: its model leaves the hand, and flag 0x20000 ("shown in the hand") goes off |
| `Combine_TopUp` | Combination kind 1 (and 2, 22, 23 the other way round): b tops up a's stack, for example loose bullets into a gun |
| `ItemCombine_AddEight` | A File 2 combination kind: b adds 8 to a's count (never past a full stack), and b is used up |
| `RoomItem_RemoveSingleUse` | Takes the item in slot i out of the game when it is one of three single-use items (0x2CF7, 0x2B01, 0xA1; not named yet) |
| `Combine_ChangeUseUp` | Combination kinds 4, 5 (and 6 the other way round): a turns into another item, and b is used up |
| `Combine_ChangeKeep` | Combination kinds 9 and 10: a turns into another item, and b stays as it is |
| `Item_FindCombine` | Says whether two items can be combined, and how |
| `ItemCombine_UseVinylTape` | Combination kind 17, David's tape: one length of the vinyl tape he carries is spent, a turns into a new item (a home-made weapon) and b is used up |
| `Item_GetCombineKind` | Says how the items in two slots combine (Item_FindCombine), without combining them |
| `Item_Combine` | File 2 still lacks names for three of the functions it calls |
| `ItemSlot_UseUp` | Uses up a carried item for good: its model goes and its slot is freed |
| `ItemSlot_ShowInHand` | Puts a carried item's model in its holder's hand |
| `ItemSlot_PickUp` | A player picks up an item lying in the room |
| `ItemSlot_Remove` | Takes an item out of the game, carried or not |
| `Combine_MergeStacks` | Joins two stacks of the same item: a is filled first, whatever does not fit stays in b |
| `Combine_ChangeRemove` | A combination where a turns into another item and b is removed, carried or not |
| `ItemSlot_TypeInfo` | Finds the row of facts (gItemInfo) for the kind of item in slot e |
| `Char_UseItemById` | Uses one of an item the character holds, when a door or thing asks for it (a key, for example) |
| `Char_ConsumeItemById` | Takes the first copy of an item out of a character's items, when a script takes it (a key handed over, for example) |
| `ItemSlot_TurnIntoNextItem` | Turns a carried item into the item its row of facts names as "becomes", when the row allows it (flag 0x80000) |
| `ItemSlot_SwapEmptyWeapon` | Swaps an empty weapon for the item it turns into, with a full count |
| `ClearBytes` | Sets size bytes from p to zero (nothing when p is NULL) |
| `Item_RemoveFromBankList` | Takes one item out of a player's item list in the world state (gWorldState.bankIds: eight item slots per player; what the game shows it as is not known yet), ... |
| `Item_RegroupBankList` | Sorts a player's item list in the world state (see Item_RemoveFromBankList) by kind again, kind 3 first |
| `Item_AppendOwnedToBank` | Adds items to a player's item list in the world state (see Item_RemoveFromBankList) and sorts it by kind |

### [char_has_item_of_sort.c](char_has_item_of_sort.c)

| Function | What it does |
|---|---|
| `Char_HasItemOfSort` | Tells whether a character carries at least one item of a given sort |

### [inventory.c](inventory.c)

| Function | What it does |
|---|---|
| `ItemSlot_RemakeHandModel` | Makes a carried item's hand model again: the old model goes and a new one is made, marked "shown in the hand" (flag 0x20000) |
| `Item_DeployType3201IfRoom` | Places item 0x3201 (not named yet) in the room where the character stands: it becomes item 0x3200 there |
| `ItemSlot_CanUseByTypeFlag` | Says whether a carried item can be used now: the test depends on the first of these flags its row has: 4 (healing), 1 (weapon), 8 (placed in the room: ... |
| `Item_CanDeployType3201` | Says whether an item can be placed in the room: item 0x3201 not while 11 of item 0x3200 are placed; any other item always |
| `ItemSlot_MergePair` | Combination kind 3: two stacks of the same item join, a filled first, the rest left in b |
| `Combine_SwapCounts` | Combination kinds 11 and 12: the two items swap counts, when b is not full and a is not empty |
| `Combine_FillFirst` | Combination kinds 13 and 14: as much of src's count as fits goes into dst |
| `Combine_UseMedicalSet` | Combination kinds 15 and 16, George's medical set: used on a herb or medicine, it turns that into another medicine |
| `ItemSlot_ChangeWithFollowUp` | Combination kind 20: a becomes item id; then, when b combined with the new a is of kind 0x14 as well, b changes too, into the item that combination names |
| `ItemSlot_CombinePair` | Combines two items, carried or lying in the room, for the two kinds that need no holder: kind 3 joins stacks, kind 4 changes the first and removes the second |
| `ItemSlot_MoveCount` | Moves up to amount from src's count to dst, as much as dst has room for |
| `ItemSlot_SwapCounts` | The two items swap counts, when a is not full and b is not empty |
| `ItemSlot_MoveCountCopy` | A copy of ItemSlot_MoveCount: moves up to amount from src's count to dst |
| `ItemSlot_SpendAndLetGo` | Spends one of an item as it leaves the hand, and starts its model moving off on its own (ItemSlot_LetGoOfModel) |
| `ItemSlot_LetGoOfModel` | Lets an item's model leave the hand: it is no longer "shown in the hand", and takes flags 0x80000 and 0x100000 and two sets of numbers that steer it from now ... |
| `ItemSlot_PlaceAboveHolder` | Puts a carried item where its holder stands, 90 units up, marks it with 9 (byte 0x2C) and makes its pick-up area |
| `Item_FindComboByKind` | Finds, among an item's rows of the combination list, the first of combination kind id: the item it combines with that way |
| `ItemType_GetScale` | Gives how large the item screen draws an item's model (its kind's first number over 100); 0.5 for an item number out of range |
| `ItemType_GetMenuTurnX` | Gives the item screen's first turn angle for an item's model (its kind's second number; the screen calls it rx); 0 for an item number out of range |
| `ItemType_GetMenuTurnZ` | Gives the item screen's second turn angle for an item's model (its kind's third number; the screen calls it rz); 0 for an item number out of range |
| `ItemType_GetMenuRaise` | Gives how far up or down the item screen moves an item's model (its kind's fourth number, which can be below zero, over 100); 0 for an item number out of range |
| `Item_SendOperationWithPosition` | Online: tells the other players' machines that an item operation happened at a place (message 9) |
| `Item_DoRemoteOperation` | Online: does on this machine an item operation another player's machine reported |
| `ItemSlot_FreeType3200AndSendOp4` | Removes a placed item 0x3200 and tells the other players' machines (operation 4) |
| `ItemSlot_RemoveIfType3200` | Removes the item in a slot, model and all, when it is a placed item 0x3200; any other item is left alone |
| `ItemSlot_FindUnownedFlagged` | Finds an item of one number lying in one room (nobody carries it, flag 1 on) |

### [inventory_f1.c](inventory_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ClassifyUse` | Sorts a used item by its row's flags: 1 for the kinds with flag 0x01000000 or any of 0x700000, 2 for the others (ItemSlot_TakeUseCost's answer) |
| `ItemSlot_TakeUseCost` | Takes the cost of one use off a carried weapon's count |
| `ItemSlot_ReplaceAndSplitCount` | Combination kinds 7 and 8: loads other rounds into a grenade launcher |
| `ItemSlot_MovePairQuantity` | Moves some of one carried item's count to another, the way the two combine: kind 13 or 1 moves up to n, kinds 11 and 12 swap the two counts |

Drafts that do not match the game yet: `consume_item_by_type_flags`.

### [inventory_f2.c](inventory_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemSlot_TransferCount` | Moves up to amount from src's count to dst, as much as dst has room for (File 2's copy of File 1's function in inventory.c) |
| `Item_UseOnce` | Uses an item once by its kind (File 2's copy of File 1's consume_item_by_type_flags): an item that changes (flag 0x80000) turns into its next item; an item ... |
| `ItemSlot_UseUpAndCloseGapF2` | Takes a carried item away for good, and the character's other items close up (File 2's copy of File 1's ItemSlot_UseUpAndCloseGap) |
| `func_00589890` | Gives the item screen's first turn angle for an item's model (File 2's copy of File 1's in inventory.c); 0 for an item number out of range |
| `func_00589920` | Gives the item screen's second turn angle for an item's model (File 2's copy of File 1's in inventory.c); 0 for an item number out of range |
| `Item_GetDropPoint` | Finds where a character puts an item down: a point in front of it (D_007186A0, turned the way it faces), on the floor there |
| `Item_PutDownPlaced` | Puts a placed item down in the room: the time bomb (0xA0) and two other items (0x2CF4, 0x2B02; not named yet) become their placed forms (0xA1, 0x2CF7, 0x2B01) |
| `f2_func_0058A9A0` | A placed time bomb (item 0xA1) goes off: sound 0x41, a flash (effect 3, twice as large) and a white light, at a point near it (D_007186B0) |
| `f2_func_0058AA70` | A placed time bomb's time is up: tells the other players' machines (operation 7, naming the player who placed it) and ends it here (RoomItem_BurnOut) |
| `RoomItem_BurnOut` | Ends a placed time bomb (item 0xA1): two effects (8 and 9) start at it, it goes off when it has not yet (f2_func_0058A9A0), and the item is taken out of the ... |

### [inventory_2_f2.c](inventory_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005870D0` | Says a healing item can be used: always 1 (Item_CanUse's test for flag 4) |
| `func_005870E0` | Says a weapon can be used: always 1 (Item_CanUse's test for flag 1) |
| `Item_CanUseInRoom` | Says whether a character can place one of the placed items (Item_CanUse's test for flag 8) |
| `func_005871D0` | Says an item with flag 0x40 can be used: always 1 (Item_CanUse's last test) |
| `ItemSlot_ConvertTo` | Turns a carried item into another item (ItemSlot_ChangeItem); item 0x72 (the firebomb) gets a count of 5 |
| `RoomItem_PlaceOnOwner` | Puts a carried item where its holder stands, 90 units up, marks it with 9 (byte 0x2C) and makes its pick-up area (File 2's copy of File 1's function in ... |
| `Char_ConsumeItemById` | Takes the first copy of an item out of a character's items, when a script takes it (File 2's copy of File 1's Char_ConsumeItemById) |
| `get_resource_template_signed_byte` | Gives byte 0xA of the item's row (for an item with flag 0x10; item 0x2D1E always gives 0x12); -1 for an empty slot or an item without the flag (File 2's copy ... |
| `func_0058A920` | Sets off a placed time bomb (item 0xA1) now: tells the other players' machines (operation 6) and makes it go off (f2_func_0058A9A0) |

### [inventory_10_f2.c](inventory_10_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_UseOne` | File 2's copy of Item_UseOne: uses one of a carried weapon (an item with flag 1 in its row) |
| `Item_UseOnCharacter` | File 2's copy of Item_UseOnCharacter: uses an item on a character (a herb or medicine heals, an item with flag 8 is used in the room) |
| `Item_ApplyHealing` | File 2's copy of Item_ApplyHealthEffects: heals and cures a player's character with a herb or medicine |
| `Item_CanUse` | File 2's copy of ItemSlot_CanUseByTypeFlag: says whether a character can use a carried item now, by the test for the first of these flags its row has: 4 ... |
| `Item_RunRemoteOperation` | Online: does on this machine an item operation another player's machine reported (File 2's copy of File 1's Item_DoRemoteOperation, with two more operations) |
| `Item_LogUseEventF2` | Records an item use in the player's file (File 2's copy of File 1's Item_LogUseEvent) |

### [inventory_11_f2.c](inventory_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00587A50` | A combination kind of File 2's: the two items swap counts, always |
| `func_0058A460` | Spends one of a placed item 0x2B01 (not named yet); with none left, it is taken out of the game and the other players' machines are told (RoomItem_SendRemove) |
| `RoomItem_SendRemove` | Takes a placed item out of the game (RoomItem_RemoveSingleUse) and tells the other players' machines (operation 4) |

### [inventory_count_in_room_f2.c](inventory_count_in_room_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomItem_CountInRoom` | Counts how many of one item lie in one room (nobody carries them, flag 1 on) |

### [inventory_flagged_item_positions.c](inventory_flagged_item_positions.c)

| Function | What it does |
|---|---|
| `collect_unowned_flagged_item_positions` | Tells the map where the items lying in a room are: each item there that nobody carries (flag 1 on) is handed on as a map point of kind 5 |
| `convert_item_3201_to_3200` | Places item 0x3201 (not named yet) in the room: it becomes item 0x3200, nobody's, flag 0x200000 on and 0x800 off (lying in the room), in the character's room, ... |

### [inventory_more_near_misses_f2.c](inventory_more_near_misses_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00587DC0` | Combination kinds 18 and 19, the junk parts (File 2's copy of File 1's consume_type19a_quantity): used on another item, they turn it into a new item; one of ... |
| `func_00586CC0` | Takes the cost of one use off a carried weapon's count (File 2's copy of File 1's ItemSlot_TakeUseCost) |

### [inventory_near_misses_f1.c](inventory_near_misses_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `consume_type19a_quantity` | Combination kinds 18 and 19: the junk parts are used on another item, which turns into a new item; one of the junk parts is spent, and the last one goes |

### [item_combine_f2.c](item_combine_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemSlot_SpendCount` | Takes step - 1 off the item's count, leaving at least 1 |
| `Item_Combine` | Combines item slots ia and ib (both carried): Item_FindCombine says how, each way its function; 0 nothing, 2 ia used up, 3 ib used up (as the combining ... |
| `ItemSlot_ReplaceAndSplitCountF2` | Gives a the item made from its own and as much of b's count as a stack holds; a's old count goes to b as the item matching a's old id, else the overflow stays ... |
| `ItemCombine_ReplaceTarget` | Turns the target's item into the one made with item 0x195 and sets its count; 1 when it did |
| `ItemCombine_UseVinylTapeF2` | A recipe that also spends one charge of the vinyl tape (item 0x199, ITEM_VINYL_TAPE) the owner carries: turns a into the result and uses up b; 3 when done |
| `ItemSlot_MovePairQuantity` | Moves quantity between two owned items according to how they combine (File 1's ItemSlot_MovePairQuantity); returns what the transfer returned |
| `use_up_item_charge` | Uses up one charge of the item in a slot: 0 when the slot is empty, 2 while charges are left (or the start byte has bit 0, which keeps them), 1 when the last ... |

### [item_combine_lookup_f2.c](item_combine_lookup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_FindCombine` | Says whether two items can be combined, and how (File 2's copy of File 1's Item_FindCombine) |

### [item_pair_action_f1.c](item_pair_action_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Item_FindPairAction` | What comes of combining the items in two slots, when it takes an action of the character's: 0 nothing, 0xFF it can't be done now (the item to fill is full, ... |

### [item_recipes.c](item_recipes.c)

| Function | What it does |
|---|---|
| `Item_ClassifyBank199Recipe` | David's own combinations: with his vinyl tape (item 0x199, at least one length left, among his extra items), some items can be made into weapons |

### [item_slot_swap.c](item_slot_swap.c)

| Function | What it does |
|---|---|
| `ItemSlot_SwapContents` | Two characters' carried items change places: each character now carries the other's item (the slots keep their numbers and owners; what they hold changes) |
| `resource_effect_mask40_returns_zero` | Uses an item with flag 0x40 on a character: does nothing yet and answers 0 (Item_UseOnCharacter's last effect) |
| `resource_use_flag4_admission_returns_one` | Says a healing item can be used: always 1 (ItemSlot_CanUseByTypeFlag's test for flag 4) |
| `resource_use_flag1_admission_returns_one` | Says a weapon can be used: always 1 (ItemSlot_CanUseByTypeFlag's test for flag 1) |
| `admit_use_flag40` | Says an item with flag 0x40 can be used: always 1 (ItemSlot_CanUseByTypeFlag's last test) |
| `send_item_operation_if_held` |  |
| `ItemSlot_UseUpAndCloseGap` | Takes a carried item away for good, and the character's other items close up |
| `Item_SendOperation` | Online: tells the other players' machines that an item operation happened (message 9; the receiving function in inventory.c lists the operations) |
| `count_active_type3200_instances` | Counts the placed items 0x3200 in the room whose models are in use and loaded (at most 11 may be placed: Item_CanDeployType3201) |
| `Item_LogUseEvent` | Records an item use in the player's file (the game's log of events) |

### [item_swap_and_health_effects.c](item_swap_and_health_effects.c)

| Function | What it does |
|---|---|
| `Item_SwapHeldWithRoomItem` | Swaps a carried item for one lying in the room: the room item is now carried, and the carried item lies where the room item was |
| `Item_ApplyHealthEffects` | Heals and cures a character with a herb or medicine |
| `ItemSlot_BreakGun` | Breaks a gun: the handgun, the handgun SG or the shotgun turns into its broken copy |
| `Item_TypeOfId` | Finds an item's kind (its row in gItemInfo) from its item number |
| `ItemSlot_GetInfo` | Gives the row of facts for the item in slot i; the blank row D_00717580 for an empty slot or one with no kind |
| `ItemSlot_TestFlags` | Asks whether the item in slot i has the given flags in its row: the answer is those of the flags in mask it has; 0 for an empty slot |
| `ItemSlot_UseOne` | Takes one off a carried item's count; the last one used, the character lets go of it, its other items close up and the item is used up |
| `ItemSlot_FindOwned` | Finds who carries a given item: the first item slot in use, with flag 1, holding item id and carried by someone |
| `ItemSlot_ChangeItem` | Turns a carried item into another item, with a full count |
| `ItemSlot_SetItem` | Makes slot e hold item id: its kind is looked up, and its model, if it has one, changes to the new item's look |
| `func_00584790` | Gives the sound bank (set of sounds) of the weapon in slot i; -1 for an empty slot or an item with none |
| `ItemSlot_GetWeapon` | Gives the weapon number of the item in slot i (its row in the weapon table gWeapons, kept in byte 0xF of the item's row); 0 for an empty slot or an item that ... |
| `get_resource_template_signed_byte` | Gives byte 0xA of the item's row (for an item with flag 0x10); -1 for an empty slot or an item without the flag |
| `ItemSlot_GetFullCount` | Gives a full count of the item in slot i (a full gun, a full spray); 0 for an empty slot |
| `ItemSlot_GetClass` | Sorts the item in slot i into one of four classes by its row's flags: 1 (flag 4, a healing item), 2 (flag 1, a weapon), 3 (flag 2), 4 anything else; 0 for an ... |
| `ItemSlot_SetModelShown` | Hides or shows the model of the item in slot i (a held item during an animation, for example) |
| `ItemActor_FindNearestToPos` | Finds the nearest item model of one kind (0x3200; File 2 0x2B01) to a point, for enemies that go for it |
| `Char_TickTimedItems` | File 2 has no timed items: it keeps this function, which does nothing and answers 0 |

Drafts that do not match the game yet: `Item_RecordCombineInFile`.

Made by `tools/signs.py`.
