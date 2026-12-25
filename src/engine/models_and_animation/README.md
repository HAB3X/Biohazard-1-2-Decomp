# Models and animation

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **models and animation**

**This folder:** 3D models and how they move.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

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
| `flFindGroupRoot` | Answers the first bone of layer id in n's tree (looking down to the children first), or NULL when the layer has no bones |
| `flGetMotionSetTime` | Answers motion's length, in frames (30 a second) |
| `flGetMotionSetLoopInfo` | Answers 1, with motion's loop value (unkC, frames) in out, when the motion has one (flag 0x8000); else 0, with 0 in out |
| `flPlayMotionExSI` | Poses the bones of layer id of root's tree at frame |
| `pose_layer_bones_at_frame` | Poses the bones of layer id from b on (its later siblings and, for bones in the layer, their children) at frame: each starts from its bind pose, takes its ... |
| `sample_whole_node_tree_tail_adapter` | Poses every bone of b's tree at frame (pose_all_bones_at_frame) |
| `Anim_PoseLayer` | Poses layer id of root's tree at frame (flPlayMotionExSI); the player's actions use it |
| `compute_node_matrix_at_time` | Builds a bone's matrix m at time (frames): v gets its nine channels (bind's, with the ones track animates read from their keys), then m is the scale, the three ... |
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
| `get_char_data_base` | Keeps the data blocks' address (gOptions.charData) in D_0023BCD0 and answers it |
| `Character_LoadDataBlock` | Loads character o's data block from its file into its place in the row and points o's model at it |
| `Char_DataLoadHook` | Does nothing (empty in the original) |
| `attach_char_data_block` | Points o's model at data block i: it keeps two addresses, the block's start and 0x74 (116) bytes into it |
| `Camera_GetScrollUV` | Works out two numbers from where point v sits against the camera: sideways (outA), the camera's turn plus the point's as seen from the camera, as shares of a ... |

### [charload.c](charload.c)

| Function | What it does |
|---|---|
| `set_model_load_render_state` | Sets the drawing settings that models are loaded under |
| `select_actor_texture_list` | Picks which textures a character uses, by kind and costume |
| `reserve_held_item_model_slot` | Makes room for the model of what a character holds (only for kinds that have one) |
| `load_character_model` | Loads a character's model, by kind and costume, from loose files; the high detail model also gets room for the held item's model |
| `load_model_by_file_name` | Loads a model by its file name (build_texture_file_name; id -1: the current texture id base): the .AMO file sets the model up (1), the .AHI file its motion (2) |
| `build_model_from_raw_sections` | Sets a model up from its data (and its motion, when there is one) |
| `load_character_motion_set_if_empty` | Loads kind's motion set file into its place unless it is already filled |
| `load_scenario_effects` | Loads the scenario's effects model (ef%02d) and data file (efdata%02d.bin) into the effects slot (key 0x2000) |
| `load_slot_small_model` | Sets up the render states and loads the small model for a slot into the model at t + 0x70 |
| `load_room_object_textures` | Loads the room's object textures (asset key 0x2A00) when the game reads loose files, not archives |
| `load_room_object_model` | The room's object model (objS%02d, textures 0x2A00) |
| `load_room_texture_list` | Loads the room's texture list from loose files into buffer a or b; load_room_objects loads the rest |
| `load_room_objects` | Loads the models and textures of a room's objects, or the saved ones when the session flag is set |
| `load_room_effects` | Reads the room's effects file (e%03d%02d%02d.bin) into a RoomEffects block; prints "ROOM EFFECT OVER!!" when it is too big |
| `load_held_item_model` | Load the model of what a character holds into that character's slot |
| `load_room_collision_files` | Loads a room's two collision files, the walls and then the floor, from loose files or the archive into the buffer at D_003065FC[0], and sets each up; returns 1 ... |
| `room_collision_load_adapter` | Loads a room's paired data files (collision data) |
| `load_held_item_model_file` | Loads the model of a held item, model, from its file, with the textures already loaded for it (texture sets 1 for keys 0x1200 to 0x13FF, 2 for 0x1400 to 0x17FF) |
| `load_file_list_screen_model` | Sets up the screen that lists the files: its model and picture in the work area after the frame's buffers |
| `load_object_model_with_pictures` | Loads model n (by number, or by name when the named files are in use) into its slot, then its picture file |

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
| `plCreateFcurveDataAAN_Linear` | plCreateFcurveDataAAN_Linear: copies a track's 32-bit straight-line keys (a time and a value each) into new key memory (pl: Capcom's shared library; Fcurve: a ... |
| `plCreateFcurveDataAAN_Hermite` | plCreateFcurveDataAAN_Hermite: copies a track's 32-bit smooth-curve keys (four numbers each) into new key memory (pl: Capcom's shared library; Fcurve: a track ... |
| `plCreateFcurveDataAAN_Complex` | plCreateFcurveDataAAN_Complex: copies a track's 32-bit keys of either kind (five words each) into new key memory (pl: Capcom's shared library; Fcurve: a track ... |
| `plCreateFcurveDataAAN_LinearShort` | plCreateFcurveDataAAN_LinearShort: copies a track's 16-bit straight-line keys into new key memory (pl: Capcom's shared library; Fcurve: a track of keys over ... |
| `plCreateFcurveDataAAN_HermiteShort` | plCreateFcurveDataAAN_HermiteShort: copies a track's 16-bit smooth-curve keys into new key memory (pl: Capcom's shared library; Fcurve: a track of keys over ... |
| `plCreateFcurveDataAAN_ComplexShort` | plCreateFcurveDataAAN_ComplexShort: copies a track's 16-bit keys of either kind into new key memory (pl: Capcom's shared library; Fcurve: a track of keys over ... |
| `plAANGetMotionEndTime` | plAANGetMotionEndTime: the latest end time among a motion's tracks (pl: Capcom's shared library; AAN: motion file) |
| `plAANGetMotionStartTime` | plAANGetMotionStartTime: the earliest start time among a motion's tracks (pl: Capcom's shared library; AAN: motion file) |
| `plAANGetModelNum` | plAANGetModelNum: how many models a motion file moves (pl: Capcom's shared library; Num: count; AAN: motion file) |
| `plAHIGetModelNum` | plAHIGetModelNum: how many models (bones) a skeleton file holds, not counting its end marker (pl: Capcom's shared library; Num: count; AHI: skeleton file) |
| `plAHIGetTreeNum` | plAHIGetTreeNum: how many bone trees a skeleton file holds (pl: Capcom's shared library; Num: count; AHI: skeleton file) |
| `plAHIGetTreeRootModel` | plAHIGetTreeRootModel: the bone at the root of bone tree n, or -1 when there is none (pl: Capcom's shared library; AHI: skeleton file) |
| `plAHIGetTreeModelNum` | plAHIGetTreeModelNum: how many bones bone tree n has (pl: Capcom's shared library; Num: count; AHI: skeleton file) |
| `plAHIGetTreeModelNum2` | plAHIGetTreeModelNum2: how many bones hang below one bone, itself included (pl: Capcom's shared library; Num: count; AHI: skeleton file) |
| `GetTreeModelNum` | GetTreeModelNum: counts one for this bone, then goes on through its child and its sibling (the next bone at the same level), adding to the count |
| `GetFileHeadAHI` | GetFileHeadAHI: the start of a skeleton file, which is its header (AHI: skeleton file) |
| `GetDataHeadAHI` | GetDataHeadAHI: finds the first chunk of the type in a skeleton file, or NULL when there is none (AHI: skeleton file) |
| `GetModelDataHeadAHI` | GetModelDataHeadAHI: finds bone chunk n of a skeleton file, counting only the chunks whose type is not 0 (AHI: skeleton file) |
| `GetModelDataAHI` | GetModelDataAHI: the data of bone chunk n, or NULL (AHI: skeleton file) |
| `plGetInitMotionSetSizeFromAHI` | plGetInitMotionSetSizeFromAHI: the bytes one bone tree's starting pose needs: 0x40 a bone and a 16-byte header (pl: Capcom's shared library; AHI: skeleton file) |
| `plCreateInitMotionSetFromAHI` | plCreateInitMotionSetFromAHI: builds bone tree root's starting pose (its skeleton) in out from a skeleton file: each bone's number, its child and sibling ... |
| `plAMOGetModelAttribute` | plAMOGetModelAttribute: copies model n's draw settings (18 words, 0x48 bytes) out of a model file (pl: Capcom's shared library; AMO: model file) |
| `plAMOGetModelNum` | plAMOGetModelNum: how many models (pl: Capcom's shared library; Num: count; meshes: shapes made of triangles) a model file holds (AMO: model file) |
| `plAMOGetMaterialNum` | plAMOGetMaterialNum: how many materials (a surface's look: colour, texture, shine) a model file holds (pl: Capcom's shared library; Num: count; AMO: model file) |
| `plAMOGetMaterialData` | plAMOGetMaterialData: the data of material n of a model file, or NULL when there is none (pl: Capcom's shared library; AMO: model file) |
| `plAMOGetTextureData` | plAMOGetTextureData: the picture data of texture n in a model file, or NULL when it is missing (pl: Capcom's shared library; AMO: model file) |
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
| `GetPrimCullTypeAMOModelMesh` | GetPrimCullTypeAMOModelMesh: strip n's k-th shape's cull flag, bit 31 (culling: leaving out the back of a shape) (AMO: model file) |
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
| `init_model_caches` | Clears the texture, model and motion slots and gives each slot its memory in the game's work area (w->unk14): 16 model slots with 0x1300 bytes of parts each, ... |
| `texset_find_free_slot` | Gives the first unused texture set slot of the 16, or NULL when all are in use |
| `texset_decref_and_free` | Drops one user of a texture set; when none is left it frees the set's textures |
| `texset_find_by_key` | Finds the loaded texture set with the given group and id; NULL when there is none |
| `texset_alloc_or_incref` | Gives the slot of texture set id, adding a user (and holder mode) when it is loaded, else loading it into a free slot |
| `texset_deref_with_flags` | Lets go of a texture set for holder mode |
| `texset_bulk_clear_by_flags` | Lets go of every texture set of group (-1: all) for holder mode: a set nobody else holds is freed; else it drops one user (keeping at least one) |
| `texset_free_contained_handles` | Frees the textures of a texture set (up to six, ended by -1) |
| `load_model_textures` | Loads a model's textures |
| `modelcache_deref_with_flags` | Lets go of a model slot for holder mode |
| `modelcache_find_free_slot` | Gives the first unused model slot of the 16, or NULL when all are in use |
| `modelcache_decref_and_free` | Drops one user of a model slot; when none is left it frees the model's parts and motions |
| `modelcache_find_by_key` | Finds the loaded model with the given group and id; NULL when there is none |
| `copy_model_state_buffer` | Gives an object's model a copy of a slot's model: the parts, counts and motion |
| `modelcache_bulk_clear_by_flags` | Lets go of every model slot of group (-1: all) for holder mode: a model nobody else holds is freed; else it drops one user (keeping at least one) |
| `load_enemy_model_and_textures` | Loads model id with texture set texId, or takes the slots that have them, for owner (NULL: only keep them loaded) |
| `acquire_model_and_textures` | Loads a model and its textures as load_enemy_model_and_textures; with no owner the scenario holds them |
| `load_cached_model_files` | Loads a model's files into slot m |
| `models_share_part_group` | Says whether two models share a part group (one of their parts has the same nonzero group number): 1 yes, 0 no |
| `scenario_model_shares_part_group` | Says whether any model the scenario holds shares a part group with m: 1 yes, 0 no |
| `scenario_model_shares_part_group_twin` | The same test as scenario_model_shares_part_group (a second copy in the original) |
| `free_enemy_motion_slot` | Frees the motion slot of enemy type and kind: its motions are let go and the slot is unused |
| `release_all_enemy_motion_slots` | Frees every motion slot in use (there are four) |
| `find_empty_enemy_motion_slot` | Gives the first unused motion slot, or NULL when all four are in use |
| `find_enemy_motion_slot` | Finds the loaded motion slot of enemy type and kind; NULL when there is none |
| `find_enemy_motion_slot_by_type` | Finds a loaded motion slot of enemy type, whatever its kind; NULL when there is none |
| `copy_enemy_motion_slot` | Copies a loaded motion slot of enemy type into dst and notes a in the slot |
| `load_enemy_motion_variant` | Loads enemy type's motion file kind into a free motion slot, unless it is loaded already |
| `enemy_motion_is_cached` | Says whether a motion is in any loaded motion slot: 1 yes, 0 no |
| `collect_enemy_cache_ids` | Lists what the scenario holds for enemies: the model ids, the texture set ids and the motion slots' type and kind |
| `collect_npc_cache_ids` | Lists the model and texture set ids loaded for NPCs (group 2) |
| `reconcile_enemy_asset_caches` | Loads what the room's enemy groups need and lets go of what they no longer do |
| `release_unused_npc_models` | Lets go of the NPC models and texture sets that the next room's characters do not need |
| `load_room_npc_models` | Loads the models of the room's four characters (asset keys from 0x1400), held by the scenario |
| `load_thing_slot_model` | Loads a model into one of the object slots: enemy type n (kind 0) or NPC type n (kind 1, its _N variant), variant sub |
| `decode_enemy_extra_motions` | Reads an enemy's extra motion file (500 motions) into out and marks it loaded (2) |
| `assign_enemy_motion_banks` | Gives enemy type a motion bank (one of six), unless it has one: its motions (copied from a loaded motion slot, or read from its file) and its extra motions |
| `owner_with_model` | Packs a record pool owner: the model number above the owner kind |
| `load_slot_character_model` | Loads a character's model into NPC slot slot |

### [keyframe.c](keyframe.c)

| Function | What it does |
|---|---|
| `flFCVGetValue2` | Gives a channel's value at a frame, by the channel's kind (0x21 to 0x23 float keys, 0x11 to 0x13 16-bit keys; 1 linear, 2 curved, 3 each key's own choice) |
| `flFCVGetValueLinear` | A float channel's value at a frame, along straight lines between its keys {value, frame}; on or outside the keys, the nearest key's value |
| `flFCVGetValueHermite` | A float channel's value at a frame, along curves between its keys {value, frame, in, out}: from the first key's out tangent to the next key's in tangent |
| `flFCVGetValueComplex` | A float channel's value at a frame, each key choosing straight (0x10000) or curved (0x20000) to the next; any other type gives 0 |
| `flFCVGetValueLinearShort` | As flFCVGetValueLinear, with 16-bit keys |
| `flFCVGetValueHermiteShort` | As flFCVGetValueHermite, with 16-bit keys |
| `flFCVGetValueComplexShort` | As flFCVGetValueComplex, with 16-bit keys |
| `flFCVSeekFcurveKeyLinear` | Finds the keys around a frame in a float straight-line channel: a the key at or before it, b the next one (NULL when the frame is on a key, before the first or ... |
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
| `flPS2SetMaterialData` | Writes one material's block: a DMA call of its chain of batches (chain), after the material's texture settings and colours as the VU1 program kind needs them, ... |
| `flPS2RetouchMaterialTexData` | Writes the texture settings of count textures into the material blocks at pkt, one texture to a block, after the textures have moved in graphics memory |
| `flPS2SetMaterialData_sub` | flPS2SetMaterialData_sub: fills in the picture settings of one surface of a 3D model |
| `flPS2SetMaterialData_sub_mult` | flPS2SetMaterialData_sub_mult: the same as flPS2SetMaterialData_sub, above, for a surface with two pictures |
| `Model_CollectTextures` | Collects a clay's textures: material_tex_list gets each material's texture (0: none), texture_list each texture once |
| `flPS2ClayRetouchMaterialTag` | Repairs the packet links of every clay after the engine has moved their memory |
| `flPS2ClayRetouchMaterialTag_sub` | Repairs one clay's packet links after its memory moved: each material block's call and each link (NEXT tag) inside its chain are moved by the same distance as ... |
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
| `decode_motion_groups_20` | Reads a motion file's groups (up to 20) into a motion set, starting at the place D_00218E40 gives for mode |
| `decode_motion_file_20_groups` | Reads a motion file with 20 groups into a motion set: the file starts with the motion count and the row length (per), then the groups at 8 |
| `decode_player_motion_file` | Reads the player motion file into the two player motion sets: the player's own groups at 8, the shared ones at 0xA8 |
| `load_common_player_motion_once` | Loads the player motions every character shares, the first time they are needed (File 2's file is named by the scenario) |
| `load_character_motion_banks` | Loads one character's motion file (named by id) and reads it into the player motion sets |
| `load_scenario_motion_table` | Loads the room's motion file (named by room) into the room's motion set |
| `convert_raw_curve_set` | Turns one motion from the file into the engine's own form (plCreateMotionSetFromAAN) |
| `load_enemy_type_sounds` | Loads the sounds of the room's enemy kinds (types), step by step until done, then installs them as one sound bank |
| `create_init_motion_set` | Reads the skeleton of one root of a model's motion file (plCreateInitMotionSetFromAHI) |
| `load_model_skeleton` | Loads a model's skeleton from its motion file (kept under a handle of its own) and gives each bone a 0x190-byte block to work in, then links the bones into a ... |
| `load_model_skeleton_second_set` | Gives each bone of a model's second set a block too, and links them, when the model has a second set |
| `load_model_motion_by_id` | Sets up a model's bones by its picture number (id): body parts 0x2000-0x20FF (kind 0) and 0x2400-0x24FF (kind 1), room objects 0x2A00-0x2FFF, doors ... |
| `load_object_model_skeletons` | Reads the room objects' bones (one skeleton root each): the world and rest pose matrices of the bones under each root |
| `load_body_part_bone_ids` | Reads, for each body part of a character (one skeleton root each), its root bone's id and the list of bone ids it holds |
| `load_door_skeleton_matrices` | Reads the room's door models (pictures 0x1800-0x1FFF), one skeleton root a door: its first bone, a number taken from the scale of its first bone without an id, ... |
| `load_effects_bone_matrices` | Reads the effects models (pictures 0x2100-0x23FF): the world matrices of root 0's bones with an id, into gOptions.unk68 |
| `decode_motion_groups_8` | Reads a motion file's groups (up to 8) into a motion set: group k's motions go to slots base + k \* stride + i |
| `decode_motion_file_8_groups` | Reads a motion file with 8 groups into a motion set: the file starts with the motion count and the row length (per), then the groups at 8 |
| `load_demo_motions` | Loads the three motion files of an event scene's characters (named by room and a) into three motion sets; a file that is not there is skipped |
| `Enemy_TexLoadHook` | Does nothing (a place left for loading enemy pictures) |
| `Npc_ModelLoadHook` | Does nothing (a place left for loading other characters' models) |
| `load_demo_bg_motion` | Loads the motion file of an event scene's background (named by a and b) into D_48C070, when it is there |
| `load_model_picture_sets` | Reads a model's picture sets from data (a count, then from 0x10 one 8-byte record a set: id, part, number of materials, where its colours are) and makes a copy ... |

### [skel.c](skel.c)

| Function | What it does |
|---|---|
| `Players_PoseSkeletons` | For each of the eight player places in use: puts the skeleton at the player's position and size, poses it from its motion (with the feet set on the floor ... |
| `Npcs_PoseSkeletons` | The same for each NPC (computer-controlled character) in play, without the feet step, with one item in hand (bone 0x13) |
| `Enemies_PoseSkeletons` | The same for each enemy that is shown, with what some kinds need first: a floor-height fix for kinds 1 (unless its definition says not) and 0x1B, the Queen ... |
| `Character_PoseSkeleton` | Poses one character's skeleton at its size, straight from its motion, when it is in use |
| `Character_TurnSphereCentre` | Turns the character's collision sphere's offset (sphere, the ball used to test what it touches) through its matrix (its turn), into sphereTurned, so the sphere ... |
| `Actor_PoseSkeleton` | Poses the skeleton of o from its matrix (its place and turn, at 0x50) and its motion |

### [skeleton.c](skeleton.c)

| Function | What it does |
|---|---|
| `flCreateInitMotionSetHandle` | Copies a model's skeleton (hdr's word 2 points at it; see chunk.c) into memory of its own and returns its handle (the number that names that memory) |
| `flCreateMotionSetHandle` | Copies a motion's data block into memory of its own (whole 4-byte words) and returns its handle |
| `flReleaseInitMotionSetHandle` | Frees the memory of a skeleton handle |
| `flReleaseMotionSetHandle` | Frees the memory of a motion handle |
| `flSetSkinTrans` | Works out each bone's skinning matrix for the tree from b and puts it in the scratchpad (a small, fast memory at 0x70000000), by bone number, where the drawing ... |
| `flSetSkinTransMatrixList` | Works out each bone's skinning matrix (its bind pose's inverse times its world matrix: what bends the model's skin to the pose) into out, by bone number (16 ... |
| `flSetMatrixList` | Copies the matrices one part of a model uses (list: how many, then their bone numbers) from mats into the scratchpad, one after the other, ready for drawing ... |
| `get_skeleton_bone_count` | Gives how many bones a skeleton handle has (0 for no skeleton) |
| `flCalcTransSI` | Works out the world matrices of the tree from b under parent, starting at scale 1 |
| `flCalcTransSISub` | Works out one bone's world matrix and then its children's and siblings'. The bone's own scale, the parents' scale undone, its place, its turn, then its ... |
| `build_bone_run_maya` | Sets up a run of bones from a Maya skeleton (flGetHierarchy3 with mode 1) |
| `flGetHierarchy3` | Sets up a run of bones (one after the other in memory) from a skeleton handle: cleared, read from the skeleton, linked into a tree, and put in the bind pose ... |
| `flGetHierarchy3_sub` | Links bone b to its parent, and through it its children and siblings, in a run of bones |
| `build_bone_list_maya` | Sets up a Maya skeleton's bones held as a list of bone pointers (build_bone_list with mode 1) |
| `build_bone_list` | As flGetHierarchy3, for bones held as a list of pointers: cleared, read from the skeleton, linked from bone 0, and put in the bind pose (mode 0 SI, 1 Maya) |
| `link_bone_list` | Links bone b to its parent, and through it its children and siblings, for bones held as a list of pointers |
| `flInitPostureHierarchySI` | Puts the tree from b in its bind pose the SI way, starting at scale 1 |
| `flInitPostureHierarchySISub` | Puts one bone in its bind pose and notes that pose undone (pose), then its children and siblings |
| `flInitPostureHierarchyMAYA` | Puts the tree from b in its bind pose the Maya way, starting at scale 1 |
| `flInitPostureHierarchyMAYASub` | As flInitPostureHierarchySISub, but the bone's own matrix holds only its turn and place; its scale goes into the matrix passed to the children instead |
| `flGetMatrixWithoutScale` | Builds a matrix from a bone's turn (v[3..5]) and place (v[6..8]), without its scale |
| `flGetMatrixSI` | Builds a bone's matrix the SI way: its scale times the parents' scale, its turn, then the parents' scale undone with its place (v[6..8]) |
| `flGetMatrixMAYA` | As flGetMatrixSI, but the bone's own scale is not multiplied by the parents'. Out: always 1 |
| `flGetHierarchyData2` | Reads bone i of a skeleton file into b: its numbers, its links (first child, next sibling) and its scale, turn and place, as both its bind pose and its pose now |
| `flGetFcurveValue` | Works out a bone's pose values at one frame of its motion track (an f-curve: a value that changes over time, kept as key points) |

### [thingdef.c](thingdef.c)

| Function | What it does |
|---|---|
| `test_thing_def_flag_nonzero` | Answers 1 when byte 6 of the thing's definition is set (its use is not known yet), else 0 |
| `read_thing_variant_signed` | Answers the variant byte of the thing's definition (which look or kind of that enemy it is) |
| `init_room_sound_records_and_cue` | Sets up the room's sounds (up to four, from the room's data) and its reverb, as the room finishes loading (Room_FinishLoading) |
| `service_active_room_sounds` | Each frame while the game plays (Game_UpdateFrame): runs the function of each of the room's sounds that is going |
| `clear_one_room_sound_work_record` | Clears one room sound's record (60 bytes) |
| `RoomSounds_EndAndClear` | As the player leaves a room (a room change, a message scene, the game's end): each of the room's sounds that is going and does not loop gets its ending played, ... |
| `copy_sound_source_position` | Copies where an object is into pos, for a sound that follows it: the position of object types 0 to 3 and 9, and type 5's own place (at byte 0x70) |

### [vu1_headers.c](vu1_headers.c)

| Function | What it does |
|---|---|
| `Vu1_SelectProgram` | Picks the VU1 program a model part is drawn with, by its drawing flags (the low 24 bits; parts with flags above that get none) and its mesh's kind: rigid, ... |
| `flPS2matMul` | Multiplies two 4x4 matrices: out = a times b (fl: Capcom's drawing library) |
| `flPS2matMul2` | ab = a \* b, dst = ab \* c (4x4): the model-view matrix and model to clip space in one |
| `flPS2matMulNormalize33` | Multiplies two matrices (m = a times b) and gives n, m's turn part with each row made one unit long, for turning the surfaces' facing directions (fl: Capcom's ... |
| `PS2SHADER_ADD_LIGHTVECD3` | Takes the three light directions dirs[0..2] into model space (each times the transpose of the 3x3 part of model, the model's matrix, which undoes its ... |
| `PS2SHADER_ADD_LIGHTVECP1` | Places the point v in m's own frame (through m's inverse), as three rows for VU1, with its scale in \*f; for one point light |
| `PS2SHADER_ADD_LIGHTVECD1P2` | Places three lights in m's frame, as columns: the first is a direction (one unit long, through the turn part), the other two are points (through m's inverse) |
| `PS2SHADER_ADD_LIGHTVECD1P2_2` | As PS2SHADER_ADD_LIGHTVECD1P2, but the two points go through all of m |
| `PS2SHADER_ADD_LIGHTCOL3` | The three lights' colours folded into one: first the room's base light (ambient), then the base light plus the lights times s, each at most s (alpha 128) |
| `PS2SHADER_ADD_LIGHTCOL3_2` | The three lights' colours: first the base light (ambient), then the lights times s, each at most s (alpha 128) |
| `PS2SHADER_ADD_LIGHTCOL1` | The base light's colour into a, and the light's (times s, at most s; alpha 128) into b |
| `PS2SHADER_ADD_UVSCROLL` | Copies rows 0, 1 and 3 of the texture slide matrix (kept in the scratchpad at 0x3FC0) for VU1 (UV scroll: sliding a texture across its surface) |
| `PS2SHADER_FLMATRIX_COPY` | Copies the scratchpad matrices (from 0x70003700) whose bit is set in mask to out |
| `Vu1Pkt_Plain` | Vu1Pkt_Plain: writes the header for the simplest program, with no lights: the base colour (scaled) and the matrices (VU1 drawing packet) |
| `Vu1Pkt_Dir3Scroll` | Vu1Pkt_Dir3Scroll: writes the header for three direction lights and a sliding texture: base light, matrices, the lights' directions and colour, and the slide ... |
| `Vu1Pkt_Scroll` | Vu1Pkt_Scroll: writes the smallest header, for the shadow programs: the light scale and the matrices (VU1 drawing packet) |
| `Vu1Pkt_Dir3ScrollFog` | Vu1Pkt_Dir3ScrollFog: as Vu1Pkt_Dir3Scroll, with fog (VU1 drawing packet) |
| `Vu1Pkt_Fade` | Vu1Pkt_Fade: writes the header for a part with a fade colour: the colour and the matrices (VU1 drawing packet) |
| `Vu1Pkt_FadeScroll` | Vu1Pkt_FadeScroll: writes the fade colour, the matrices and the texture slide (VU1 drawing packet) |
| `Vu1Pkt_FadeScrollFog` | Vu1Pkt_FadeScrollFog: writes the fade colour, the matrices, the texture slide and the fog (VU1 drawing packet) |
| `Vu1Pkt_FadeScrollFogView` | Vu1Pkt_FadeScrollFogView: writes the fade colour, the matrices, the texture slide, the fog and the viewport (VU1 drawing packet) |
| `Vu1Pkt_FadeView` | Vu1Pkt_FadeView: writes the fade colour, the matrices and the viewport (VU1 drawing packet) |
| `Vu1Pkt_LitFog` | Vu1Pkt_LitFog: writes the header for one direction light and two point lights: the fog, the matrices, and the lights' places and colours (VU1 drawing packet) |
| `Vu1Pkt_LitFogBones` | Vu1Pkt_LitFogBones: as Vu1Pkt_LitFog for a part that bends: up to 32 bone matrices, each with its facing matrix (VU1 drawing packet) |
| `Vu1Pkt_LitFogView` | Vu1Pkt_LitFogView: as Vu1Pkt_LitFog, with the viewport matrix (VU1 drawing packet) |
| `Vu1Pkt_LitFogViewBones` | Vu1Pkt_LitFogViewBones: as Vu1Pkt_LitFogBones, with the viewport matrix (VU1 drawing packet) |
| `Vu1Pkt_LitFadeFog` | Vu1Pkt_LitFadeFog: as Vu1Pkt_LitFog, with the fade colour (VU1 drawing packet) |
| `Vu1Pkt_LitFadeFogBones` | Vu1Pkt_LitFadeFogBones: as Vu1Pkt_LitFogBones, with the fade colour (VU1 drawing packet) |
| `Vu1Pkt_LitFadeFogScroll` | Vu1Pkt_LitFadeFogScroll: as Vu1Pkt_LitFadeFog, with the texture slide (VU1 drawing packet) |
| `Vu1Pkt_LitFadeFogScrollBones` | Vu1Pkt_LitFadeFogScrollBones: the header of the bending lit programs: as Vu1Pkt_PointFadeFogScrollView's, with up to 32 bone matrices (each with its facing ... |
| `Vu1Pkt_PointFadeFogScrollView` | Vu1Pkt_PointFadeFogScrollView: the header of the lit programs: the matrices, the light and the fog, then a jump into buf and the program's start (an MSCAL ... |
| `Vu1Pkt_PointFadeScrollView` | Vu1Pkt_PointFadeScrollView: as Vu1Pkt_PointFadeFogScrollView, without fog (VU1 drawing packet) |
| `Vu1Pkt_Dir3ScrollFogBones` | Vu1Pkt_Dir3ScrollFogBones: the header for a part that bends, lit by three direction lights: the bones' matrices, the lights' directions and colour, fog and the ... |
| `Vu1Pkt_LitFogScrollBones` | Vu1Pkt_LitFogScrollBones: as Vu1Pkt_LitFogBones, with the texture slide (VU1 drawing packet) |
| `Vu1Pkt_FadeScrollView` | Vu1Pkt_FadeScrollView: the header for the unlit programs: the matrices only (VU1 drawing packet) |

Made by `tools/signs.py`.
