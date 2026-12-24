# Common

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **common**

**This folder:** What enemies share: distances, picking a target, getting up again.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_dispatch_f1.c](action_dispatch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SlidingModel_Run` | Runs the sliding model for one frame |
| `SlidingModel_Init` | Action 0: sets the sliding model up, over two frames |

### [animation_speeds.c](animation_speeds.c)

### [common.c](common.c)

| Function | What it does |
|---|---|
| `Enemy_GetPlayerDistance` | Returns how far a player is from an enemy, from the table |
| `Enemy_MeasurePlayerDistance` | Returns how far a player is from an enemy, on the flat |
| `Enemy_GetBearingToPlayer` | Returns the direction from an enemy to a player, as a direction in the room (the table's angle, turned half a turn) |
| `Enemy_GetPlayerAngleFromFacing` | Returns the direction from an enemy to a player, counted from the way the enemy faces (0: straight ahead) |
| `Enemy_GetRawPlayerAngle` | Returns the table's own angle for a player and an enemy: the direction from the player to the enemy, the opposite of Enemy_GetBearingToPlayer |
| `Enemy_IsPlayerHidden` | Returns 1 when something hides a player from an enemy, 0 when not (from the table) |
| `Enemy_GetNpcDistance` | Returns how far a partner (NPC) is from an enemy, from the table |
| `Enemy_MeasureNpcDistance` | Returns how far a partner (NPC) is from an enemy, on the flat: as Enemy_MeasurePlayerDistance does for a player |
| `Enemy_GetNpcAngleFromFacing` | Returns the direction from an enemy to a partner (NPC), counted from the way the enemy faces |
| `Enemy_GetAngleToPlayerOrOverride` | Returns the direction from an enemy to a partner (NPC), counted from the way the enemy faces; an enemy with flag 0x80 set gets its own kept target angle instead |
| `Enemy_UpdateTargetRelation` | Brings an enemy's distance and direction to its target up to date, from the tables |
| `Enemy_MeasureTargetDistance` | Returns an enemy's distance to its target, measured with Enemy_MeasurePlayerDistance or Enemy_MeasureNpcDistance |
| `Enemy_GetTargetAngle` | Returns the direction from an enemy to its target, counted from the way the enemy faces |
| `Enemy_TakeCandidateTarget` | Makes whoever an enemy has just touched its target, if that is a player or a partner |
| `test_actor_target_floor_bit_clear` | Tells whether an enemy and its target both stand on floor whose number has bit 0 clear |
| `GammaHunter_Update` | Runs a gamma hunter (enemy type 23) for one frame |
| `GammaHunter_Init` | Action 0: sets a gamma hunter up |

### [common_f2.c](common_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunMotionEvents` | Runs the "animation events" of one enemy: the sounds and effects tied to frames of its animations (a footstep, a growl) |
| `Enemy_PlayLoopingMotion` | Plays animation 0x64 over and over: piece 0 starts it, piece 1 keeps it going |

### [draw_values_f1.c](draw_values_f1.c)

**File 1 only.**

### [draw_values_f2.c](draw_values_f2.c)

**File 2 only.**

### [enemy_action_steps_f2.c](enemy_action_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_GoToNearestItem` | Sends an enemy to the nearest item lying on the floor |
| `Enemy_RunAction` | Runs the enemy's action for one frame |
| `Enemy_PickActionByTarget` | Chooses the enemy's next action from where its target is |
| `Enemy_WakeHiddenEnemy` | A variant 2 enemy wakes a hidden one |

### [enemy_fall_and_reappear_f2.c](enemy_fall_and_reappear_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_PauseTickEndAtZero` | A zombie's pause: it stands and plays its animation until the pause is over |
| `Enemy_FallToFloorAction` | An enemy drops down to the floor |
| `Enemy_ReappearAction` | An enemy that was killed comes back |

### [fall_fade_wait_f2.c](fall_fade_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunFallAction` | An enemy falls to the floor |
| `Enemy_RunFadeOutAction` | An enemy fades out |
| `Enemy_IdleRandomMotion` | An enemy idles, playing one of two animations (5 or 0x1B) picked at random, until it finds a target |

### [motion_change.c](motion_change.c)

| Function | What it does |
|---|---|
| `Actor_CountDownMoveDistance` | Counts down the distance an enemy has left to move, by how far its animation moved it this frame |
| `Model_RestoreTrackIds` | Gives each part of an enemy's model its number back from the table D_006D7330 (36 parts, or 73 for form 1) |
| `func_005A1680` | Clears the number (at 0xC6) of each model part that one animation uses |
| `Actor_KeepMotion` | Keeps an enemy playing one animation: starts it (blending over 10 frames) if another is playing, otherwise moves it on by one frame |
| `RustedRods_GetOwnerMotionCode` | Returns a code for the animation the Queen Leech is playing, for the rusted rods to copy: 3 for 0xD2, 4 for 0xD3, 2 for 0xD4, 5 for 0xCA, 0 for any other |

### [motion_events.c](motion_events.c)

| Function | What it does |
|---|---|
| `Enemy_RunMotionEvents` | Runs the animation events of one enemy, by its type |
| `Enemy_PlaySoundAtFrame` | Plays a sound from the enemy when its animation passes a frame |
| `Enemy_PlayVariedSoundAtFrame` | Plays a sound from the enemy, or a variation of it, when its animation passes a frame |
| `Enemy_SpawnFloorEffectAtFrame` | Makes a splash, or another effect on the floor, under one part of the enemy's body when its animation passes a frame |
| `Enemy_PlayEitherSoundAtFrame` | Plays one of two sounds from the enemy when its animation passes a frame |
| `Enemy_FireShotAtFrame` | Fires a shot from the enemy when its animation passes a frame |
| `set_flag_or_sound_on_frame_crossing` | Switches an enemy's attack on or off when its animation passes a frame |
| `Enemy_SelectDoorModelAtFrame` | Starts the program of the enemy's door model when its animation passes a frame (for an enemy that opens a door) |
| `start_bank_sound_unless_action_3_or_4` | Plays an enemy's attack sound ("sound", from sound table 1) when its animation passes a frame, unless the enemy is hurt or down (action 3 or 4) |
| `Enemy_PlaySoundAtPointAtFrame` | Plays a sound at a place in the room when the enemy's animation passes a frame |

### [motion_events_f2.c](motion_events_f2.c)

**File 2 only.**

### [motion_events_unidentified_enemy_f2.c](motion_events_unidentified_enemy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy32_PlayMotionEvents` | Plays the sounds, camera shakes and attacks of enemy type 32's animations |

### [player_bearings.c](player_bearings.c)

| Function | What it does |
|---|---|
| `Enemy_GetPlayerAngleOrOverride` | Returns the direction of a player from an enemy, counted from the way the enemy faces |
| `Enemy_IsHiddenFromPlayer` | Returns 1 when an enemy is hidden from a player (something stands between them), 0 when not |
| `Enemy_PlayLoopingMotion` | Plays animation 0x64 over and over: piece 0 starts it, piece 1 keeps it going |

### [saved_pose_checks.c](saved_pose_checks.c)

| Function | What it does |
|---|---|
| `Crow_CheckSavedPose` | The crow's check (table place 5) |
| `GammaHunter_CheckSavedPose` | The gamma hunter's check (table place 23) |
| `Enemy16_CheckSavedPose` | The check of enemy type 16 (not identified yet; table place 16): the same as GammaHunter_CheckSavedPose |
| `Enemy32_CheckSavedPose` | The check of enemy type 32 (not identified yet; table place 32): as GammaHunter_CheckSavedPose, but for steps 0 to 7, 9, 11 to 14 and 17, and the place always ... |
| `Dog_CheckSavedPose` | The dog's check (table place 2; place 65 uses it too): as GammaHunter_CheckSavedPose, for steps 0 to 7 |
| `Enemy30_CheckSavedPose` | The check of enemy type 30 (src/game/enemies/type_30; table place 30): the same as Dog_CheckSavedPose |
| `GammaHunter_EnterStep8` | The gamma hunter starts moving to its saved pose: action 1, step 8 (place 23 of gEnemySlideStarts) |
| `Crow_EnterStepD` | The crow starts moving to its saved pose: action 1, step 13 (place 5 of gEnemySlideStarts) |
| `TentacleTip_CheckSavedPose` | The tentacle tip's check (table place 55): as GammaHunter_CheckSavedPose, for steps 0 to 8 |
| `TentacleTip_EnterStep9` | The tentacle tip starts moving to its saved pose: action 1, step 9 (place 55 of gEnemySlideStarts) |

### [set_route_start.c](set_route_start.c)

| Function | What it does |
|---|---|
| `Enemy_RunActionByParity` | Runs one frame of an enemy that has two actions (the table D_0023B018): even action numbers run the first, odd ones the second |

Made by `tools/signs.py`.
