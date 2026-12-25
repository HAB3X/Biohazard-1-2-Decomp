# Items

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **items**

**This folder:** Items in the room and in the inventory.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [inventory/](inventory) | Carried items: picking up, swapping, using up, sending to other players | 125 |
| [item_actions/](item_actions) | Giving, taking and swapping items between characters and the room | 51 |
| [room_items/](room_items) | Items lying in the room: setting them up, placing and drawing them | 51 |

## Files here

### [item_log_place_use_f2.c](item_log_place_use_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_LogPlaceUse` | Notes in the log of events which item George or David used, when he is ours, at one of the places where that counts |

### [item_things_and_reports_f2.c](item_things_and_reports_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Items_RunTimers` | In some scenarios counts down item 0xA1 in every slot: a sound while it is on, and what happens when its time is nearly up and up |
| `ItemActor_UpdateHeldOrRoom` | Updates an item's thing: in someone's hand it is shown as they are, and put away when they are out; else it glints, is let go or turned |
| `ItemScreen_SetUpItemModel` | Sets up the model of an item for the item screen: turned and scaled as its kind asks |
| `Item_ReportTransfer` | Counts an item given or taken for the end screen, by the machine that runs the character, and notes who gave it |

### [item_use_steps_f2.c](item_use_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_UseHandItem` | Uses one of the item in a character's hand and puts away what is used up |
| `Item_PutDownWithinLimit` | Puts items 0x2CF4, 0x2B02 and 0xA0 down where a character stands, unless the room has enough of them already |
| `Zone_OfferItem` | The zone of an item: a character in it is offered the item, with how high it lies; one who may not have it gets the zone's line |

### [items.c](items.c)

| Function | What it does |
|---|---|
| `ItemActor_Alloc` | A new (cleared) item thing, put last in the list (first when at != 0); NULL when none is free |
| `ItemActor_Free` | Gives an item thing back (0 when the pool is full) |
| `ItemSlot_ClearAllReservations` | Clears every room item's unk2A |
| `ItemSlot_Reserve` | Player who reserves slot i (being picked up) |
| `ItemSlot_Release` | Player who (0xFF: anyone) lets go of slot i's reservation |
| `ItemSlot_IsReservedByOther` | Whether slot i is reserved by someone other than who |
| `ItemSlot_ClearReservations` | Clears player p's reservation (unk2A: player + 1) on every item slot in use |

### [items_f1.c](items_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `interpolate_key_pairs_and_mark_end` | Linear interpolation over n (value, time) pairs at time t; past the last pair it returns the last value and sets end |

### [items_f2.c](items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Attack_CalcEnemyDamage` | The damage character b's attack `rec` does to enemy a: the attack's own value from weapon 0xC8 up, nothing from 0x90, otherwise the weapon's power (D_00740E90) ... |
| `interpolate_key_pairs_and_mark_end` | Linear interpolation over n (value, time) pairs at time t; past the last pair it returns the last value and sets end |

Drafts that do not match the game yet: `func_0061FFC0`.

### [items_2.c](items_2.c)

| Function | What it does |
|---|---|
| `func_00682750` | Loads weapon w's data for player kind (when it holds something) |

Drafts that do not match the game yet: `Item_StepWeaponParts`.

### [reserve_item_slot_for_player_f2.c](reserve_item_slot_for_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `reserve_item_slot_for_player` | Reserves item slot `slot` for the player (player + 1) when the slot is in use and the player's flags do not have 0x2000000 |

### [reset_pool_of_64_records.c](reset_pool_of_64_records.c)

| Function | What it does |
|---|---|
| `reset_pool_of_64_records` | Clears a pool of 64 records and lists each one in its free table, last first |

Made by `tools/signs.py`.
