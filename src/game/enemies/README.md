# Enemies

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **enemies**

**This folder:** One folder or file per enemy, and what they share.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [alpha_hunter/](alpha_hunter) | Alpha hunter, MA-124 (type 22) | 124 |
| [caterpillar/](caterpillar) | Giant caterpillar (type 10) | 81 |
| [cocoon/](cocoon) | Moth cocoon holding a victim (type 38) | 9 |
| [common/](common) | What enemies share: distances, picking a target, getting up again | 60 |
| [common_update/](common_update) | Turning, timers and which machine runs an enemy online | 128 |
| [crow/](crow) | Crow (type 5) | 90 |
| [crowd/](crowd) | Flat zombies that fill out crowds (type 17) | 3 |
| [dog/](dog) | Cerberus, the zombie dog (type 2) | 97 |
| [g_mutant/](g_mutant) | G-Mutant (type 29) | 72 |
| [gamma_hunter/](gamma_hunter) | Gamma hunter (type 23) | 61 |
| [giant_bee/](giant_bee) | Giant bee (type 6) | 107 |
| [giant_moth/](giant_moth) | Giant moth (type 9) | 36 |
| [giant_spider/](giant_spider) | Giant spider (type 7) | 90 |
| [leechman/](leechman) | Leechman (type 27) | 65 |
| [licker/](licker) | Licker (type 0) | 132 |
| [neptune_shark/](neptune_shark) | Mutant shark Neptune (type 26) | 22 |
| [placement/](placement) | Placing the room's enemies, and running them every frame | 22 |
| [queen_leech/](queen_leech) | Queen leech (type 19) | 42 |
| [rat/](rat) | Rat (type 4) | 4 |
| [regis_licker/](regis_licker) | Regis Licker (type 20) | 42 |
| [rusted_rods/](rusted_rods) | Cluster of rusted steel rods (type 56) | 14 |
| [scissortail/](scissortail) | Scissortail (type 36) | 89 |
| [severed_arms/](severed_arms) | Pair of severed arms (type 59) | 40 |
| [targeting/](targeting) | Angles, distances and choosing who to attack | 43 |
| [tentacle_tip/](tentacle_tip) | Severed tentacle tip (type 55) | 57 |
| [thanatos/](thanatos) | Thanatos Tyrant (type 43) | 64 |
| [type_30/](type_30) | Enemy type 30, not identified | 63 |
| [type_58/](type_58) | Enemy type 58, not identified | 17 |
| [type_60/](type_60) | Enemy type 60, not identified | 13 |
| [zombie/](zombie) | Zombie (type 1) | 644 |

## Files here

### [default_enemy_f1.c](default_enemy_f1.c)

**File 1 only.** Fallback for every type without its own code.

| Function | What it does |
|---|---|
| `start_motion_0x64_then_advance` | Runs, for one frame, an enemy whose type has no update of its own: on its first frame it is shown and starts animation 0x64 (number 100); after that the ... |

### [enemies.c](enemies.c)

| Function | What it does |
|---|---|
| `QueenLeech_AttachAtBone` | Puts an object on bone 17 of the Queen Leech, turned as the bone is |

### [enemies_f2.c](enemies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ApplyTiltAndMoveByType` | Runs the "tilt to the surface and move" function of an enemy that walks on walls: the licker, the giant bee, the giant spider or the scissortail |
| `Enemy_HideByType` | Hides an enemy and writes its type's hidden step (the step of its hiding action it waits in, plus one), so that its own code knows how to bring it back: zombie ... |
| `EnemySet_ApplyToEnemy` | Brings an enemy up to date from the room's record of it, when a player comes into a room |
| `Enemy_RunStepWhileTargetInMotionB0` | The zombie's first kind of grab in File 2 (action 2, step 0): runs the grab's piece it is in while the character it holds still shows it is held by an enemy |
| `Enemy_IsInListedTypes` | Returns 1 when the enemy in row idx of the room's record is one of eleven listed types, 0 when not |

### [knockback_pairs.c](knockback_pairs.c)

### [knockback_pairs_f1.c](knockback_pairs_f1.c)

**File 1 only.**

### [knockback_pairs_f2.c](knockback_pairs_f2.c)

**File 2 only.**

### [low_detail_zombie.c](low_detail_zombie.c)

Low-detail zombie (type 37).

| Function | What it does |
|---|---|
| `CrowdProp_DrawSwayGroup` | Draws every swaying figure of one crowd |
| `LowZombie_DrawCrowd` | Draws every simple zombie of one crowd |

### [low_detail_zombie_f1.c](low_detail_zombie_f1.c)

**File 1 only.** Low-detail zombie (type 37).

| Function | What it does |
|---|---|
| `Crowd_TakeRecord` | Takes the next free record of the 32 that the simple zombies share, clears it and writes its type in |
| `Crowd_PickRandomPointAhead` | Picks a random point ahead: 0.3 to 0.99 of "radius" away, in the direction "heading". In: heading; radius |
| `LowZombie_UpdateCrowd` | Runs one crowd of simple zombies for one frame |

### [low_detail_zombie_sway_f1.c](low_detail_zombie_sway_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `LowZombie_SwayAndWander` | Moves the far-off zombie figures of one crowd for a frame: each sways through its animation and, now and then, shuffles a little way toward a new spot |

Made by `tools/signs.py`.
