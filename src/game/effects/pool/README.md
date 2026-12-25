# Pool

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [effects](..) > **pool**

**This folder:** Smoke, sparks, blood and the like: making each effect, keeping it in the list, and moving it on each frame.

## How it works

- **In the game:** every visual effect on screen comes out of this pool.
- **How:** the pool keeps two lists of effects. Starting an effect takes a free one and fills it from its definition; each frame the game reads each part's place from its animation tracks, builds the part's turn and place, and queues the parts for drawing. A finished effect goes back to the pool (`pool_reset_free_and_queue.c`).
- **Files:** File 1 and File 2 keep their own copies of the part placing (`pool_f1.c`, `pool_f2.c`, `pool_place_part_f2.c`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [pool.c](pool.c)

| Function | What it does |
|---|---|
| `Effect_Alloc` | Takes a free effect from the pool and puts it in list 0 or 1 (where: 0 first, 1 last, 2 after at, 3 before at), cleared and numbered |
| `Effect_LinkAtHead` | Puts effect p first in list (Effect_Alloc, where 0) |
| `Effect_LinkAtTail` | Puts effect p last in list (Effect_Alloc, where 1) |
| `Effect_LinkBefore` | Puts effect p just before effect at in list (Effect_Alloc, where 3) |
| `Effect_LinkAfter` | Puts effect p just after effect at in list (Effect_Alloc, where 2) |
| `Effect_AllocForId` | Takes a new effect of model id, last in list 0, with its scale and colour reset |
| `Effect_InitParts` | Starts effect p from its definition as it appears: sets its timers and makes a part for each part the definition lists, while free parts last |
| `Effect_ReleaseParts` | Gives effect p's parts back to the pool when the effect ends |
| `Effect_PushPartTowardCamera` | Moves part e of effect o by s game units toward the camera, and keeps that as where the effect is drawn, so it shows in front of what it sits on |
| `Effect_Spawn` | Starts a new effect id (variant variant) with flags and its own update: at ofs, or at ofs measured from a turned and placed starting point m when one is given ... |
| `Effect_SpawnStandard` | Starts an effect as Effect_Spawn does, with the standard update (Effect_UpdateStandard) |
| `Effect_UpdateList` | Runs one frame of every effect in list (Effect_UpdateAll runs lists 0 and 1 once a frame) |
| `Effect_TakePart` | Takes a free effect part from the pool of 256 parts; NULL when none is free |
| `Effect_SpawnWithOwner` | Starts an effect last in list, with update, its kind number b and owner |

### [pool_f1.c](pool_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_SamplePartPose` | Reads one part's pose for this frame from its effect's track (track id - 1): size, place and angles, and the part's colour values from their channels |
| `Effect_BuildPartMatrix` | Works out how a part of an effect is drawn this frame: its size, then its turn, then its place, all kept together in one matrix (a grid of numbers that holds a ... |
| `Eff_QueueParts` | Queues for drawing (adds to the list the game draws later this frame) each part of effect o that its part reader placed this frame (the effect keeps a yes/no ... |
| `Eff_SampleChildTrack` | Reads one part's pose for this frame from its effect's track |

### [pool_f2.c](pool_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_QueueBothListsF2` | Queues both lists of effects for drawing, once a frame as File 2 draws its picture (Ingame_RenderFrameF2) |
| `Effect_QueueParts` | Queues for drawing each part of effect rw that its part reader placed this frame (the effect keeps a yes/no for each part), by its distance from the camera, at ... |
| `Effect_QueueList0F2` | Queues the visible effects of list 0 for drawing, once a frame, when their owner (if any) is drawn |
| `Effect_QueueList1` | File 2's own copy (File 1's is in pool_reset_free_and_queue.c) |
| `Effect_PushPartTowardCamera` | Moves part e of effect o by s game units toward the camera, and keeps that as where the effect is drawn, so it shows in front of what it sits on |

### [pool_create_child_f2.c](pool_create_child_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_Spawn` | Makes a new effect: takes a slot for effect id from the pool, picks its variant, finds its definition, and sets its update, its draw, its offset ofs and its ... |
| `Effect_SamplePartPose` | Places one part of an effect for this frame: reads the part's size, angles and position from track id of the effect's animation, and its colour values from ... |
| `Eff_SampleChildTrack` | Places one part of an effect for this frame, like Effect_SamplePartPose |

### [pool_free_part_and_update.c](pool_free_part_and_update.c)

| Function | What it does |
|---|---|
| `Effect_FreePart` | Gives an effect part's record back to the pool and counts it free; past 256 free it prints "Illegal Matrix Work!!" (the program's debug text) |
| `Effect_UpdateAll` | Runs every effect for this frame: both effect lists (0 and 1) |

### [pool_place_part_f2.c](pool_place_part_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_BuildPartMatrix` | Works out how one part of an effect is drawn this frame: its size, then its turn, then its place, all kept together in one matrix (a grid of numbers that holds ... |

### [pool_reset_free_and_queue.c](pool_reset_free_and_queue.c)

| Function | What it does |
|---|---|
| `Effect_ResetPool` | Empties the effect pool so no effect is left on screen: links all 168 effects into the free list, clears both lists and frees the effect parts |
| `Effect_Free` | Takes effect p out of its list and puts it last in the free list, hidden and stopped, so it leaves the screen |
| `Effect_FreeAllInList` | Frees every effect of list (0 or 1) and empties it |
| `Effect_QueueList0` | Queues the visible effects of list 0 for drawing, once a frame (Effect_QueueBothLists), sorted by their distance from the camera |
| `Effect_QueueList1` | Queues the visible effects of list 1 for drawing, once a frame: sorted by their distance from the camera, or, when the effect's switch 0x10000 is on, by its ... |
| `Effect_QueueBothLists` | Queues both lists of effects for drawing, once a frame as the game draws its picture (Ingame_RenderFrame) |

Made by `tools/signs.py`.
