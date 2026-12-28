# Placement

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **placement**

**This folder:** Placing the room's enemies, and running them every frame.

## How it works

- **In the game:** the enemies you meet when you come into a room, and the ones still there when you come back.
- **Data:** `placement_enemy_list.c` reads the scenario's enemy list into the scenario's enemy sets (`gEnemySets`, 256 rows of 0x60 bytes). The list is the `.emd` file: 96-byte records with the type, the variant, the place, the group, the pattern bits (one of four patterns, A to D, is picked when a scenario starts) and the difficulty bits; a record is kept only when both match (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)).
- **How:** when players come into a room, the enemies of that room are made from its sets (`placement_create_f2.c`); each frame each enemy's update runs from a table by type (`update_slots_f2.c`). When the players leave, the enemies are written back into the sets (`placement_save_room.c`).
- **Read more:** the `EnemySet` record in [FIELDS.md](../../../../docs/FIELDS.md).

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
| `Enemy_LoadTargetPriorities` | Gives an enemy the order in which it tries the four players as targets, from the target-order table D_006FB4E0 |
| `Enemy_SetUpFromSet` | Sets an enemy up from its row in the room's record |
| `Enemy_UpdateAll` | Runs every enemy in the room for one frame |

### [placement_alloc_f2.c](placement_alloc_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_Alloc` | Takes a free enemy from the pool, cleared, and adds it to the list of enemies in use |

### [placement_create_f2.c](placement_create_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `is_set_wanted` | Returns not 0 when set flag n is set (gWorldState.setFlags: one yes/no mark per enemy set, kept by the story): the row with that flag takes part |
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
| `Placement_LoadEnemyList` | Loads the scenario's list of enemies and fills the room's record from it |
| `Enemy_FindRouteIndex` | Finds where an enemy's own room comes in the list of rooms of its route (the rooms an enemy that follows the players walks through), and keeps the answer in ... |

### [placement_frame_f2.c](placement_frame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_EmptyPool` | Empties the enemy pool: clears all 50 enemies, lists them all as free, and leaves none in use |
| `Placement_SetUpRoomEnemies` | Sets up the room's enemies once the room has loaded (Room_FinishLoading calls it): creates them from the room's record, then makes the list of those in use |
| `Enemy_MarkBeatenSets` | Notes which groups of enemies have been beaten |
| `Enemy_GetBitMask` | Returns a number with only one yes/no mark set: mark n (1, 2, 4, 8 and so on: 1 doubled n times) |

### [placement_load_enemy_list_f2.c](placement_load_enemy_list_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Placement_LoadEnemyList` | Loads the scenario's list of enemies and sets up those that belong to the difficulty and to the chance of this game: place, health and way |

### [placement_pool.c](placement_pool.c)

| Function | What it does |
|---|---|
| `Enemy_EmptyPool` | Empties the enemy pool: clears all 50 enemies, lists them all as free, and leaves none in use |

### [placement_save_room.c](placement_save_room.c)

| Function | What it does |
|---|---|
| `Enemy_SaveRoomToSets` | Writes every enemy's place, heading, health, posture and target back into the room's record, so the room is the same when it is entered again |
| `Enemy_AllocModelNode` | Makes a whole enemy for a message (a short scripted scene): takes one from the enemy pool, loads its textures, model and data, shows all its parts at full ... |

### [placement_script_flags.c](placement_script_flags.c)

| Function | What it does |
|---|---|
| `Room_ApplyScriptFlagRow` | Switches up to eight flags, as one row of the table at the start of the room's message file says |
| `set_or_clear_auxiliary_spk_bit` | Switches timer flag n (gTimerRunningBits, set while scenario timer n runs) on (on not 0) or off |

### [sight_and_turning.c](sight_and_turning.c)

### [update_slots_f1.c](update_slots_f1.c)

**File 1 only.**

### [update_slots_f2.c](update_slots_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
