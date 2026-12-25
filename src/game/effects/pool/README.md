# Pool

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [effects](..) > **pool**

**This folder:** Creating, linking and updating effects.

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
| `Effect_PushPartTowardCamera` | Moves part e of effect o by s game units along the line from the camera, and keeps that as where the effect is drawn, so it shows in front of what it sits on |
| `Effect_Spawn` | Starts a new effect id (variant variant) with flags and its own update: at ofs, or relative to matrix m when one is given (the effect keeps a copy) |
| `Effect_SpawnStandard` | Starts an effect as Effect_Spawn does, with the standard update (Effect_UpdateStandard) |
| `Effect_UpdateList` | Runs one frame of every effect in list (Effect_UpdateAll runs lists 0 and 1 once a frame) |
| `Effect_TakePart` | Takes a free effect part from the pool of 256 parts; NULL when none is free |
| `Effect_SpawnWithOwner` | Starts an effect last in list, drawn as a thing, with update, value b and owner |

### [pool_f1.c](pool_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_SamplePartPose` | Reads one part's pose for this frame from its effect's track (track id - 1): size, place and angles, turned by the effect's matrix (or the camera's with part ... |
| `Effect_BuildPartMatrix` | Builds the matrix a part of an effect is drawn with: its size, then its angles (kind 0x12 turns in the order z, y, x), turned by the effect's matrix (or the ... |
| `Eff_QueueParts` | Queues for drawing each part of effect o that changed this frame (o->unkF4), by its distance from the camera at its place (moved by the effect's matrix when it ... |
| `Eff_SampleChildTrack` | Reads one part's pose for this frame from its effect's track, with the extras flags ask for: 8 sets every channel to 1, 0x100 reads the size channel ... |

### [pool_f2.c](pool_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_QueueBothListsF2` | Queues both lists of effects for drawing, once a frame as File 2 draws its picture (Ingame_RenderFrameF2) |
| `Effect_QueueParts` | Queues for drawing each part of effect rw that changed this frame (rw->unkF4), by its distance from the camera, at its place moved by the record the effect ... |
| `Effect_QueueList0F2` | Queues the visible effects of list 0 for drawing, once a frame, when their owner (if any) is drawn: with flags 0x8000 and 0x2000 their parts, with 0x8000 alone ... |
| `Effect_QueueList1` | Queues the visible effects of list 1 for drawing, once a frame: by depth when flag 0x10000 is set, else by their distance from the camera at their place (moved ... |
| `Effect_PushPartTowardCamera` | Moves part e of effect o by s game units along the line from the camera, and keeps that as where the effect is drawn |

### [pool_create_child_f2.c](pool_create_child_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_Spawn` | Makes a new effect: takes a slot for effect id from the pool, picks its variant, finds its definition, and sets its update, its draw, its offset ofs, its flags ... |
| `Effect_SamplePartPose` | Places one part of an effect for this frame: reads the part's size, angles and position from track id of the effect's animation, fades its channels, turns the ... |
| `Eff_SampleChildTrack` | Places one part of an effect for this frame, like Effect_SamplePartPose, with the effect's flags deciding the extras: 8 full colour, 0x100 channel 11's fade, ... |

### [pool_free_part_and_update.c](pool_free_part_and_update.c)

| Function | What it does |
|---|---|
| `Effect_FreePart` | Gives an effect part's record back to the pool and counts it free; past 256 free it prints "Illegal Matrix Work!!" (the program's debug text) |
| `Effect_UpdateAll` | Runs every effect for this frame: both effect lists (0 and 1) |

### [pool_place_part_f2.c](pool_place_part_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_BuildPartMatrix` | Works out where one part of an effect is drawn: a matrix from the part's size, angles and position, turned by the matrix the effect follows (or, with flag ... |

### [pool_reset_free_and_queue.c](pool_reset_free_and_queue.c)

| Function | What it does |
|---|---|
| `Effect_ResetPool` | Empties the effect pool so no effect is left on screen: links all 168 effects into the free list, clears both lists and frees the effect parts |
| `Effect_Free` | Takes effect p out of its list and puts it last in the free list, hidden and stopped, so it leaves the screen |
| `Effect_FreeAllInList` | Frees every effect of list (0 or 1) and empties it |
| `Effect_QueueList0` | Queues the visible effects of list 0 for drawing, once a frame (Effect_QueueBothLists), sorted by their distance from the camera |
| `Effect_QueueList1` | Queues the visible effects of list 1 for drawing, once a frame: by their distance from the camera, or by depth with flag 0x10000 |
| `Effect_QueueBothLists` | Queues both lists of effects for drawing, once a frame as the game draws its picture (Ingame_RenderFrame) |

Made by `tools/signs.py`.
