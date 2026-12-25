# Placement

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **placement**

**This folder:** Placing the room's enemies, and running them every frame.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cutscene_actor.c](cutscene_actor.c)

| Function | What it does |
|---|---|
| `ScriptedEnemy_Update` | Runs an enemy that belongs to a scripted scene, for one frame |

### [enemy_set_route_walk_f2.c](enemy_set_route_walk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_WalkFixedRoute` | Once in a while: takes a set to the next point of its room, or to the next room of the route when there is none left |

### [placement.c](placement.c)

| Function | What it does |
|---|---|
| `Enemy_Alloc` | Takes a free enemy from the pool, cleared, and adds it to the list of enemies in use |
| `Enemy_LoadAssets` | Loads what one enemy needs to be drawn: its textures, its model and its animations, each only if the enemy type has one |
| `Session_IsOfflineGame` | Returns 1 when the game is being played offline, 0 when online |
| `Placement_CreateRoomEnemies` | Creates the enemies of the room the players have just come into |
| `Enemy_LoadTargetPriorities` | Gives an enemy the order in which it tries the four players as targets, from the table D_006FB4E0 |
| `Enemy_SetUpFromSet` | Sets an enemy up from its row in the room's record |

Drafts that do not match the game yet: `Enemy_UpdateAll`.

### [placement_alloc_f2.c](placement_alloc_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_Alloc` | Takes a free enemy from the pool, cleared, and adds it to the list of enemies in use |

### [placement_create_f2.c](placement_create_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `is_set_wanted` | Returns not 0 when flag n of the room's record is set: the enemy with that flag takes part |
| `Placement_CreateRoomEnemies` | Creates the enemies of the room the players have just come into |

### [placement_draw_f1.c](placement_draw_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_DrawAll` | Draws the room's enemies |

### [placement_draw_f2.c](placement_draw_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemies_DrawAll` | Draws the room's enemies |

### [placement_enemy_list.c](placement_enemy_list.c)

| Function | What it does |
|---|---|
| `Enemy_FindRouteIndex` | Finds where an enemy's own room comes in the list of rooms of its route, and keeps the answer in its row (unk40); -1 when it has no route or the room is not on ... |

Drafts that do not match the game yet: `Placement_LoadEnemyList`.

### [placement_frame_f2.c](placement_frame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_EmptyPool` | Empties the enemy pool: clears all 50 enemies, lists them all as free, and leaves none in use |
| `Placement_SetUpRoomEnemies` | Sets up the room's enemies once the room has loaded: creates them from the room's record, then makes the list of those in use |
| `Enemy_MarkBeatenSets` | Notes which groups of enemies have been beaten |
| `Enemy_GetBitMask` | Returns a number with only bit n set |

### [placement_pool.c](placement_pool.c)

| Function | What it does |
|---|---|
| `Enemy_EmptyPool` | Empties the enemy pool: clears all 50 enemies, lists them all as free, and leaves none in use |

### [placement_save_room.c](placement_save_room.c)

| Function | What it does |
|---|---|
| `Enemy_SaveRoomToSets` | Writes every enemy's place, heading, health, posture and target back into the room's record, so the room is the same when it is entered again |
| `Enemy_AllocModelNode` | Makes an enemy for a scripted scene or a scripted prop |

### [placement_script_flags.c](placement_script_flags.c)

| Function | What it does |
|---|---|
| `Room_ApplyScriptFlagRow` | Switches up to eight flags, as one row of the table at the start of the room's message file says |
| `set_or_clear_auxiliary_spk_bit` | Switches flag n on (on not 0) or off |

### [sight_and_turning.c](sight_and_turning.c)

### [update_slots_f1.c](update_slots_f1.c)

**File 1 only.**

### [update_slots_f2.c](update_slots_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
