# Effects

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **effects**

**This folder:** Smoke, sparks, blood and other effects.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [pool/](pool) | Creating, linking and updating effects | 35 |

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
| `Effect_SpawnFallingSpinners` | Makes up to four effects that spin as they fall: two to four that fly up (kind 0), or none to two (kinds 1 and 2) |
| `Task_FlickerThenFadeLight` | Makes a light flicker, fades it out and frees it |

### [effect_drifting_fragment_and_fade_f1.c](effect_drifting_fragment_and_fade_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateDriftingFragment` | Moves a drifting spark one frame: it spins, moves by its speed and speeds up |
| `Effect_AdjustPartFade` | Fades every part of an effect in or out by delta (added to each colour channel, kept between 0 and 1) |
| `Effect_UpdateWithSound` | The every-frame update of an effect that makes one sound: hidden for its delay (frames, 30 a second), it shows, and after its sound delay plays its sound once ... |

### [effect_falling_and_delayed_spawn_f2.c](effect_falling_and_delayed_spawn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateFalling` | The every-frame update of an effect that falls (Effect_WaitThenFall starts it): it moves by its speed, falls faster each frame and drags its parts along |
| `func_0068FCB0` | Starts the owner-timer task (OwnerTimer_Task) for a living character, unless one is already running for that character, and notes the low two bits of flags for ... |
| `EffectJob_SpawnDelayedEffectsAtList` | Starts effect 4 at every place of the list the job's first value picks (D_24A3C8, with D_24A3D0 places), each waiting the job's second value in frames (30 a ... |

### [effect_followers_f2.c](effect_followers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Shot_LinkEffectUntilHit` | Hides a shot and links an effect turned to its owner; frees both once it is hit or 0x4B frames have passed |
| `Effect_PlaceAtHeldMuzzle` | Puts an effect on the muzzle of the weapon its target holds, turned to point along it |
| `Effect_SpawnAboveActor` | Spawns effect 0x83 lying flat, 150 above the actor |
| `Effect_FollowTargetBone` | Keeps one of two followers (unk4 0 or 1) on its bone of its target: the bone's place and matrix |

### [effect_on_character_joint_f1.c](effect_on_character_joint_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateOnCharacterJoint` | The every-frame update of an effect that follows a player (Effect_SpawnPlayerFollowers starts it): it runs only while the current room's extended flag is set ... |

### [effect_on_floor_81_and_heights.c](effect_on_floor_81_and_heights.c)

| Function | What it does |
|---|---|
| `Effect_SpawnSurfaceEffectOnFloor` | Starts surface effect kind on the floor under pos, but only when that floor is of collision kind 0x81 (which floors those are is not known yet) |
| `Effect_RecordHeight` | Notes the height a player (number 0 to 3) is at, in D_0070E4C0, as they start to fall; the water splash later sizes itself from it |
| `Eff_SpawnWaterSplash` | Makes the splash you see and hear when a character falls into water or moves in it |
| `Effect_GetSpawnPoint` | Works out where an effect starts on a character: at the character, or at joint node of its model (0xFF: none), plus an offset x, z turned the way the character ... |

### [effect_part_track_readers_f1.c](effect_part_track_readers_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Effect_SampleTrackPose`.

### [effect_part_track_readers_f2.c](effect_part_track_readers_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `Effect_SampleTrackPose`.

### [effect_parts_and_fragments_f2.c](effect_parts_and_fragments_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateTimedParts` | Updates an effect of parts that follows its target's matrix, two frames at a time; at its end it starts again or is freed |
| `Effect_UpdateFragmentShower` | Throws a fragment every 1 to 10 frames until 80 frames have gone |
| `Effect_UpdateFallingFlare` | Falls, turning, from one of five points of its source, then fades out |
| `Task_SoundWhenSwingPasses` | Makes one of two sounds when an effect that swings passes a point: up or down, in one of its two directions |

### [effect_random_angle_and_follow_f2.c](effect_random_angle_and_follow_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateWithRandomPartAngle` | The every-frame update of an effect with one part turned at random: on its first frame it picks one of 16 angles (a sixteenth of a full turn, 0x10000, each) ... |
| `Effect_UpdateDelayed` | The every-frame update of an effect that waits before it shows: hidden for its delay (frames, 30 a second), then each frame it places its parts from their ... |
| `Effect_FollowParentAndPlaySound` | The every-frame update of a sound effect that sticks to a character (an animation event starts it, MotEvent_Effect): on its first frame it picks its sound ... |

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
| `EffectJob_StartListedEffects` | Starts up to four room effects at once: for each of the job's values 1 to 4 that is not 0xFF, the effect at that number of the room's effect lists (position ... |
| `EffectJob_SpawnEffectsAtList` | Starts effect 5 at every place of the list the job's first value picks (D_0074E570, with D_24A3E0 places) |
| `EffectJob_SpawnTwoDelayedEffects` | Starts effect 7 at two fixed places (D_0074E580), each waiting the job's second value in frames (30 a second) before it shows |

### [effect_room_lights_and_followers.c](effect_room_lights_and_followers.c)

| Function | What it does |
|---|---|
| `key_value` | Gives a light key's value (Key_Interpolate reads keys through it) |
| `Effect_SpawnInZone` | Starts effect 0x22 at point at, only in scenario 24 (0x18) and only inside a sound area whose id's high byte is 0x43 or 0x44 |
| `Effect_RunSparkStep` | Runs one frame of a drifting spark thing by its action (start, fly or end) through the table jtbl_006D5BE8 |
| `Effect_StepKeyedChannel` | Moves channel ch of light effect p one frame along its n keys from key k: Key_Interpolate gives the value at the channel's frame, which becomes a size ... |
| `Key_Interpolate` | Gives the value at frame of n keys (each a value and the frame it is reached at), on a straight line between the two keys either side; before the first key the ... |
| `Effect_RunOwnerEffectStep` | Runs one frame of an effect that shows only in some rooms, by its action (start, run or end), through the table jtbl_006D81B8 |
| `Effect_ShowIfRoomAllows` | Shows effect e only in scenario 35 (0x23, Below Freezing Point), while event flag 0x40000 of bank 7 is clear and the room has a height listed in D_006D8190; ... |
| `Effect_SpawnSurfaceEffect` | Starts the effect the surface table gives for kind (a splash and the like), on the owner's matrix when there is one and offset by ofs; the owner owns it |
| `Effect_ResetScaleAndColour` | Gives a new effect its model and resets its three sizes, its colour and two more values to 1 |
| `Effect_UpdateDelayed` | Runs one frame of an effect that waits before it shows: hidden for its delay (timer0, frames), then each frame its parts' poses are read and the changed ones ... |
| `Effect_FollowParentAndPlaySound` | Runs one frame of an effect that follows a character: on its first frame it picks its start by whether the target is a player, or frees itself when it has no ... |
| `Effect_WaitThenStart` | Runs one frame of an effect's start delay: counts timer0 (frames) down, then switches to its simple update (Effect_UpdateSimple) and runs it at once |

### [effect_sample_part_channel11.c](effect_sample_part_channel11.c)

| Function | What it does |
|---|---|
| `Effect_InitSpinningParticle` | Starts a spinning particle (action 0 of its update): shown, with random spin speeds, 5 frames before it fades, and a drift: variant 0 sideways 5 game units a ... |
| `Effect_Release` | Frees an effect's parts and gives the effect back to the pool when it ends (an effect's last action) |
| `Effect_ReleaseCopyB` | Frees an effect's parts and gives the effect back to the pool when it ends (an effect's last action) |
| `Effect_ReleaseCopyC` | Frees an effect's parts and gives the effect back to the pool when it ends (an effect's last action) |
| `Effect_SamplePartChannel11` | Reads every type-11 channel of an effect piece at the owner's frame and keeps one minus its value over 16, times scale, as the piece's size |
| `Effect_StartOwnerEffect` | Starts effect 0x23 on a character when its motion's effect event says so (MotEvent_Effect) |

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
| `Effect_UpdateThenFadeOut` | Runs one frame of an effect that shows, waits, then fades: after its delay its parts' poses are read until its time runs out; then it waits timer3 frames and ... |
| `Effect_UpdateTumblingFragment` | Runs one frame of a tumbling fragment (ceiling debris and the like): after its delay it starts in a random direction with three random spins, then moves and ... |
| `Effect_SpawnUnderOwnerPeriodically` | Runs one frame of the poison cloud a poisoned character gives off (Effect_NewPoisonEffect): while its owner has status bit 2 (poisoned) and is in our room, it ... |

### [effect_scattered_fragment_and_owner_joint.c](effect_scattered_fragment_and_owner_joint.c)

| Function | What it does |
|---|---|
| `Effect_UpdateScatteredFragment` | Moves a scattered fragment (a flying chip or spark) one frame: it spins, moves by its speed and speeds up |
| `func_005BD7D0` | Runs the owner-joint effect's current step from its step table (jtbl_0071A330: Effect_PlaceOnOwnerJoint, Effect_UpdateParts, then the end step) |
| `Effect_PlaceOnOwnerJoint` | The first step of an effect that sits on a joint of the character it follows: it puts the effect on joint unk4 of the character's model, offset by the table's ... |

### [effect_spark_start_f1.c](effect_spark_start_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_InitSpark` | Starts a drifting spark: it shows at its start point with two random spins, rises at 5 game units a frame, drifts sideways at random (up to 3.5 game units a ... |

### [effect_spawns_and_flash_f2.c](effect_spawns_and_flash_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnForEnemy` | Starts the effects of an enemy's death or arrival, by its type |
| `Effect_SpawnRolledFragment` | Starts a fragment, rolled from the eight of a set, that is thrown any way and falls |
| `Task_FlickerLightThenFade` | Flickers a light until its character's motion comes to one of three, then fades it out over a third of a second and ends |

### [effect_spawns_by_kind_f2.c](effect_spawns_by_kind_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnAtBoneByKind` | Starts the effect of number n for its owner, at its place from a bone; effects 10 and 14 are left out online under rule 1 |
| `Effect_SpawnTintedGlintInTurn` | Starts one of three glints by chance at a place, tinted, and works out how long until the next of three turns |
| `Char_SetPulseLight` | Lights a character brighter and darker again over 14 frames, in the colour of its pulse |

### [effect_texture_offsets_and_spinners.c](effect_texture_offsets_and_spinners.c)

| Function | What it does |
|---|---|
| `Effect_SampleTextureOffsets` | Gives a scene effect its texture offsets for this frame: reads the u and v channels (kinds 9 and 10) of a track group at the effect's time, each key value over ... |
| `Effect_SpawnSurfaceEffectAtBone` | Starts surface effect kind (dust, a splash) on the floor under a model's bone (moved by rot when given): in mode 0 only on a kind 0x81 floor, in mode 1 on any ... |
| `Effect_UpdateFallingSpinner` | Runs one frame of a falling, spinning effect: it waits a random 0 to 4 frames, then turns by a fixed random step (up to 0x800 of 0x10000 a turn a frame) while ... |
| `Effect_UpdateTrailAfterParent` | Runs one frame of a trail: while the effect it follows is alive and of kind 0xF it copies its matrix and place and adds effect 0x10 there each frame; then it ... |
| `Effect_UpdateSimple` | Runs one frame of a simple effect: on its first frame it is placed at its offset (with a random heading when bit 0x80 is set); then its parts' poses are read ... |
| `Effect_UpdateThenFadeOnEventFlag` | Runs one frame of an effect that stays until an event flag is set (the flag number in timer3, bank 6): then it plays sound 0xC4 and fades out faster and faster ... |

### [effect_update_fog_flash_f1.c](effect_update_fog_flash_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateFogFlash` | Runs the room flash for one frame |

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

Drafts that do not match the game yet: `Effect_SpawnCharacterSplashes`.

### [effects_f2.c](effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateOnJoint` | Runs one frame of an effect fixed to a joint of its character (the model works and joint effects call it): it takes the joint's matrix (kind 3: only its ... |
| `func_0055FC40` | Runs one frame of a falling effect by its action, through jtbl_007179C8: 0 func_0055FC60 (set up), 1 Effect_WaitThenFall, 2 Effect_UpdateFalling |
| `func_0055FC60` | Sets a falling effect up (its action 0): hidden, on to action 1; with a count in byte 5 it is shrunk by a fifth for each and gets bit 0x100 of unk23E |
| `Effect_WaitThenFall` | Runs action 1 of a falling effect: counts timer0 (frames) down; when it runs out the effect shows and starts to fall (action 2, Effect_UpdateFalling) |
| `Effect_ReturnToPool` | Gives effect e back to the pool |
| `func_00563720` | Runs one frame of a drifting spark by its action, through jtbl_00717CE8: 0 func_00563740 (start), 1 Effect_UpdateDriftingFragment, 2 Effect_Release |
| `func_00563740` | Starts a drifting spark (File 1's Effect_InitSpark): shown at its start with two random spins, for 5 frames before it fades |
| `Effect_UpdateDriftingFragment` | Moves a drifting spark or fragment one frame: it turns, moves and speeds up; after its life it fades out, and it ends (action 2, hidden) when it has faded or ... |
| `Effect_ResetModelAndScale` | Gives a new effect its model and resets its three sizes, its colour, two more values and the diagonal of its matrix to 1 |
| `Effect_AdjustPartFade` | Fades an effect's parts by adding delta to each of their channels, kept between 0 and 1 (0 gone, 1 full) |

### [effects_of_hits_and_sprays_f2.c](effects_of_hits_and_sprays_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_HitOnRandomBodyPart` | Shows a hit: its effect at one of four bones picked by the hit's motion, turned to who did it |
| `Effect_UpdateStepSplashes` | Splashes at five bones of an enemy whenever one goes into the water, or moves fast in it, but not more often than every half second |
| `Effect_UpdateHeldSpray` | Keeps a spray at the muzzle of what a character holds, in four turns, and ends when the character stops |

### [landing_effects_f2.c](landing_effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RustedRods_SpawnLandingEffect` | Starts the effect a falling rusted rod sets off where it lands: in step 1 it counts its timer down (frames, 30 a second), then starts surface effect 6 on the ... |

Made by `tools/signs.py`.
