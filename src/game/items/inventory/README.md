# Inventory

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **inventory**

**This folder:** Carried items: picking up, swapping, using up, sending to other players.

## How it works

- **In the game:** what a character carries: picking items up, using them (healing, sprays, weapons), combining two (the item screen's "combine", mixing herbs among them), and spending ammunition.
- **How:** each character has item slots with a count; using an item spends its count, and an empty item leaves play. Online, item changes are sent to the other players.
- **Also here:** George's medical set, and File 2's placed items such as the time bomb (`inventory.c`, `inventory_f2.c`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [carried_items_and_combining.c](carried_items_and_combining.c)

| Function | What it does |
|---|---|
| `ItemSlot_RemoveActor` | Takes item slot i's model out of the room, and the area around it where a player can pick it up |
| `ItemSlot_PutAway` | Puts a held item away: its model leaves the hand, and flag 0x20000 ("shown in the hand") goes off |
| `Combine_TopUp` | Combination kind 1 (and 2, 22, 23 the other way round): b tops up a's stack, for example loose bullets into a gun |
| `ItemCombine_AddEight` | File 2's combination kinds 24 and 25 (Item_Combine's list in item_combine_f2.c; which items the tables give these kinds is not checked yet): b adds 8 to a's ... |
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
| `ClearBytes` | Sets size bytes of memory from p onward to zero (nothing when p points nowhere, NULL) |
| `Item_RemoveFromBankList` | Takes one item out of a player's item list in the world state (gWorldState.bankIds: eight item slots per player; where the game shows it is not known yet), and ... |
| `Item_RegroupBankList` | Sorts a player's item list in the world state (see Item_RemoveFromBankList) by kind again, kind 3 first |
| `Item_AppendOwnedToBank` | Adds items to a player's item list in the world state (see Item_RemoveFromBankList) and sorts it by kind |

### [char_has_item_of_sort.c](char_has_item_of_sort.c)

| Function | What it does |
|---|---|
| `Char_HasItemOfSort` | Tells whether a character carries at least one item of a given sort |

### [inventory.c](inventory.c)

| Function | What it does |
|---|---|
| `ItemSlot_RemakeHandModel` | Makes a carried item's hand model again: the old model goes and a new one is made, marked "shown in the hand" (slot flag 0x20000) |
| `Item_DeployType3201IfRoom` | Puts the Leech Man's item 0x3201 down in the room where the character stands: it becomes the placed item 0x3200 there |
| `ItemSlot_CanUseByTypeFlag` | Says whether a carried item can be used now |
| `Item_CanDeployType3201` | Says whether an item can be put down in the room: the Leech Man's item 0x3201 not while 11 placed items 0x3200 are down; any other item always |
| `ItemSlot_MergePair` | Combination kind 3 (the scenario's item table names the kind for each pair): two stacks of the same item join |
| `Combine_SwapCounts` | Combination kinds 11 and 12: the two items swap counts (b takes a's count and a takes b's), when b is not full and a is not empty |
| `Combine_FillFirst` | Combination kinds 13 and 14: as much of the giving item's count (src) as fits goes into the receiving item (dst) |
| `Combine_UseMedicalSet` | Combination kinds 15 and 16, George's medical set: used on a herb or medicine, it turns that into another medicine |
| `ItemSlot_ChangeWithFollowUp` | Combination kind 20: a becomes item id; then, when b combined with the new a is also kind 20 (0x14), b changes too, into the item that combination names |
| `ItemSlot_CombinePair` | Combines two items, carried or lying in the room, for the two kinds that need no holder: kind 3 joins stacks, kind 4 changes the first and removes the second |
| `ItemSlot_MoveCount` | Moves up to amount from the giving item's count (src) to the receiving item (dst), as much as dst has room for |
| `ItemSlot_SwapCounts` | The two items swap counts (a takes b's count and b takes a's), when a is not full and b is not empty; the player sees their two numbers change places |
| `ItemSlot_MoveCountCopy` | A second copy of ItemSlot_MoveCount, with the same steps: moves up to amount from the giving item's count (src) to the receiving item (dst) |
| `ItemSlot_SpendAndLetGo` | Spends one of an item as it leaves the hand, and starts its model flying off on its own (ItemSlot_LetGoOfModel) |
| `ItemSlot_LetGoOfModel` | Lets an item's model leave the hand |
| `ItemSlot_PlaceAboveHolder` | Puts a carried item where its holder stands, 90 game units up (about chest height), sets its look number (byte 0x2C, the number item looks are picked by) to 9, ... |
| `Item_FindComboByKind` | Finds, among an item's rows of the combination list, the first of combination kind id: the item it combines with that way |
| `ItemType_GetScale` | Gives how large the item screen draws an item's model (its kind's first number over 100: 100 is full size); 0.5 (half size) for an item number out of range |
| `ItemType_GetMenuTurnX` | Gives how far the item screen tips an item's model forward or back (its kind's second number: a turn about the left-right line, in the game's angle units, ... |
| `ItemType_GetMenuTurnZ` | Gives how far the item screen tilts an item's model sideways (its kind's third number: a turn about the front-back line, in the game's angle units, 0x1000 a ... |
| `ItemType_GetMenuRaise` | Gives how far up or down the item screen moves an item's model, in game units (its kind's fourth number, which can be below zero, over 100); 0 for an item ... |
| `Item_SendOperationWithPosition` | Online: tells the other players' machines that an item operation happened at a place (message 9) |
| `Item_RunRemoteOperation` | Online: does on this machine an item operation another player's machine reported |
| `ItemSlot_FreeType3200AndSendOp4` | Removes a placed Leech Man's item 0x3200 from the room and tells the other players' machines (operation 4, "remove a placed 0x3200"), so it goes on every screen |
| `ItemSlot_RemoveIfType3200` | Removes the item in one item slot (its numbered record in gRoomItems), model and all, when it is a placed Leech Man's item 0x3200; any other item is left alone |
| `ItemSlot_FindUnownedFlagged` | Finds an item of one number lying placed in one room (nobody carries it, slot flag 1 on) |

### [inventory_f1.c](inventory_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ClassifyUse` | Says whether one use of a weapon costs one off its count: 1 (one comes off) for the kinds whose row has flag 0x01000000 or any of 0x100000, 0x200000 and ... |
| `ItemSlot_TakeUseCost` | Takes the cost of one use off a carried weapon's count |
| `Combine_ChangeLauncherRounds` | Combination kinds 7 and 8: loads other rounds into a grenade launcher (kind 8 is kind 7 with the two items the other way round) |
| `ItemSlot_UseOnceByKind` | Uses an item up by its kind: one comes off an item that gets used up (row flag 0x40000; the last one goes), or the item turns into its next item (row flag ... |
| `ItemSlot_MovePairQuantity` | Moves some of one carried item's count to another, the way the two combine (the combination kind the scenario's item table gives the pair): kind 13 ("fill up ... |

### [inventory_f2.c](inventory_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemSlot_TransferCount` | Moves up to amount from the giving item's count (src) to the receiving item (dst), as much as dst has room for (File 2's copy of File 1's ItemSlot_MoveCount in ... |
| `Item_UseOnce` | Uses an item once by its kind (File 2's copy of File 1's ItemSlot_UseOnceByKind): an item that changes (row flag 0x80000) turns into its next item; an item ... |
| `ItemSlot_UseUpAndCloseGapF2` | Takes a carried item away for good, and the character's other items close up (File 2's copy of File 1's ItemSlot_UseUpAndCloseGap) |
| `func_00589890` | Gives how far the item screen tips an item's model forward or back, in the game's angle units (0x1000 a full turn; File 2's copy of File 1's ... |
| `func_00589920` | Gives how far the item screen tilts an item's model sideways, in the game's angle units (0x1000 a full turn; File 2's copy of File 1's ItemType_GetMenuTurnZ in ... |
| `Item_GetDropPoint` | Finds where a character puts an item down: a fixed point in front of it (three numbers kept in the program's data, D_007186A0, turned the way it faces), on the ... |
| `Item_PutDownPlaced` | Puts a placed item down in the room: the time bomb (0xA0) and two scenario items (0x2CF4 and 0x2B02) become their placed forms (0xA1, 0x2CF7 and 0x2B01) |
| `TimeBomb_GoOff` | A placed time bomb (item 0xA1) goes off: its bang (sound 0x41 of the shared sound set), a flash (effect 3 of the effect table, twice as large) and a white ... |
| `TimeBomb_TimeUp` | A placed time bomb's time is up: tells the other players' machines (operation 7, naming the player who placed it) and ends it here (TimeBomb_End) |
| `TimeBomb_End` | Ends a placed time bomb (item 0xA1): two effects start at it (effects 8 and 9 of the effect table; which pictures they are is not named yet), it goes off when ... |

### [inventory_2_f2.c](inventory_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005870D0` | Says a healing item can be used: always 1 (Item_CanUse asks it for items whose row has flag 4) |
| `func_005870E0` | Says a weapon can be used: always 1 (Item_CanUse asks it for items whose row has flag 1) |
| `Item_CanUseInRoom` | Says whether a character can put down one of the placed items (Item_CanUse's test for row flag 8) |
| `func_005871D0` | Says an item whose row has flag 0x40 (a kind not named yet) can be used: always 1 (Item_CanUse asks it last) |
| `ItemSlot_ConvertTo` | Turns a carried item into another item (ItemSlot_ChangeItem); item 0x72 (the firebomb) gets a count of 5 |
| `RoomItem_PlaceOnOwner` | Puts a carried item where its holder stands, 90 game units up (about chest height), sets its look number (byte 0x2C, the number item looks are picked by) to 9, ... |
| `Char_ConsumeItemById` | Takes the first copy of an item out of a character's items, when a script takes it (File 2's copy of File 1's Char_ConsumeItemById) |
| `get_resource_template_signed_byte` | Gives the story flag an item sets when taken: an item whose row has flag 0x10 keeps the flag's number in its row (the byte item.h calls unkA); item 0x2D1E ... |
| `TimeBomb_SetOffNow` | Sets off a placed time bomb (item 0xA1) now: tells the other players' machines (operation 6, "the time bomb goes off") and makes it go off (TimeBomb_GoOff); ... |

### [inventory_10_f2.c](inventory_10_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_UseOne` | File 2's copy of Item_UseOne: uses one of a carried weapon (an item with flag 1 in its row) |
| `Item_UseOnCharacter` | File 2's copy of Item_UseOnCharacter: uses an item on a character (a herb or medicine heals; an item whose row has flag 8 is put down or set off in the room, ... |
| `Item_ApplyHealing` | File 2's copy of Item_ApplyHealthEffects: heals and cures a player's character with a herb or medicine |
| `Item_CanUse` | File 2's copy of ItemSlot_CanUseByTypeFlag: says whether a character can use a carried item now, by the test for the first of these flags in its kind's row of ... |
| `Item_RunRemoteOperation` | Online: does on this machine an item operation another player's machine reported (File 2's own copy of File 1's Item_RunRemoteOperation in inventory.c, with ... |
| `Item_LogUseEventF2` | Records an item use in the player's file (File 2's copy of File 1's Item_LogUseEvent) |
| `ItemSlot_UseUpShots` | Uses up `shots` of what is left in a weapon that keeps count; empty, it is marked so |

### [inventory_11_f2.c](inventory_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00587A50` | Combination kinds 11 and 12 in File 2 (kind 12 is 11 with the two items the other way round): the two items swap counts, always (File 1's Combine_SwapCounts ... |
| `func_0058A460` | Spends one of the placed item 0x2B01; with none left, it is taken out of the game and the other players' machines are told (RoomItem_SendRemove) |
| `RoomItem_SendRemove` | Takes a placed item out of the game (RoomItem_RemoveSingleUse) and tells the other players' machines (operation 4, "remove a single-use item"), so it vanishes ... |

### [inventory_count_in_room_f2.c](inventory_count_in_room_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomItem_CountInRoom` | Counts how many of one item lie placed in one room (nobody carries them, and slot flag 1, "placed, in play", is on) |

### [inventory_flagged_item_positions.c](inventory_flagged_item_positions.c)

| Function | What it does |
|---|---|
| `collect_unowned_flagged_item_positions` | Tells the map where the items lying in a room are: each item there that nobody carries and that is placed (slot flag 1, in play) is handed on as a map point of ... |
| `convert_item_3201_to_3200` | Puts the Leech Man's item 0x3201 down in the room: it becomes the placed item 0x3200, nobody's, marked as having no pick-up area (slot flag 0x200000 on) and ... |

### [inventory_more_near_misses_f2.c](inventory_more_near_misses_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Combine_UseJunkPartsF2` | Combination kinds 18 and 19, the junk parts (File 2's copy of File 1's Combine_UseJunkParts): used on another item, they turn it into a new item; one of the ... |
| `ItemSlot_TakeUseCostF2` | Takes the cost of one use off a carried weapon's count (File 2's copy of File 1's ItemSlot_TakeUseCost) |

### [inventory_near_misses_f1.c](inventory_near_misses_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Combine_UseJunkParts` | Combination kinds 18 and 19: the junk parts are used on another item, which turns into a new item; one of the junk parts is spent, and the last one goes |

### [item_combine_f2.c](item_combine_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemSlot_SpendCount` | Takes one less than step off the item's count (step is the number its caller passes), never leaving less than 1 |
| `Item_Combine` | Combines two items a character carries, as the player chose on the item screen |
| `Combine_ChangeLauncherRoundsF2` | Combination kinds 7 and 8: loads other rounds into a grenade launcher or a capsule shooter (kind 8 is kind 7 with the two items the other way round) |
| `ItemCombine_ReplaceTarget` | Combination kinds 15 and 16: George's medical set used on a herb or a medicine turns it into another with a new count |
| `ItemCombine_UseVinylTapeF2` | Combination kind 17: David makes a new item with his vinyl tape: one length of the tape (item 0x199) he carries is spent (the last one goes), a becomes the new ... |
| `ItemSlot_MovePairQuantity` | Moves count between two carried items during a loading action, by how they combine: kind 13 fill the first, 11 and 12 swap the two counts (func_00587A50), 1 ... |
| `use_up_item_charge` | Spends one of the item in slot i as it is thrown, and lets go of its model (ItemSlot_LetGoOfModel, given the two groups of numbers that steer the flying model: ... |

### [item_combine_lookup_f2.c](item_combine_lookup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_FindCombine` | Says whether two items can be combined, and how (File 2's copy of File 1's Item_FindCombine) |

### [item_pair_action.c](item_pair_action.c)

| Function | What it does |
|---|---|
| `Item_FindPairAction` | Works out which loading action two combined items need |

### [item_recipes.c](item_recipes.c)

| Function | What it does |
|---|---|
| `Item_FindTapeCombine` | David's own combinations: with his vinyl tape (item 0x199, at least one length left, among his extra items), some items can be made into weapons |

### [item_record_combine_in_file_f1.c](item_record_combine_in_file_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Item_RecordCombineInFile` | Records a combination in the player's file (the game's log of what each player did; Log_EventRecordWithValues), for the ones the file lists |

### [item_slot_swap.c](item_slot_swap.c)

| Function | What it does |
|---|---|
| `ItemSlot_SwapContents` | Two characters' carried items change places: each character now carries the other's item (the slots keep their numbers and owners; what they hold changes) |
| `resource_effect_mask40_returns_zero` | Uses an item whose row has flag 0x40 (a kind the code does not name yet) on a character: does nothing and answers 0, so nothing is spent (Item_UseOnCharacter's ... |
| `resource_use_flag4_admission_returns_one` | Says a healing item can be used: always 1 (ItemSlot_CanUseByTypeFlag's test for flag 4) |
| `resource_use_flag1_admission_returns_one` | Says a weapon can be used: always 1 (ItemSlot_CanUseByTypeFlag's test for flag 1) |
| `admit_use_flag40` | Says an item whose row has flag 0x40 (a kind the code does not name yet) can be used: always 1 (ItemSlot_CanUseByTypeFlag's last test) |
| `send_item_operation_if_held` |  |
| `ItemSlot_UseUpAndCloseGap` | Takes a carried item away for good, and the character's other items close up |
| `Item_SendOperation` | Online: tells the other players' machines that an item operation happened (message 9; Item_RunRemoteOperation, the receiving function, lists the operations) |
| `count_active_type3200_instances` | Counts the Leech Man's placed items 0x3200 in the room whose models are in use and loaded (at most 11 may be down: Item_CanDeployType3201) |
| `Item_LogUseEvent` | Records an item use in the player's file (the game's log of events) |

### [item_swap_and_health_effects.c](item_swap_and_health_effects.c)

| Function | What it does |
|---|---|
| `Item_SwapHeldWithRoomItem` | Swaps a carried item for one lying in the room: the room item is now carried, and the carried item lies where the room item was |
| `Item_ApplyHealthEffects` | Heals and cures a character with a herb or medicine |
| `ItemSlot_BreakGun` | Breaks a gun: the handgun, the handgun SG or the shotgun turns into its broken copy |
| `Item_TypeOfId` | Finds an item's kind (its row in gItemInfo) from its item number |
| `ItemSlot_GetInfo` | Gives the row of facts for the item in slot i; a blank row (D_00717580, all zeros) for an empty slot or one with no kind |
| `ItemSlot_TestFlags` | Asks whether the item in slot i has the given flags in its row: mask holds the flags asked about, and the answer is those of them the item has; 0 for an empty ... |
| `ItemSlot_UseOne` | Takes one off a carried item's count; the last one used, the character lets go of it, its other items close up and the item is used up |
| `ItemSlot_FindOwned` | Finds who carries a given item: the first item slot in use, placed (slot flag 1, in play), holding item id and carried by someone |
| `ItemSlot_ChangeItem` | Turns a carried item into another item, with a full count |
| `ItemSlot_SetItem` | Makes slot e hold item id: its kind is looked up, and its model, if it has one, changes to the new item's look |
| `func_00584790` | Gives the sound bank (set of sounds) of the weapon in slot i; -1 for an empty slot or an item with none |
| `ItemSlot_GetWeapon` | Gives the weapon kind of the item in slot i (its row in the weapon table gWeapons, kept in the item's row of facts); 0 for an empty slot or an item that is no ... |
| `get_resource_template_signed_byte` | Gives the story flag an item sets when taken: an item whose row has flag 0x10 keeps the flag's number in its row (the byte item.h calls unkA) |
| `ItemSlot_GetFullCount` | Gives a full count of the item in slot i (a full gun, a full spray); 0 for an empty slot |
| `ItemSlot_GetClass` | Sorts the item in slot i into one of four classes by its row's flags: 1 (flag 4, a healing item), 2 (flag 1, a weapon), 3 (flag 2, a kind not named yet), 4 ... |
| `ItemSlot_SetModelShown` | Hides or shows the model of the item in slot i (a held item during an animation, for example) |
| `ItemActor_FindNearestToPos` | Finds the nearest item model of one kind to a point, for enemies that go for it: in File 1 the placed Leech Man's item 0x3200, in File 2 item 0x2B01 (a ... |
| `Char_TickTimedItems` | File 2 has no timed items: it keeps this function, which does nothing and answers 0 |

Made by `tools/signs.py`.
