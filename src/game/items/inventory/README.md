# Inventory

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **inventory**

**This folder:** Carried items: picking up, swapping, using up, sending to other players.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [carried_items_and_combining.c](carried_items_and_combining.c)

| Function | What it does |
|---|---|
| `ItemSlot_RemoveActor` | Removes item slot i's thing and pick-up area |
| `ItemSlot_PutAway` | Takes item slot i out of play: ItemSlot_RemoveActor, and flag 0x20000 cleared |
| `Combine_TopUp` | Combine kind: b's count tops up a's stack; 1, or 3 when b is used up (0: a is full already) |
| `ItemCombine_AddEight` | Combine kind (File 2 only): b adds 8 to a's stack, up to a full one, and is used up (3); 0 when a is full already |
| `RoomItem_RemoveSingleUse` | Takes the item in slot i out of the room when it is one of the three single-use ids (0x2CF7, 0x2B01, 0xA1) |
| `Combine_ChangeUseUp` | Combine kind: a becomes item arg, b is used up (3) |
| `Combine_ChangeKeep` | Combine kind: a becomes item arg, b stays (1) |
| `Item_FindCombine` | How items a and b combine (and its arg): character 4 carrying both has her own ways for some (Item_ClassifyBank199Recipe); else a's entries in gItemCombos |
| `ItemCombine_UseVinylTape` | Spends one charge of the vinyl tape (item 0x199, ITEM_VINYL_TAPE) the owner carries, turns a into item arg and uses b up; 3 when it did |
| `Item_GetCombineKind` | How item slots ia and ib combine (Item_FindCombine); 0 when either is empty |
| `Item_Combine` | File 2 still lacks names for three of the functions it calls |
| `ItemSlot_UseUp` | Uses up the carried item in slot i (ItemSlot_RemoveActor, and its thing) |
| `ItemSlot_ShowInHand` | Shows the carried item in slot i in its holder's hand (its thing, flag 0x20000); the thing |
| `ItemSlot_PickUp` | Player who picks up the item in slot i: 2 if Item_CanTake says no; else it's carried (its thing and collision go), 1 |
| `ItemSlot_Remove` | Removes item slot i: an owned one through ItemSlot_UseUp; else frees its room object and unk20 and clears the slot |
| `Combine_MergeStacks` | Combine kind: two stacks of one item become one (a filled first, the rest left in b); 1, or 2 when b is emptied and removed |
| `Combine_ChangeRemove` | Combine kind: a becomes item arg and b is removed (2) |
| `ItemSlot_TypeInfo` | Slot e's item type (the empty one, gItemInfo[0x80], for none) |
| `Char_UseItemById` | Uses one of the item the actor holds in its four hand slots when the item can be used up, and tells the others |
| `Char_ConsumeItemById` | Takes the first copy of an item out of an actor's inventory, tells the others and frees its slot |
| `transform_resource_to_template_half` | Turns an item slot into the item named in its type when its type allows it; returns 1 if it did |
| `replace_depleted_owned_resource` | Turns a used-up item into its replacement item with a full count, plays a sound and returns 1 |
| `ClearBytes` | Fills size bytes at p with zero; nothing when p is null |
| `Item_RemoveFromBankList` | Takes id out of bank's list of 8 resource ids and regroups the rest by kind (4 kinds, at most 12 kept) |
| `Item_RegroupBankList` | Regroups bank's 8 resource ids by kind (kinds 3 down to 0, at most 12) and returns how many there are |
| `Item_AppendOwnedToBank` | Appends eligible owned item ids from extra into bank's 8-slot list and regroups them by category |

### [char_has_item_of_sort.c](char_has_item_of_sort.c)

| Function | What it does |
|---|---|
| `Char_HasItemOfSort` | Tells whether a character carries at least one item of a given sort |

### [inventory.c](inventory.c)

| Function | What it does |
|---|---|
| `recreate_resource_instance` | Rebuilds the item object of a slot: removes the old one, creates a new one and copies the slot's flags; returns it or NULL |
| `Item_DeployType3201IfRoom` | Deploys a type 0x3201 item when fewer than 11 type 0x3200 items are live; returns 4, or 0 when it did not |
| `ItemSlot_CanUseByTypeFlag` | Whether the held item in a slot may be used, by the test for its type's flag (4, 1, 8, 0x40, the first one set) |
| `Item_CanDeployType3201` | Written this way so it rebuilds the original exactly; the game plays the same |
| `ItemSlot_MergePair` | Puts b's count onto a when both hold the same item and neither is full |
| `swap_pair_quantities` | Swaps the counts of two item slots when b is not full and a is not empty; always 1 |
| `fill_first_quantity` | Moves as much of the second slot's quantity as fits into the first; returns 0 if nothing moved, 1 if some moved and 3 if the second slot was used up |
| `replace_target_content` | Written this way so it rebuilds the original exactly; the game plays the same |
| `ItemSlot_ChangeWithFollowUp` | Turns item a into id; when b combined with it then gives result 0x14, b turns into what that names |
| `ItemSlot_CombinePair` | Tries to combine two active item slots by their recipe: merges the stacks or changes and removes one; returns the result |
| `transfer_resource_quantity` | Moves up to amount of src's count to dst, as far as dst has room; returns 0 when nothing moved, 1 when some did and 3 when that used src up |
| `swap_positive_resource_quantity` | Swaps the counts of two item slots when a is not full and b is not empty; returns 1 when it did |
| `transfer_resource_quantity_to_capacity` | The same as transfer_resource_quantity |
| `use_resource_instance` | Uses up one of an item slot's quantity (unless free use is on) and sets up its use vectors; returns 0, 1 when used up, or 2 |
| `configure_resource_instance_use_vectors` | Sets the flags and two vectors of an item object that is being used |
| `start_item_action_nine` | Puts a room item where its holder stands, 90 units up, sets its byte 0x2C to 9 and makes its area |
| `Item_LookUpCombination` | Looks up a combination for the item and the given partner id; returns its result type and writes its extra value |
| `ItemType_GetScale` | The same for the unsigned property at 0, over 100; 0.5 for ids out of range |
| `get_content_property_unsigned_half_two` | Returns the halfword at 2 of the property record of an item type, found from the item id (ids of 10000 and up map to 500 plus the last two digits) |
| `get_content_property_unsigned_half_four` | Returns the halfword at 4 of the property record of an item type, found from the item id (ids of 10000 and up map to 500 plus the last two digits) |
| `get_content_property_signed_half_six` | Returns a content's signed property at 6 in gItemTypeProps, over 100 (ids from 10000 up map to 500 + id % 100); 0 for ids out of range |
| `Item_SendOperationWithPosition` | In an online session, sends a type 9 message with an item slot, two operation bytes and a position |
| `dispatch_routed_resource_operation` | In an online session, runs the item operation (use, transform, remove, convert) for the player the message names |
| `ItemSlot_FreeType3200AndSendOp4` | Frees an item slot if it holds a type 0x3200 item and passes operation 4 on for it |
| `release_and_destroy_resource` | Takes the object of an item slot out and frees the slot when it holds a type 0x3200 item |
| `ItemSlot_FindUnownedFlagged` | Returns the first active, unowned, flagged item slot of the given group and content, or 0 when there is none |

### [inventory_f1.c](inventory_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ClassifyUse` | The use result of an item from its type flags: 1 for the usable kinds, 2 otherwise |
| `ItemSlot_TakeUseCost` | Takes the use cost off an item's count (more for some characters) and classifies the result: 3 when it ran out, 1 when its type is used up, else 2 |
| `ItemSlot_ReplaceAndSplitCount` | Gives a the item and as much of b's count as a full stack holds; a's old count goes to b as the item matching a's old id (0x17-0x1B), or the overflow stays in ... |
| `ItemSlot_MovePairQuantity` | Moves quantity between two owned items according to how they combine; returns what the transfer returned |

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
| `Item_UseOne` | Uses up one of a carried item whose type has flag 1, as func_00586CC0 answers |
| `Item_UseOnCharacter` | Uses a carried item on a character: healing items (type flag 4) through Item_ApplyHealing, those of flag 8 through func_00586DD0, taking one off the count |
| `Item_ApplyHealing` | Uses a healing item's effect on a character (File 2 only): heals (300, or the item's own amount by table; three quarters of it in the mode gRuleBits bit 3 ... |
| `Item_CanUse` | Whether a carried item can be used by the character, as the check for its type answers (type flag 4, 1, 8 or 0x40); 0 for an empty or used-up slot |
| `Item_RunRemoteOperation` | In an online session, runs the item operation for the player the message names (File 1's dispatch_routed_resource_operation, with two more operations) |
| `Item_LogUseEventF2` | Logs the use of our player's item (File 1's Item_LogUseEvent) |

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
| `Item_SwapHeldWithRoomItem` | Puts the carried item `held` where the room item `item` lies and gives `item` to held's owner |
| `Item_ApplyHealthEffects` | Applies the type's effect bits (ItemInfo.unkA[0]) to user: 1 heals (300 under status 8, else D_006D62B8[item id]), 2/4/8 set a status flag, 0x10 and 0x20 act ... |
| `remap_active_resource_content_zero_one_b` | Changes item 0, 1 or 0xB in an active slot to item 0x1C5, 0x1C8 or 0x1C6; returns 1 when it did, else 0 |
| `Item_TypeOfId` | By item id (ids from 10000 are id % 100 + 500) |
| `ItemSlot_GetInfo` | The type info of the item in slot i |
| `ItemSlot_TestFlags` | The flags of item slot i's type that are in mask; 0 for an empty slot |
| `ItemSlot_UseOne` | Uses one of item slot's count for o; at 0 the item leaves o's inventory and its slot |
| `ItemSlot_FindOwned` | The first item slot in use with flag 1 that holds item id and has an owner; out gets the owner's number |
| `ItemSlot_ChangeItem` | Turns the carried item in slot i into item id (with its count, ItemSlot_GetFullCount); 1 if done |
| `ItemSlot_SetItem` | Slot e now holds item id: its type, and its thing in the room's look |
| `func_00584790` | The weapon kind of item slot i's type; -1 for an empty slot |
| `ItemSlot_GetWeapon` | Byte 0xF of item slot i's type; 0 for an empty slot |
| `get_resource_template_signed_byte` | The byte at 0xA of item slot i's type when the type has flag 0x10; -1 otherwise |
| `ItemSlot_GetFullCount` | A full stack of the item in slot i (item 0x3717: 1200, or 600 with option unkC) |
| `ItemSlot_GetClass` | The class of item slot i by its type's flags: 1 (flag 4), 2 (flag 1), 3 (flag 2), else 4; 0 for an empty slot |
| `set_resource_instance_high_flag` | Sets (on 0) or clears the top flag of item slot i's room object |
| `ItemActor_FindNearestToPos` | The nearest pickup (kind 0x3200, active, its item present) to pos within 100 in height: its place into out and its item slot returned; 0 when none |
| `Char_TickTimedItems` |  |

Drafts that do not match the game yet: `record_local_actor_resource_recipe`.

Made by `tools/signs.py`.
