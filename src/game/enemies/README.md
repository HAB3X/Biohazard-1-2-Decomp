# Enemies

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **enemies**

**This folder:** One folder or file per enemy, and what they share.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [alpha_hunter/](alpha_hunter) | Alpha hunter, MA-124 (type 22) | 120 |
| [caterpillar/](caterpillar) | Giant caterpillar (type 10) | 78 |
| [cocoon/](cocoon) | Moth cocoon holding a victim (type 38) | 9 |
| [common/](common) | What enemies share: distances, picking a target, getting up again | 61 |
| [common_update/](common_update) | Turning, timers and which machine runs an enemy online | 127 |
| [crow/](crow) | Crow (type 5) | 83 |
| [crowd/](crowd) | Flat zombies that fill out crowds (type 17) | 3 |
| [dog/](dog) | Cerberus, the zombie dog (type 2) | 89 |
| [g_mutant/](g_mutant) | G-Mutant (type 29) | 68 |
| [gamma_hunter/](gamma_hunter) | Gamma hunter (type 23) | 57 |
| [giant_bee/](giant_bee) | Giant bee (type 6) | 112 |
| [giant_moth/](giant_moth) | Giant moth (type 9) | 36 |
| [giant_spider/](giant_spider) | Giant spider (type 7) | 89 |
| [leechman/](leechman) | Leechman (type 27) | 63 |
| [licker/](licker) | Licker (type 0) | 128 |
| [neptune_shark/](neptune_shark) | Mutant shark Neptune (type 26) | 22 |
| [placement/](placement) | Placing the room's enemies, and running them every frame | 22 |
| [queen_leech/](queen_leech) | Queen leech (type 19) | 41 |
| [regis_licker/](regis_licker) | Regis Licker (type 20) | 37 |
| [rusted_rods/](rusted_rods) | Cluster of rusted steel rods (type 56) | 14 |
| [scissortail/](scissortail) | Scissortail (type 36) | 79 |
| [severed_arms/](severed_arms) | Pair of severed arms (type 59) | 39 |
| [targeting/](targeting) | Angles, distances and choosing who to attack | 42 |
| [tentacle_tip/](tentacle_tip) | Severed tentacle tip (type 55) | 56 |
| [thanatos/](thanatos) | Thanatos Tyrant (type 43) | 56 |
| [type_30/](type_30) | Enemy type 30, not identified | 63 |
| [type_58/](type_58) | Enemy type 58, not identified | 17 |
| [type_60/](type_60) | Enemy type 60, not identified | 13 |
| [zombie/](zombie) | Zombie (type 1) | 632 |

## Files here

### [default_enemy_f1.c](default_enemy_f1.c)

**File 1 only.** Fallback for every type without its own code.

| Function | What it does |
|---|---|
| `start_motion_0x64_then_advance` | Runs the enemy for a frame: the first time it appears in motion 0x64, after that the motion runs on |

### [enemies.c](enemies.c)

| Function | What it does |
|---|---|
| `QueenLeech_AttachAtBone` | When the current actor is a thing of kind 0x13, puts o at its bone 17, with that bone's matrix |

### [enemies_f2.c](enemies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ApplyTiltAndMoveByType` | Runs the step of its own that an enemy of kind 0, 6, 7 or 0x24 has |
| `Enemy_HideByType` | Hides the enemy and sets one of its unnamed state bytes by its kind (unknowns.tsv) |
| `EnemySet_ApplyToEnemy` | Loads an enemy set entry's state into its enemy when the entry is in the current room (health, posture and the action its type starts in); otherwise hides the ... |
| `Enemy_RunStepWhileTargetInMotionB0` | Runs the handler of the enemy's current step while its target stays in state 0xB0; when the target leaves that state during steps 2 to 5, gives up and goes on ... |
| `Enemy_IsInListedTypes` | Tells whether byte 2 of an enemy set (the enemy type) is one of the eleven kinds listed |

### [enemy_brain_steps_f2.c](enemy_brain_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_NoticeBrainTargetA` | Whether the enemy notices its target within range: what notice_if_run_by_this_machine gives, 0 if not |
| `Enemy_NoticeBrainTargetB` | Enemy_NoticeBrainTargetA for the second brain, with its own target and its chance at 0xC54 |
| `Enemy_ChaseOrPickStepA` | With a player in sight it goes for that player, one of two ways by chance; else it takes one of 16 steps from a table and how long to go on with it |
| `Enemy_ChaseOrPickStepB` | Enemy_ChaseOrPickStepA for the second brain, with its own table |
| `Enemy_PickStepFromTable` | On the machine that runs the room: takes one of 16 steps from a table, how long to go on with it, and a wait |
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
| `TentacleTip_StepComeBack` | Comes back after it died: hidden until its time is up, then it stands at the room's respawn point and starts action 5, step 1 |
| `TentacleTip_MoveByRoot` | Moves it by its motion's root, turned by its heading and stretched by its scale; in action 2, step 0 by its reach |
| `Zombie_StepLunge` | A lunge: until frame 74 it goes forward by the table's length for its strength; from frame 76 on it can be hit again |
| `Zombie_PickHeadTurn` | Where a zombie turns its head: to its target when track is set and the target is seen within 2000 and not behind, else straight on |

### [knockback_pairs.c](knockback_pairs.c)

### [knockback_pairs_f1.c](knockback_pairs_f1.c)

**File 1 only.**

### [knockback_pairs_f2.c](knockback_pairs_f2.c)

**File 2 only.**

### [low_detail_zombie.c](low_detail_zombie.c)

Low-detail zombie (type 37).

| Function | What it does |
|---|---|
| `CrowdProp_DrawSwayGroup` | Draws the swaying props belonging to t's crowd slice under a fixed directional light |
| `LowZombie_DrawCrowd` | Evaluates the six bone rotation and translation curves for each low-detail zombie in t's slice and draws it |

### [low_detail_zombie_f1.c](low_detail_zombie_f1.c)

**File 1 only.** Low-detail zombie (type 37).

| Function | What it does |
|---|---|
| `Crowd_TakeRecord` | Takes the next of the crowd's 32 records, clears it and puts an id in it |
| `Crowd_PickRandomPointAhead` | Sets out to a random distance, 0.3 to 0.99 of radius, in the direction heading |
| `LowZombie_UpdateCrowd` | Allocates and places the group's low-detail zombies on its first frame, then steps their curves and wandering |

Made by `tools/signs.py`.
