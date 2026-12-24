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
| `RoomPart_SlideZWithAcks` | Task_MoveFourRoomParts' child: slides room model `model` along Z by curve D_006DA5C0[curve] (twice a pass at half rate), tells the parent, waits `wait` frames, ... |
| `RoomPart_TurnXOnSignal` | A child task that turns room model `model` around X by curve D_006DA6E0[curve] once its parent sets curve below 3 (3: idle) |
| `Sound_PlayMotionCrossings` | Plays the sounds of six motions of a related actor as their listed frames pass |
| `ModelSlot_TurnYByCurve` | Turns a bound room model slot around Y along keyframe curve D_0023AAF0[t->curve] while awake, then restores its matrix on step 2 |
| `ModelSlot_TurnXByCurve` | Turns a bound room model slot around X along keyframe curve D_0023AAF8[t->curve] while awake, clearing both signal halfwords when the curve finishes |
| `ModelSlot_TurnYByFixedCurve` | Turns a bound room model slot around Y along the one keyframe curve whose values are in D_0023AB00 and times in D_0023AB04 while awake, then restores its ... |
| `AlphaHunter_PlayMotionEvents` | Requests the sounds and effects of the actor's motions as their listed frames pass |
| `Enemy30_PlayMotionEvents` | Plays enemy type 30's sounds as its animations pass set frames: for each of eleven motions (0x6E to 0x136), the sound and the frame to play it on ... |
| `Crow_PlayMotionEvents` | Plays the sounds of fourteen primary motions as their listed frames pass |
| `StaticProp_InitZoneAndQueue` | Sets up a static room prop on its first frame with a 100x100x100 type-0x86 trigger zone around its position, then queues the prop for frame work each tick |
| `Leechman_PlayMotionEvents` | Plays the sounds of thirty-seven motions of the actor as their listed frames pass, and spatial sound 0x11 every 30 frames |
| `Rat_PlayMotionEvents` | The rat's animation events: in animation 0x66, one of three sounds at random as it starts and one of two at frame 12 |
| `GiantBee_PlayMotionEvents` | Plays the sounds of an actor motion list as their listed frames pass; motion 0x134 depends on its health |
| `Neptune_PlayMotionEvents` | Plays the sounds, surface effects and events of the 6ce actor's motions as their listed frames pass |
| `GiantSpider_PlayMotionEvents` | Plays the sounds of the 6d actor's primary motions as their listed frames pass |

### [sound_f1.c](sound_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `repeat_npc_sound` | Finds the NPC whose model matches this effect's slot, then replays sound 5 on it every 120 frames until the NPC leaves or reaches state 7 or 4 |
| `ModelSlot_LowerByKeys` | Written this way so it rebuilds the original exactly; the game plays the same |
| `GiantMoth_PlayMotionEvents` | The giant moth's animation events: the sounds tied to frames of each of its animations |
| `Dog_PlayMotionEvents` | The dog's animation events: the sounds tied to frames of each of its animations |
| `Licker_PlayMotionEvents` | The licker's animation events: the sounds tied to frames of each of its animations (two of them only while it is in motion state 0 or 1) |

### [sound_f2.c](sound_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy12_PlayMotionEvents` | Motion events of things of kind 0xC: the sounds of each motion as its listed frames pass |
| `Actor_PlayFootstepAtFrame` | Once the actor's motion crosses `frame`, runs Actor_PlayKindSound with the kind (2 for kind 4) and plays a sound of bank 12: entry 4 for kind 2, 2 or 3 for ... |
| `AlphaHunter_PlayMotionEventsF2` | Motion events of things of kind 0x16: the sounds and attacks of each motion as its listed frames pass |
| `Enemy30_PlayMotionEvents` | Motion events of things of kind 0x1E: the sounds of each motion as its listed frames pass |
| `Enemy16_PlayMotionEvents` | Motion events of things of kind 0x10: the sounds of each motion as its listed frames pass; none while byte 0xBBB is set |
| `Crow_PlayMotionEvents` | Motion events of things of kind 5: the sounds of each motion as its listed frames pass |
| `Dog_PlayMotionEventsF2` | The dog's animation events (type 2, and type 65 uses it too): the sounds tied to frames of each animation |
| `Licker_PlayMotionEventsF2` | The licker's animation events (type 0): the sounds tied to frames of each animation |
| `GiantBee_PlayMotionEventsF2` | Motion events of things of kind 6: the sounds of each motion as its listed frames pass; motion 0x12F is silent on a floor of kind 0x81 (looked for from 500 ... |
| `GiantSpider_PlayMotionEvents` | Motion events of things of kind 7 (D_00718320): the sounds of each motion as its listed frames pass |
| `Enemy49_PlayMotionEvents` | Motion events of things of kind 0x31: those of kind 5, but motion 0x130 has another sound on a floor of kind 0x81 (looked for from 200 above the thing) |
| `Job_CreateResourceCallback` | Job: starts the callback task func_00715760 with the entry args[2] names, and ends on the next frame |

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

### [task_announce_when_flag_22F_up_f2.c](task_announce_when_flag_22F_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `task_announce_when_flag_22F_up` | Waits for event flag 0x22F (word 17 of flag bank 6, bit 0x8000) |

Made by `tools/signs.py`.
