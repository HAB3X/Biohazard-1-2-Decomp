# Models and animation

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **models and animation**

**This folder:** 3D models and how they move.

## How it works

- The 3D models of characters and things, and playing their movements (animations, which the code calls motions).
- A model is a tree of bones. Each frame, every bone is posed from its motion at the current time; a motion's length is counted in frames (30 a second) and may loop back to a set frame.
- Bones can be split into layers, so one part of a body plays one motion while the rest plays another (the player's actions use this).
- Each character's data block (its model and motion tables) is loaded from its file into a row of blocks.
- The motion kinds are listed in docs/VALUES.md, Motion kinds. How motion files are packed is only partly worked out.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [vu1/](vu1) | The small programs that VU1, the PS2's second vector unit, runs to turn a model's corner points into triangles on the screen | 0 |

## Files here

### [anim.c](anim.c)

| Function | What it does |
|---|---|
| `flMotionSetBaseAddress` | Makes motion (a handle) the current one, for the key readers too |
| `flCalcTransVelocity` | Answers in out how far bone b's own motion moves it between times t0 and t1 (frames): the change in its matrix's place, in game units |
| `flBlendMotionEx` | Mixes the pose of layer id of src's tree into dst's: dst's pose times weight a plus src's times weight b, for a smooth change from one motion to the next |
| `flBlendMotionExSub` | The walk behind flBlendMotionEx: for each bone of layer id from n on (and m's matching bone), mixes its scales and its local matrix as n times a plus m times b |
| `clear_motion_links_over_node_tree` | Takes the motion off every bone of n's tree, so none of them moves until a new one is set |
| `find_and_clear_animation_track_links` | Takes the motion off the bones of layer id of root's tree |
| `clear_anim_links_in_subtree` | The walk behind find_and_clear_animation_track_links: takes the motion off each bone of layer id from n on, going into the children only of bones in the layer |
| `flSetMotionEx` | Starts motion (a handle) on the bones of layer id of root's tree: each bone of the layer, in order, takes the next of the motion's tracks |
| `flSetMotionExSub` | The walk behind flSetMotionEx: gives each bone of layer id from n on the current motion and its next track (data), going into the children only of bones in the ... |
| `flFindGroupRoot` | Answers the first bone of layer id in n's tree (looking down to the children first), or nothing (NULL, an empty address) when the layer has no bones |
| `flGetMotionSetTime` | Answers motion's length, in frames (30 a second) |
| `flGetMotionSetLoopInfo` | Answers 1, with the motion's loop point (the frame it loops back to, kept in unkC) in out, when the motion has one (the top bit, 0x8000, of its flags is set); ... |
| `flPlayMotionExSI` | Poses the bones of layer id of root's tree at frame |
| `pose_layer_bones_at_frame` | Poses the bones of layer id from b on (its later siblings and, for bones in the layer, their children) at frame: each starts from its bind pose, takes its ... |
| `sample_whole_node_tree_tail_adapter` | Poses every bone of b's tree at frame (pose_all_bones_at_frame) |
| `Anim_PoseLayer` | Poses layer id of root's tree at frame (flPlayMotionExSI); the player's actions use it |
| `compute_node_matrix_at_time` | Builds a bone's matrix m at time (frames): v gets the bone's ten numbers from its rest pose (bind), and the ones the track animates are read from their keys; m ... |
| `pose_all_bones_at_frame` | Poses every bone of b's tree at frame, whatever its layer: as pose_layer_bones_at_frame, without the layer test |
| `bind_motion_offsets_to_nodes` | Starts motion (a handle) on every bone of root's tree, whatever its layer: each takes the next of the motion's tracks |
| `bind_sequential_motion_offsets` | The walk behind bind_motion_offsets_to_nodes: gives every bone from n on the current motion and its next track, as flSetMotionExSub does without the layer test |

### [anim_f2.c](anim_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `save_motion_layer_pose` | save_motion_layer_pose: remembers the pose of one layer of a skeleton |
| `save_layer_pose` | save_layer_pose: remembers the pose of the bones of layer id (a layer: a group of bones one animation moves) |

### [anim_curve.c](anim_curve.c)

| Function | What it does |
|---|---|
| `Anim_LerpKeys` | Answers the value at time on the straight line through key (prevTime, prevValue) and key (nextTime, nextValue) |
| `Anim_CubicKeys` | Answers the value at time on the smooth curve between two keys: their values and times, the slope the first key leaves with and the slope the second arrives ... |

### [anim_file.c](anim_file.c)

| Function | What it does |
|---|---|
| `Anim_ChunkKeySize` | Anim_ChunkKeySize: works out how much memory one part of an animation file will need once it is unpacked |

### [chardata.c](chardata.c)

| Function | What it does |
|---|---|
| `move_pos_by_angle` | Moves point pos by dist (game units) in the direction angle points, turning around the up axis (y) from straight ahead (D_00358BB8, the z direction) |
| `get_char_data_base` | Notes where the characters' data blocks start (gOptions.charData) in D_0023BCD0, the place this file reads it from, and answers it |
| `Character_LoadDataBlock` | Loads character o's data block from its file into its place in the row and points o's model at it |
| `Char_DataLoadHook` | Does nothing (empty in the original) |
| `attach_char_data_block` | Points o's model at data block i: it keeps two links to it, the block's start (unk1460) and the part 0x74 (116) bytes into it (unk1464); what that second part ... |
| `Camera_GetScrollUV` | Works out two numbers from where point v sits against the camera: sideways (outA), the camera's turn plus the point's as seen from the camera, as shares of a ... |

### [charload.c](charload.c)

| Function | What it does |
|---|---|
| `set_model_load_render_state` | Sets the drawing settings a character's model is loaded under: material mode 2, lights on (0x800), fog on (0x8000), no scissor, the fade colour on, sliding ... |
| `select_actor_texture_list` | Loads the textures for character obj's model, filed under the character's asset key (0x1000 + 8 \* kind; 0x1100 + 8 \* kind for the high detail form, form 1) |
| `reserve_held_item_model_slot` | Makes room for the model of what a character holds, for the character kinds that have one: the kind's entry in D_003559A0 (a table of 0x14-byte entries, one a ... |
| `load_character_model` | Loads a character's model, by kind and costume, into its model slot (gCharacterModelSlots[kind]); the high detail model also gets room for the held item's model |
| `load_model_by_file_name` | Loads a model by its file name (build_texture_file_name; id -1: the current texture id base): the .AMO file sets the model up (1), the .AHI file its motion (2) |
| `build_model_from_raw_sections` | Sets a model up from its data already in memory (and its motion, when there is one): its materials and pictures, then its parts |
| `load_character_motion_set_if_empty` | Loads character kind's motion set file (data\rom\motion\player\pl%02d_pc_000.bin) into its place unless it is already filled (the place's second byte, ... |
| `load_scenario_effects` | Loads the scenario's effects model (ef%02d) and data file (efdata%02d.bin) into the effects slot (key 0x2000), so sparks, blood and the like can be drawn |
| `load_slot_small_model` | Loads model number slot (filed under asset key 0x3000 + 8 \* slot) into the model kept inside the block t: the model at t + 0x70 bytes, its parts list at t + ... |
| `load_room_object_textures` | Loads the room's object textures (asset key 0x2A00) when the game reads loose files, not archives |
| `load_room_object_model` | Loads the model of the room's objects (the items and things lying about), file objS%02d, with its textures filed under 0x2A00, into the room's object model ... |
| `load_room_texture_list` | Loads the room's texture list from loose files |
| `load_room_objects` | Loads the models of a room's objects |
| `load_room_effects` | Loads the room's effects (the room's own sparks, drips and lights): its effects model, from loose files, then its effects file (e%03d%02d%02d.bin), whose three ... |
| `load_held_item_model` | Loads the model of what a character holds (model, a number) into that character's held-model place (held, in D_003B9490: one 0x824-byte place a character, byte ... |
| `load_room_collision_files` | Loads a room's two collision files, the walls (w...) and then the floor (g...), from loose files or the archive, into the room's collision buffer (the first of ... |
| `room_collision_load_adapter` | Loads a room's two collision files (load_room_collision_files) and drops its answer |
| `load_held_item_model_file` | Loads the model of a held item, model, from its file (COMMON\&lt;name>_N.NBD; the name is the texture file name without its first 15 letters, the folder part), ... |
| `load_file_list_screen_model` | Loads a model (def%02d) and its data file (defdat%02d.bin) for a message scene, both numbered by gOptionsScenario[0]; the local called language holds that ... |
| `load_object_model_with_pictures` | Loads object model n into the room's object model (D_39B740): from loose files by number, or with archives on (gOptions.useArchives) from the archive by its ... |

### [chunk.c](chunk.c)

| Function | What it does |
|---|---|
| `GetFileHeadAAN` | GetFileHeadAAN: the start of a motion file, which is its header (AAN: motion file) |
| `GetModelHeadAAN` | GetModelHeadAAN: finds model n's part of a motion file, by stepping over the parts before it (AAN: motion file) |
| `plGetLoopInfoAan` | plGetLoopInfoAan: answers 1 when a motion file loops, with its loop frame in \*loop; else 0 (pl: Capcom's shared library; AAN: motion file) |
| `plGetMotionSetSizeFromAAN` | plGetMotionSetSizeFromAAN: adds up the bytes a motion file needs once loaded, a header for each model plus its tracks (pl: Capcom's shared library; AAN: motion ... |
| `plCreateMotionSetFromAAN` | plCreateMotionSetFromAAN: loads every motion of a motion file into memory at mem, ready to play, and puts its header in out (pl: Capcom's shared library; AAN: ... |
| `plCreateMotionFromAAN` | plCreateMotionFromAAN: loads motion n of a motion file into a, by the file's kind (1 or 2) (pl: Capcom's shared library; AAN: motion file) |
| `plCreateMotionFromAANSub_SRT` | Loads one motion's tracks (SRT: scale, rotate, translate, the three ways a bone can change) |
| `plCreateFcurveDataAAN` | plCreateFcurveDataAAN: copies one track's keys out of a motion file, using the copier for its key format (pl: Capcom's shared library; Fcurve: a track of keys ... |
| `plCreateFcurveDataAAN_Linear` | plCreateFcurveDataAAN_Linear: copies a track's straight-line keys (a time and a value each, decimal numbers of 4 bytes) into new key memory (pl: Capcom's ... |
| `plCreateFcurveDataAAN_Hermite` | plCreateFcurveDataAAN_Hermite: copies a track's smooth-curve keys (four decimal numbers of 4 bytes each) into new key memory (pl: Capcom's shared library; ... |
| `plCreateFcurveDataAAN_Complex` | plCreateFcurveDataAAN_Complex: copies a track's keys of either kind (five numbers of 4 bytes each) into new key memory (pl: Capcom's shared library; Fcurve: a ... |
| `plCreateFcurveDataAAN_LinearShort` | plCreateFcurveDataAAN_LinearShort: copies a track's straight-line keys, kept as short whole numbers (2 bytes each), into new key memory (pl: Capcom's shared ... |
| `plCreateFcurveDataAAN_HermiteShort` | plCreateFcurveDataAAN_HermiteShort: copies a track's smooth-curve keys, kept as short whole numbers (2 bytes each), into new key memory (pl: Capcom's shared ... |
| `plCreateFcurveDataAAN_ComplexShort` | plCreateFcurveDataAAN_ComplexShort: copies a track's keys of either kind, six short whole numbers (2 bytes each) a key, into new key memory (pl: Capcom's ... |
| `plAANGetMotionEndTime` | plAANGetMotionEndTime: the latest end time among a motion's tracks (pl: Capcom's shared library; AAN: motion file) |
| `plAANGetMotionStartTime` | plAANGetMotionStartTime: the earliest start time among a motion's tracks (pl: Capcom's shared library; AAN: motion file) |
| `plAANGetModelNum` | plAANGetModelNum: how many models a motion file moves (pl: Capcom's shared library; Num: count; AAN: motion file) |
| `plAHIGetModelNum` | plAHIGetModelNum: how many models (bones) a skeleton file holds, not counting its end marker: when the top bit of the file's flags is set (0x80000000), its ... |
| `plAHIGetTreeNum` | plAHIGetTreeNum: how many bone trees a skeleton file holds (pl: Capcom's shared library; Num: count; AHI: skeleton file) |
| `plAHIGetTreeRootModel` | plAHIGetTreeRootModel: the bone at the root of bone tree n, or -1 when there is none (pl: Capcom's shared library; AHI: skeleton file) |
| `plAHIGetTreeModelNum` | plAHIGetTreeModelNum: how many bones bone tree n has (pl: Capcom's shared library; Num: count; AHI: skeleton file) |
| `plAHIGetTreeModelNum2` | plAHIGetTreeModelNum2: how many bones hang below one bone, itself included (pl: Capcom's shared library; Num: count; AHI: skeleton file) |
| `GetTreeModelNum` | GetTreeModelNum: counts one for this bone, then goes on through its child and its sibling (the next bone at the same level), adding to the count |
| `GetFileHeadAHI` | GetFileHeadAHI: the start of a skeleton file, which is its header (AHI: skeleton file) |
| `GetDataHeadAHI` | GetDataHeadAHI: finds the first chunk of the type in a skeleton file, or nothing (NULL, an empty address) when there is none (AHI: skeleton file) |
| `GetModelDataHeadAHI` | GetModelDataHeadAHI: finds bone chunk n of a skeleton file, counting only the chunks whose type is not 0 (AHI: skeleton file) |
| `GetModelDataAHI` | GetModelDataAHI: the data of bone chunk n, or nothing (NULL) when there is no such chunk (AHI: skeleton file) |
| `plGetInitMotionSetSizeFromAHI` | plGetInitMotionSetSizeFromAHI: the bytes one bone tree's starting pose needs: 0x40 a bone and a 16-byte header (pl: Capcom's shared library; AHI: skeleton file) |
| `plCreateInitMotionSetFromAHI` | plCreateInitMotionSetFromAHI: builds bone tree root's starting pose (its skeleton) in out from a skeleton file: each bone's number, its child and sibling ... |
| `plAMOGetModelAttribute` | plAMOGetModelAttribute: copies model n's draw settings (18 numbers of 4 bytes, 0x48 bytes in all) out of a model file (pl: Capcom's shared library; AMO: model ... |
| `plAMOGetModelNum` | plAMOGetModelNum: how many models (parts, each a shape made of triangles) a model file holds (pl: Capcom's shared library; Num: count; AMO: model file) |
| `plAMOGetMaterialNum` | plAMOGetMaterialNum: how many materials (a surface's look: colour, texture, shine) a model file holds (pl: Capcom's shared library; Num: count; AMO: model file) |
| `plAMOGetMaterialData` | plAMOGetMaterialData: the data of material n of a model file, or nothing (NULL) when there is none (pl: Capcom's shared library; AMO: model file) |
| `plAMOGetTextureData` | plAMOGetTextureData: the picture data of texture n in a model file, or nothing (NULL) when it is missing (pl: Capcom's shared library; AMO: model file) |
| `plAMOGetMaterialListNum` | plAMOGetMaterialListNum: how many entries mesh n's material list has (chunk 0x50000); 0 when it has none (pl: Capcom's shared library; Num: count; AMO: model ... |
| `GetFileHeadAMO` | GetFileHeadAMO: the header of a model file (the file itself) (AMO: model file) |
| `SearchDirectoryAMO` | SearchDirectoryAMO: answers 0 when the chunk has a child chunk of the type, else -1 (AMO: model file) |
| `GetSubDataAMO` | GetSubDataAMO: finds the chunk's n-th child of the type (of any type for type -1), or NULL when there is none (AMO: model file) |
| `GetIndexListNumAMOModelMesh` | GetIndexListNumAMOModelMesh: how many strips a mesh has (a strip is a run of triangles that share edges); -1 when none (Num: count; AMO: model file) |
| `GetIndexListDescAMOModelMesh` | GetIndexListDescAMOModelMesh: strip n's type (AMO: model file) |
| `GetPrimitiveNumAMOModelMesh` | GetPrimitiveNumAMOModelMesh: how many shapes (primitives) strip n holds (Num: count; AMO: model file) |
| `GetAllPrimitiveNumAMOModelMesh` | GetAllPrimitiveNumAMOModelMesh: how many shapes (primitives) all of a mesh's strips hold (Num: count; AMO: model file) |
| `GetVertexNumAMOModelMesh` | GetVertexNumAMOModelMesh: how many corner points (vertices) a mesh has; -1 when none (Num: count; AMO: model file) |
| `GetMaterialIndexAMOModelMesh` | GetMaterialIndexAMOModelMesh: strip n's k-th material number (AMO: model file) |
| `GetPrimVertexNumAMOModelMesh` | GetPrimVertexNumAMOModelMesh: how many corner points strip n's k-th shape has (Num: count; AMO: model file) |
| `GetPrimCullTypeAMOModelMesh` | GetPrimCullTypeAMOModelMesh: strip n's k-th shape's cull mark: the top bit (0x80000000) of the shape's first number, which also holds its length in the lower ... |
| `GetPrimVertexIndexAMOModelMesh` | GetPrimVertexIndexAMOModelMesh: strip n's k-th shape's j-th corner point number (AMO: model file) |
| `GetVertexAMOModelMesh` | GetVertexAMOModelMesh: corner point n's place (three numbers) (AMO: model file) |
| `GetNormalAMOModelMesh` | GetNormalAMOModelMesh: corner point n's normal: the way the surface faces there, for lighting (AMO: model file) |
| `GetStAMOModelMesh` | GetStAMOModelMesh: corner point n's texture place (S and T, also called U and V: where on the picture it sits) (AMO: model file) |
| `GetVertexColorAMOModelMesh` | GetVertexColorAMOModelMesh: corner point n's colour (AMO: model file) |
| `GetWeightNumAMOModelMesh` | GetWeightNumAMOModelMesh: how many bones pull on corner point n (its weights) (Num: count; AMO: model file) |
| `GetWeightAMOModelMesh` | GetWeightAMOModelMesh: corner point n's k-th weight: a bone and how much it pulls (AMO: model file) |
| `plAMOCreateClayFromImage` | plAMOCreateClayFromImage: converts mesh n of a model file into the form the drawing code uses ("clay"); only meshes of type 4 are converted, types 3, 6, 7 and ... |
| `ConvertModelMeshAMO` | ConvertModelMeshAMO: converts a mesh, as a model whose corners follow bones (weights) or a plain one (AMO: model file) |
| `CheckMaterialChangeAMO` | CheckMaterialChangeAMO: answers 1 when the mesh's strips use more than one material (not all the same as strip 0's first), else 0 (AMO: model file) |
| `ConvertModelMeshAMO_WeightModel` | ConvertModelMeshAMO_WeightModel: converts a mesh whose corners follow bones, for a character that bends (AMO: model file) |
| `ConvertModelMeshAMO_NormalModel` | ConvertModelMeshAMO_NormalModel: converts a mesh whose corners do not follow bones, for a thing that does not bend (AMO: model file) |

### [enemyload.c](enemyload.c)

| Function | What it does |
|---|---|
| `init_model_caches` | Clears the texture, model and motion slots and gives each slot its memory in the game's work area (the block whose place is kept in w->unk14): 16 model slots ... |
| `texset_find_free_slot` | Gives the first unused texture set slot of the 16, or nothing (NULL) when all are in use |
| `texset_decref_and_free` | Drops one user of a texture set; when none is left it frees the set's textures |
| `texset_find_by_key` | Finds the loaded texture set with the given group and id; nothing (NULL) when there is none |
| `texset_alloc_or_incref` | Gives the slot of texture set id, adding a user (and holder mode) when it is loaded, else loading it into a free slot |
| `texset_deref_with_flags` | Lets go of a texture set for holder mode |
| `texset_bulk_clear_by_flags` | Lets go of every texture set of group (-1: all) for holder mode: a set nobody else holds is freed; else it drops one user (keeping at least one) |
| `texset_free_contained_handles` | Frees the textures of a texture set (up to six, ended by -1) |
| `load_model_textures` | Loads a model's textures |
| `modelcache_deref_with_flags` | Lets go of a model slot for holder mode |
| `modelcache_find_free_slot` | Gives the first unused model slot of the 16, or nothing (NULL) when all are in use |
| `modelcache_decref_and_free` | Drops one user of a model slot; when none is left it frees the model's parts and motions |
| `modelcache_find_by_key` | Finds the loaded model with the given group and id; nothing (NULL) when there is none |
| `copy_model_state_buffer` | Gives an object's model a copy of a slot's model: the parts, counts and motion |
| `modelcache_bulk_clear_by_flags` | Lets go of every model slot of group (-1: all) for holder mode: a model nobody else holds is freed; else it drops one user (keeping at least one) |
| `load_enemy_model_and_textures` | Loads model id with texture set texId, or takes the slots that have them, for owner (NULL: only keep them loaded) |
| `acquire_model_and_textures` | Loads a model and its textures as load_enemy_model_and_textures; with no owner the scenario holds them |
| `load_cached_model_files` | Loads a model's files into slot m |
| `models_share_part_group` | Says whether two models share a part group (one of their parts has the same nonzero group number): 1 yes, 0 no |
| `scenario_model_shares_part_group` | Says whether any model the scenario holds shares a part group with m: 1 yes, 0 no |
| `scenario_model_shares_part_group_twin` | The same test as scenario_model_shares_part_group (a second copy in the original), for its own caller |
| `free_enemy_motion_slot` | Frees the motion slot of enemy type and kind: its motions are let go and the slot is unused |
| `release_all_enemy_motion_slots` | Frees every motion slot in use (there are four) |
| `find_empty_enemy_motion_slot` | Gives the first unused motion slot, or nothing (NULL) when all four are in use |
| `find_enemy_motion_slot` | Finds the loaded motion slot of enemy type and kind; nothing (NULL) when there is none |
| `find_enemy_motion_slot_by_type` | Finds a loaded motion slot of enemy type, whatever its kind; nothing (NULL) when there is none |
| `copy_enemy_motion_slot` | Copies a loaded motion slot of enemy type into dst and notes a in the slot (unkA): a is the motion bank the type is given (assign_enemy_motion_banks passes it) |
| `load_enemy_motion_variant` | Loads enemy type's motion file kind into a free motion slot, unless it is loaded already |
| `enemy_motion_is_cached` | Says whether a motion is in any loaded motion slot (each slot holds up to 1,600 motions): 1 yes, 0 no |
| `collect_enemy_cache_ids` | Lists what the scenario holds for enemies: the model ids, the texture set ids and the motion slots' type and kind |
| `collect_npc_cache_ids` | Lists the model and texture set ids loaded for NPCs (group 2) |
| `reconcile_enemy_asset_caches` | Loads what the room's enemy groups need and lets go of what they no longer do |
| `release_unused_npc_models` | Lets go of the NPC models and texture sets that the next room's characters do not need |
| `load_room_npc_models` | Loads the models of the room's four characters (asset keys from 0x1400), held by the scenario |
| `load_thing_slot_model` | Loads a model into one of the object slots: enemy type n (kind 0) or NPC type n (kind 1, its _N variant), variant sub |
| `decode_enemy_extra_motions` | Reads an enemy's extra motion file (500 motions) into out and marks it loaded (2) |
| `assign_enemy_motion_banks` | Gives enemy type a motion bank (one of six), unless it has one: its motions (copied from a loaded motion slot, or read from its file) and its extra motions |
| `owner_with_model` | Builds the owner number record_pool_reserve files a model's parts under: the owner kind in the low two bytes and the model number above them |
| `load_slot_character_model` | Loads a character's model into NPC slot slot |

### [keyframe.c](keyframe.c)

| Function | What it does |
|---|---|
| `flFCVGetValue2` | Gives a channel's value at a frame, by the channel's kind (0x21 to 0x23 decimal-number keys, 0x11 to 0x13 short whole-number keys; 1 linear, 2 curved, 3 each ... |
| `flFCVGetValueLinear` | A float channel's value at a frame, along straight lines between its keys {value, frame}; on or outside the keys, the nearest key's value |
| `flFCVGetValueHermite` | A float channel's value at a frame, along curves between its keys {value, frame, in, out}: from the first key's out tangent to the next key's in tangent |
| `flFCVGetValueComplex` | A float channel's value at a frame, each key choosing straight (0x10000) or curved (0x20000) to the next; any other type gives 0 |
| `flFCVGetValueLinearShort` | As flFCVGetValueLinear, with 16-bit keys |
| `flFCVGetValueHermiteShort` | As flFCVGetValueHermite, with 16-bit keys |
| `flFCVGetValueComplexShort` | As flFCVGetValueComplex, with 16-bit keys |
| `flFCVSeekFcurveKeyLinear` | Finds the keys around a frame in a decimal-number straight-line channel: a the key at or before it, b the next one (nothing, NULL, when the frame is on a key, ... |
| `flFCVSeekFcurveKeyHermite` | As flFCVSeekFcurveKeyLinear, for a float curved channel |
| `flFCVSeekFcurveKeyComplex` | As flFCVSeekFcurveKeyLinear, for a float channel of mixed keys |
| `flFCVSeekFcurveKeyLinearShort` | As flFCVSeekFcurveKeyLinear, for 16-bit keys |
| `flFCVSeekFcurveKeyHermiteShort` | As flFCVSeekFcurveKeyLinear, for a 16-bit curved channel |
| `flFCVSeekFcurveKeyComplexShort` | As flFCVSeekFcurveKeyLinear, for a 16-bit channel of mixed keys |

### [mesh_packets.c](mesh_packets.c)

| Function | What it does |
|---|---|
| `U32Val` | Hands back the number it is given |
| `flCreateClayHandle` | Makes a clay from a mesh and returns its number (from 1), or 0 when its packets could not be built |
| `flPS2CreateClay` | Sets a clay up from its mesh: picks its VU1 program, works out and takes its memory, builds its packets and collects its textures |
| `flPS2GetMLCLAY` | Rebuilds a mesh's description from the clay's kept copy: its 36-byte header, with the strips (0x30 bytes in) and the points (after the strips, on a 16-byte ... |
| `flPS2GetClaySize` | Works out how much packet memory a clay needs, and takes it |
| `flPS2ConvClayData` | Builds a clay's packets from its mesh: for each material, a chain of batches that DMA sends to VU1 |
| `flPS2HalfColorSub` | Turns one colour byte (0 to 255) into the number the VU1 programs want |
| `Model_BuildPartPackets` | Writes the material blocks of a clay's n materials (mat lists them) one after another from dst, each gModelPktSteps[prog] bytes, and closes the list with an ... |
| `flPS2SetMaterialData` | Writes one material's block: a DMA call (a mark that sends the material's chain of batches, chain, and comes back), after the material's texture settings and ... |
| `flPS2RetouchMaterialTexData` | Writes the texture settings of count textures into the material blocks at pkt, one texture to a block, after the textures have moved in graphics memory |
| `flPS2SetMaterialData_sub` | flPS2SetMaterialData_sub: fills in the picture settings of one surface of a 3D model |
| `flPS2SetMaterialData_sub_mult` | flPS2SetMaterialData_sub_mult: the same as flPS2SetMaterialData_sub, above, for a surface with two pictures |
| `Model_CollectTextures` | Collects a clay's textures into its two lists: the list by material (material_tex_list) gets each material's texture (0: none), the list of textures to load ... |
| `flPS2ClayRetouchMaterialTag` | Repairs the packet links of every clay after the engine has moved their memory |
| `flPS2ClayRetouchMaterialTag_sub` | Repairs one clay's packet links after its memory moved: each material block's call and each link inside its chain (a NEXT tag, the DMA mark that says where the ... |
| `flExecuteClay` | Draws clay n (from 1) this frame: queues its packets for DMA, with its textures loaded first and its VU1 program sent first when it is not the one loaded |
| `flReleaseClayHandle` | Frees a clay and its memory, after the packets being sent are finished |
| `set_clay_texture` | Gives one of a clay's materials another texture |

### [model_file.c](model_file.c)

| Function | What it does |
|---|---|
| `ModelFile_GetPartList` | Copies the matrix list of part partIdx of modelFile (a mesh part, one with a shape to draw) into out: the count first, then each entry as a 16-bit number |
| `ModelFile_GetPart` | Finds part partIdx of modelFile |
| `ModelFile_GetMat` | Finds material matIdx of modelFile |
| `ModelFile_GetTex` | Finds texture texIdx of modelFile |
| `ModelFile_GetPartMats` | Copies the numbers of the materials part partIdx uses into outMatIds |

### [motion.c](motion.c)

| Function | What it does |
|---|---|
| `plFCVSetBaseAddress` | Sets where the loaded curve data starts (gFcvBaseAddress); each curve keeps its keys as an offset from it |
| `plFCVFcurveInterpolateHermite` | Answers the value at time t on the smooth curve from key (t0, p0), leaving with slope m0, to key (t1, p1), arriving with slope m1 (Hermite smoothing: the curve ... |
| `plGetFcurveStartTime` | Answers the time of curve t's first key, read where its kind keeps it; 0 for a curve with one value |
| `plGetFcurveTime` | Answers curve t's end time, the time of its last key (plGetFcurveEndTime) |
| `plGetFcurveEndTime` | Answers the time of curve t's last key: n keys on from the start, by the kind's key size (4 to 20 bytes); 0 for a curve with one value |

### [motionload.c](motionload.c)

| Function | What it does |
|---|---|
| `decode_motion_groups_20` | Reads a motion file's groups (up to 20) into a motion set (a store of a character's or enemy's motions, the animations it plays), starting at the place the ... |
| `decode_motion_file_20_groups` | Reads a motion file with 20 groups into a motion set: the file starts with the motion count and the row length (per), then the groups from byte 8 |
| `decode_player_motion_file` | Reads the player motion file into the two player motion sets: the player's own groups (from byte 8, into D_004B9AF0) and the groups every character shares ... |
| `load_common_player_motion_once` | Loads the player motions every character shares, the first time they are needed (File 2's file is named by the scenario) |
| `load_character_motion_banks` | Loads one player motion file (its file name holds the number id) and reads it into the player motion sets |
| `load_scenario_motion_table` | Loads the scenario's motion file into the shared motion store (gMotionStores) |
| `convert_raw_curve_set` | Turns one motion from the file into the form the game plays, ready in memory (Capcom's library function plCreateMotionSetFromAAN does it) |
| `load_enemy_type_sounds` | Loads the sounds of the room's enemy kinds (types), step by step until done, then installs them as one sound bank (bank slot 12) |
| `create_init_motion_set` | Reads the skeleton of one root (one tree of bones; a model can have several) of a model's skeleton file |
| `load_model_skeleton` | Loads a model's skeleton from its skeleton file (kept under a handle of its own) and gives each bone a block of 400 bytes (0x190, the size of one bone's ... |
| `load_model_skeleton_second_set` | Gives each bone of a model's second set of bone blocks (a second copy of its pose, unk4) a block too, and links them, when the model has one |
| `load_model_motion_by_id` | Sets up a model's bones by its model number (id, the number its file is listed under; the ranges are written in hex): body parts 0x2000-0x20FF (kind 0) and ... |
| `load_object_model_skeletons` | Reads the room objects' bones (one skeleton root, a tree of bones, each): the world and rest pose matrices (where each bone sits and faces, now and at rest) of ... |
| `load_body_part_bone_ids` | Reads, for each body part of a character (one skeleton root, a tree of bones, each), its root bone's id and the list of bone ids (unk174, each bone's own ... |
| `load_door_skeleton_matrices` | Reads the room's door models (model numbers 0x1800 to 0x1FFF), one skeleton root (tree of bones) a door |
| `load_effects_bone_matrices` | Reads an effects model (model numbers 0x2100 to 0x23FF): the world matrices (where each bone sits and faces) of the bones with an id in its first tree of bones ... |
| `decode_motion_groups_8` | Reads a motion file's groups (up to 8) into a motion set |
| `decode_motion_file_8_groups` | Reads a motion file with 8 groups into a motion set: the file starts with the motion count and the row length (per), then the groups from byte 8 |
| `load_demo_motions` | Loads the three motion files of an event scene's characters into three motion sets (D_0048D990, D_0048CD00 and the player's own set, D_004B9AF0); a file that ... |
| `Enemy_TexLoadHook` | Does nothing (a place left for loading enemy pictures) |
| `Npc_ModelLoadHook` | Does nothing (a place left for loading other characters' models) |
| `load_demo_bg_motion` | Loads the motion file of an event scene's background (its moving scenery) into the background motion set (D_48C070), when the file is there |
| `load_model_picture_sets` | Reads a model's picture sets from data (a count, then from byte 16 one 8-byte record a set: id, part, number of materials, where its colours are) and makes a ... |

### [skel.c](skel.c)

| Function | What it does |
|---|---|
| `Players_PoseSkeletons` | For each of the eight player places in use: puts the skeleton at the player's position and size, poses it from its motion, and puts the items in both hands |
| `Npcs_PoseSkeletons` | The same for each NPC (computer-controlled character) in play, without the feet step, with one item in the main hand (bone 19, 0x13) |
| `Enemies_PoseSkeletons` | The same for each enemy that is shown, with what some kinds need first: a floor-height fix (Model_AdjustRootY) for zombies (kind 1, unless its variant's ... |
| `Character_PoseSkeleton` | Poses one character's skeleton at its size, with the height fix (Model_AdjustRootY), straight from its motion, when it is in use |
| `Character_TurnSphereCentre` | Turns the character's collision sphere's offset (unk1AC, the centre of the ball used to test what it touches, measured from the character) by the way it faces ... |
| `Actor_PoseSkeleton` | Poses the skeleton of o from its world matrix (its place and turn) and its motion |

### [skeleton.c](skeleton.c)

| Function | What it does |
|---|---|
| `flCreateInitMotionSetHandle` | Copies a model's skeleton (the model file's header gives where it starts; chunk.c reads that header) into memory of its own and returns its handle (the number ... |
| `flCreateMotionSetHandle` | Copies a motion's data block into memory of its own, 4 bytes at a time, and returns its handle |
| `flReleaseInitMotionSetHandle` | Frees the memory of a skeleton handle |
| `flReleaseMotionSetHandle` | Frees the memory of a motion handle |
| `flSetSkinTrans` | Works out each bone's skinning matrix (how far the skin near that bone moves with it) for the tree from b and puts them in the scratchpad (a small, fast memory ... |
| `flSetSkinTransMatrixList` | Works out each bone's skinning matrix (its bind pose's inverse times its world matrix: what bends the model's skin to the pose) into out, by bone number (16 ... |
| `flSetMatrixList` | Copies the matrices one part of a model uses (list: how many, then their bone numbers) from mats into the scratchpad, one after the other, ready for drawing ... |
| `get_skeleton_bone_count` | Gives how many bones a skeleton handle has (0 for no skeleton) |
| `flCalcTransSI` | Works out the world matrices of the tree from b under parent, starting at scale 1 |
| `flCalcTransSISub` | Works out one bone's world matrix (where the bone sits and faces in the room) and then its children's and siblings'. The order: the bone's own scale, its turn, ... |
| `build_bone_run_maya` | Sets up a run of bones from a Maya skeleton (flGetHierarchy3 with mode 1) |
| `flGetHierarchy3` | Sets up a run of bones (one after the other in memory) from a skeleton handle: cleared, read from the skeleton, linked into a tree, and put in the bind pose ... |
| `flGetHierarchy3_sub` | Links bone b to its parent, and through it its children and siblings, in a run of bones |
| `build_bone_list_maya` | Sets up a Maya skeleton's bones held as a list of bone places (each entry says where in memory one bone is), with build_bone_list in mode 1 |
| `build_bone_list` | As flGetHierarchy3, for bones held as a list of bone places (each entry says where in memory one bone is): cleared, read from the skeleton, linked from bone 0, ... |
| `link_bone_list` | Links bone b to its parent, and through it its children and siblings, for bones held as a list of bone places (each entry says where in memory one bone is) |
| `flInitPostureHierarchySI` | Puts the tree from b in its bind pose the SI way, starting at scale 1 |
| `flInitPostureHierarchySISub` | Puts one bone in its bind pose and notes that pose undone (pose), then its children and siblings |
| `flInitPostureHierarchyMAYA` | Puts the tree from b in its bind pose the Maya way, starting at scale 1 |
| `flInitPostureHierarchyMAYASub` | As flInitPostureHierarchySISub, but the bone's own matrix holds only its turn and place; its scale goes into the matrix passed to the children instead |
| `flGetMatrixWithoutScale` | Builds a matrix from a bone's turn (its values 4 to 6) and place (values 7 to 9), without its scale |
| `flGetMatrixSI` | Builds a bone's matrix the SI way: its scale times the parents' scale, its turn, then the parents' scale undone with its place (the bone's values 7 to 9) |
| `flGetMatrixMAYA` | As flGetMatrixSI, but the bone's own scale is not multiplied by the parents'. Out: always 1 |
| `flGetHierarchyData2` | Reads bone i of a skeleton file into b: its numbers, its links (first child, next sibling) and its scale, turn and place, as both its bind pose and its pose now |
| `flGetFcurveValue` | Works out a bone's pose values at one frame of its motion track (an f-curve: a value that changes over time, kept as key points) |

### [thingdef.c](thingdef.c)

| Function | What it does |
|---|---|
| `test_thing_def_flag_nonzero` | Answers 1 when byte 6 of the thing's definition is set, else 0 |
| `read_thing_variant_signed` | Answers the variant byte of the thing's definition (which look or kind of that enemy it is) |
| `init_room_sound_records_and_cue` | Sets up the room's sounds (up to four, from the room's data) and its reverb, as the room finishes loading (Room_FinishLoading); you then hear the room's hum, ... |
| `service_active_room_sounds` | Each frame while the game plays (Game_UpdateFrame): runs the function of each of the room's sounds that is going |
| `clear_one_room_sound_work_record` | Clears one room sound's record (60 bytes) |
| `RoomSounds_EndAndClear` | As the player leaves a room (a room change or a message scene, GamePhase_ChangeRoom and GamePhase_PlayMessage): each of the room's sounds that is going and ... |
| `copy_sound_source_position` | Copies where an object is into pos, for a sound that follows it: the position of a player (type 0), NPC (1), enemy (2), type 3 or type 9 (the thing of an ... |

### [vu1_headers.c](vu1_headers.c)

| Function | What it does |
|---|---|
| `Vu1_SelectProgram` | Picks the VU1 program a model part is drawn with, by its drawing settings (gRenderFlags2 when the part was built) and its mesh's kind: rigid, bending (skinned) ... |
| `flPS2matMul` | Multiplies two 4x4 matrices (grids of 16 numbers that place and turn a thing): out = a times b (fl: Capcom's drawing library) |
| `flPS2matMul2` | Multiplies three 4x4 matrices in one go: ab = a times b, then dst = ab times c |
| `flPS2matMulNormalize33` | Multiplies two matrices (m = a times b) and gives n, m's turn part with each row made one unit long, for turning the surfaces' facing directions (fl: Capcom's ... |
| `PS2SHADER_ADD_LIGHTVECD3` | Gets the three direction lights ready for a part: turns each light's direction back by the way the model is turned, so the direction is seen from the model's ... |
| `PS2SHADER_ADD_LIGHTVECP1` | Gets one point light (a light that shines out from one spot, like a bulb) ready for a part: works out where the light's spot v is as seen from the model (by ... |
| `PS2SHADER_ADD_LIGHTVECD1P2` | Gets three lights ready for a part, as seen from the model (m: the model's place and turn), written side by side: the first is a direction light (turned back ... |
| `PS2SHADER_ADD_LIGHTVECD1P2_2` | As PS2SHADER_ADD_LIGHTVECD1P2, for bending parts: the two point lights' spots are moved through the whole of m (its place, turn and size) rather than just ... |
| `PS2SHADER_ADD_LIGHTCOL3` | Writes the three lights' colours for VU1: first the room's even light everywhere (ambient), then the ambient light plus each light, times s |
| `PS2SHADER_ADD_LIGHTCOL3_2` | Writes the three lights' colours for VU1: first the room's even light everywhere (ambient), then each light times s, not added to the ambient light |
| `PS2SHADER_ADD_LIGHTCOL1` | Writes light 0's colours for a part with one point light: its diffuse colour (the colour it shines on what faces it) into a, and its ambient colour (its even ... |
| `PS2SHADER_ADD_UVSCROLL` | Copies rows 0, 1 and 3 of the texture slide matrix (UV scroll: sliding a texture across its surface, as for running water) for VU1 |
| `PS2SHADER_FLMATRIX_COPY` | Copies the bone matrices a bending part uses from the scratchpad (the processor's small fast memory; they start at 0x70003700) to out |
| `Vu1Pkt_Plain` | Vu1Pkt_Plain: writes the header for the simplest programs, with no lights, fog, fade or slide: the room's base light (ambient, scaled, which every header ... |
| `Vu1Pkt_Dir3Scroll` | Vu1Pkt_Dir3Scroll: writes the header for three direction lights and a sliding texture: base light, matrices, the lights' directions and colour, and the slide ... |
| `Vu1Pkt_Scroll` | Vu1Pkt_Scroll: writes the header for an unlit part with a sliding texture: the matrices and the texture slide (VU1 drawing packet) |
| `Vu1Pkt_Dir3ScrollFog` | Vu1Pkt_Dir3ScrollFog: as Vu1Pkt_Dir3Scroll, with fog (VU1 drawing packet) |
| `Vu1Pkt_Fade` | Vu1Pkt_Fade: writes the header for a part with a fade colour: the colour and the matrices (VU1 drawing packet) |
| `Vu1Pkt_FadeScroll` | Vu1Pkt_FadeScroll: writes the fade colour, the matrices and the texture slide (VU1 drawing packet) |
| `Vu1Pkt_FadeScrollFog` | Vu1Pkt_FadeScrollFog: writes the fade colour, the matrices, the texture slide and the fog (VU1 drawing packet) |
| `Vu1Pkt_FadeScrollFogView` | Vu1Pkt_FadeScrollFogView: writes the fade colour, the matrices, the texture slide, the fog and the viewport (the part of the screen drawn to) (VU1 drawing ... |
| `Vu1Pkt_FadeView` | Vu1Pkt_FadeView: writes the fade colour, the matrices and the viewport (the part of the screen drawn to) (VU1 drawing packet) |
| `Vu1Pkt_LitFog` | Vu1Pkt_LitFog: writes the header for one direction light and two point lights: the fog, the matrices, and the lights' places and colours (VU1 drawing packet) |
| `Vu1Pkt_LitFogBones` | Vu1Pkt_LitFogBones: as Vu1Pkt_LitFog for a part that bends: up to 32 bone matrices, each with its facing matrix (the bone's turn alone, for turning the ... |
| `Vu1Pkt_LitFogView` | Vu1Pkt_LitFogView: as Vu1Pkt_LitFog, with the viewport matrix (VU1 drawing packet) |
| `Vu1Pkt_LitFogViewBones` | Vu1Pkt_LitFogViewBones: as Vu1Pkt_LitFogBones, with the viewport matrix (VU1 drawing packet) |
| `Vu1Pkt_LitFadeFog` | Vu1Pkt_LitFadeFog: as Vu1Pkt_LitFog, with the fade colour (VU1 drawing packet) |
| `Vu1Pkt_LitFadeFogBones` | Vu1Pkt_LitFadeFogBones: as Vu1Pkt_LitFogBones, with the fade colour (VU1 drawing packet) |
| `Vu1Pkt_LitFadeFogScroll` | Vu1Pkt_LitFadeFogScroll: as Vu1Pkt_LitFadeFog, with the texture slide (VU1 drawing packet) |
| `Vu1Pkt_LitFadeFogScrollBones` | Vu1Pkt_LitFadeFogScrollBones: the header of the bending lit programs with fade, fog and a sliding texture: the fade colour, the fog, the matrices, the texture ... |
| `Vu1Pkt_PointFadeFogScrollView` | Vu1Pkt_PointFadeFogScrollView: the header for a part lit by one point light, with fade, fog, a sliding texture and the viewport (the part of the screen drawn ... |
| `Vu1Pkt_PointFadeScrollView` | Vu1Pkt_PointFadeScrollView: as Vu1Pkt_PointFadeFogScrollView, without fog (VU1 drawing packet) |
| `Vu1Pkt_Dir3ScrollFogBones` | Vu1Pkt_Dir3ScrollFogBones: the header for a part that bends, lit by three direction lights: the bones' matrices, the lights' directions and colour, fog and the ... |
| `Vu1Pkt_LitFogScrollBones` | Vu1Pkt_LitFogScrollBones: as Vu1Pkt_LitFogBones, with the texture slide (VU1 drawing packet) |
| `Vu1Pkt_FadeScrollView` | Vu1Pkt_FadeScrollView: the header for an unlit part with fade, a sliding texture and the viewport: the fade colour, the matrices, the texture slide and the ... |

Made by `tools/signs.py`.
