# Enemies

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **enemies**

**This folder:** One folder or file per enemy, and what they share.

## How it works

- **In the game:** every monster, plus a few things the game runs as enemies (the save typewriter, crowds of far-off zombies, the Queen Leech's rods).
- **How:** each enemy type has its own update, picked from the game's tables by type (`placement/`). An enemy keeps its action in `act[0]` and the step of that action in `act[1]`; the update runs the step it is in once a frame (30 frames a second). What all enemies share is in `common/`, `common_update/` and `targeting/`.
- **Data:** each enemy comes from a 96-byte record of the scenario's `.emd` file; its group lets the room's script start it, and a record the script never names never moves (from caprado's notes, not checked against our code; [FORMATS.md](../../../docs/FORMATS.md)).
- **Read more:** [one page per enemy](../../../docs/enemies/README.md), [FOLLOW_ONE_ENEMY.md](../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../docs/VALUES.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [alpha_hunter/](alpha_hunter) | The alpha hunter, MA-124 (enemy type 22): turning to aim at a player, its attacks, and the wait before it appears | 124 |
| [caterpillar/](caterpillar) | The giant caterpillar (enemy type 10): its moves, and the tables it picks its next move from at random | 81 |
| [cocoon/](cocoon) | The moth cocoon that holds a victim (enemy type 38): it hangs there, an event opens it, and it fades away | 9 |
| [common/](common) | What enemies share: distances, picking a target, getting up again | 60 |
| [common_update/](common_update) | What runs for every enemy: turning, timers, and which player's console runs an enemy online | 140 |
| [crow/](crow) | The crow (enemy type 5): crows stand about or fly, and take off and attack when someone stays near them | 90 |
| [crowd/](crowd) | The crowds of far-off zombies: flat pictures of zombies (enemy type 17) that fill out a crowd cheaply | 3 |
| [dog/](dog) | Cerberus, the zombie dog (enemy type 2): how it runs at a player, leaps, bites and bounces off | 97 |
| [g_mutant/](g_mutant) | The G mutant (enemy type 29): its moves, and how long it waits before the next one | 72 |
| [gamma_hunter/](gamma_hunter) | The gamma hunter (enemy type 23): walking its route and going in and out of the water | 61 |
| [giant_bee/](giant_bee) | The giant bee (enemy type 6): it flies, lands on walls and ceilings, swoops past its target and dives to sting | 107 |
| [giant_moth/](giant_moth) | The giant moth (enemy type 9): how it flies, clings to walls and where it can be hit | 36 |
| [giant_spider/](giant_spider) | The giant spider (enemy type 7): it walks on floors, walls and ceilings, attacks, spits, leaps and drops down | 90 |
| [leechman/](leechman) | The Leech Man (enemy type 27): choosing what to do next, and where it stands against its victim | 65 |
| [licker/](licker) | The licker (enemy type 0): how it clings to floors, walls and ceilings, moves between them and attacks | 132 |
| [neptune_shark/](neptune_shark) | The mutant shark Neptune (enemy type 26): its shadow and the shapes a hit is tested against | 22 |
| [placement/](placement) | Placing the room's enemies, and running them every frame | 22 |
| [queen_leech/](queen_leech) | The Queen Leech (enemy type 19), a boss: its moves, the tables it picks them from, and the bursts of its death | 42 |
| [rat/](rat) | The rat (enemy type 4): it appears, then scurries about the room at random, now standing still, now running | 4 |
| [regis_licker/](regis_licker) | The Regis Licker (enemy type 20): what a hit does to it, and its tongue slash aimed up or down at its target | 42 |
| [rusted_rods/](rusted_rods) | The rusted steel rods of the Queen Leech fight (enemy type 56): some follow the Queen Leech, others fall and can hit a player | 14 |
| [scissortail/](scissortail) | The scissortail (enemy type 36): walking its route, turning away, closing in, and dropping from the ceiling | 89 |
| [severed_arms/](severed_arms) | The pair of severed arms (enemy type 59): how they grab a player, let go, and where a hit on them lands | 40 |
| [targeting/](targeting) | Angles, distances and choosing who to attack | 43 |
| [tentacle_tip/](tentacle_tip) | The severed tentacle tip (enemy type 55): it drops in, crawls, clings to a player and falls dead | 57 |
| [thanatos/](thanatos) | The Thanatos Tyrant (enemy type 43): it chases its target, strikes, and follows players from room to room | 64 |
| [type_30/](type_30) | Enemy type 30, probably the small creatures the G mutant lets loose: their moves, attacks, being hurt and dying | 63 |
| [type_58/](type_58) | Enemy type 58; which thing it is, is not known yet. It is an object in the room that the right weapon destroys | 17 |
| [type_60/](type_60) | Enemy type 60; which creature it is, is not known yet. It stays unseen, then appears with a light, a burst and a sound | 13 |
| [zombie/](zombie) | The zombie (enemy type 1): how it walks about, goes for a player, grabs and bites, falls when hit and gets up again | 644 |

## Files here

### [default_enemy_f1.c](default_enemy_f1.c)

**File 1 only.** What the game runs for an enemy type that has no code of its own.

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

### [enemy_brain_steps_f2.c](enemy_brain_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_NoticeBrainTargetA` | Whether the enemy notices its target within range: what Enemy_NoticesIfRunHere gives, 0 if not |
| `Enemy_NoticeBrainTargetB` | Enemy_NoticeBrainTargetA for the second brain, with its own target and its chance at 0xC54 |
| `Enemy_ChaseOrPickStepA` | With a player in sight it goes for that player, one of two ways by chance; else it takes one of 16 steps from a table and how long to go on with it |
| `Enemy_ChaseOrPickStepB` | Enemy_ChaseOrPickStepA for the second brain, with its own table |
| `Thanatos_PickAttackSecondCopy` | On the machine that runs the room: takes one of 16 steps from a table, how long to go on with it, and a wait |
| `Enemy_ResetShapesAndDecide` | Gives the enemy the shadow, hit shape and body sphere of its shape again and has it choose: action 7 when func_00708890 says so, else Enemy_ChaseOrPickStepB |
| `Enemy_RecoverFromHit` | Gives the enemy its shadow, hit shape and body sphere again after a hit, then has it choose |
| `Enemy_IsWayToPointBlockedA` | Whether something stands between the enemy and its saved point (0xD20): tested from `side` and from 40 to the other side of it, 100 up |
| `Enemy_WalkToSavedPoint` | Walks an enemy to its saved point (0xD20) along the room's route, taking the next node when it is within 40 of this one or its time is up, and turns it that way |

### [enemy_dives_and_shapes_f2.c](enemy_dives_and_shapes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StartDiveAtTarget` | Once its motion has ended: the crow dives at its target's chest, 20 units a frame, facing it, and cries (sound 0x10, or 0x11 for the dive that grabs) |
| `Enemy_StartDiveAtTarget` | Crow_StartDiveAtTarget for another flying enemy, with sounds 0xCE and 0xCF |
| `Enemy_StayAtTargetHead` | Moves the enemy to its place at its target's head, 5 units a frame until it is there |
| `Enemy_ChangeShape` | Changes the enemy's shape: its shadow, hit shape, sphere, rates and shown parts, in its set too |
| `Enemy_StepGoBackToSpot` | Goes back to a set spot for 15 seconds, turning to it as it walks (motions 2 and 3); there, or when the time is up, it goes on as func_0070D990 decides |
| `Enemy16_SetStepTimer` | Sets how long an enemy of type 16 goes on with its step of action 1, by chance: 5 to 10 seconds in steps 1 and 4, 1 to 2 in step 2, in step 3 by its posture |
| `Enemy45_GoOnWithMotion` | Goes on with the motion of an enemy of type 45, or starts another one, blended over 10 frames; at once in the steps that must not blend |
| `Enemy45_StepComeBack` | An enemy of type 45 that died: hidden until its set's time is up, then it stands at the room's respawn point with full health and starts action 10 |
| `Enemy_SpawnStepDustAtFrame` | Starts effect 0x92 at the enemy's foot when its motion passes the frame |
| `Actor_IsPlayerInClearLine` | Whether player n is in this room with nothing between them and the actor (10 up) |

### [enemy_hits_and_checks_f2.c](enemy_hits_and_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_TakeHitAndMarkDead` | Takes the damage waiting on an enemy of kind 0x33: sound, hit effect, damage; marks its set dead when it dies |
| `Enemy_StartDeathWithSounds` | Starts an enemy's death at sub-step 0: health to -1 (its set's too), no more hits, three sounds and flag 0x800 of the room; sub-step 0xFF, already dead when ... |
| `Enemy_ReactToHitAndRelease` | Reacts to a hit on an enemy of kind 0xC: whoever hit it is remembered, a grab on it is let go, the hit effect and sound play, a character it holds is released, ... |
| `Enemy_ChooseTurnSide` | Picks the side (act[3], 0 ahead or 1 behind) for the turn an enemy is about to make: from its turn so far in step 4, from the way to the nearest item in step 7 |
| `Zombie_ChooseStepByDoorStatus` | Goes on with the zombie's motion, and picks its next sub-step from the state of the switch of its door: 11 when that is 1 or 6, 7 when it is 2, 3 or 4 |
| `Caterpillar_SpawnEffectWhenWeak` | Once a second, while a caterpillar has a quarter of its health or less, spawns an effect on the floor below its bone 0x14 |
| `Actor_DieFromFlaggedWeapon` | On the machine that runs the room: an actor hit by a weapon with flag 0x10 (or by no weapon, 0xFA and 0xFB) loses all its health at once; weapons 0x41 to 0x44 ... |
| `Enemy_UpdateTouchSounds` | Plays an enemy's sounds as it is touched: sound 0xB when a character touches it, then, two seconds later, one of two by chance |
| `Enemy_RunWithTarget` | Runs an enemy that goes for a target; with no target it does what func_00701FE0 does instead |
| `Enemy_TestViewAndHeadingA` | Returns 1 when the enemy sees its saved point (within 0x6AA4 of straight ahead), 2 when it faces within a quarter turn of the heading it is to stand at, else 0 |
| `Enemy_TestViewAndHeadingB` | The same test again, for another enemy |

### [enemy_type_updates_f2.c](enemy_type_updates_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Vec3_AddTo` | Adds b to a vector |
| `Enemy12_Update` | An enemy of type 12, each frame: how far and which way its target is, a hit on it, the handler of its action, and its pushes |
| `Enemy35_Update` | An enemy of type 35, each frame: how far and which way its target is, a hit on it, the handler of its action, and its pushes |
| `Enemy48_Update` | An enemy of type 48, each frame: keeps where it was, looks at its target, takes a hit, and runs the handler of its action |
| `Enemy35_StepLieDown` | Lying down after a hit: motion 0x12C and sound 7, then it lies still until its time is up and starts action 4, step 1 |
| `Enemy16_StepWaitForGrab` | Reaches out for a second: with a character caught it starts action 2, step 2; with none it goes back to action 1, step 6 |
| `Enemy16_StayAtWaterSurface` | Keeps the enemy at the surface of the water it is in, 158 or 108 below it, and sets how far it reaches: 600 when its target is out of the water |
| `Enemy_PlaceFourOfKind63` | Puts up to four hidden enemies of kind 0x3F side by side at the end of the room, each with the side and row that the tables give, and starts them |
| `Enemy_LinkToKind44` | Starts an enemy that belongs to one of kind 0x2C: takes it as its target with its set and look |
| `Enemy_RunStepAndCountDown` | Runs the handler of the enemy's step; in the first four it takes note of the players, in steps 2 and 3 it picks a target, and at sub-step 0 it gets its body ... |
| `Enemy_StepGetUpAgain` | Gets up again: motion 0x1A, and what is missing of the byte at 0xBBB falls by a tenth, to 25 at least |
| `Thanatos_StepDie` | Dies: takes no more hits, its set is marked dead and motion 0x13 starts; the player who hit it gets the hit |
| `Enemy_StepDropToFloor` | Lets go and falls: motion 0x1C moves it down until it is at the floor, then motion 0x1D ends the fall and its target is told (hand_actor_over_to_target) |
| `Crow_CheckDiveEnd` | A diving crow, each frame: ends the dive when it touches a character, catches one it can hold, is lower than its target's head, or has a wall or the floor in ... |
| `Enemy_CheckDiveEnd` | Crow_CheckDiveEnd for another flying enemy: it stops lower than bone 0xB of its target |
| `TentacleTip_MoveByRoot` | Moves it by its motion's root, turned by its heading and stretched by its scale; in action 2, step 0 by its reach |
| `Zombie_StepLunge` | A lunge: until frame 74 it goes forward by the table's length for its strength; from frame 76 on it can be hit again |
| `Zombie_PickHeadTurn` | Where a zombie turns its head: to its target when track is set and the target is seen within 2000 and not behind, else straight on |

### [knockback_pairs.c](knockback_pairs.c)

### [knockback_pairs_f1.c](knockback_pairs_f1.c)

**File 1 only.**

### [knockback_pairs_f2.c](knockback_pairs_f2.c)

**File 2 only.**

### [low_detail_zombie.c](low_detail_zombie.c)

Far-off zombies drawn as simple walking models (enemy type 37), so a crowd costs little to draw.

| Function | What it does |
|---|---|
| `CrowdProp_DrawSwayGroup` | Draws every swaying figure of one crowd |
| `LowZombie_DrawCrowd` | Draws every simple zombie of one crowd |

### [low_detail_zombie_f1.c](low_detail_zombie_f1.c)

**File 1 only.** Far-off zombies drawn as simple walking models (enemy type 37), so a crowd costs little to draw.

| Function | What it does |
|---|---|
| `Crowd_TakeRecord` | Takes the next free record of the 32 that the simple zombies share, clears it (64 bytes, 0x40) and writes its type in |
| `Crowd_PickRandomPointAhead` | Picks a random point ahead: 0.3 to 0.99 of "radius" (in game units) away, in the direction "heading". LowZombie_UpdateCrowd calls it to give each far-off ... |
| `LowZombie_UpdateCrowd` | Runs one crowd of simple zombies for one frame |

### [low_detail_zombie_sway_f1.c](low_detail_zombie_sway_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `LowZombie_SwayAndWander` | Moves the far-off zombie figures of one crowd for a frame: each sways through its animation and, now and then, shuffles a little way toward a new spot |

Made by `tools/signs.py`.
