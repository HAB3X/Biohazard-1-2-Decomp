# Items

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **items**

**This folder:** Items in the room and in the inventory.

## How it works

- **In the game:** the items you can pick up, carry, combine, use, give and drop, and the items lying in each room.
- **How:** an item on the ground is drawn as an "item thing" from a pool (`items.c`); picking it up first reserves it for the player who is picking it up. `inventory/` has carried items, `item_actions/` the item screen and items changing hands, `room_items/` the items of a scenario.
- **Read more:** the item numbers are in [VALUES.md](../../../docs/VALUES.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [inventory/](inventory) | Carried items: picking up, swapping, using up, sending to other players | 130 |
| [item_actions/](item_actions) | Giving, taking and swapping items between characters and the room | 52 |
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
| `ItemActor_Alloc` | Takes a free item thing from the pool (the game's fixed store of 64 item things, made once and reused), cleared, and adds it to the chain of item things in use ... |
| `ItemActor_Free` | Gives an item thing back to the pool and takes it out of the list |
| `ItemSlot_ClearAllReservations` | Clears every reservation in the room: no item is being picked up by anyone |
| `ItemSlot_Reserve` | Reserves item slot i for player "who", who is picking it up |
| `ItemSlot_Release` | Ends a reservation of item slot i: player "who" lets go of it; 0xFF clears it whoever holds it |
| `ItemSlot_IsReservedByOther` | Returns 1 when item slot i is reserved by a player other than "who"; 0 when free, reserved by "who", or empty |
| `ItemSlot_ClearReservations` | Clears every reservation player p holds |

### [items_f1.c](items_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `interpolate_key_pairs_and_mark_end` | Reads a value off a curve made of points (value, time), joined by straight lines |

### [items_f2.c](items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Attack_CalcEnemyDamage` | Works out the damage a character's attack does to an enemy |
| `Attack_CalcPlainDamage` | Attack_CalcEnemyDamage for a target that is no enemy: the percentage depends on the weapon and the distance alone, and rule bit 8 doubles the damage |
| `interpolate_key_pairs_and_mark_end` | Reads a value off a curve made of points (value, time), joined by straight lines |

Drafts that do not match the game yet: `func_0061FFC0`.

### [items_2.c](items_2.c)

| Function | What it does |
|---|---|
| `func_00682750` | Loads the motion file of weapon w (data/rom/motion/weapon/wpNN.wmd, the file name the program builds from its own text) for player kind, into that player's own ... |

Drafts that do not match the game yet: `Item_StepWeaponParts`.

### [reserve_item_slot_for_player_f2.c](reserve_item_slot_for_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `reserve_item_slot_for_player` | Reserves an item slot for a player who is picking the item up, so no one else can take it meanwhile, unless the player's items have already been dropped (flag ... |

### [reset_pool_of_64_records.c](reset_pool_of_64_records.c)

| Function | What it does |
|---|---|
| `ItemActor_ResetPool` | Empties the pool of 64 item things (the objects drawn for items on the ground): clears them all, marks all 64 free, and empties the list of those in use |

Made by `tools/signs.py`.
