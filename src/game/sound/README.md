# Sound

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **sound**

**This folder:** Which sound effects play during play, and when.

## How it works

- **In the game:** which sound plays when an enemy moves, a part of the room moves, or a footstep lands.
- **Data:** sound table 0 (`gSoundDefsMain`) holds one 32-byte row for each of 512 sound numbers (`sound_tables.c`). Each kind of enemy has a sound list tied to its animations (`sound.c`'s top says how to read them).
- **Not worked out yet:** File 2's enemy types 13, 35 (probably the ivy) and 48 (probably the flying bug).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [eff_play_sound_cross_height_f1.c](eff_play_sound_cross_height_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `emit_random_sound_below_height` | A room task (a small job the game runs every frame) of the scenario "Outbreak" (its table D_006DA3A0): follows one of the room's moving models and, while that ... |
| `Eff_PlaySoundCrossHeight` | A room task of the scenario "Decisions, Decisions" (its table D_00707F30): follows one of the room's moving models (number idx of its group's list of model ... |

### [enemy_motion_sounds_f2.c](enemy_motion_sounds_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy35_PlayMotionEvents` | Plays the sounds of enemy type 35 (probably the ivy, the plant enemy; see the file top): motion 0x15E sound 8 on animation frame 16, 0x15F sound 3 or 4 (at ... |
| `Enemy13_PlayMotionEvents` | Plays the sounds of enemy type 13 (not identified yet; see docs/VALUES.md), by animation frame: - motion 0x65: sound 0 or 1 (at random) on frame 28; - motion ... |
| `Enemy48_PlayMotionEvents` | Plays the sounds of enemy type 48 (probably the flying bug; see the file top): motion 0x64 sound 0 or 1 (at random each time) on animation frames 4, 12 and 20; ... |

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
| `ModelSlot_TurnXByCurve` | The same as ModelSlot_TurnYByCurve, but it tilts the part (about the left-right line) along a path of the table of recorded tilt paths (D_0023AAF8), and at the ... |
| `ModelSlot_TurnYByFixedCurve` | The same as ModelSlot_TurnYByCurve, with one fixed path: its turn values are in one table (D_0023AB00) and the frames they fall on in another (D_0023AB04) |
| `AlphaHunter_PlayMotionEvents` | Plays the alpha hunter's sounds as its animations reach set frames, and switches its attack on and off on others (see "How to read the sound lists" at the top ... |
| `Enemy30_PlayMotionEvents` | Plays the sounds of enemy type 30 (not identified yet; see docs/VALUES.md; its code is in src/game/enemies/type_30) as its animations reach set frames: for ... |
| `Crow_PlayMotionEvents` | Plays the crow's sounds as its fourteen animations reach set frames (see "How to read the sound lists" at the top of this file) |
| `Typewriter_Update` | The typewriter (the one you save the game at; enemy type 61): sets it up on its first frame and keeps it in the list of things that can be hit |
| `Leechman_PlayMotionEvents` | Plays the leech man's sounds as its thirty-seven animations reach set frames, and its own sound 0x11 once a second (every 30 frames; see "How to read the sound ... |
| `Rat_PlayMotionEvents` | The rat's animation events: in animation 0x66, one of three sounds at random as it starts and one of two at frame 12 |
| `GiantBee_PlayMotionEvents` | Plays the giant bee's sounds as its animations reach set frames (see "How to read the sound lists" at the top of this file) |
| `Neptune_PlayMotionEvents` | Plays Neptune's (the giant shark's) sounds, marks on the floor or water, and switches its attack on and off as its animations reach set frames (see "How to ... |
| `GiantSpider_PlayMotionEvents` | Plays the giant spider's sounds as its animations reach set frames (see "How to read the sound lists" at the top of this file) |

### [sound_f1.c](sound_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `repeat_npc_sound` | A sound task of the scenario "Outbreak" (its first in scenario_callbacks_f1.c): finds the computer-run person with the first model of the list D_23AAE0 (model ... |
| `ModelSlot_LowerByKeys` | A child task that lowers one part of the room's model along a recorded path of heights while it is awake; at the path's end it raises its event flag and plays ... |
| `GiantMoth_PlayMotionEvents` | The giant moth's animation events: the sounds tied to frames of each of its animations |
| `Dog_PlayMotionEvents` | The dog's animation events: the sounds tied to frames of each of its animations |
| `Licker_PlayMotionEvents` | The licker's animation events: the sounds tied to frames of each of its animations |

### [sound_f2.c](sound_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy12_PlayMotionEvents` | Plays enemy type 12's (not identified yet) sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `Actor_PlayFootstepAtFrame` | Plays a footstep when the enemy's animation passes a frame: the step itself (Actor_PlayKindSound, with kind 4 played as kind 2), then a step sound from sound ... |
| `AlphaHunter_PlayMotionEventsF2` | Plays the alpha hunter's sounds as its animations reach set frames, and switches its attack on and off (how to read the list: the top of sound.c) |
| `Enemy30_PlayMotionEvents` | Plays enemy type 30's (not identified yet) sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `Enemy16_PlayMotionEvents` | Plays enemy type 16's (not identified yet) sounds as its animations reach set frames; nothing plays while it is on a wall or ceiling (its byte at 0xBBB says ... |
| `Crow_PlayMotionEvents` | Plays the crow's sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `Dog_PlayMotionEventsF2` | The dog's animation events (type 2, and type 65, probably the hyena, uses it too): the sounds tied to frames of each animation |
| `Licker_PlayMotionEventsF2` | The licker's animation events (type 0): the sounds tied to frames of each animation |
| `GiantBee_PlayMotionEventsF2` | Plays the giant bee's sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `GiantSpider_PlayMotionEvents` | Plays the giant spider's sounds as its animations reach set frames (how to read the list: the top of sound.c) |
| `Enemy49_PlayMotionEvents` | Plays enemy type 49's sounds (probably the hornbill, a bird; see docs/VALUES.md) as its animations reach set frames: the crow's list, except that in animation ... |
| `Job_CreateResourceCallback` | A room script job (job kind 5 of File 2's job table D_00751090): starts a task (ModelTask_MoveByKeysThenFlag) on the room model that the job's third number ... |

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
| `Sound_PlayFootstep` | Plays an enemy's footstep when its animation passes a frame: first the floor's own footstep effect for the kind of step (none for an enemy of variant 9: def, ... |

### [sound_position_ticks_f1.c](sound_position_ticks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_position_sounds` | A room sound task of the scenario "Outbreak" (its table D_006DA3A0): at one fixed place (D_006DA790: 8000, 110, 13655 game units) it plays sound 0x73 once, if ... |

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
| `task_announce_when_flag_22F_up` | A room task of the scenario "Underbelly" (its table D_00750ED0): waits for event flag 0x22F. (Counted on from the event flags, bank 6, flag 0x22F runs past ... |

Made by `tools/signs.py`.
