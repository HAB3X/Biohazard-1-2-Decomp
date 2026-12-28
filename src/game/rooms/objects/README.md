# Objects

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **objects**

**This folder:** Objects in the room, the grid they stand on, and pushing them.

## How it works

- **In the game:** the boxes, cabinets and shelves that players push from square to square or climb.
- **How:** the room is laid out as a grid of squares; each object covers squares of it, and a push moves it from square to square. `grid_constrain_move_f1.c` stops a player walking through objects; File 2 also tracks who may start a push and who stands on an object.
- **Data:** in File 2 the room's doors and objects start from a `.sto` file: a version, a count, then a 20-byte record for each with its kind, its number and starting values (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [clear_room_grid_and_counters.c](clear_room_grid_and_counters.c)

| Function | What it does |
|---|---|
| `clear_room_grid_and_counters` | Empties the room object grid (gRoomGrid: the room's grid of 50-unit squares the objects stand on, with the squares the room itself blocks) and sets its two ... |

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
| `Grid_ConstrainMove` | Holds a player's move this frame against the room objects, so the player cannot walk through a box |

### [grid_counts_f1.c](grid_counts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_IncrementCount` | Counts one more character on room object id, up to the number its type allows |
| `Grid_DecrementCount` | Counts one character fewer on room object id, not below 0 |
| `Grid_HasCapacity` | Says whether room object id can take one more character: 1 when it is in use, not moving (flag 2 clear) and below its type's limit, else 0 |

### [grid_find_by_id_f2.c](grid_find_by_id_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_FindById` | Finds the room object with number id among the 16 (its number is byte 2 of its record, unk2); returns it, or none (NULL, a pointer to nothing) when no object ... |

### [grid_footprint_f2.c](grid_footprint_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_BuildFootprintQuad` | The four corners (x, z) of the floor room object obj covers, turned the way it faces, into out (as objects_f1.c's: from D_006E5860, the corners of a square one ... |
| `Grid_Disable` | Takes room object id out of the room (as objects_f1.c's): not placed, its model slot's pose put back, its model and three areas (the area round it and its two ... |
| `Grid_ClearPushes` | Clears two bytes of each of the 16 room objects in use: the side a helper pushes from (helperSide) and the helpers' marks (unk28, byte 0x28: one mark for each ... |
| `Grid_MarkFlag80` | Sets flag 0x80 on room object i when it is in use (only the low 5 bits of i count, the object's number 0 to 31) |

### [grid_get_pos_f2.c](grid_get_pos_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_GetPos` | Works out where room object s stands in the room, into out: the middle of the grid squares it takes up |
| `Grid_SetClimbStart` | Sets where a character has to stand to climb onto an object: before its side, not too near a corner |

### [grid_is_push_path_free_f1.c](grid_is_push_path_free_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_IsPushPathFree` | Whether the grid object in slot id can move one cell towards dir (1 +y, 2 +x, 4 -y, 8 -x): the strip of mask cells it would enter is free and no other object ... |

### [grid_load_f2.c](grid_load_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_LoadGrid` | Loads the room's object grid from room data d when the room is entered: its corner, size, the squares the room itself blocks, and its eight marked squares ... |
| `Grid_AddAllCollision` | Gives every room object of the current room its walls (Grid_AddCollision), after func_005E8600 empties the old object walls |

### [grid_occupancy_f1.c](grid_occupancy_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_EnableById` | Puts room object id back in the room: marks it placed (flag 1); when it is in the player's room and has no model yet, makes one; then rebuilds the room's walls ... |
| `Grid_RebuildOccupancy` | Rebuilds which grid squares are taken: first the room's own (D_00711080), then every square a player, NPC or enemy stands on (MARK_OCCUPIED_CELLS, above) |
| `Grid_ClaimSecondaryDirection` | A second player asks to help push room object id from the side it faces (angle: its facing, 0x10000 a full turn) |
| `Grid_CountPush` | Counts one more push stroke of a player pushing room object id from the side it faces (angle, 0x10000 a full turn) |
| `Grid_ClearSecondaryClaim` | Lets go of the second player's claim on room object slot (see Grid_ClaimSecondaryDirection), so another player may help from another side |
| `Grid_DecayPush` | Takes one push stroke off room object id's push count (see Grid_CountPush) |

### [grid_occupants_f2.c](grid_occupants_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CellBit` | The on/off mark of grid square z in its 32-bit word of a grid row: mark z % 32 (each word holds 32 squares; the caller picks the word, z / 32) |
| `Rooms_ClearOccupants` | Forgets who stands on each of the 16 room objects (byte 0x19, one on/off mark per player), before RoomObjects_UpdateStanders counts them again |
| `Grid_EnableById` | Puts room object id back in the room (as File 1's): marks it placed (flag 1); when it is in the player's room and has no model yet, makes one; then rebuilds ... |
| `Grid_CanStartPush` | May player slot, standing at pos, climb onto room object id? (The name says push, but its only caller is the climb offer of an object's side area, ... |
| `Grid_GetStandHeight` | How far player a climbs down from the room object it stands on: half the object's height (value, byte 0x1E, in steps of 50 game units) |
| `Grid_FindOccupant` | Which room object covers grid square (x, y) in the player's room: its number, or -1 when none does or the square is off the grid (its width and depth, ... |
| `Grid_ReleasePusher` | A player lets go of room object id: msg is the player who lets go (its byte 3 is the player's number, its mark in the pushers); that mark in the pushers (byte ... |
| `Grid_GetPushSoundF2` | The push-sound value of room object i: byte 5 of its record (pad4[1]; 0 when it is not in use) |
| `Grid_ResetPush` | Ends any push on room object i: clears flags 0x80 (marked by a push message) and 2 (moving) and its push bytes (the way of the push, 0x1B; the helper's side, ... |
| `RoomObjects_UpdateStanders` | Works out who stands on each room object: clears every object's standers (byte 0x19), then gives each player in play with mark 0x01000000 in its status ... |
| `RoomObjects_ResetUnwatched` | Ends the pushes on every room object in a room no player is in (as Grid_ResetPush, without moving the model): it clears flags 0x80 and 2 and the push bytes ... |
| `Grid_CanPushFromCell` | Is the grid square next to pos, in push direction dir, free? dir is one of four marks: 1 towards +z (the room's front to back), 2 towards +x (across), 4 ... |

### [grid_placements_f2.c](grid_placements_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomObjects_Reset` | Empties every room object record (16) and the room's grid, and clears the five values that go with them: the count of records in use (D_0024B1AC), "objects ... |
| `Grid_LoadPlacementsF2` | Loads the scenario's room objects from its placement file and fills in one record for each, until the 16 records are used up |
| `Grid_MakeActor` | Makes room object r's model in the room, turned the way it faces, and puts it where it stands (func_00688950, File 2's Grid_UpdatePos) |
| `Grid_EnoughPushersWeighted` | Is there enough pushing on room object rec when player slot joins in? The players pushing it (the marks of byte 0x27, plus slot) are added up, Mark counting as ... |
| `Grid_PusherCountWithinMax` | Is there room for player slot to help push room object rec? Out: 1 when the players pushing it (the marks of byte 0x27, plus slot) are no more than byte 0x26 ... |
| `Grid_CountStandingPlayers` | How many players stand on room object rec, counting player slot too (the marks of byte 0x19) |

### [grid_position_record.c](grid_position_record.c)

| Function | What it does |
|---|---|
| `Grid_UpdatePositionRecord` | Moves room object number slot (0 to 31) to the place its grid square gives (Grid_UpdatePos; File 2's copy is func_00688950) |

### [grid_rebuild_occupancy_f2.c](grid_rebuild_occupancy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_RebuildOccupancyF2` | Marks afresh the cells of the grid that players, NPCs and enemies stand on, by floor |

### [grid_reset_request_f1.c](grid_reset_request_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_ResetRequest` | Ends any push on room object id: it forgets the push and its direction, moves its model to where it now stands when it is in the player's room, and rebuilds ... |

### [grid_room_triangles_f2.c](grid_room_triangles_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_AddRoomTriangle` | Adds a triangle to the list of the room's things, its corners in the order of its normal |

### [grid_setup_and_placement.c](grid_setup_and_placement.c)

| Function | What it does |
|---|---|
| `Grid_ClearAll` | Clears every room object, their types, the grid and the counts, as a scenario's room objects are set up (RoomObjects_InitScenario) |
| `Grid_Place` | Makes the room object of placement s as a scenario starts (Grid_LoadPlacements): its cell, which quarter turn it faces, its size (its type's, or with flag 4 ... |
| `Grid_SetUpRoom` | Puts this room's objects (things characters can stand on) into the room as it finishes loading (Room_FinishLoading): each one placed in this room gets its ... |
| `RoomObjects_InitScenario` | Gets a scenario's room objects ready as the scenario's resources load (Scenario_LoadAllResources): clears them, loads their types (objSSS.dat) and their ... |
| `Grid_LoadPlacements` | Loads the scenario's room object placements from rSSS.sto (from single files or the room archive) and makes an object for each |
| `Grid_LoadTypes` | Loads the scenario's object kinds file, obj%03d.dat (the number is the scenario passed in), into gRoomObjTypes |
| `Grid_NewActor` | Makes a new thing (a drawn, updated object) for a room object of this type: its update by the type's kind, the room object draw function and the type's model, ... |
| `Grid_MakeActor` | Makes room object r's thing as its room loads (Grid_SetUpRoom) or when a script turns the object on (Grid_EnableById): turned by its quarter turns (0x4000 ... |
| `Grid_GetSideAreaQuads` | Works out two strips beside room object o, as four corners (x, z) each in whole game units |
| `Grid_MoveChar` | Counts a character moving from room object prev onto room object now (-1: none): one more on now (up to the number its type allows) and one fewer on prev |
| `Grid_FindUnder` | Finds the room object a character stands on: when pos is at least 50 game units above the grid, gives the object at its cell in out |
| `Grid_GetLift` | Gives how high room object i lifts a character standing on it, in game units: 50 for each step of its height, 0 for a flag-4 object or one not in use |
| `Grid_ProbeGrid` | Says where pos is on the room objects' grid, for a character's move (Grid_ConstrainMove): 0 outside the grid on the floor's own level, 1 on a free cell, 2 on a ... |
| `Grid_ProbeGridFor` | The same as Grid_ProbeGrid, but a cell taken by a room object other than skip that is full (as many characters on it as its type allows) counts as blocked (2) |

### [grid_type_reads_f1.c](grid_type_reads_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_GetFewestPushers` | The fewest players who must push room object id together for it to move |
| `Grid_GetMostPushers` | The most players who may push room object id together (the same id rule as above: an id of 0x20 or more takes the kind in D_00395E68); the push stops when more ... |
| `Grid_GetPushSound` | The push-sound value of room object id's kind (the same id rule as above: an id of 0x20 or more takes the kind in D_00395E68) |
| `set_stand_position_beside_grid_slot` | Where player o must stand to push room object id, and which way to face: one square (50 game units) out from the side o is facing, centred on that side |

### [objects.c](objects.c)

| Function | What it does |
|---|---|
| `Grid_GetFootprintCorners` | The four corners (x, z) of the area round room object s, into out: its own size in squares, turned the way it faces, with each corner moved 10 game units ... |
| `Grid_LoadGrid` | Loads the room's object grid from room data d when the room is entered: its corner, size, the squares the room itself blocks, and its eight marked squares ... |
| `Grid_ResolveRotatedCells` | The squares room object s takes up for the way it faces, measured from its own square (from D_006EF480, the place shapes: one row per shape, one entry per turn) |
| `Grid_GetPos` | Works out where room object s stands in the room, into out: the middle of the grid squares it takes up |
| `Grid_UpdatePos` | Moves room object s, and its model, to where its squares say it stands; finds the floor under it, and moves its own area along |
| `Grid_MakeAreas` | Makes the areas (zones) round room object s again, by what its kind asks for: an area round it to push it from (zone kind 0x81, for a kind that can be pushed ... |
| `Grid_AddCollision` | Gives room object s solid walls, so characters cannot walk through it: a box over its squares, made of eight wall triangles (two for each side) |
| `Grid_BuildBlockedGrid` | Builds the square grids of floors 1 to 3 (D_00711080[1] to [3]): every square starts set, then the squares of the room objects in this room whose height is ... |
| `Grid_BuildGrid` | Builds the grid of taken squares for floor 0 (a set mark is taken): the squares the room itself blocks, plus the squares of every room object in this room |
| `Grid_AtCell` | The number of the room object that takes square (x, y) of the grid; -1 when none does or the square is off the grid (outside its width, unkC, and depth, unkE, ... |
| `Grid_GetCell` | Works out which grid square point p is in, into cell (column, row) when given |
| `Grid_IsAtPushSide` | Whether player o is in place to push room object number item: 1 yes, 0 no |
| `Grid_UpdateActor` | The every-frame update of a room object's model o |
| `Grid_AddAllCollision` | Gives every room object of the current room its walls (Grid_AddCollision), after the code at 0x005E8600 (not in C yet) empties the old object walls |
| `Grid_FindById` | Finds the room object with number id among the 32 (its number is byte 2 of its record); returns it, or none (NULL, a pointer to nothing) when no object has ... |
| `Grid_IsFreeBeyondPlusX` | Whether room object s can move one square towards +column (across the room): every square of the column just beyond its edge, along its rows, must be on the ... |
| `Grid_IsFreeBeyondMinusX` | Whether room object s can move one square towards -column: every square of the column just before its first column, along its rows, must be on the grid and ... |
| `Grid_IsFreeBeyondPlusZ` | Whether room object s can move one square towards +row (along the room's z): every square of the row just beyond its last row, along its columns, must be on ... |
| `Grid_IsFreeBeyondMinusZ` | Whether room object s can move one square towards -row: every square of the row just before its first row, along its columns, must be on the grid and free (as ... |
| `Grid_IsPushAllowed` | Whether room object number id can be pushed towards dir (1 +row, 2 +column, 4 -row, 8 -column): 1 yes, 0 no |
| `Grid_ClassifyPush` | How a push by character t on room object number id goes, by the way t faces: 0 it can be pushed (and is not moving another way), 1 it cannot (not in use, mark ... |

### [objects_f1.c](objects_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Grid_BuildFootprintQuad` | The four corners (x, z) of the floor room object obj covers, turned the way it faces, into out (from D_006E5860, the corners of a square one unit wide round ... |
| `Grid_Disable` | Takes room object id out of the room: clears its placed flag, puts its model slot's resting pose back, frees the model and the object's three areas (the places ... |
| `Grid_EntryHalfHeight` | How far player t climbs to get onto room object id: half the steps (of 50 game units) from t's level up to the object's top (d) |
| `Grid_ExitHalfHeight` | How far player t climbs down from the room object under it: half its level above the floor (in steps of 50 game units) |

### [objects_f2.c](objects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Grid_Alloc` | A new room object record for room: the first free one of records 1 to 15 (record 0 is never used), emptied, marked in use and numbered (unk2, the object's ... |
| `func_00688950` | Moves room object o's model to where the object stands: works out its middle (Grid_GetPos), keeps it in the record and the model, reads the floor sub-kind ... |
| `func_00688AE0` | Sets up the room objects as the player's room loads: every record forgets its model, areas and push; each placed object (flag 1) of this room gets its model ... |
| `Grid_CreateActor` | A new model for a room object: a free item object with id, the update function of its kind, model number model, at (0, 0, 0), not turned, full size (D_00726E30 ... |
| `RoomGrid_Rebuild` | Rebuilds the grid of taken squares (D_007586C0, 96 rows of 96 marks): the room's own (D_00395EB0: the squares walls and fixed furniture take), then the squares ... |
| `Grid_AddStander` | Player bit (0 to 3) now stands on room object idx: its mark in the standers (byte 0x19) is set |
| `func_0068AA90` | Player bit (0 to 3) no longer stands on room object idx: its mark in the standers (byte 0x19) is cleared |
| `Grid_CanStepOn` | May a player climb onto room object id (who: that player's number)? Out: 1 when the object is in use, is not moving (flag 2) or held still (flag 0x40), has no ... |
| `Grid_GetHalfValue` | How far player a climbs to get onto room object id: half the object's height (byte 0x1E, in steps of 50 game units) |
| `func_0068AF40` | Player who has moved from room object leave to room object enter (-1: none): its mark in the standers (byte 0x19) is set on the new one and cleared on the old |
| `func_0068B270` | The height of room object idx's top, in game units (byte 0x1E times 50) |
| `Grid_IsRightFree` | Can room object r be pushed one square towards +x (across the room)? Out: 1 when the column of squares just past its +x side (unk16 + unk1D) is on the grid and ... |
| `Grid_IsLeftFree` | Can room object r be pushed one square towards -x? As Grid_IsRightFree, for the column just before its first column (unk16 - 1), along its whole depth (rows ... |
| `Grid_IsFrontFree` | Can room object r be pushed one square towards +z (the room's front to back)? As Grid_IsRightFree, for the row of squares just past its +z side (unk17 + ... |
| `Grid_IsBackFree` | Can room object r be pushed one square towards -z? As Grid_IsRightFree, for the row just before its first row (unk17 - 1), along its whole width (columns unk16 ... |
| `Grid_ReleaseMover` | Player bit lets go of helping to push room object idx: its mark in byte 0x28 (the helpers) is cleared, and once no helper is left byte 0x1C (the side they push ... |
| `Grid_GetPushStatus` | May player a push room object id from the side it faces? Out: 0 yes; 1 not (not in use, mark 0x10, or the side is not free: Grid_IsSideFree, as File 1's copy ... |
| `Grid_StartPush` | Player a starts pushing room object id: the side it faces (rounded to a quarter turn, only a side the object can be pushed from) becomes the push direction ... |
| `Grid_PushWeightOk` | Are the right players pushing room object id for it to move? Out: 1 when the pushers (the marks of byte 0x27) add up to its need (byte 0x25; Mark counts as ... |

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

### [room_model_start_f2.c](room_model_start_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Flags_HasBit` | Whether a bit of a half-word is set |
| `RoomModel_StartDoorProgram` | Moves a door's model with the character or enemy that goes through it: takes the door's switch record and starts the program (a list of moves) that its door ... |

### [room_object_push_f2.c](room_object_push_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Turn` | Turns a direction round, or makes it longer |
| `GridRecord_GetPosition` | Works out where a room object stands: the grid's corner plus 50 game units a square and 25 a half square |
| `func_0063E440` | How far a room object's item (the thing it carries) must move to stand 51 game units from the object's place, on the ground only |
| `Dir_ToBits` | Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x |
| `Grid_FindBlockedSides` | Tells whether a move away from a room object would push the character into a wall: returns the sides the move points to that have a wall next to them ... |
| `func_0063E650` | How far a character must move to stand clear of a room object: off the nearest side with no wall next to it, 11 game units beyond its edge |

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
