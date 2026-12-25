# Sound

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **sound**

**This folder:** Sound effects.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [eff_play_sound_cross_height_f1.c](eff_play_sound_cross_height_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `emit_random_sound_below_height` | Follows an actor of the effect's kind and, every 30 frames while the actor is below height -199, plays one of two sounds at its position; ends when no such ... |
| `Eff_PlaySoundCrossHeight` | Tracks a target from gRoomModelList and plays sound 0x2E or 0x2F when its y crosses down past D_007081F8[group] |

### [enemy_motion_sounds_f2.c](enemy_motion_sounds_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy35_PlayMotionEvents` | Plays the sounds of motions 0x15E, 0x15F and 0x161 at their frames |
| `Enemy13_PlayMotionEvents` | Plays the sounds of motions 0x65, 0xF0 and 0x132 at their frames |
| `Enemy48_PlayMotionEvents` | Plays the sounds of motions 0x64 and 0x6E at their frames |

### [severed_arms_motion_events_f1.c](severed_arms_motion_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SeveredArms_PlayMotionEvents` | For motions 0x64-0x66, 0x6F/0x72 and 0x70/0x73 requests the frame-crossing sounds and collision events with the given playback speed |

### [severed_arms_motion_events_f2.c](severed_arms_motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SeveredArms_PlayMotionEvents` | For motions 0x64-0x66, 0x6F/0x72 and 0x70/0x73 requests the frame-crossing sounds and collision events with the given playback speed |

### [sound.c](sound.c)

| Function | What it does |
|---|---|
| `RoomPart_SlideZWithAcks` | Task_MoveFourRoomParts' child: slides room model `model` along Z by curve D_006DA5C0[curve] (twice a pass at half rate), tells the parent, waits `wait` frames, ... |
| `RoomPart_TurnXOnSignal` | A child task that turns room model `model` around X by curve D_006DA6E0[curve] once its parent sets curve below 3 (3 means idle) |
| `Sound_PlayMotionCrossings` | Plays the sounds of six motions of a related actor as their listed frames pass |
| `ModelSlot_TurnYByCurve` | Turns a bound room model slot around Y along keyframe curve D_0023AAF0[t->curve] while awake, then restores its matrix on step 2 |
| `ModelSlot_TurnXByCurve` | Turns a bound room model slot around X along keyframe curve D_0023AAF8[t->curve] while awake, clearing both signal halfwords when the curve finishes |
| `ModelSlot_TurnYByFixedCurve` | Turns a bound room model slot around Y along the one keyframe curve whose values are in D_0023AB00 and times in D_0023AB04 while awake, then restores its ... |
| `AlphaHunter_PlayMotionEvents` | Requests the sounds and effects of the actor's motions as their listed frames pass |
| `Enemy30_PlayMotionEvents` | Plays the sounds of the 61c3e0 actor's secondary motions as their listed frames pass |
| `Crow_PlayMotionEvents` | Plays the sounds of fourteen primary motions as their listed frames pass |
| `StaticProp_InitZoneAndQueue` | Sets up a static room prop on its first frame with a 100x100x100 type-0x86 trigger zone around its position, then queues the prop for frame work each tick |
| `Leechman_PlayMotionEvents` | Plays the sounds of thirty-seven motions of the actor as their listed frames pass, and spatial sound 0x11 every 30 frames |
| `Sound_PlayMotion66` | Requests the sounds of motion 0x66: one when it starts and one at its frame 12 |
| `GiantBee_PlayMotionEvents` | Plays the sounds of an actor motion list as their listed frames pass; motion 0x134 depends on its health |
| `Neptune_PlayMotionEvents` | Plays the sounds, surface effects and events of the 6ce actor's motions as their listed frames pass |
| `GiantSpider_PlayMotionEvents` | Plays the sounds of the 6d actor's primary motions as their listed frames pass |

### [sound_f1.c](sound_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `repeat_npc_sound` | Finds the NPC whose model matches this effect's slot, then replays sound 5 on it every 120 frames until the NPC leaves or reaches state 7 or 4 |
| `request_60f710_clip_sounds` | Requests the sounds that go with the frames of the current clip of an actor of the 0x60F710 family, for the clips that have any |
| `request_6509a0_clip_sounds` | Requests the sounds that go with the frames of the current clip of an actor of the 0x6509A0 family, for the clips that have any |
| `request_651350_clip_sounds` | Requests the sounds that go with the frames of the current clip of an actor of the 0x651350 family, for the clips that have any, two of them only in some ... |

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
| `Dog_PlayMotionEvents` | Motion events of things of kind 2: the sounds of each motion as its listed frames pass |
| `Licker_PlayMotionEvents` | Motion events of things of kind 0: the sounds of each motion as its listed frames pass |
| `GiantBee_PlayMotionEventsF2` | Motion events of things of kind 6: the sounds of each motion as its listed frames pass; motion 0x12F is silent on a floor of kind 0x81 (looked for from 500 ... |
| `GiantSpider_PlayMotionEvents` | Motion events of things of kind 7 (D_00718320): the sounds of each motion as its listed frames pass |
| `Enemy49_PlayMotionEvents` | Motion events of things of kind 0x31: those of kind 5, but motion 0x130 has another sound on a floor of kind 0x81 (looked for from 200 above the thing) |
| `Job_CreateResourceCallback` | Job: starts the callback task ModelTask_MoveByKeysThenFlag with the entry args[2] names, and ends on the next frame |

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
| `Sound_PlayFootstep` | A footstep on frame: its sound effect by kind (unless def 9), then step sound 9 (kind 4), 4 (kind 2) or 2-3 at random |

### [sound_position_ticks_f1.c](sound_position_ticks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_position_sounds` | Plays sound 0x73 while the flag is clear, then sound 0x74 once bit 1 of the event flags is set |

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
| `task_announce_when_flag_22F_up` | Once event flag 0x22F is up, plays sound 0x29, shows text 0x21 if it was not shown before, and ends the task with Task_Free |

Made by `tools/signs.py`.
