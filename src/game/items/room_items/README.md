# Room items

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [items](..) > **room items**

**This folder:** Items lying in the room: setting them up, placing and drawing them.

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
| `RoomItems_DrawAll` | Draws every item model in the room, once a frame (the list from gLastItemObj; the types named Effect here are item objects) |

### [room_items.c](room_items.c)

| Function | What it does |
|---|---|
| `ItemSlot_ClearAll` | Empties every item table as a scenario starts (Scenario_ReloadItemSlots): the item slots, the item rows and combinations, the item-by-id index (0xFF: none), ... |
| `ItemSlot_New` | Takes a free item slot (slot 0 is never used) and sets it up for item id at place, in room a |
| `Item_LoadPlacesOnline` | Puts the scenario's items in their places for an online game, by chance |
| `Item_LoadPlacesOffline` | Puts the scenario's items in their places for an offline game, from the fixed list for this difficulty (file number difficulty + 0x10) |
| `Item_LoadRoomFile` | Reads the scenario's item file into the work area (from the AFS archives, or as a loose file in development) and hands its three tables to their loaders: the ... |
| `Item_LoadTypes` | Loads the item file's item rows: header {3, n rows, m combinations, k}, then four offsets: the n rows of 0x18 bytes (gItemInfo), n heights of 4 bytes, k floats ... |
| `Item_LoadSpots` | Loads the item file's spots: header {3, n}, then n spots of 0x24 bytes |
| `copy_counted_resource_property_rows` | Loads the item file's item screen display rows ({count, then count rows of 8 bytes}: model size and turns) into gItemTypeProps |
| `Item_GiveNpcItems` | Gives each computer-played character (NPC models 1 to 0x98) the one item it starts with (D_006EF550: {item, count}; 0xFFFF: none), when it has room |
| `ItemActor_New` | Makes the 3D object for item id: its model, its update by the item row's kind (D_006D5C30), at the room's centre until placed |
| `ItemActor_RemakeRoom` | Makes the item objects again after a room loads (Room_FinishLoading): a carried item (flag 0x20000) gets a new object for its holder's hand; a placed item ... |
| `ItemSlot_MakeActor` | Makes the 3D object of the item lying in slot e (again), and its pick-up area |
| `ItemSlot_GetCorners` | The four floor corners of item e's pick-up box in the room (x, z, in game units): its shape's corners (D_006EF080) turned by the item's heading and moved to ... |
| `ItemSlot_MakeArea` | Makes item e's pick-up area again (the zone a character must stand in to pick it up): its shape's box from the floor corners and its top and bottom heights, ... |
| `find_logical_resource` | The slot of the item at place (1 up), in use or not; NULL when none |
| `ItemPlace_Restore` | Story script command: the item at place is placed again (flag 1, no longer hidden), and gets its object and pick-up area when it lies in this room unheld and ... |
| `ItemPlace_Take` | Story script command: the item at place is taken away: no longer placed or hidden, and its object and pick-up area go |
| `ItemSlot_NewOwned` | Makes a new item that a character is holding (not one lying in a room) |
| `ItemPlace_Show` | Story script command: the item at place appears (placed, flag 0x200000 set) and gets its object when it lies in this room unheld |
| `ItemSlot_PlaceAgain` | Story script command: the item at place is placed again (flag 1, no longer hidden) and, lying in this room unheld, gets its pick-up area |
| `ItemPlace_IsTaken` | Story script test: whether the item at place has been taken (it is in play but no longer lies in a room, or its slot was freed as gone) |
| `ItemSlot_Free` | Frees item slot i when it is used up or taken out of the game: no longer in use or placed, marked gone (flag 0x20000000) for ItemPlace_IsTaken |
| `Item_TakeFromHolder` | Story script command: item id is taken away from whoever carries it (players 0-3, then computer-played characters): its object goes, the holder lets go of it ... |
| `ItemPlace_SetGlint` | Story script command: turns the glint of the item at place on (on 1) or off (on 0), on the slot and on its object (flag 0x800) |
| `ItemPlace_SetNoGlint` | Story script command: stops (on 1) or allows (on 0) the glint of the item at place, on the slot and on its object (flag 0x400) |
| `ItemPlace_PutBack` | Story script command: the item at place is put back in the room and appears after a wait of a frames (an object started by Item_StartDelayedUpdate), when it ... |
| `ItemActor_GetTypeFlags` | Which of the bits in mask item object o's row has (gItemInfo flags); 0 when o or its row is missing |
| `ItemActor_UpdateGlint` | Makes a lying item glint now and then, so the player can spot it |
| `ItemActor_Update` | Each item object's update, once a frame (File 1) |
| `test_zone_who_matches` | Whether character o passes an item spot's who-may-take test: test 0 anyone; 1 the player whose number is val; 2 the character val |
| `Item_CanTake` | Whether character who (0-3 a player, 4 and up a character the computer plays) may pick up the item in slot item |

### [room_items_f1.c](room_items_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RoomItem_DrawLit` | Draws one item model that RoomItems_DrawAll queued by camera distance, lit by the two lights nearest it |
| `Item_StartDelayedUpdate` | Starts an item object for model id that appears only after a wait (activate_delayed_item_at_zero counts it down) |
| `rebind_room_item_to_id` | Changes the model an item object shows to model id: its update (by the item row's kind, D_006D5C30) and its bones from the room's model list |

Drafts that do not match the game yet: `request_take_item_from_zone`.

### [room_items_f2.c](room_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomItem_DrawLit` | Draws one item model that RoomItems_DrawAll queued by camera distance, lit by the two lights nearest it |
| `Item_StartDelayedUpdate` | Starts an item object for model id that appears only after a wait (activate_delayed_item_at_zero counts it down) |
| `ItemActor_Create` | Starts the object of an item lying in the room for model id, hidden until its wait ends (ItemActor_WaitToShow) |
| `rebind_room_item_to_id` | Changes the model an item object shows to model id: its update (by the item row's kind, D_006D5C30) and its model's parts (RoomModel_LoadBlockSet) |
| `RoomItems_ClearAll` | Empties every item table as a scenario starts (Item_ReloadRoom): the 256 item slots (0x3C00 bytes, 60 each), the combinations, the item rows, the item-by-id ... |
| `func_00566D90` | An empty function: does nothing |

### [room_items_6_f2.c](room_items_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomItems_PlaceRandom` | Puts the scenario's items in their places for an online game, by chance |
| `RoomItems_PlaceFixed` | Puts the scenario's items in their places for an offline game, from the fixed list for this difficulty (file number difficulty + 0x10) |
| `func_00566DA0` | In Desperate times, counts down item 0x2CF7 wherever it lies in use, by one a call, and has it taken out of the game (RoomItem_SendRemove) when its count ... |

### [room_items_reload_room_f2.c](room_items_reload_room_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_ReloadRoom` | Sets up every item of the scenario as it loads (Scenario_LoadAllResources): clears the item slots, places the items (the fixed list offline, a random roll ... |
| `Item_LoadRoomFile` | Reads the scenario's item file into the work area (from the AFS archives, or as a loose file in development) and hands its three tables to their loaders: the ... |
| `ItemActor_WaitToShow` | A new item object's first update: hides it for timer2 frames, then shows it and hands it to its normal update (ItemActor_UpdateHeldOrRoom) |

### [room_items_reload_slots.c](room_items_reload_slots.c)

| Function | What it does |
|---|---|
| `Scenario_ReloadItemSlots` | Sets up every item of the scenario as it loads (Scenario_LoadAllResources): clears the item slots, places the items (Item_LoadPlacesOffline or ... |
| `release_marked_instance` | When an item object is marked to go (flag 0x40000000), takes it out of its slot, and frees the slot when the item is used up and may be freed (flag 0x40000) |
| `activate_delayed_item_at_zero` | An item that appears after a wait: counts its wait (frames, at offset 0x10) down once a frame; at 0, if it lies in this room and nobody holds it, it appears ... |

Made by `tools/signs.py`.
