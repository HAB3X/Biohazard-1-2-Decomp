# Objects

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **objects**

**This folder:** Objects in the room, the grid they stand on, and pushing them.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [clear_room_grid_and_counters.c](clear_room_grid_and_counters.c)

| Function | What it does |
|---|---|
| `clear_room_grid_and_counters` | Clears a table of records and resets its two counters |

### [grid_areas_and_push_f2.c](grid_areas_and_push_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_RefreshAreas` | Makes the areas of a placed thing again where it stands now: its own, its two sides' and the one on top |
| `Grid_MayPushFromSide` | Online: whether a player may push a placed thing from the side he faces, once enough players are at the same side, and notes him there |

### [grid_blocked_and_collision_f2.c](grid_blocked_and_collision_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_BuildBlockedGrid` | Once a frame: updates who stands on the objects when that is due, and notes which object is at each of eight cells |
| `Grid_AddCollision` | Makes the collision of an object: a box as big as the object, wider by 90 units at a side that has a wall next to it and by one unit less at each |
| `Grid_ClampToOccupant` | Copies place `from` to `out`, moved so that it is no nearer than 20 units to the edge of the object under `to`; as it is when there is no object |

### [grid_constrain_move_f1.c](grid_constrain_move_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_ConstrainMove` | Holds a character's move from one place to another against the objects of the room, and gives where it ends |

### [grid_counts_f1.c](grid_counts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_IncrementCount` | Adds one to a room grid object's count while it is below its type's capacity |
| `Grid_DecrementCount` | Takes one off a room grid object's count while it is above zero |
| `Grid_HasCapacity` | Tells whether a room grid object is active, not changing and below its type's capacity |

Drafts that do not match the game yet: `Grid_IsPushPathFree`, `Grid_AddCollision`.

### [grid_find_by_id_f2.c](grid_find_by_id_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_FindById` | Returns the room object with the given id, or NULL |

### [grid_footprint_f2.c](grid_footprint_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_BuildFootprintQuad` | Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates |
| `Grid_Disable` | Switches a grid object off, frees its model and sounds, and rebuilds the room's collision |
| `Grid_ClearPushes` | Clears two counters of every active room object |
| `Grid_MarkFlag80` | Sets flag 0x80 on an active room slot |

### [grid_get_pos_f2.c](grid_get_pos_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_GetPos` | Where slot s's thing stands: the room's origin plus its cells (50 units each), centred on what it takes up |

### [grid_load_f2.c](grid_load_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_LoadGrid` | Loads a room's extra grid definition into the work area and builds its blocked-cell grid |
| `Grid_AddAllCollision` | Rebuilds the collision of this room's placed objects |

### [grid_occupancy_f1.c](grid_occupancy_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_EnableById` | Marks the grid object with the given id as placed and, when it belongs to the current room and has no thing yet, makes its thing; then rebuilds the collision |
| `Grid_RebuildOccupancy` | Each frame, starts the combined room grid from the room's own cells and adds the cells every player, NPC and thing stands on |
| `Grid_ClaimSecondaryDirection` | Claims the object's secondary direction for the heading angle when the session mode allows it and the object is free (neither flag 0x10 nor 0x20): returns 1 ... |
| `Grid_CountPush` | Counts one more frame of a push on the object's primary direction for the heading angle (quarter turns, rounded), latching the direction on the first frame |
| `Grid_ClearSecondaryClaim` | Clears an active room grid slot's secondary direction claim |
| `Grid_DecayPush` | Lets the object's push count run down by one frame; when it reaches zero (or flag 2 is set) clears flag 2 and the latched direction |

### [grid_occupants_f2.c](grid_occupants_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CellBit` | The bit of cell z in its word of the grid |
| `Rooms_ClearOccupants` | Empties the occupant mask of every room object record in use |
| `Grid_EnableById` | Marks the grid object with the given id as placed and, when it belongs to the current room and has no thing yet, makes its thing; then rebuilds the collision |
| `Grid_CanStartPush` | A character may start a push if the slot accepts another person and the cell is clear |
| `Grid_GetStandHeight` | Half of byte 0x1E of the room object record at 0xCC0, when the record is in use and its byte 0x19 is set; otherwise 0 |
| `Grid_FindOccupant` | Returns the number of the room object record of the current room that covers the grid cell (x, y), or -1 when there is none or the cell lies outside the grid |
| `Grid_ReleasePusher` | Clears one player's bit in a room object record, then releases the object when flag 2 is set or no bits are left |
| `func_0068C420` | Returns byte 5 of a room object's record, 0 when it is not in use |
| `Grid_ResetPush` | Puts a room object in use back at rest: clears flags 0x82 and its counters, hands it to func_00688950 when it is in the room we see, and builds the collision ... |
| `RoomObjects_UpdateStanders` | Rebuilds the room objects' mask of which actors stand in them: clears it on every used record, then sets one bit per flagged actor in the record named by the ... |
| `RoomObjects_ResetUnwatched` | Clears flags 0x82 and the counters of every room object whose room no player is in |
| `Grid_CanPushFromCell` | Checks the next grid cell against the padded wall mask, then against the things in the room |

Drafts that do not match the game yet: `Grid_GetSideAreaQuads`.

### [grid_placements_f2.c](grid_placements_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomObjects_Reset` | Clears the room object records, the room's grid data (gRoomGrid) and the five counters that go with them |
| `Grid_LoadPlacementsF2` | Loads the room's placements (r%03d.sto, format 3: {3, n, n spots of 0x14 bytes}) and makes a room object of each, up to the 15 the table holds |
| `Grid_MakeActor` | Makes room object r's thing, turned and set up |
| `Grid_EnoughPushersWeighted` | Whether the players pushing the room object (its mask at 0x27 plus the given player), character 1 counting as two, are at least as many as it needs (0x25) |
| `Grid_PusherCountWithinMax` | Whether the room object has room for the players pushing it (its mask at 0x27 plus the given player, at most 0x26) |
| `Grid_CountStandingPlayers` | Counts the players on the room object (its mask at 0x19 plus the given player) |

### [grid_position_record.c](grid_position_record.c)

| Function | What it does |
|---|---|
| `Grid_UpdatePositionRecord` | Updates a room grid object's position record |

### [grid_rebuild_occupancy_f2.c](grid_rebuild_occupancy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_RebuildOccupancyF2` | Marks afresh the cells of the grid that players, NPCs and enemies stand on, by floor |

### [grid_reset_request_f1.c](grid_reset_request_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_ResetRequest` | Clears a room grid object's request and direction, updates its position when it is in the current room and rebuilds the collision |

### [grid_room_triangles_f2.c](grid_room_triangles_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_AddRoomTriangle` | Adds a triangle to the list of the room's things, its corners in the order of its normal |

### [grid_setup_and_placement.c](grid_setup_and_placement.c)

| Function | What it does |
|---|---|
| `Grid_TurnedCells` | The cells object o takes for its turn: Grid_ResolveRotatedCells by another view of the record, for the drafts here |
| `Grid_ClearAll` | Clears the room objects, their types and the grid |
| `Grid_Place` | Makes the room object of placement s: its cell, heading, size (the type's, or with flag 4 its own, as type 0x1F) and flags |
| `Grid_SetUpRoom` | The room's objects when the room starts |
| `RoomObjects_InitScenario` | Resets the room's objects, loads their types for the current room and loads their placements |
| `Grid_LoadPlacements` | Loads the room's placements (r%03d.sto: {2, n, n spots of 0x10}) |
| `Grid_LoadTypes` | Types: {?, n, offset of n types, offset of n s16} |
| `Grid_NewActor` | A new thing for a room object of type |
| `Grid_MakeActor` | Makes room object o's thing, turned and set up |
| `Grid_GetSideAreaQuads` | Works out a grid object's two side areas: for each of the four corners of its footprint, turned by its heading, one quad pushed out sideways and one pushed out ... |
| `Grid_MoveChar` | A character moved from object prev onto now (-1: none): counts it off the one and onto the other (up to the type's limit) |
| `Grid_FindUnder` | The object (area) under pos, when pos is on top of one |
| `Grid_GetLift` | How high the object (area) i lifts who stands on it |
| `Grid_ProbeGrid` | Tells where a position is on the room grid: 0 outside the grid on the floor's own level, 1 on a free grid cell, 2 on a blocked cell, 3 outside the grid on ... |
| `Grid_ProbeGridFor` | Grid_ProbeGrid, where a cell (1) taken by an object other than skip that is full (as many characters on it as its type allows) counts as 2 |

### [grid_type_reads_f1.c](grid_type_reads_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_GetRequestThreshold` | Returns the request threshold of a room grid object's type |
| `Grid_GetParameter4` | Returns the fourth parameter of a room grid object's type |
| `Grid_GetParameter5` | Returns the fifth parameter of a room grid object's type |
| `set_stand_position_beside_grid_slot` | Sets where an actor stands, and the heading it takes, to go through a room grid object, by the side it faces |

### [objects.c](objects.c)

| Function | What it does |
|---|---|
| `Grid_GetFootprintCorners` | The four corner points of slot s's own area: its size (w x h cells) turned by its heading, 10 units larger |
| `Grid_LoadGrid` | With D_0023BF54: when a slot is for this room, takes d (and sets gRoomObjectsActive) |
| `Grid_ResolveRotatedCells` | The cells (x0, y0, x1, y1) slot s takes for its turn |
| `Grid_GetPos` | Where slot s's thing stands: the room's origin plus its cells (50 units each), centred on what it takes up |
| `Grid_UpdatePos` | Puts slot s (and its thing) where it stands |
| `Grid_MakeAreas` | (Re)makes slot s's areas: its own, its sides and its top, by its kind |
| `Grid_AddCollision` | Slot s's box (its cells, at least 300 units high unless it has side areas) as collision walls; a side with something within 90 units in front of it is pushed ... |
| `Grid_BuildBlockedGrid` | Once a frame: the grid the room's solid objects block, per floor |
| `Grid_BuildGrid` | The room grid: the room's own cells (from the room data) plus what is placed |
| `Grid_AtCell` | The slot that takes cell (x, y) of the room grid, or -1 |
| `Grid_GetCell` | The room grid's cell (50 units each from its origin) under p, into cell when given: whether it is inside the grid |
| `Grid_IsAtPushSide` | Whether o, at the point it reaches (0x1AC through its matrix), is at a side of slot item's thing it faces from (by its heading, the slot's sides) and not on a ... |
| `Grid_UpdateActor` | A placed object's item update: shown unless flag 8; one with an area of its own, once pushed as long as its type asks, moves a cell the way it is pushed and ... |
| `Grid_AddAllCollision` | Grid_AddCollision for every slot in use with flag 1 that belongs to the current room, after func_005E8600 |
| `Grid_FindById` | The slot whose unk2 is id; NULL when there is none (or id is negative) |
| `Grid_IsFreeBeyondPlusX` | Tells whether the grid cells just beyond a room object's positive x edge are inside the grid and free |
| `Grid_IsFreeBeyondMinusX` | Tells whether the grid cells just beyond a room object's negative x edge are inside the grid and free |
| `Grid_IsFreeBeyondPlusZ` | Tells whether the grid cells just beyond a room object's positive z edge are inside the grid and free |
| `Grid_IsFreeBeyondMinusZ` | Tells whether the grid cells just beyond a room object's negative z edge are inside the grid and free |
| `Grid_IsPushAllowed` | Whether a push towards dir (a way bit) is allowed: the leading edge of the object's footprint is clear |
| `Grid_ClassifyPush` | Returns 0 to 4 for how a room object can be pushed by an actor, from the object's flags and the actor's facing |

### [objects_f1.c](objects_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_BuildFootprintQuad` | Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates |
| `Grid_Disable` | Switches a grid object off, frees its model and sounds, and rebuilds the room's collision |
| `Grid_EntryHalfHeight` | Returns half the difference between a grid object's base height and the actor's height above D_00395EA4, in units of 50, and offline counts the object's use; 0 ... |
| `Grid_ExitHalfHeight` | Returns half the actor's height above D_00395EA4, in units of 50, and offline takes back one use of the grid object under it; 0 when the actor is not above ... |

Drafts that do not match the game yet: `Grid_RebuildOccupancy`.

### [objects_f2.c](objects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_Alloc` | Claims the first free record of the room object table (slot 0 is never used) for the given room; returns it, or NULL when 15 are already in use |
| `func_00688950` | Updates a room object record: gets its position (Grid_GetPos), copies it into the record and into the record's slot, queries the floor under it and refreshes ... |
| `func_00688AE0` | Puts the room objects of the current room in place: clears the links and counters of every record in use, makes the object and collision of those that belong ... |
| `Grid_CreateActor` | Takes a free item object and sets it up with the given item id and model, the update function for its kind, no turn, scale 1 and position 0; NULL when none is ... |
| `RoomGrid_Rebuild` | Rebuilds the table of blocked grid cells: copies the base table, then sets the cells under every room object of the current room that has flag 1 |
| `Grid_AddStander` | Sets one of the low four bits of unk19 in a room object that is in use |
| `func_0068AA90` | Clears one of the low four bits of unk19 in a room object that is in use |
| `Grid_CanStepOn` | Whether a player can step on the room object: it is in use, not flagged 2 or 0x40, has 0 at 0x1C and 0x28 and holds no more players than its limit (0x24) |
| `Grid_GetHalfValue` | Returns half of the room object's value at 0x1E when it is in use, not flagged 2 or 0x40 and can take the player too (limit at 0x24), otherwise 0 |
| `func_0068AF40` | Moves a character's bit in the room objects' masks (0x19): sets it on the object it enters and clears it on the one it leaves, when they differ and are in use |
| `func_0068B270` | Returns 50 units times a room object's value, or 0 when the object is not in use or has flag 4 |
| `Grid_IsRightFree` | Returns 1 when the grid column after the room object is inside the grid and free in every row it covers, otherwise 0 |
| `Grid_IsLeftFree` | Returns 1 when the grid column before the room object is inside the grid and free in every row it covers, otherwise 0 |
| `Grid_IsFrontFree` | Returns 1 when the grid row after the room object is inside the grid and free in every column it covers, otherwise 0 |
| `Grid_IsBackFree` | Returns 1 when the grid row before the room object is inside the grid and free in every column it covers, otherwise 0 |
| `Grid_ReleaseMover` | Clears a bit of unk28 in a room object that is in use, and its unk1C once no bit is left |
| `Grid_StartPush` | Records the direction an actor faces toward the room object with the given id: keeps the facing quarter, if the object allows it, as its push direction (0x1B) ... |
| `Grid_PushWeightOk` | Whether the right number of players push the room object (its mask at 0x27): at least unk25, with character 1 counting as two, and at most unk26 heads |

Drafts that do not match the game yet: `Grid_GetPushStatus`.

### [place_shapes_f1.c](place_shapes_f1.c)

**File 1 only.**

### [room_model_keys_f2.c](room_model_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ModelTask_MoveByKeysThenFlag` | Moves a model of the room up and down by a table of keys, with a sound at both ends, and sets a flag of the player |
| `ModelTask_TurnByKeys` | Turns a model of the room by a table of keys, with a sound as it starts |

### [room_model_push_and_sway_f2.c](room_model_push_and_sway_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomModel_UpdatePushed` | Updates the model of a thing: starts it moving when a push begins, with its place in the grid and the message for the others, and keeps the thing where the ... |
| `RoomModel_StepPushed` | Moves a thing by 50 units the way it is pushed: faster for a strong character, and faster still for two |
| `ModelTask_MoveByKeys` | Moves a model of the room up and down by a table of keys, two keys' frames at a time at the half frame rate, with a sound at both ends |

### [test_grid_slot_edge_free_f2.c](test_grid_slot_edge_free_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_IsSideFree` | Tests the grid edge next to a room object in the direction the mask picks (1, 2, 4 or 8, of the sides the object allows): 1 when the object can go there, 0 ... |

### [world_position_to_grid_cell_f2.c](world_position_to_grid_cell_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `world_position_to_grid_cell` | Turns a world position into a cell of the grid (50 units wide, from the origin gRoomGrid, D_00397218), stores the cell in out when given, and returns 1 when ... |

Made by `tools/signs.py`.
