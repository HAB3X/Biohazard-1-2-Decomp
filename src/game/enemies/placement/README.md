# Placement

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **placement**

**This folder:** Placing the room's enemies, and running them every frame.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cutscene_actor.c](cutscene_actor.c)

| Function | What it does |
|---|---|
| `ScriptedEnemy_Update` | Runs an actor owned by a cutscene: shows it on step 1, switches to action 0x23 when flagged, steps its scripted translation and yaw over moveFrames, and ... |

### [enemy_set_route_walk_f2.c](enemy_set_route_walk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_WalkFixedRoute` | Once in a while: takes a set to the next point of its room, or to the next room of the route when there is none left |

### [placement.c](placement.c)

| Function | What it does |
|---|---|
| `Enemy_Alloc` | Takes a free enemy from the pool, clears it and links it first in the list (last with back) |
| `Enemy_LoadAssets` | Loads the textures, model and motions of an enemy's type for its model slot |
| `Session_IsOfflineGame` | Tells whether this is an offline game (a one-line wrapper of is_session_offline) |
| `Placement_CreateRoomEnemies` | Creates the enemies of the room the players have entered from its enemy sets, loading their assets and sounds, and the enemies other players' consoles have ... |
| `Enemy_LoadTargetPriorities` | Copies the four numbers that say which players an enemy prefers to target from the table, by its enemy set's row and its choice |
| `Enemy_SetUpFromSet` | Sets an enemy up from its enemy set: health, place and direction, size, target and the numbers that say how it behaves |

Drafts that do not match the game yet: `Enemy_UpdateAll`.

### [placement_alloc_f2.c](placement_alloc_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_Alloc` | Takes a free enemy from the pool, clears it and links it first in the list (last with back) |

### [placement_create_f2.c](placement_create_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `is_set_wanted` | Whether the event flag an enemy set waits for is set |
| `Placement_CreateRoomEnemies` | Creates the enemies of the room the players have entered from its enemy sets, loading their assets and sounds, and the enemies of the types that go from room ... |

### [placement_draw_f1.c](placement_draw_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_DrawAll` | Draws each visible enemy within its draw distance and marks the others as not drawn |

### [placement_draw_f2.c](placement_draw_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemies_DrawAll` | Draws the room's enemies: runs the draw function of each active, visible one that is not off screen, and notes which were drawn |

### [placement_enemy_list.c](placement_enemy_list.c)

| Function | What it does |
|---|---|
| `Enemy_FindRouteIndex` | Stores the position of the enemy's room in its route list, or -1 when it has no route |

Drafts that do not match the game yet: `Placement_LoadEnemyList`.

### [placement_frame_f2.c](placement_frame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_EmptyPool` | Empties the enemy pool: clears the 50 enemies, lists them all as free and leaves none in use |
| `Placement_SetUpRoomEnemies` | Sets up the room's enemies once the room has loaded: Room_FinishLoading calls it where File 1 calls Placement_CreateRoomEnemies |
| `Enemy_MarkBeatenSets` | Marks each enemy set whose scene flag is up and whose enemy has no health left or is down as beaten, in a table of bits |
| `Enemy_GetBitMask` | Returns the mask with bit n set |

### [placement_pool.c](placement_pool.c)

| Function | What it does |
|---|---|
| `Enemy_EmptyPool` | Empties the enemy pool: clears the 50 enemies, lists them all as free and leaves none in use |

### [placement_save_room.c](placement_save_room.c)

| Function | What it does |
|---|---|
| `Enemy_SaveRoomToSets` | Leaving a room (not as a guest online): each enemy's place, health and target go back into its enemy set, for when the room is entered again |
| `Enemy_AllocModelNode` | Allocates an enemy node for a cutscene or scripted prop, loads its textures and model, shows all of its parts, and starts the phase-fraction task for kind 0x1B ... |

### [placement_script_flags.c](placement_script_flags.c)

| Function | What it does |
|---|---|
| `Room_ApplyScriptFlagRow` | Goes through row n of the table the room's messages start with: eight script flags, each switched on (bit 15 set), off, or left (0xFFFF) |
| `set_or_clear_auxiliary_spk_bit` | Switches script flag n on or off |

### [sight_and_turning.c](sight_and_turning.c)

### [update_slots_f1.c](update_slots_f1.c)

**File 1 only.**

### [update_slots_f2.c](update_slots_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
