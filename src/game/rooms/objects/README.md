# Objects

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **objects**

**This folder:** Objects in the room, the grid they stand on, and pushing them.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [clear_room_grid_and_counters.c](clear_room_grid_and_counters.c)

| Function | What it does |
|---|---|
| `clear_room_grid_and_counters` | Empties the room object grid and sets its two counters to 0: no grid is active, no object is placed |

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
| `Grid_FindById` | Finds the room object with number id among the 16; returns it, or NULL (none) when no object has that number or id is below 0 |

### [grid_footprint_f2.c](grid_footprint_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_BuildFootprintQuad` | Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates |
| `Grid_Disable` | Switches a grid object off, frees its model and sounds, and rebuilds the room's collision |
| `Grid_ClearPushes` | Clears two counters of every active room object |
| `Grid_MarkFlag80` | Sets flag 0x80 on an active room slot |

### [grid_load_f2.c](grid_load_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_LoadGrid` | Loads the room's object grid from room data d when the room is entered: its corner, size, the squares the room itself blocks, and its eight marked squares |
| `Grid_AddAllCollision` | Gives every room object of the current room its walls (Grid_AddCollision), after func_005E8600 empties the old object walls |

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
| `RoomObjects_Reset` | Empties every room object record (16) and the room's grid, and clears the five bytes that go with them (objects on, placed, and three counts) |
| `Grid_LoadPlacementsF2` | Loads the scenario's room objects from its placement file and fills in one record for each, until the 16 records are used up |
| `Grid_MakeActor` | Makes room object r's model in the room, turned the way it faces, and puts it where it stands |
| `Grid_EnoughPushersWeighted` | Is there enough pushing on room object rec when player slot joins in? The players pushing it (bits of byte 0x27, plus slot) are added up, Mark counting as two; ... |
| `Grid_PusherCountWithinMax` | Is there room for player slot to help push room object rec? Out: 1 when the players pushing it (bits of byte 0x27, plus slot) are no more than byte 0x26 ... |
| `Grid_CountStandingPlayers` | How many players stand on room object rec, counting player slot too (bits of byte 0x19) |

### [grid_position_record.c](grid_position_record.c)

| Function | What it does |
|---|---|
| `Grid_UpdatePositionRecord` | Moves room object number slot (0 to 31) to the place its grid square gives; the room scripts call it |

### [grid_reset_request_f1.c](grid_reset_request_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_ResetRequest` | Clears a room grid object's request and direction, updates its position when it is in the current room and rebuilds the collision |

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
| `Grid_GetFootprintCorners` | The four corners (x, z) of the area round room object s, into out: its own size in squares, turned the way it faces, 10 game units larger each way |
| `Grid_LoadGrid` | Loads the room's object grid from room data d when the room is entered: its corner, size, the squares the room itself blocks, and its eight marked squares |
| `Grid_ResolveRotatedCells` | The squares room object s takes up for the way it faces, as four numbers measured from its own square: first column, first row, end column, end row |
| `Grid_GetPos` | Where room object s stands, into out: the grid's corner plus its squares (50 game units each), at the middle of the squares it takes up |
| `Grid_UpdatePos` | Moves room object s, and its model, to where its squares say it stands; finds the floor under it, and moves its own area along |
| `Grid_MakeAreas` | Makes the areas (zones) round room object s again, by what its kind asks for: an area round it (zone 0x81, for the sides it is reached from), the two side ... |
| `Grid_AddCollision` | Gives room object s solid walls, so characters cannot walk through it: a box over its squares, made of eight wall triangles (two for each side) |
| `Grid_BuildBlockedGrid` | Builds the square grids of floors 1 to 3 (D_00711080[1] to [3]): every square starts set, then the squares of the room objects in this room whose height is ... |
| `Grid_BuildGrid` | Builds the grid of taken squares for floor 0 (a set bit is taken): the squares the room itself blocks, plus the squares of every room object in this room |
| `Grid_AtCell` | The number of the room object that takes square (x, y) of the grid; -1 when none does or the square is off the grid |
| `Grid_GetCell` | Works out which grid square point p is in, into cell (column, row) when given |
| `Grid_IsAtPushSide` | Whether player o is in place to push room object number item: 1 yes, 0 no |
| `Grid_UpdateActor` | The every-frame update of a room object's model o |
| `Grid_AddAllCollision` | Gives every room object of the current room its walls (Grid_AddCollision), after func_005E8600 empties the old object walls |
| `Grid_FindById` | Finds the room object with number id among the 32; returns it, or NULL (none) when no object has that number or id is below 0 |
| `Grid_IsFreeBeyondPlusX` | Whether room object s can move one square towards +column |
| `Grid_IsFreeBeyondMinusX` | Whether room object s can move one square towards -column (see Grid_IsFreeBeyondPlusX) |
| `Grid_IsFreeBeyondPlusZ` | Whether room object s can move one square towards +row (see Grid_IsFreeBeyondPlusX) |
| `Grid_IsFreeBeyondMinusZ` | Whether room object s can move one square towards -row (see Grid_IsFreeBeyondPlusX) |
| `Grid_IsPushAllowed` | Whether room object number id can be pushed towards dir (1 +row, 2 +column, 4 -row, 8 -column): 1 yes, 0 no |
| `Grid_ClassifyPush` | How a push by character t on room object number id goes, by the way t faces: 0 it can be pushed (and is not moving another way), 1 it cannot (not in use, ... |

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
| `Grid_Alloc` | A new room object record for room: the first free one of records 1 to 15 (record 0 is never used), emptied, marked in use and numbered |
| `func_00688950` | Moves room object o's model to where the object stands: works out its middle (Grid_GetPos), keeps it in the record and the model, reads the floor sub-kind ... |
| `func_00688AE0` | Sets up the room objects as the player's room loads: every record forgets its model, areas and push; each placed object (flag 1) of this room gets its model ... |
| `Grid_CreateActor` | A new model for a room object: a free item object with id, the update function of its kind, model number model, at (0, 0, 0), not turned, full size |
| `RoomGrid_Rebuild` | Rebuilds the grid of taken squares (D_007586C0, 96 rows of 96 bits): the room's own (D_00395EB0), then the squares under every placed object (flag 1) of the ... |
| `Grid_AddStander` | Player bit (0 to 3) now stands on room object idx: its bit in the standers (byte 0x19) is set |
| `func_0068AA90` | Player bit (0 to 3) no longer stands on room object idx: its bit in the standers (byte 0x19) is cleared |
| `Grid_CanStepOn` | May player who climb onto room object id? Out: 1 when the object is in use, is not moving (flag 2) or held still (flag 0x40), is not being moved by anyone ... |
| `Grid_GetHalfValue` | How far player a climbs to get onto room object id: half the object's height (byte 0x1E, in steps of 50 game units) |
| `func_0068AF40` | Player who has moved from room object leave to room object enter (-1: none): its standers bit (byte 0x19) is set on the new one and cleared on the old |
| `func_0068B270` | The height of room object idx's top, in game units (byte 0x1E times 50) |
| `Grid_IsRightFree` | Can room object r be pushed one square towards +x? Out: 1 when the column of squares just past its +x side is on the grid and free along its whole depth, else 0 |
| `Grid_IsLeftFree` | The same towards -x: the column just past its -x side |
| `Grid_IsFrontFree` | The same towards +z: the row of squares just past its +z side, along its whole width |
| `Grid_IsBackFree` | The same towards -z: the row just past its -z side |
| `Grid_ReleaseMover` | Player bit lets go of moving room object idx: its bit in byte 0x28 is cleared, and once no bit is left byte 0x1C (the side being moved) is cleared too |
| `Grid_StartPush` | Player a starts pushing room object id: the side it faces (rounded to a quarter turn, only a side the object can be pushed from) becomes the push direction ... |
| `Grid_PushWeightOk` | Are the right players pushing room object id for it to move? Out: 1 when the pushers (bits of byte 0x27) add up to its need (byte 0x25; Mark counts as two) and ... |

Drafts that do not match the game yet: `Grid_GetPushStatus`.

### [place_shapes_f1.c](place_shapes_f1.c)

**File 1 only.**

### [test_grid_slot_edge_free_f2.c](test_grid_slot_edge_free_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_IsSideFree` | Whether room object number id can be pushed one square the way sides picks (1, 2, 4 or 8, one of the sides it is pushed from): 1 yes, 0 no |

### [world_position_to_grid_cell_f2.c](world_position_to_grid_cell_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `world_position_to_grid_cell` | Works out which square of the room object grid (50 units a square) the point pos is in |

Made by `tools/signs.py`.
