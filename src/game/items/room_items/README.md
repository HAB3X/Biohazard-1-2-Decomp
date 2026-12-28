# Room items

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **room items**

**This folder:** Items lying in the room: setting them up, placing and drawing them.

## How it works

- **In the game:** where items lie in each room when a scenario starts, and drawing them on the floor.
- **Data:** the scenario's item file `item%03d.dat` gives, for each item, its room, its place and angle, a second place, and whether it leans against a wall; the placement files `item%03d%02d.tbl`, one per difficulty, say which item goes where (`room_items.c`; the `.dat` fields are from caprado's notes, not checked against our code).
- **How:** offline File 2 uses a fixed list; online it rolls one of four lists at random (`room_items_6_f2.c`). Some item objects appear only after a wait.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [item_can_take_f2.c](item_can_take_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_CanTake` | Whether character who (0-3 a player, 4 and up a character the computer plays) may pick up the item in slot item |

### [render_or_enqueue_active_item.c](render_or_enqueue_active_item.c)

| Function | What it does |
|---|---|
| `RoomItems_DrawAll` | Draws every item model in the room, once a frame (the chain of item things from gLastItemObj; the types named Effect here are item things) |

### [request_take_item_from_zone_f1.c](request_take_item_from_zone_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `request_take_item_from_zone` | Sets the pending pick-up and its height band on the character in an item spot |

### [room_items.c](room_items.c)

| Function | What it does |
|---|---|
| `ItemSlot_ClearAll` | Empties every item table as a scenario starts (Scenario_ReloadItemSlots): the item slots, the item rows and combinations, the table that turns an item number ... |
| `ItemSlot_New` | Takes a free item slot (slot 0 is never used) and sets it up for item id at place, in room a (the room it lies in; 0 for an item someone carries) |
| `Item_LoadPlacesOnline` | Puts the scenario's items in their places for an online game, by chance |
| `Item_LoadPlacesOffline` | Puts the scenario's items in their places for an offline game, from the fixed list for this difficulty (file number difficulty + 16, 0x10) |
| `Item_LoadRoomFile` | Reads the scenario's item file into the work area (from the game's packed archive files on the disc, the AFS files, or as a loose file in development) and ... |
| `Item_LoadTypes` | Loads the item file's item rows |
| `Item_LoadSpots` | Loads the item file's spots |
| `copy_counted_resource_property_rows` | Loads the item file's item screen display rows into the item screen's display table (gItemTypeProps): the table starts with how many rows there are, then that ... |
| `Item_GiveNpcItems` | Gives each computer-played person (person numbers 1 to 152, 0x98) the one item it starts with, from the program's table of starting items (D_006EF550: one ... |
| `ItemActor_New` | Makes the 3D object for item id: its model, and the function that moves it each frame (picked by the item row's kind from the table D_006D5C30), at the room's ... |
| `ItemActor_RemakeRoom` | Makes the item objects again after a room loads (Room_FinishLoading) |
| `ItemSlot_MakeActor` | Makes the 3D object of the item lying in slot e (again), and its pick-up area |
| `ItemSlot_GetCorners` | The four floor corners of item e's pick-up box in the room (x, z, in game units): its shape's corners (from the program's table of pick-up shapes, D_006EF080) ... |
| `ItemSlot_MakeArea` | Makes item e's pick-up area again (the zone a character must stand in to pick it up): its shape's box from the floor corners and its top and bottom heights, ... |
| `find_logical_resource` | The slot of the item at place (places are numbered from 1), in use or not; nothing (NULL) when none |
| `ItemPlace_Restore` | Story script command: the item at place is placed again (flag 1, no longer hidden), and gets its object and pick-up area when it lies in this room unheld and ... |
| `ItemPlace_Take` | Story script command: the item at place is taken away: no longer placed or hidden, and its object and pick-up area go |
| `ItemSlot_NewOwned` | Makes a new item that a character is holding (not one lying in a room) |
| `ItemPlace_Show` | Story script command: the item at place appears: it is placed (slot flag 1) and gets its model when it lies in this room unheld, but it also gets flag ... |
| `ItemSlot_PlaceAgain` | Story script command: the item at place is placed again (flag 1, no longer hidden) and, lying in this room unheld, gets its pick-up area |
| `ItemPlace_IsTaken` | Story script test: whether the item at place has been taken (it is in play but no longer lies in a room, or its slot was freed as gone) |
| `ItemSlot_Free` | Frees item slot i when it is used up or taken out of the game: no longer in use or placed, marked gone (flag 0x20000000) for ItemPlace_IsTaken |
| `Item_TakeFromHolder` | Story script command: item id is taken away from whoever carries it (players 0-3, then computer-played characters): its object goes, the holder lets go of it ... |
| `ItemPlace_SetGlint` | Story script command: turns the glint of the item at place on (on 1) or off (on 0), on the slot and on its object (flag 0x800) |
| `ItemPlace_SetNoGlint` | Story script command: stops (on 1) or allows (on 0) the glint of the item at place, on the slot and on its object (flag 0x400) |
| `ItemPlace_PutBack` | Story script command: the item at place is put back in the room and appears after a wait of a sixtieths of a second (an object started by ... |
| `ItemActor_GetTypeFlags` | Which of the flags asked about (mask) item object o's kind has in its row of facts (gItemInfo); 0 when o or its row is missing |
| `ItemActor_UpdateGlint` | Makes a lying item glint now and then, so the player can spot it |
| `ItemActor_Update` | Each item object's update, once a frame (File 1) |
| `test_zone_who_matches` | Whether character o passes an item spot's who-may-take test |
| `Item_CanTake` | Whether character who (0-3 a player, 4 and up a character the computer plays) may pick up the item in slot item |

### [room_items_f1.c](room_items_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RoomItem_DrawLit` | Draws one item model that RoomItems_DrawAll queued by camera distance, lit by the two lights nearest it |
| `Item_StartDelayedUpdate` | Starts an item object for model id that appears only after a wait (activate_delayed_item_at_zero counts it down) |
| `rebind_room_item_to_id` | Changes the model an item object shows to model id: the function that moves it each frame (picked by the item row's kind from the table D_006D5C30) and the ... |

### [room_items_f2.c](room_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomItem_DrawLit` | Draws one item model that RoomItems_DrawAll queued by camera distance, lit by the two lights nearest it |
| `Item_StartDelayedUpdate` | Starts an item object for model id that appears only after a wait (activate_delayed_item_at_zero counts it down) |
| `ItemActor_Create` | Starts the object of an item lying in the room for model id, hidden until its wait ends (ItemActor_WaitToShow) |
| `rebind_room_item_to_id` | Changes the model an item object shows to model id: the function that moves it each frame (picked by the item row's kind from the table D_006D5C30) and its ... |
| `RoomItems_ClearAll` | Empties every item table as a scenario starts (Item_ReloadRoom): the 256 item slots, the combinations, the item rows, the table that turns an item number into ... |
| `func_00566D90` | An empty function: does nothing |

### [room_items_6_f2.c](room_items_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomItems_PlaceRandom` | Puts the scenario's items in their places for an online game, by chance |
| `RoomItems_PlaceFixed` | Puts the scenario's items in their places for an offline game, from the fixed list for this difficulty (file number difficulty + 16, 0x10) |
| `func_00566DA0` | In Desperate times, counts down the placed item 0x2CF7 (that scenario's own item, put down from 0x2CF4; the item list gives it no name) wherever it lies in ... |

### [room_items_reload_room_f2.c](room_items_reload_room_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_ReloadRoom` | Sets up every item of the scenario as it loads (Scenario_LoadAllResources): clears the item slots, places the items (the fixed list offline, a random roll ... |
| `Item_LoadRoomFile` | Reads the scenario's item file into the work area (from the game's packed archive files on the disc, the AFS files, or as a loose file in development) and ... |
| `ItemActor_WaitToShow` | A new item object's first update, once a frame: hides it while its wait counts down by one a frame (frames at 30 a second; ItemActor_Create set the wait, in ... |

### [room_items_reload_slots.c](room_items_reload_slots.c)

| Function | What it does |
|---|---|
| `Scenario_ReloadItemSlots` | Sets up every item of the scenario as it loads (Scenario_LoadAllResources): clears the item slots, places the items (Item_LoadPlacesOffline or ... |
| `release_marked_instance` | When an item object is marked to go (object flag 0x40000000; what sets it is not in C yet), takes it out of its slot, and frees the slot when the item has ... |
| `activate_delayed_item_at_zero` | An item that appears after a wait: counts its wait (frames at 30 a second, in the object's frame counter) down once a frame; at 0, if it lies in this room and ... |

Made by `tools/signs.py`.
