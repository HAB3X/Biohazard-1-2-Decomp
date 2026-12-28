# Effects

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **effects**

**This folder:** Smoke, sparks, blood and the other short-lived things drawn on top of a room.

## How it works

- **In the game:** smoke, sparks, blood, splashes in water, a poison cloud, light flashes: the short-lived things drawn on top of the room.
- **How:** an effect is taken from the pool (`pool/`), set up from its definition (model, colour, parts), then moved each frame along its animation tracks until it ends or fades. Some follow a character or a bone; some show only in certain scenarios or rooms; some wait for an event flag before they fade.
- **Not worked out yet:** many single effects have names made from what the code does, not from what you see.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [pool/](pool) | Smoke, sparks, blood and the like: making each effect, keeping it in the list, and moving it on each frame | 35 |

## Files here

### [actor_swell_by_keys_f2.c](actor_swell_by_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Task_SwellActorByKeys` | Makes an enemy grow in all three directions by three tables of keys while its motion 0x104 runs, and turns it red as it grows |

### [contact_effects_and_flicker_f2.c](contact_effects_and_flicker_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SetBlastSize` | Sets how big an effect is, and how it is drawn in room 7 of scenario 40 |
| `Effect_SpawnContactByKind` | Makes the effect of a contact of kind `kind` (1 to 14) at a spot; none for two weapons when rule bit 1 is set and we play together |
| `Effect_SpawnWithFloorMark` | Makes two effects at a spot and one that fades out on the floor before it, all as big as `size` says, with a sound |
| `Crow_SpawnFeathers` | Scatters the crow's feathers around it |
| `Task_FlickerThenFadeLight` | Makes a light flicker, fades it out and frees it |

### [effect_big_body_splashes.c](effect_big_body_splashes.c)

| Function | What it does |
|---|---|
| `Effect_UpdateBigBodySplashes` | Makes the splashes of one player's character, while they are in the room on screen and over water |

### [effect_drifting_fragment_and_fade_f1.c](effect_drifting_fragment_and_fade_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateDriftingFragment` | Moves a drifting spark one frame: it spins, moves by its speed and speeds up |
| `Effect_AdjustPartFade` | Fades every part of an effect in or out by delta |
| `Effect_UpdateWithSound` | The every-frame update of an effect that makes one sound: hidden for its delay (frames, 30 a second), it shows, and after its sound delay plays its sound once ... |

### [effect_falling_and_delayed_spawn_f2.c](effect_falling_and_delayed_spawn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateFalling` | The every-frame update of an effect that falls (Effect_WaitThenFall starts it): it moves by its speed, falls faster each frame and drags its parts along |
| `func_0068FCB0` | Starts a short timer for a living character: a task (OwnerTimer_Task, a small job the game runs every frame) that counts 15 frames down (half a second at 30 a ... |
| `EffectJob_SpawnDelayedEffectsAtList` | Starts effect number 4 (what it looks like is not known yet) at every place of a list, each waiting the job's second value in frames (30 a second) before it ... |

### [effect_fill_piece_from_track_f1.c](effect_fill_piece_from_track_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_FillPieceFromTrack` | Fills one piece of an effect from the effect's track (the list of values the piece follows over time) at `index` (counted from 1; 0 or no piece: nothing, ... |

### [effect_follow_then_fall_off.c](effect_follow_then_fall_off.c)

| Function | What it does |
|---|---|
| `Effect_FollowThenFallOff` | The every-frame update of effect 0x65: it shows after five frames, plays its first ten, then rides on its owner |

### [effect_followers_f2.c](effect_followers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Shot_LinkEffectUntilHit` | One frame of a shot of kind 21 (Shot_Update) |
| `Effect_PlaceAtHeldMuzzle` | Puts an effect on the muzzle of the weapon its target holds, turned to point along it |
| `Effect_SpawnAboveActor` | Starts effect 0x83 lying flat, 150 game units above an actor (up as the actor stands) and turned with it |

### [effect_hit_on_random_body_part.c](effect_hit_on_random_body_part.c)

| Function | What it does |
|---|---|
| `Effect_HitOnRandomBodyPart` | Shows a hit: its effect at one of four bones picked by the hit's motion, turned to who did it |

### [effect_on_character_joint_f1.c](effect_on_character_joint_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateOnCharacterJoint` | The every-frame update of an effect that follows a player |

### [effect_on_floor_81_and_heights.c](effect_on_floor_81_and_heights.c)

| Function | What it does |
|---|---|
| `Effect_SpawnSurfaceEffectOnFloor` | Starts a surface effect (an effect drawn on a floor or water, picked by its number, kind) on the floor under pos, but only when that floor is of collision kind ... |
| `Effect_RecordHeight` | Notes the height a player (number 0 to 3) is at, in a table of four heights, one for each player (D_0070E4C0), as they start to fall; the water splash later ... |
| `Eff_SpawnWaterSplash` | Makes the splash you see and hear when a character falls into water or moves in it |
| `Effect_GetSpawnPoint` | Works out where an effect starts on a character: at the character, or at one joint (a moving point of the model's skeleton, number node; 0xFF: none, use the ... |

### [effect_part_track_readers_f1.c](effect_part_track_readers_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_SampleTrackPose` | Reads where an effect's part is at the effect's frame |

### [effect_part_track_readers_f2.c](effect_part_track_readers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SampleTrackPose` | Reads where an effect's part is at the effect's frame |

### [effect_parts_and_fragments_f2.c](effect_parts_and_fragments_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateTimedParts` | Updates an effect of parts that can follow its target, two sixtieths of a second a frame |
| `Effect_UpdateFragmentShower` | Throws fragments about its place, one at a time with 2 to 11 frames between them, until the waits it has picked add up to 80 |
| `Effect_UpdateFallingFlare` | Lets a flare fall, turning, from one of five points of its source |
| `Task_SoundWhenSwingPasses` | Makes one of two sounds, by chance, each time a swinging effect passes a point |

### [effect_place_child_part_f1.c](effect_place_child_part_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_PlaceChildPartFromTrack` | Places one child part of an effect from the effect's track number `id` (counted from 1): where it is (turned with what the effect rides on), its angles and ... |

### [effect_place_part_by_track_f2.c](effect_place_part_by_track_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `sample_part_fade` | Reads how solid each material of a part is this frame, from its fade channels: one minus a sixteenth of the value |
| `Effect_PlacePartByTrack` | Places a part of an effect by its track for this frame: place, turn, size, fade and how far its picture has slid |

### [effect_random_angle_and_follow_f2.c](effect_random_angle_and_follow_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateWithRandomPartAngle` | The every-frame update of an effect with one part turned at random: on its first frame it picks one of 16 angles (a sixteenth of a full turn, 0x10000, each) ... |
| `Effect_UpdateDelayed` | The every-frame update of an effect that waits before it shows: hidden for its delay (frames, 30 a second), then each frame it places its parts from their ... |
| `Effect_FollowParentAndPlaySound` | The every-frame update of a sound effect that sticks to a character (an animation event starts it, MotEvent_Effect): on its first frame it picks its sound by ... |

### [effect_random_yaw_and_spinner_f2.c](effect_random_yaw_and_spinner_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateSimple` | The every-frame update most simple effects use (splashes, followers and others, as their spawners set it): on its first frame it shows the effect at its ... |
| `Effect_UpdateFallingSpinner` | The every-frame update of a falling, spinning piece (set as an effect's update by its spawner): it waits 0 to 4 frames at random, then shows, spins about its ... |

### [effect_release_and_spawn_jobs_f2.c](effect_release_and_spawn_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_Release` | Ends an effect: frees its parts' records and gives its slot back to the effect pool |
| `EffectJob_StartListedEffects` | Starts up to four room effects at once |
| `EffectJob_SpawnEffectsAtList` | Starts effect number 5 (what it looks like is not known yet) at every place of a list |
| `EffectJob_SpawnTwoDelayedEffects` | Starts effect number 7 (what it looks like is not known yet) at two fixed places, kept in a table in the game's data, each waiting the job's second value in ... |

### [effect_room_lights_and_followers.c](effect_room_lights_and_followers.c)

| Function | What it does |
|---|---|
| `key_value` | Gives a light key's value |
| `Effect_SpawnInZone` | Starts effect number 34 (0x22; what it looks like is not known yet) at point at |
| `Effect_RunSparkStep` | Runs one frame of a drifting spark by the step it is on (0 start, 1 fly, 2 end), from the spark's list of steps |
| `Effect_StepKeyedChannel` | Moves channel ch of light effect p one frame along its n keys from key k: Key_Interpolate gives the value at the channel's frame, which becomes a size ... |
| `Key_Interpolate` | Gives the value at frame of n keys (each a value and the frame it is reached at), on a straight line between the two keys either side; before the first key the ... |
| `Effect_RunOwnerEffectStep` | Runs one frame of an effect that shows only in some rooms of Below Freezing Point, by the step it is on (0 start, 1 run, 2 end) from the effect's list of steps |
| `Effect_ShowIfRoomAllows` | Shows effect e only in scenario 35 (0x23, Below Freezing Point), while one story flag is still off and the room has a height in a table of one height for each ... |
| `Effect_SpawnSurfaceEffect` | Starts the effect the surface table gives for kind (a splash and the like) |
| `Effect_ResetScaleAndColour` | Gives a new effect its model and resets its three sizes, its colour (red, green, blue and see-through level, kept at 0x208 to 0x214 of the effect's record) and ... |
| `Effect_UpdateDelayed` | Runs one frame of an effect that waits before it shows: hidden for its delay (timer0, frames), then each frame its parts' poses are read and the changed ones ... |
| `Effect_FollowParentAndPlaySound` | Runs one frame of an effect that follows a character: on its first frame it picks its sound by whether the target is a player, or frees itself when it has no ... |
| `Effect_WaitThenStart` | Runs one frame of an effect's start delay: counts timer0 (frames) down, then switches to its simple update (Effect_UpdateSimple) and runs it at once |

### [effect_room_motion_track_f2.c](effect_room_motion_track_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `turn_part` | Turns a part with its effect |
| `Effect_UpdateRoomMotionTrack` | Runs a drop of the liquid an enemy spits (Effect_SpawnThrownLiquid makes five): it moves on and falls, with its parts moving by their tracks, until it meets ... |

### [effect_sample_part_channel11.c](effect_sample_part_channel11.c)

| Function | What it does |
|---|---|
| `Effect_InitSpinningParticle` | Starts a spinning particle (step 0 of its list of steps; Effect_UpdateScatteredFragment is step 1): shown, with random spin speeds, 5 frames (a sixth of a ... |
| `Effect_Release` | Frees an effect's parts and gives the effect back to the pool when it ends (an effect's last step) |
| `Effect_ReleaseCopyB` | The second of the three copies of Effect_Release (see there): frees an effect's parts and gives the effect back to the pool at its last step |
| `Effect_ReleaseCopyC` | The third of the three copies of Effect_Release (see there): frees an effect's parts and gives the effect back to the pool at its last step |
| `Effect_SamplePartChannel11` | Reads a piece's fade for this frame: what the player sees is the piece fading in or out |
| `Effect_StartOwnerEffect` | Starts effect number 35 (0x23; what it looks like is not known yet) on a character when its motion's effect event says so (MotEvent_Effect) |

### [effect_sampled_update_f2.c](effect_sampled_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateStandard` | The standard every-frame update of an effect: hidden for its delay (frames, 30 a second), then each frame it places its parts from their tracks |

### [effect_sampled_updates.c](effect_sampled_updates.c)

| Function | What it does |
|---|---|
| `Effect_UpdateStandard` | Runs one frame of the standard effect, the update most effects use: hidden for its delay, then shown at its offset, and each frame its parts' poses are read ... |
| `Effect_UpdateWithRandomPartRoll` | Runs one frame of an effect like Effect_UpdateStandard whose second part gets a random roll (one of 16 steps of 0x1000, 0x10000 a full turn) when it appears |
| `Effect_UpdateWithRandomScale` | Runs one frame of a contact effect (Effect_SpawnContactByKind): like Effect_UpdateStandard, but all its parts get one random size when it appears and are moved ... |
| `Effect_UpdateThenFadeOut` | Runs one frame of an effect that shows, waits, then fades: after its delay its parts' poses are read until its time runs out; then it waits a number of frames ... |
| `Effect_UpdateTumblingFragment` | Runs one frame of a tumbling fragment (ceiling debris and the like): after its delay it starts in a random direction with three random spins, then moves, and ... |
| `Effect_SpawnUnderOwnerPeriodically` | Runs one frame of the poison cloud a poisoned character gives off (Effect_NewPoisonEffect): while its owner has poisoned mark (bit 2 of its status) and is in ... |

### [effect_scattered_fragment_and_owner_joint.c](effect_scattered_fragment_and_owner_joint.c)

| Function | What it does |
|---|---|
| `Effect_UpdateScatteredFragment` | Moves a scattered fragment (a flying chip or spark) one frame: it spins, moves by its speed and speeds up |
| `func_005BD7D0` | Runs one frame of the effect that sits on a character's joint, by the step it is on, from its list of three steps: 0 Effect_PlaceOnOwnerJoint, 1 ... |
| `Effect_PlaceOnOwnerJoint` | The first step of an effect that sits on a joint of the character it follows: it puts the effect on the joint Effect_StartOwnerEffect chose (joint 5 or 8 of ... |

### [effect_spark_start_f1.c](effect_spark_start_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_InitSpark` | Starts a drifting spark: it shows at its start point with two random spins, rises at 5 game units a frame, drifts sideways at random (up to 3.5 game units a ... |

### [effect_spawn_at_muzzle_f2.c](effect_spawn_at_muzzle_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnAtMuzzle` | Makes the effect of a weapon at its muzzle, by `kind`: smoke, fire, a held spray or a tinted flash |

### [effect_spawn_burst_around_f2.c](effect_spawn_burst_around_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnBurstAround` | Throws a handful of pieces from about a spot; they all fly the same way, turning, and fall (Effect_UpdateScatteredFragment) |

### [effect_spawn_burst_forward.c](effect_spawn_burst_forward.c)

| Function | What it does |
|---|---|
| `Effect_SpawnBurstForward` | Throws a handful of pieces about a spot in direction `dir`. Row `how` says how many and which |

### [effect_spawn_character_splashes_f1.c](effect_spawn_character_splashes_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnCharacterSplashes` | The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the set), one splash where the bone is in the ... |

### [effect_spawn_character_splashes_f2.c](effect_spawn_character_splashes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnCharacterSplashes` | Makes the rings and splashes of a character in water |

### [effect_spawn_held_spray_f2.c](effect_spawn_held_spray_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnHeldSpray` | Makes the spray of a weapon that is held down |

### [effect_spawn_thrown_liquid_f1.c](effect_spawn_thrown_liquid_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnThrownLiquid` | Makes the effects of the liquid an enemy spits, for one stage of its flight: one effect where it leaves the mouth or lands, one on the water when there is ... |

### [effect_spawn_thrown_liquid_f2.c](effect_spawn_thrown_liquid_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnThrownLiquid` | Makes the effects of the liquid an enemy spits, for one stage of its flight: one effect where it leaves the mouth or lands, one on the water when there is ... |

### [effect_spawn_weapon_hit_f1.c](effect_spawn_weapon_hit_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnWeaponHit` | Shows what a hit looks like where it lands, by the weapon that made it |

### [effect_spawns_and_flash_f2.c](effect_spawns_and_flash_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnForEnemy` | Starts the effects that go with an enemy, by its type |
| `Effect_SpawnRolledFragment` | Starts a fragment, picked by chance from the eight of a set, that flies up and off in any direction, turning, then falls and fades |
| `Task_FlickerLightThenFade` | Flickers a light while its character does the action it was made for (action 2, step 0x12) |

### [effect_spawns_by_kind_f2.c](effect_spawns_by_kind_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnAtBoneByKind` | Starts the casing that a fired weapon throws out, at its place on the weapon |
| `Effect_SpawnTintedGlintInTurn` | Starts one of three glints, picked by chance, at a place, tinted, and says how long to wait for the next one |
| `Char_SetPulseLight` | Lights a player brighter and then darker again over 14 frames, after they use a healing item or take a hit: the room's light with the colour of the pulse added |

### [effect_start_from_table_f1.c](effect_start_from_table_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_StartFromTable` | Starts the effect with this number in the effect table: its parts, with their models and tracks, at a place, turned, and on the thing it follows if there is one |

### [effect_start_from_table_f2.c](effect_start_from_table_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_StartFromTable` | Starts the effect with this number in the effect table: its parts, with their models and tracks, at a place, turned, and on the thing it follows if there is one |

### [effect_step_splash_pieces.c](effect_step_splash_pieces.c)

| Function | What it does |
|---|---|
| `Effect_StepSplashPieces` | Moves the pieces of a splash one frame |

### [effect_texture_offsets_and_spinners.c](effect_texture_offsets_and_spinners.c)

| Function | What it does |
|---|---|
| `Effect_SampleTextureOffsets` | Gives a scene effect its picture shift for this frame |
| `Effect_SpawnSurfaceEffectAtBone` | Starts surface effect kind (dust, a splash) on the floor under one joint of a model's skeleton (a moving point of the model, number node) |
| `Effect_UpdateFallingSpinner` | Runs one frame of a falling, spinning effect: it waits a random 0 to 4 frames, then turns by a fixed random step (up to 0x800 of 0x10000 a turn a frame) while ... |
| `Effect_UpdateBloodPool` | Runs one frame of the blood under an enemy that has gone down (the tentacle tip and enemy type 30): effect 0x74, which spawn_linked_effects_72_73_74 lays flat ... |
| `Effect_UpdateTrailAfterParent` | Runs one frame of a trail: while the effect it follows is alive and of kind 15 (0xF) it copies that effect's turn and place (its matrix, a grid of numbers that ... |
| `Effect_UpdateSimple` | Runs one frame of a simple effect: on its first frame it is placed at its offset (with a random heading when the effect's switch 0x80, "turn at random", is ... |
| `Effect_UpdateThenFadeOnEventFlag` | Runs one frame of an effect that stays until a story flag is set |

### [effect_update_fog_flash_f1.c](effect_update_fog_flash_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateFogFlash` | Runs the room flash for one frame |

### [effect_update_room_motion_track_f1.c](effect_update_room_motion_track_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `turn_part` | Turns a part with its effect |
| `Effect_UpdateRoomMotionTrack` | Runs a drop of the liquid an enemy spits (Effect_SpawnThrownLiquid makes five): it moves on and falls, with its parts moving by their tracks, until it meets ... |

### [effect_update_thrown_casing_f2.c](effect_update_thrown_casing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateThrownCasing` | Lets a casing fly out of a weapon and turn for 45 frames |

### [effect_update_with_sound_f2.c](effect_update_with_sound_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateWithSound` | File 2's copy of the every-frame update of an effect that makes one sound: hidden for its delay (frames, 30 a second), it shows, and after its sound delay ... |

### [effects.c](effects.c)

| Function | What it does |
|---|---|
| `build_matrix_from_rotation_and_position` | t's matrix from its angles and position |
| `Effect_SetTint` | Gives effect p and its parts the colour (r, g, b) at full strength (flag 0x40) |
| `Effect_SetDefaultTint` | Gives effect e the default colour and size from the global colour table, then sets flag 0x100 |
| `Effect_SelectVariant` | Sets an effect's kind and its variant (-1: a random one of the kind's) |
| `Effect_FindDefinition` | The definition (and its parts) of effect n |
| `Effect_SpawnPlayerFollowers` | In scenario 0x18, makes three of effect 0x21 that follow a player, each a different joint |
| `Effect_ShowFromMask` | Shows effect p while its bit in the global effect mask is set, and hides it otherwise |
| `play_bank_12_sound_when_tagged` | Plays sound a of the effects' sound bank at position b, for an owner that has a sound tag or variant set |
| `Vec3_RotateAroundY` | Turns the vector v round the y axis by ang, where 0x10000 is a full turn |
| `Effect_UpdateParts` | Updates an effect: samples every part's transform, advances its frame, ages it by 2 and goes to step 2 once its time has run out |
| `Eff_SamplePieceChannels` | Samples every type-11 channel of a piece's track list at the effect's frame as 1 - value / 16 into scale |
| `Eff_StepFacingParts` | Frees a facing effect when its lifetime ends, otherwise samples its parts and offsets their yaw by camera angle |

### [effects_f2.c](effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateOnJoint` | Runs one frame of an effect fixed to a joint of its character (a moving point of the character's skeleton; the code that drives a character's extra model ... |
| `func_0055FC40` | Runs one frame of a falling effect, by the step it is on, from its list of three steps: 0 func_0055FC60 (set up), 1 Effect_WaitThenFall, 2 Effect_UpdateFalling |
| `func_0055FC60` | Sets a falling effect up (step 0): hidden, on to step 1 |
| `Effect_WaitThenFall` | Runs action 1 of a falling effect: counts timer0 (frames) down; when it runs out the effect shows and starts to fall (action 2, Effect_UpdateFalling) |
| `Effect_ReturnToPool` | Gives effect e back to the effect pool (the fixed set of effect slots the game reuses), at an effect's last step |
| `func_00563720` | Runs one frame of a drifting spark, by the step it is on, from its list of three steps: 0 func_00563740 (start), 1 Effect_UpdateDriftingFragment, 2 ... |
| `func_00563740` | Starts a drifting spark (File 1's Effect_InitSpark): shown at its start with two random spins, for 5 frames before it fades |
| `Effect_UpdateDriftingFragment` | Moves a drifting spark or fragment one frame: it turns, moves and speeds up; after its life it fades out (its see-through level drops by its fade step each ... |
| `Effect_ResetModelAndScale` | Gives a new effect its model and resets to 1: its three sizes; its colour (the four numbers at 0x208: red, green, blue and see-through level); two more values ... |
| `Effect_AdjustPartFade` | Fades an effect's parts by adding delta to each of their colour values (a list for each part), kept between 0 and 1 (0 gone, 1 full) |

### [effects_of_hits_and_sprays_f2.c](effects_of_hits_and_sprays_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateStepSplashes` | Splashes at five bones of an enemy whenever one goes into the water, or moves fast in it, but not more often than every half second |
| `Effect_UpdateHeldSpray` | Keeps a spray at the muzzle of what a character holds, in four turns, and ends when the character stops |

### [effects_weapon_hit_and_shock_f2.c](effects_weapon_hit_and_shock_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `NextRandom` | The next number of a row of random ones, by the one before |
| `Effect_SpawnWeaponHit` | Shows what a hit looks like where it lands, by the weapon that made it |
| `Effect_SpawnShockSparks` | Lets sparks fly round a body, or round a spot when there is no body: one big flash and up to eight small ones about it |

### [landing_effects_f2.c](landing_effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RustedRods_SpawnLandingEffect` | Starts the effect a falling rusted rod sets off where it lands: in step 1 it counts its timer down (frames, 30 a second), then starts surface effect number 6 ... |

### [smoke_cloud_on_character_f1.c](smoke_cloud_on_character_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Sparks_NextRandom` | The next number of a row of random ones, worked out from the one before |
| `Effect_SpawnSmokeCloudOnChar` | Lets electric sparks fly round a character or an enemy that was shocked: one big flash (effect 0x8F) with a light, and up to twelve small ones (effect 0x90) at ... |

### [task_pin_part_to_target_head_f2.c](task_pin_part_to_target_head_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `part_of` | A bone of a model |
| `set_part_pos` | Puts a bone of a model at a place |
| `Task_PinPartToTargetHead` | Keeps a part of an enemy on the head of the one it holds, as long as motion 0x15F runs |

### [timeline_pose_part.c](timeline_pose_part.c)

| Function | What it does |
|---|---|
| `Timeline_PosePart` | Evaluates an actor's timeline pose from its keyframe (single key when endFrame is 0xFFFF, else quadratic Bezier position and linear degree-to-angle ... |

### [traced_surface_mark_f1.c](traced_surface_mark_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_LeaveTracedMark` | Leaves a mark on what is behind someone who was hit |

Made by `tools/signs.py`.
