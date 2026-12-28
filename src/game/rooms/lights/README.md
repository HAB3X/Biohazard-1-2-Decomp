# Lights

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **lights**

**This folder:** The room's lighting and fog.

## How it works

- **In the game:** each room's lighting and fog, and the short flashes where something hits or breaks.
- **How:** a room has four light sets, groups of up to 32 lights that the room's script switches on and off together (script ops such as `Scr_LightOn`; `lights_light_sets.c`). Short-lived lights follow an enemy or flash at a hit.
- **Data:** each room's lights and fog come from its `.lig` and `.fog` files (from caprado's notes, not checked against our code).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [color_prog_tick_global_f1.c](color_prog_tick_global_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ColorProg_TickGlobal` | Runs one of the room's coloured lights for a frame: steps the colour curves of its active group and, while its bit of the light mask (D_003AEF70) is set, gives ... |

### [directions.c](directions.c)

### [light_key_interpolate_f1.c](light_key_interpolate_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `LightKey_Interpolate` | Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours, radius and the last value in even steps), or ... |

### [light_set_from_keys_f2.c](light_set_from_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Light_SetFromKeys` | Sets a light for this frame: between two keys its place follows a bent way, and its colours, reach and strength change evenly |

### [lights.c](lights.c)

| Function | What it does |
|---|---|
| `Lights_Init` | Puts the scene's lighting back to its starting values: the six light slots (three in set a, three in set b), the fog, the ambient and tint colours, and the ... |
| `clamp_color` | Adds a value to one part of a colour (red, green, blue or alpha, each 0 to 255) and keeps the result within 0 to 255 (a sum below 0 becomes 0, above 255 ... |
| `publish_primary_scene_light_directions` | Lighting mode 0: points the lights from their angles and hands the fog to the renderer |
| `Lights_ApplyPrimaryColour` | Lighting mode 1: sends color1 plus its offsets (offset1[], each part kept within 0 to 255) as the renderer's ambient colour (render state 0xE), and the first ... |
| `Lights_ApplySecondSet` | Lighting mode 2: sends color2 plus its offsets (offset2[]) as the renderer's ambient colour (render state 0xE), and the second set's lights as the renderer's ... |
| `Lights_SetMode` | Sets the lighting mode (0, 1 or 2, see the top of this file) unless it is already set, so the renderer is told only when the mode changes |
| `queue_ground_projected_effect` | Draws a blob shadow (a round dark patch) under character o: on the floor below its shadow point, 3 game units above the floor, when that floor is less than 10 ... |
| `create_orange_light_task` | Lights an orange light at pos for actor t: a light of the second set built from the orange preset (File 1's D_006EC170, File 2's D_0072DA00: its colours and ... |
| `choose_actor_auxiliary_geometry` | Draws o's shadow the way the scene says for its kind: the model's own shape cast on the floor (queue_drop_shadow; only when the model has its shadow data, ... |
| `publish_selected_auxiliary_light_payload` | Makes room light i (D_007131A0[i]) the renderer's first light: its colours, place and reach go into light a[0], which is sent as render state 0x5A when a[0] is ... |
| `scan_sixty_four_auxiliary_lights` | Picks the brightest of the room's 64 lights (D_007131A0) at point p and makes it the renderer's first light (publish_selected_auxiliary_light_payload) |
| `Light_AllocSlot` | Takes a free light of the second set (D_007123A0, the 64 lights that light characters and items), marks it on and counts it in gLightSlotsUsed |
| `Light_FreeSlot` | Frees light l of the second set: clears it and counts it off |
| `allocate_lighting_primary_record` | Makes a light of the second set (Light_AllocSlot): def, when given, fills it from its colour on (0x34 bytes: its colours, place, falloff and reach), and the ... |
| `score_light_payload` | How bright light l is at point p: the brightest of its red, green and blue, divided by the distance times the light's falloff (l[11], its range); at a distance ... |
| `evaluate_cosine_radial_light_weight` | How bright light l is at point p: its brightest of red, green and blue, times a share that falls smoothly from 1 at the light to 0 at its reach (l[12]): the ... |
| `select_top_two_eligible_lights` | Picks the two strongest lights of the second set (D_007123A0) at point p and makes them the renderer's second and third lights (b[1] and b[2]), then sends ... |
| `add_rgb_vectors` | Adds two colours, a and b (three numbers each: red, green, blue, 0 to 1), into out, and keeps each part within 0 to 1 |
| `publish_global_light_parameter_blocks` | Hands the renderer the scene's own lights, those that are on: the first light (render state 0x5A) is b[0] with unk304 added to its two colours (as in ... |
| `publish_base_lighting_block` | Gives the renderer its first light again (render state 0x5A): b[0] with unk304 added to its two colours (a colour shift, red, green and blue; what sets it is ... |
| `route_global_light_publication` | Lights group g of the room for drawing: with own 1, by the scene's own lights (publish_global_light_parameter_blocks); otherwise by the brightest of the room's ... |
| `allocate_lighting_auxiliary_record` | Makes a light of the room's own list (Light_AllocRecord: one of the 64 lights of D_007131A0, which light the scenery): src, when given, fills it from its ... |
| `Weapon_SelectMotionSet` | Starts one of the held gun's own animations (its moving parts, from the weapon's motion file, loaded into the player's 0x800-byte area D_00713FC0) and sets it ... |

### [lights_f1.c](lights_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `construct_positioned_dual_pool_transient` | Lights a short flash at pos for actor t: the preset D_006EC0F0 placed there becomes both a light of the second set (in the actor's group of the room, byte ... |
| `Light_SpawnWhiteAt` | Lights a short white flash at pos: the preset D_006EC130 placed there becomes both a light of the second set and one of the room's lights, in the group of the ... |
| `construct_actor_surface_tagged_orange` | Lights an orange light at pos that goes with actor t: the preset D_006EC1B0 placed there becomes a light of the second set, in the group of the floor the actor ... |
| `Light_SpawnBlueAt` | Lights a short blue flash at pos: the preset D_006EC1F0 placed there becomes both a light of the second set and one of the room's lights, in the group of the ... |
| `func_006808F0` | Frees light p of the room's own list (one 0x38-byte light of D_007131A0): clears it and counts it off (D_0023BF64), when it is there and in use |
| `LightKey_Bind` | Takes a cutscene's light key m for light i |

### [lights_f2.c](lights_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomLights_Reset` | Puts out every light of the room and empties the lighting tables, ready for a new room's lights (File 2's copy of File 1's RoomLightSet_Reset): no light set ... |
| `RoomLightSets_Load` | Loads the room's light sets from the room's light set file (File 2's copy of RoomLightSet_Load): a light set is a group of lights the room's script can switch ... |
| `Light_SpawnFlash` | Lights a short flash at pos for actor a: the preset D_0072D980 placed there becomes both a light of the second set and one of the room's lights, in the group ... |
| `Light_SpawnFollowFlash` | Lights a flash at pos that goes with actor a: the preset D_0072DA40 placed there becomes a light of the second set, in the group of the floor the actor stands ... |
| `Light_SpawnFlashAtPos` | Lights a short flash at pos: the preset D_0072DA80 placed there becomes both a light of the second set and one of the room's lights, in the group of the floor ... |
| `Light_SpawnActionFlash` | Lights a flash at pos for actor a while it uses an item (action 2, step 0x12; which item is not worked out yet), or for no actor: the preset D_0072DAC0 placed ... |
| `func_0068E550` | Frees light p of the room's own list (one 0x38-byte light of D_007131A0): clears it and counts it off (D_0023BF64), when it is there and in use |

### [lights_cutscene_and_orange_f1.c](lights_cutscene_and_orange_f1.c)

**File 1 only.**

### [lights_drafts_f2.c](lights_drafts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LightKey_Bind` | Takes a cutscene's light key m for light i (File 2's copy of File 1's LightKey_Bind in lights_f1.c) |

### [lights_init_f2.c](lights_init_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lights_Init` | Sets the lights and the fog to the game's first values: white and grey lights and a dark fog; empties the lists of lights |

### [lights_light_sets.c](lights_light_sets.c)

| Function | What it does |
|---|---|
| `RoomLightSet_Reset` | Puts out every light of the room and empties the lighting tables, ready for a new room's lights: no light set picked or in use (D_003062BE and D_003062BD, -1: ... |
| `RoomLightSet_Load` | Loads the room's light sets from the room's light set file f, then resets the room's lights (RoomLightSet_Reset) |
| `RoomLightSet_Select` | Picks the room's light set n (0 to 3) as the one RoomLightSet_LightOn and RoomLightSet_LightOff work on, when the set is there (D_003062BE: the picked set) |
| `RoomLightSet_LightOn` | Switches on light i of the picked light set: it becomes a light of the second set (the lights that light characters and items; kind 1, a light from a light ... |
| `RoomLightSet_LightOff` | Switches off light i of the picked light set: its light of the second set is freed (Light_FreeSlot) and its mark in the set's lit is cleared |

### [lights_light_sets_f2.c](lights_light_sets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomLightSet_LightOn` | Switches on light i of the picked light set: it becomes a light of the second set (the lights that light characters and items; kind 1, a light from a light ... |
| `RoomLightSet_LightOff` | Switches off light i of the picked light set: its light of the second set is freed (Light_FreeSlot) and its mark in the set's lit is cleared |
| `RoomLightSet_Select` | Picks the room's light set n (0 to 3) as the one RoomLightSet_LightOn and RoomLightSet_LightOff work on, when the set is there (its mark unk0 not 0); D_3134CE ... |

### [lights_room_light.c](lights_room_light.c)

| Function | What it does |
|---|---|
| `RoomLight_SetCurrent` | Makes lighting setup n (one of the room's 16, D_003ACD80) the room's, unless it already is: its fog's start and end, its fog colour (mode 0's, kept in ... |
| `RoomLight_Load` | Loads the room's lighting setups from the room's light file f (version 2 only): up to 16 setups of 0x60 bytes each, then, after them, the colour behind ... |
| `Light_AllocRecord` | Takes a free light of the room's own list (D_007131A0, the 64 lights that light the scenery: 0x38 bytes each), marks it in use (its first byte 1) and counts it ... |
| `instantiate_default_lighting_handles` | Switches on the room's starting lights: picks light set 0 and switches on all 32 of its lights (the room's lamps), makes lighting setup 0 the room's, then ... |
| `clear_light_pairs` | Forgets the cutscene's light keys: for each of the 32 cutscene lights, the key it starts from and the key it moves towards (D_0035FE60, two for each light; see ... |
| `sample_position_sector` | Lights what is drawn at point p by the two strongest lights of the second set there (select_top_two_eligible_lights), in the group of the room of the floor ... |

### [lights_second_copies_f2.c](lights_second_copies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Light_SpawnWhiteAt` | Lights a short white flash at pos (File 2's copy of File 1's Light_SpawnWhiteAt): the preset D_0072D9C0 (a light's colours, falloff and reach kept in the ... |

### [room_light_colour_f2.c](room_light_colour_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S32` | The number itself |
| `ColorProg_TickGlobal` | Colours all of the room's light, so that the room glows or pulses: moves the colour one frame along its program (a list of changes over time) and, while the ... |

### [room_light_fade_task_f1.c](room_light_fade_task_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Task_FadeOutRoomLights` | The task the transient lights above make: it fades its two lights (primary at 0x28, auxiliary at 0x24) over three frames along a curve (bezier_point_xz through ... |

Made by `tools/signs.py`.
