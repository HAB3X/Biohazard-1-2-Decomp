# Lights

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **lights**

**This folder:** Room lighting and fog.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [directions.c](directions.c)

### [lights.c](lights.c)

| Function | What it does |
|---|---|
| `clamp_color` | Adds a value to a colour component and clamps the result to 0 to 255 |
| `publish_primary_scene_light_directions` | Mode 0: three lights from angles (the third may follow the camera), ambient and fog |
| `Lights_ApplyPrimaryColour` | Sends the scene's primary colour, clamped with its offsets, to the render state, and its second colour when enabled |
| `Lights_ApplySecondSet` | Mode 2: ambient and the second set of lights, the first moved by unk304 |
| `Lights_SetMode` | Sets the lighting mode (0-2) unless it is already set |
| `queue_ground_projected_effect` | A blob shadow under o, on the floor below its shadow point when that is close under it |
| `create_orange_light_task` | Builds a light from the orange preset placed at pos, binds it to the actor's surface group and starts the task that holds it with the actor; an actor that is ... |
| `choose_actor_auxiliary_geometry` | Draws o's shadow as the scene says for its kind: the model's own (queue_drop_shadow, needing its character data) or a blob (queue_ground_projected_effect) |
| `publish_selected_auxiliary_light_payload` | Makes room light i (out of range or off: none) the characters' light |
| `scan_sixty_four_auxiliary_lights` | The brightest room light at p (of the group, or of any with 0) becomes the characters' |
| `Light_AllocSlot` | A free light of the second set (marked on), or NULL |
| `Light_FreeSlot` | Frees a light of the second set; 1 when it was on |
| `allocate_lighting_primary_record` | Adds a light of the second set from def (0x34 bytes: color on), of the group and kind |
| `score_light_payload` | How bright light l (from its colour) is at p: its brightest channel, falling off with the distance; -1 without either |
| `evaluate_cosine_radial_light_weight` | How bright light l (from its colour) is at p: falling off to 0 at l[12] by a quarter cosine, times its brightest channel; -1 without either |
| `select_top_two_eligible_lights` | The two strongest lights of the second set at p (of the group, or any with 0) become the characters' other two lights (Scene b[1], b[2]); kind 0 lights over ... |
| `add_rgb_vectors` | Adds two colour vectors and limits each component to 0 to 1 |
| `publish_global_light_parameter_blocks` | Hands the renderer the enabled lights: command 0x5A gets mode 2's first light moved by unk304, 0x5B and 0x5C get mode 0's second and third as they are; then no ... |
| `publish_base_lighting_block` | Restores the renderer's first light (mode 2's, moved by unk304) |
| `route_global_light_publication` | Publishes the global light settings, or picks the best of sixty-four auxiliary lights when the caller does not own the lights |
| `allocate_lighting_auxiliary_record` | A new entry from Light_AllocRecord with src's 0x34 bytes (when given) copied in at 4 and b at 1 |
| `Weapon_SelectMotionSet` | Selects the held weapon's motion channel table from the player's bank and resets its frame and flags |

Drafts that do not match the game yet: `Lights_Init`.

### [lights_f1.c](lights_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `construct_positioned_dual_pool_transient` | Builds a light from the preset at D_006EC0F0 placed at pos and creates the callback task holding its primary and auxiliary records for the actor's surface ... |
| `Light_SpawnWhiteAt` | Same as the blue variant with the preset at D_006EC130 |
| `construct_actor_surface_tagged_orange` | Builds a light from the preset at D_006EC1B0 placed at pos, binds it to the actor's surface group (byte 0x175) and creates the callback task that holds the ... |
| `Light_SpawnBlueAt` | Builds a light from the preset at D_006EC1F0 placed at pos, looks up the surface class under pos and creates the callback task holding its primary and ... |
| `func_006808F0` | Clears one 0x38-byte record and counts it off, when it exists and is in use |
| `LightKey_Bind` | Binds a light's key record in list 0 (or just remembers it for list 1): the colours as 0 to 1 values, the position, the floor class under it and a kind chosen ... |

### [lights_f2.c](lights_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomLights_Reset` | Resets the queued slot tables and counters: zeroes the work tables, sets the four slot bytes at 0x3134E4 to -1 and their four flag bytes to 0 |
| `RoomLightSets_Load` | Loads a block of item lists into gRoomLightSets: clears the table, copies each list's id, count and 0x34 byte entries when the block's type is 4, then resets ... |
| `Light_SpawnFlash` | Starts a light task at the given position: unless feature 0xAE is off, with the preset D_0072D980 and a primary and an auxiliary light for the actor's group |
| `Light_SpawnFollowFlash` | Starts a light task at the given position: unless feature 0xAE is off, with the preset D_0072DA40 and a primary light for the actor's group, and links it to ... |
| `Light_SpawnFlashAtPos` | Starts a light at a position, unless feature 0xAE is switched off: a callback task with a primary and an auxiliary light record for the floor group there |
| `Light_SpawnActionFlash` | Starts a light at a position for an actor in action 2 step 0x12, or for none: a callback task that keeps the actor and has a primary light record for the ... |
| `func_0068E550` | Clears one 0x38-byte record and counts it off, when it exists and is in use |

### [lights_cutscene_and_orange_f1.c](lights_cutscene_and_orange_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `LightKey_Interpolate`.

### [lights_drafts_f2.c](lights_drafts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LightKey_Bind` | Written this way so it rebuilds the original exactly; the game plays the same |

### [lights_light_sets.c](lights_light_sets.c)

| Function | What it does |
|---|---|
| `RoomLightSet_Reset` | Resets the tables that go with them |
| `RoomLightSet_Load` | Copies the records in f (version 4 only) |
| `RoomLightSet_Select` | Picks record n (when it's there) |
| `RoomLightSet_LightOn` | Makes entry i of the picked record a light (the second set, kind 1) |
| `RoomLightSet_LightOff` | Takes entry i's light away again |

### [lights_light_sets_f2.c](lights_light_sets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomLightSet_LightOn` | Lights light i of the selected room light set again, when it has a range |
| `RoomLightSet_LightOff` | Puts out light i of the selected room light set |
| `RoomLightSet_Select` | Selects room light set n when it exists |

### [lights_room_light.c](lights_room_light.c)

| Function | What it does |
|---|---|
| `RoomLight_SetCurrent` | Makes light set n the room's (unless it already is) |
| `RoomLight_Load` | Copies the room's light sets from f (version 2), takes the fog colour that follows them, and sets the first |
| `Light_AllocRecord` | Claims the first free record of the 64 at D_007131A0; returns NULL when all are in use |
| `instantiate_default_lighting_handles` | Switches on the room's default lights and allocates 32 lighting records and one auxiliary record |
| `clear_light_pairs` | Clears the 32 start and end light records of the cutscene |
| `sample_position_sector` | Looks up the floor class at a position and picks the two strongest lights there |

### [lights_second_copies_f2.c](lights_second_copies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Light_SpawnWhiteAt` | Creates the white transient light at pos from the preset at D_0072D9C0, unless feature 0xAE is switched off |

### [room_light_colour_f2.c](room_light_colour_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S32` | The number itself; it goes second in a sum then |
| `ColorProg_TickGlobal` | Runs the curves of a light and, while its bit is set, gives the room its colours; black otherwise |

Made by `tools/signs.py`.
