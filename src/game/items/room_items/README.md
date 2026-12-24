# Room items

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **room items**

**This folder:** Items lying in the room: setting them up, placing and drawing them.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [item_can_take_f2.c](item_can_take_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_CanTake` | Tells whether player or NPC `who` may pick up the item slot: the slot must be in use, the holder must not already carry a flagged copy, and the scene's ... |

### [render_or_enqueue_active_item.c](render_or_enqueue_active_item.c)

| Function | What it does |
|---|---|
| `RoomItems_DrawAll` | Draws the item objects (0x250-byte objects, the list from gLastItemObj): queued by camera distance, seen only while their owner is, or lit by a white copy of ... |

### [room_items.c](room_items.c)

| Function | What it does |
|---|---|
| `ItemSlot_ClearAll` | Clears the item slots, the item types and their tables, and the picked-up bits |
| `ItemSlot_New` | A free item slot (not 0), set up for item id at place |
| `Item_LoadPlacesOnline` | Placements, online: per spot three picks {id, count, weight %} |
| `Item_LoadPlacesOffline` | Placements, offline: one {id, count} per spot (table 0x10 + difficulty) |
| `Item_LoadRoomFile` | The room's item file: {types, spots, gItemTypeProps}, each {offset, count} |
| `Item_LoadTypes` | Item types: {3, n, m, k, offsets of n \* 0x18 (gItemInfo), n \* 4, k \* 4, m \* 2} |
| `Item_LoadSpots` | Item spots ({3, n, n spots}): each fills the slot placed at its place |
| `copy_counted_resource_property_rows` | Copies p's {count, count 8-byte entries} to gItemTypeProps |
| `Item_GiveNpcItems` | Gives each player running an NPC model (below 0x99) the item D_006EF550 lists for it |
| `ItemActor_New` | A new thing for item id |
| `ItemActor_RemakeRoom` | The room's item things again (from the slots), and the items lying in this scenario |
| `ItemSlot_MakeActor` | Makes the thing of the item lying in slot e (again): placed, raised by its type or with its own pose (D_006EF3A0), and its collision |
| `ItemSlot_GetCorners` | Item e's footprint corners in the room (its shape turned by its heading, at its place) |
| `ItemSlot_MakeArea` | (Re)makes item e's pick-up area |
| `find_logical_resource` | The slot of the item at place (> 0) |
| `ItemPlace_Restore` | The item at place is placed again (flag 1, not 0x200000): its thing made if it hasn't one |
| `ItemPlace_Take` | The item at place is taken: no longer placed, its thing and its (unk20) gone |
| `ItemSlot_NewOwned` | Makes a new item that a character is holding (not one lying in a room) |
| `ItemPlace_Show` | The item at place: shown (lying here: its thing made) |
| `ItemSlot_PlaceAgain` | The item at place is placed again (flag 1) and, lying in this room, gets its pick-up area |
| `ItemPlace_IsTaken` | Whether the item at place has been taken |
| `ItemSlot_Free` | Frees slot i (flag 0x20000000: gone) |
| `Item_TakeFromHolder` | Item id is taken from whoever holds it (players 0-3, then NPCs) |
| `ItemPlace_SetGlint` | Flag 0x800 (0x400) of the item at place, and of its thing |
| `ItemPlace_SetNoGlint` | Sets or clears flag 0x400 (which stops the glint) of the item at place and its thing |
| `ItemPlace_PutBack` | The item at place is put (back) here: its thing made if it lies in this room |
| `ItemActor_GetTypeFlags` | The item type flags of mask that item thing o's type has |
| `ItemActor_UpdateGlint` | An item thing's glint (not for ids 0x12C-0x12E and 0x27A6): when its wait runs out it shines for 4 frames at its point (or off it by unk218 along rot), then ... |
| `ItemActor_Update` | Each frame of an item thing: a held one shows only while its holder is drawn in our room (and is put away when the holder is gone); a lying one glints (flag ... |
| `test_zone_who_matches` | Whether character o passes zone test z (0 anyone, 1 player number, 2 character; z->want says whether it must match) |
| `Item_CanTake` | Whether character who (players 0-3, NPCs 4 on) may take item slot item: not a one-of-a-kind (0x8000000) it has, nor (scenario 0x23) one of the 0x34BC-0x34BE ... |

### [room_items_f1.c](room_items_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RoomItem_DrawLit` | Draws a queued item object with the lighting it needs: a white copy of the first light, or the lights nearest it |
| `Item_StartDelayedUpdate` | Starts an item thing for model id with a delayed update, its animation frame halved at the game's slow speed |
| `rebind_room_item_to_id` | Points an item's thing at an item id: its update function and its bone matrices from the room's model |

Drafts that do not match the game yet: `request_take_item_from_zone`.

### [room_items_f2.c](room_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomItem_DrawLit` | Draws a queued effect with the lighting it needs: a white copy of the first light, or the lights nearest it |
| `Item_StartDelayedUpdate` | Makes the thing of an item that starts later: model id, update activate_delayed_item_at_zero, its animation at `frame` (half of it at 30 frames a second), and ... |
| `ItemActor_Create` | Makes the thing of an item in a room: model id, update ItemActor_WaitToShow, its animation at `frame` (half of it at 30 frames a second), and x for ... |
| `rebind_room_item_to_id` | Points an item's thing at an item id: its update function, and its model's block set (File 1 finds the model's root and copies its bone matrices instead) |
| `RoomItems_ClearAll` | Clears the room's item tables for a new scene: the items, the item type and combination tables, the 0x81 default values (0x32 each), and the fact words; then ... |
| `func_00566D90` | Empty function |

### [room_items_6_f2.c](room_items_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomItems_PlaceRandom` | Loads the room's random placement file for a random variant and, for each group of three {id, count, weight}, rolls once and creates the one entry its weight ... |
| `RoomItems_PlaceFixed` | Loads the room's fixed placement file and creates an item slot for every entry that names an item; stops when the slots run out |
| `func_00566DA0` | In scene 0xF, counts down each item 0x2CF7 that lies in a room and runs RoomItem_SendRemove on it at 0 while the session is up |

### [room_items_reload_room_f2.c](room_items_reload_room_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_ReloadRoom` | Reloads the room's item data: runs the loader RoomItems_PlaceFixed or RoomItems_PlaceRandom for the current room (by is_session_offline), then the item file's, ... |
| `Item_LoadRoomFile` | Loads the room's item data file (by the image decoder in mode 0, from the scenario archive otherwise) and hands its three tables (item types, item spots, ... |
| `ItemActor_WaitToShow` | Counts a timer down and, when it reaches zero, switches the entry to its next update routine |

### [room_items_reload_slots.c](room_items_reload_slots.c)

| Function | What it does |
|---|---|
| `Scenario_ReloadItemSlots` | Clears and reloads the scenario's item slots (offline or online), gives free items their count and gives the NPCs their items |
| `release_marked_instance` | Takes a marked item object (flag 0x40000000) out of its slot and frees the slot when it is empty and may be freed |
| `activate_delayed_item_at_zero` | Counts the item's delay down and, at zero, brings the item into play in this room (as an actor, then as an area); an item of another room only has its flag ... |

Made by `tools/signs.py`.
