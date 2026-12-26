# Common

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **common**

**This folder:** What enemies share: distances, picking a target, getting up again.

## How it works

- **In the game:** what most enemies do alike: noticing how far away the players and partners are, keeping a target, getting up again.
- **How:** helpers that every enemy's steps call: distances and directions to the players and NPCs, a "saved pose" (a place, a heading and the action and step it was in) an enemy glides back to, and the animation events that play a footstep sound, a splash or a shot on set frames.
- **Not worked out yet:** enemy type 32 has animation events here; a fan's notes call it the elephant, which is not checked.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actor_motion_by_layout_f2.c](actor_motion_by_layout_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Motion_IsLayoutCompatible` | Whether motion n is made for the smaller skeleton of a character's or an npc's model (or there is none) |
| `Model_ClearBonePartsForMotion` | Takes the track number from each part of t's model that motion n lists |
| `Model_RestoreBoneParts` | Gives each part of t's model its track number again |
| `advance_motion_with_temp_track_ids` | Advances the actor's motion by tick frames on every track |
| `find_motion` | The id of a motion in a set; bit 0x8000 asks for the first track of a set of whole motions |
| `Motion_StartWithLayout` | Starts a motion on every track of the actor, blended in over blend frames, and notes where each one loops |

### [animation_speeds.c](animation_speeds.c)

### [common.c](common.c)

| Function | What it does |
|---|---|
| `Enemy_GetPlayerDistance` | Returns how far a player is from an enemy, in game units, from the table |
| `Enemy_MeasurePlayerDistance` | Returns how far a player is from an enemy, on the flat |
| `Enemy_GetBearingToPlayer` | Returns the direction from an enemy to a player, as a direction in the room (65536 a full turn) |
| `Enemy_GetPlayerAngleFromFacing` | Returns the direction from an enemy to a player, counted from the way the enemy faces (0: straight ahead) |
| `Enemy_GetAngleFromPlayer` | Returns the direction from a player to an enemy, as the table keeps it: the opposite of Enemy_GetBearingToPlayer |
| `Enemy_IsPlayerHidden` | Returns the table's "hidden" mark for a player and an enemy: 1 when something hides the player from the enemy, 0 when not (the code that fills the table ... |
| `Enemy_GetNpcDistance` | Returns how far a partner (NPC) is from an enemy, in game units, from the partners' table (gNpcRelations) |
| `Enemy_MeasureNpcDistance` | Returns how far a partner (NPC) is from an enemy: from the partners' table, or, for an enemy that flies or climbs (its switches, enemyFlags, have 0x40 on: ... |
| `Enemy_GetNpcAngleFromFacing` | Returns the direction from an enemy to a partner (NPC), counted from the way the enemy faces |
| `Enemy_GetNpcAngleOrKept` | Returns the direction from an enemy to a partner (NPC), counted from the way the enemy faces; an enemy whose switches (enemyFlags) have 0x80 on gets the angle ... |
| `Enemy_UpdateTargetRelation` | Brings an enemy's distance and direction to its target up to date, from the tables |
| `Enemy_MeasureTargetDistance` | Returns an enemy's distance to its target, measured with Enemy_MeasurePlayerDistance or Enemy_MeasureNpcDistance |
| `Enemy_GetTargetAngle` | Returns the direction from an enemy to its target, counted from the way the enemy faces |
| `Enemy_TakeTouchedAsTarget` | Makes whoever an enemy has just touched its target, if that is a player or a partner |
| `Enemy_BothOnUnmarkedFloor` | Tells whether an enemy and its target both stand on unmarked floor: each floor of a room has a number (floorId), and an odd number marks the floor |
| `GammaHunter_Update` | Runs a gamma hunter (enemy type 23) for one frame |
| `GammaHunter_Init` | Action 0: sets a gamma hunter up |

### [common_f2.c](common_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunMotionEvents` | Runs the "animation events" of one enemy: the sounds and effects tied to frames of its animations (a footstep, a growl) |
| `Enemy_PlayLoopingMotion` | Plays motion 0x64 (100; enemy motion numbers start at 0x64, so it is the enemy's first motion) over and over |

### [draw_values_f1.c](draw_values_f1.c)

**File 1 only.**

### [draw_values_f2.c](draw_values_f2.c)

**File 2 only.**

### [enemy_action_steps_f2.c](enemy_action_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_GoToNearestItem` | Sends an enemy to the nearest item lying on the floor, to eat it |
| `Enemy_RunAction` | Runs action 5, the enemy hidden and waiting to come back, for one frame |
| `Enemy_PickActionByTarget` | Chooses the enemy's next action from where its target is: attack when it can reach, else turn, wait or chase |
| `Enemy_WakeHiddenEnemy` | A variant 2 enemy wakes a hidden one |

### [enemy_fall_and_reappear_f2.c](enemy_fall_and_reappear_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_PauseTickEndAtZero` | A zombie's pause: it stands and plays its animation until the pause is over |
| `Enemy_FallToFloorAction` | An enemy drops down to the floor |
| `Enemy_ReappearAction` | An enemy that was killed comes back |

### [enemy_run_knockbacks_f2.c](enemy_run_knockbacks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunKnockbacks` | Runs the two knockbacks of an enemy: after a short wait the part tips away from the blow, then comes back over some frames |

### [enemy_update_all_f2.c](enemy_update_all_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_UpdateAll` | Runs every enemy that is there for a frame, keeps what is marked of its set, and turns it back when its time is over |

### [fall_fade_wait_f2.c](fall_fade_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunFallAction` | An enemy's drop: its height follows its up-down speed, which keeps turning upward |
| `Enemy_RunFadeOutAction` | An enemy fades out |
| `Enemy_IdleRandomMotion` | An enemy stands idle, playing one of two idle animations (numbers 5 and 0x1B) picked at random, until it notices someone to go after |

### [motion_change.c](motion_change.c)

| Function | What it does |
|---|---|
| `Actor_CountDownMoveDistance` | Counts down the distance an enemy has left to move, by how far its animation moved it this frame |
| `Model_RestoreBoneParts` | Gives each bone of an enemy's model back the number of the model part it belongs to, from the table gBonePartNumbers (36 bones, or 73 when the enemy's form is ... |
| `Model_ClearBonePartsForMotion` | Clears the part number (EmBone.id, at 0xC6) of each bone of the model that one animation moves, so those bones are no longer tied to their model part ... |
| `Actor_KeepMotion` | Keeps an enemy playing one animation: starts it (fading over 10 frames from the old one) if another is playing, otherwise moves it on by one frame |
| `RustedRods_GetOwnerMotionCode` | Returns a code for the animation the Queen Leech is playing, for the rusted rods to copy: 3 for 0xD2, 4 for 0xD3, 2 for 0xD4, 5 for 0xCA, 0 for any other |

### [motion_events.c](motion_events.c)

| Function | What it does |
|---|---|
| `Enemy_RunMotionEvents` | Runs the animation events of one enemy, by its type |
| `Enemy_PlaySoundAtFrame` | Plays a sound from the enemy when its animation passes a frame (a footstep, a growl) |
| `Enemy_PlayVariedSoundAtFrame` | Plays a sound from the enemy, or a variation of it, when its animation passes a frame |
| `Enemy_SpawnFloorEffectAtFrame` | Makes a mark on the floor (a splash or dust) under one part of the enemy's body when its animation passes a frame |
| `Enemy_PlayEitherSoundAtFrame` | Plays one of two sounds from the enemy, picked by the floor it stands on, when its animation passes a frame (a footstep that sounds different on some floors) |
| `Enemy_FireShotAtFrame` | Fires a shot from the enemy when its animation passes a frame |
| `Enemy_SetAttackAtFrame` | Switches an enemy's attack on or off when its animation passes a frame, so that a swing hurts only during the frames the animation list sets |
| `Enemy_StartDoorModelAtFrame` | Makes a door move when the enemy's animation passes a frame (for an enemy that opens a door): the door's model, which the enemy keeps while it stands at the ... |
| `Enemy_PlaySoundUnlessHurtAtFrame` | Plays a sound from the enemy ("sound", its number in sound bank 1, one of the game's numbered sets of sounds) when its animation passes a frame, unless the ... |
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
| `Enemy_IsHiddenFromPlayer` | Returns 1 when an enemy is hidden from a player (the table of who is where marks it hidden), 0 when not |
| `Enemy_PlayLoopingMotion` | Plays motion 0x64 (100; enemy motion numbers start at 0x64, so it is the enemy's first motion) over and over |

### [saved_pose_checks.c](saved_pose_checks.c)

| Function | What it does |
|---|---|
| `Crow_CheckSavedPose` | The crow's saved-pose check (type 5): whether the crow can slide to its saved pose |
| `GammaHunter_CheckSavedPose` | The gamma hunter's saved-pose check (type 23): whether the hunter can slide to its saved pose |
| `Enemy16_CheckSavedPose` | The saved-pose check of enemy type 16 (a fan's notes call type 16 the Gnew; not checked): whether it can slide to its saved pose |
| `Enemy32_CheckSavedPose` | The saved-pose check of enemy type 32 (a fan's notes call type 32 the elephant; not checked): whether it can slide to its saved pose |
| `Dog_CheckSavedPose` | The dog's saved-pose check (type 2; type 65, an enemy type not identified yet, uses it too): whether the dog can slide to its saved pose |
| `Enemy30_CheckSavedPose` | The saved-pose check of enemy type 30 (which enemy that is is not known yet; its code is in src/game/enemies/type_30): whether it can slide to its saved pose |
| `GammaHunter_StartSlideToSavedPose` | The gamma hunter starts sliding to its saved pose: it goes to step 8 of action 1, its slide step |
| `Crow_StartSlideToSavedPose` | The crow starts sliding to its saved pose: it goes to step 13 of action 1, its slide step |
| `TentacleTip_CheckSavedPose` | The saved-pose check of the severed tentacle tip (type 55: the tip of a cut-off tentacle, which moves as an enemy of its own): whether it can slide to its ... |
| `TentacleTip_StartSlideToSavedPose` | The tentacle tip starts sliding to its saved pose: it goes to step 9 of action 1, its slide step |

### [sliding_model_f1.c](sliding_model_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SlidingModel_Run` | Runs the sliding model for one frame: it cannot be hit, then its current action runs (gSlidingModelActions) |
| `SlidingModel_Init` | Action 0: sets the sliding model up, over two frames |

Made by `tools/signs.py`.
