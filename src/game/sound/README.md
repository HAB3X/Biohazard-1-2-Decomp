# Sound

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **sound**

**This folder:** Sound effects.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [eff_play_sound_cross_height_f1.c](eff_play_sound_cross_height_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `emit_random_sound_below_height` | Follows a room model (the one whose id is D_23AAE8[e->unk4]) and, while it is below height -199, plays sound 0x2E or 0x2F (even odds) at it every 30 frames |
| `Eff_PlaySoundCrossHeight` | Follows one room model (number idx of its group's list) and plays sound 0x2E or 0x2F (even odds) at it each time it drops past its group's height (D_007081F8: ... |

### [enemy_motion_sounds_f2.c](enemy_motion_sounds_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy35_PlayMotionEvents` | Plays enemy type 35's sounds: motion 0x15E sound 8 on frame 16, 0x15F sound 3 on frame 36, 0x161 sound 5 on frame 4 (0x160 has none) |
| `Enemy13_PlayMotionEvents` | Plays enemy type 13's sounds for motions 0x65, 0xF0 and 0x132, each on its own frames |
| `Enemy48_PlayMotionEvents` | Plays enemy type 48's sounds: motion 0x64 sound 0 on frames 4, 12 and 20; motion 0x6E sound 4 on frame 2 |

### [severed_arms_motion_events_f1.c](severed_arms_motion_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SeveredArms_PlayMotionEvents` | Plays the severed arms' sounds and switches their attack on and off as their animations pass set frames |

### [severed_arms_motion_events_f2.c](severed_arms_motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SeveredArms_PlayMotionEvents` | Plays the severed arms' sounds and switches their attack on and off as their animations pass set frames |

### [sound.c](sound.c)

| Function | What it does |
|---|---|
| `RoomPart_SlideZWithAcks` | A child task of Task_MoveFourRoomParts: slides one part of the room's model (a door, a panel) forwards or back along a recorded path, waits, then slides it ... |
| `RoomPart_TurnXOnSignal` | A child task that tilts one part of the room's model (turning it about the left-right line) along a recorded path whenever its parent picks a path |
| `Caterpillar_PlayMotionEvents` | Plays the giant caterpillar's sounds as its animations reach set frames (see "How to read the sound lists" at the top of this file) |
| `ModelSlot_TurnYByCurve` | A child task that turns one part of the room's model about the up-down line along a recorded path each time its parent wakes it, then rests until woken again |
| `ModelSlot_TurnXByCurve` | The same as ModelSlot_TurnYByCurve, but it tilts the part (about the left-right line) along a path of D_0023AAF8, and at the path's end it clears both of its ... |
| `ModelSlot_TurnYByFixedCurve` | The same as ModelSlot_TurnYByCurve, with one fixed path: its values are in D_0023AB00 and its frame numbers in D_0023AB04 |
| `AlphaHunter_PlayMotionEvents` | Plays the alpha hunter's sounds as its animations reach set frames, and switches its attack on and off on others (see "How to read the sound lists" at the top ... |
| `Enemy30_PlayMotionEvents` | Plays enemy type 30's sounds as its animations reach set frames: for each of eleven motions (0x6E to 0x136), the sound and the frame to play it on ... |
| `Crow_PlayMotionEvents` | Plays the crow's sounds as its fourteen animations reach set frames (see "How to read the sound lists" at the top of this file) |
| `Typewriter_Update` | The typewriter: sets it up on its first frame and keeps it in the list of things that can be hit |
| `Leechman_PlayMotionEvents` | Plays the leech man's sounds as its thirty-seven animations reach set frames, and its own sound 0x11 once a second (every 30 frames; see "How to read the sound ... |
| `Rat_PlayMotionEvents` | The rat's animation events: in animation 0x66, one of three sounds at random as it starts and one of two at frame 12 |
| `GiantBee_PlayMotionEvents` | Plays the giant bee's sounds as its animations reach set frames (see "How to read the sound lists" at the top of this file) |
| `Neptune_PlayMotionEvents` | Plays Neptune's (the giant shark's) sounds, marks on the floor or water, and switches its attack on and off as its animations reach set frames (see "How to ... |
| `GiantSpider_PlayMotionEvents` | Plays the giant spider's sounds as its animations reach set frames (see "How to read the sound lists" at the top of this file) |

### [sound_f1.c](sound_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `repeat_npc_sound` | A sound task of the scenario "Outbreak" (its first in scenario_callbacks_f1.c): finds the computer-run person whose model is the one this task names and has ... |
| `ModelSlot_LowerByKeys` | A child task that lowers one part of the room's model along a recorded path of heights while it is awake; at the path's end it raises its event flag and plays ... |
| `GiantMoth_PlayMotionEvents` | The giant moth's animation events: the sounds tied to frames of each of its animations |
| `Dog_PlayMotionEvents` | The dog's animation events: the sounds tied to frames of each of its animations |
| `Licker_PlayMotionEvents` | The licker's animation events: the sounds tied to frames of each of its animations (two of them only while it is in motion state 0 or 1) |

### [sound_f2.c](sound_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy12_PlayMotionEvents` | Plays enemy type 12's (not identified yet) sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `Actor_PlayFootstepAtFrame` | Plays a footstep when the enemy's animation passes a frame: the step itself (Actor_PlayKindSound, with kind 4 played as kind 2), then a step sound from sound ... |
| `AlphaHunter_PlayMotionEventsF2` | Plays the alpha hunter's sounds as its animations reach set frames, and switches its attack on and off (how to read the list: the top of sound.c) |
| `Enemy30_PlayMotionEvents` | Plays enemy type 30's (not identified yet) sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `Enemy16_PlayMotionEvents` | Plays enemy type 16's (not identified yet) sounds as its animations reach set frames; nothing plays while its byte 0xBBB is set (how to read the list: the top ... |
| `Crow_PlayMotionEvents` | Plays the crow's sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `Dog_PlayMotionEventsF2` | The dog's animation events (type 2, and type 65 uses it too): the sounds tied to frames of each animation |
| `Licker_PlayMotionEventsF2` | The licker's animation events (type 0): the sounds tied to frames of each animation |
| `GiantBee_PlayMotionEventsF2` | Plays the giant bee's sounds as its animations reach set frames; in animation 0x12F it is silent over a floor of kind 0x81 (looked for from 500 units above it) ... |
| `GiantSpider_PlayMotionEvents` | Plays the giant spider's sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `Enemy49_PlayMotionEvents` | Plays enemy type 49's (not identified yet) sounds as its animations reach set frames: the crow's list, except that in animation 0x130 the sound depends on the ... |
| `Job_CreateResourceCallback` | A room script job: starts the task ModelTask_MoveByKeysThenFlag for the resource that the job's third number names, and ends on the next frame |

### [sound_at_effect_size_f2.c](sound_at_effect_size_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Task_SoundAtEffectSize` | Plays one of two sounds when an effect grows or shrinks past a size, in one of the three directions; Sound_StartEffectTasks starts it |
| `Task_SoundWhenSizePasses` | Makes one of two sounds each time one of four sizes of an effect passes an edge, on its way up or down |

### [sound_footstep_f1.c](sound_footstep_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Sound_PlayFootstep` | Plays an enemy's footstep when its animation passes a frame: first the floor's own footstep effect for the kind of step (none for an enemy of def 9; kind 4 ... |

### [sound_position_ticks_f1.c](sound_position_ticks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_position_sounds` | A room's sound task: at the place D_006DA790 it plays sound 0x73 once, if flag 2 of event flag bank 6 is not up yet; when that flag goes up it plays sound 0x74 ... |

### [sound_tables.c](sound_tables.c)

### [sound_with_effect_tasks_f2.c](sound_with_effect_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Sound_StartEffectTasks` | Starts a task for each row of a table: a sound at a stage of an effect, or when it drops |

### [task_announce_when_flag_22F_up_f2.c](task_announce_when_flag_22F_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `task_announce_when_flag_22F_up` | Waits for event flag 0x22F (word 17 of flag bank 6, bit 0x8000) |

Made by `tools/signs.py`.
