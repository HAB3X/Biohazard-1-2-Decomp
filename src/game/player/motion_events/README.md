# Motion events

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **motion events**

**This folder:** Sounds, attacks and effects that go with each character motion.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [motion_event_sets_f1.c](motion_event_sets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set6` | File 1's motion events of motion set 6: footsteps, sounds, effects and attack events of the layer-1 animations (0x65 to 0x68, 0x12C to 0x12F, 0x172, 0x174 and ... |
| `MotionEvents_Set8` | File 1's motion events of motion set 8: footsteps, sounds and effects of the layer-1 animations (0x65 to 0x68, 0x12C to 0x12E and others) |
| `MotionEvents_Set5` | File 1's motion events of motion set 5: footsteps, sounds, effects and attack events of the layer-1 animations (0x65 to 0x68, 0x12D and others) |

### [motion_event_sets_f2.c](motion_event_sets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set3` | File 2's motion events of motion set 3: sounds, footsteps, attack events and effects of the layer-1 animations 0x65 to 0x68, 0x12C to 0x135, 0x172 and 0x174, ... |
| `MotionEvents_Set4` | File 2's motion events of motion set 4: the layer-1 animations 0x65 to 0x68, 0x125 and 0x12C to 0x130 |
| `MotionEvents_Set5` | File 2's motion events of motion set 5: the layer-1 animations 0x65 to 0x68 and 0x12D. In 0x12D the attack's sound is 121 when the character's step (act[1]) is ... |
| `MotionEvents_Set6` | File 2's motion events of motion set 6: the layer-1 animations 0x65 to 0x68, 0x12C to 0x133, 0x172 and 0x174, then footsteps of some layer-0 animations |
| `MotionEvents_Set8` | File 2's motion events of motion set 8: the layer-1 animations 0x65 to 0x68, 0x12C to 0x131 and others |

### [motion_events.c](motion_events.c)

| Function | What it does |
|---|---|
| `MotionEvents_Dispatch` | Picks the motion-event list for a character's animations and runs it, once a frame |
| `Char_RunMotionEvents` | File 1's motion events of a character that uses another kind of character's animations (motionSource 0xFF): motionSourceArg (0 to 0x2B) picks that kind's list |
| `create_class_two_actor_callback` | A motion event for Jim only: when his layer-1 animation passes the given frame, it starts a task that moves an item along a set path ... |
| `Door_PlayDoorSound` | File 2's door sound: a sound for what the door does (kind 0 or 1) and which door model it is (Door_ChooseSoundCode), played at the door's bone 15 (one point of ... |
| `Char_PlayMotionSet0Events` | File 1's motion events of motion set 0: first the footsteps of the layer-0 animation, then every event of the layer-1 animation, then the list sets 0 and 1 ... |
| `Char_PlayMotionSet1Events` | File 1's motion events of motion set 1, as Char_PlayMotionSet0Events for set 0: the layer-0 animation's footsteps, the layer-1 animation's events, then the ... |
| `MotEvent_RunSecondTrackMotions` | File 1's list of layer-1 animations that motion sets 0 and 1 share: their footsteps, sounds, attack events and effects |
| `dispatch_three_paired_motion_node` | The motion events of other-character kind 2 (Char_RunMotionEvents): attacks, effects and sounds of animations 2, 5 and 8 |
| `motion_event_callback_59fca0_no_op` | Does nothing: the motion events of other-character set 5 (Char_RunMotionEvents calls it; that set has no events) |
| `motion1_4_node_effect_profile1_schedules` | The motion events of other-character kind 0x10 in File 1: an effect during animations 1 and 4 (and their twins 0x33 and 0x36) |
| `dispatch_five_paired_motion_node15` | The motion events of other-character kind 0x12: effects during animations 1, 4, 0xC, 0xF and 0x16 (and their twins 0x32 higher) |
| `MotEvent_RunLongPairedMotions` | The motion events of other-character kind 0x16 in File 1: footsteps and effects of animations 1 and 2 (and their twins 0x33 and 0x34) |
| `motion1_2_kind2_audio_at_variant_frame` | The motion events of other-character kind 0x1A in File 1: a footstep in animations 1 and 2 (and their twins 0x33 and 0x34) |
| `dispatch_six_paired_motion_node_audio` | The motion events of other-character kind 0x1B: sounds, attacks and effects of animations 2, 3, 4, 6, 7 and 8 (and their twins 0x32 higher) |
| `motion1_2_paired_kind2_audio` | The motion events of other-character kind 0x1D in File 1: a footstep and an effect in animations 1 and 2 (and their twins 0x33 and 0x34) |
| `motion_event_callback_5a04e0_no_op` | Does nothing: the motion events of other-character set 0x23 (Char_RunMotionEvents calls it; that set has no events) |
| `dispatch_four_paired_motion_node14` | The motion events of other-character kind 0x24: effects or a sound in animations 1, 2, 3 and 6 (and their twins 0x32 higher) |
| `dispatch_four_paired_motion_kind2_audio` | The motion events of other-character kind 0x2B in File 1: footsteps in animations 1 to 4 (and their twins 0x33 to 0x36) |
| `motion_event_callback_5a0920_no_op` | Does nothing: the scenario motion events of scenario 0 (no scenario) (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `scenario_one_motion640_position_audio34` | The scenario motion events of scenario 1 (Outbreak): while a character plays animation 0x640, a sound plays at its position as the animation passes frame 60 ... |
| `motion_event_callback_5a0990_no_op` | Does nothing: the scenario motion events of scenario 2, Hellfire (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a09a0_no_op` | Does nothing: the scenario motion events of scenario 4 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a09b0_no_op` | Does nothing: the scenario motion events of scenario 6, End Of The Road (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a09c0_no_op` | Does nothing: the scenario motion events of scenario 10, Underbelly (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a09d0_no_op` | Does nothing: the scenario motion events of scenario 15, Desperate Times (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a09e0_no_op` | Does nothing: the scenario motion events of scenario 16 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a09f0_no_op` | Does nothing: the scenario motion events of scenario 18 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0a00_no_op` | Does nothing: the scenario motion events of scenario 19 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0a10_no_op` | Does nothing: the scenario motion events of scenario 24 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0a20_no_op` | Does nothing: the scenario motion events of scenario 26, Flashback (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `Char_PlayMotion64A64BFootsteps` | The scenario motion events of scenario 28 (The Hive) in File 1: footsteps during animations 0x64A and 0x64B. When the game runs it: once a frame for a ... |
| `motion_event_callback_5a0b30_no_op` | Does nothing: the scenario motion events of scenario 32 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0b40_no_op` | Does nothing: the scenario motion events of scenario 34 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0b50_no_op` | Does nothing: the scenario motion events of scenario 35, Below Freezing Point (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0b60_no_op` | Does nothing: the scenario motion events of scenario 37 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0b70_no_op` | Does nothing: the scenario motion events of scenario 39 (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0b80_no_op` | Does nothing: the scenario motion events of scenario 40, Wild Things (MotionEvents_00570310 calls it there; that scenario has no events of its own) |
| `motion_event_callback_5a0b90_no_op` | Does nothing: the scenario motion events of scenario 41, Decisions Decisions (MotionEvents_00570310 calls it there; that scenario has no events of its own) |

### [motion_events_f1.c](motion_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotEvent_RunEighteenPairedMotions` | File 1's motion events of other-character kind 1: footsteps, sounds, attack events and effects of eighteen animations (4 to 0x20) and their twins 0x32 higher |

### [motion_events_f2.c](motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_005755B0` | File 2's list of layer-1 animations that motion sets 0 and 1 share (0xA9 to 0x39E): their footsteps, sounds, attack events and effects |
| `MotionEvents_005764C0` | File 2's motion events of other-character kind 1 (Char_RunMotionEvents): footsteps, sounds, attack events and effects of animations 4 to 0x20 (and twins) |
| `MotionEvents_00576BA0` | File 2's motion events of other-character kind 0x10 (Char_RunMotionEvents): footsteps, sounds and effects of animations 1 to 6 (and twins) |
| `MotionEvents_00576FC0` | File 2's motion events of other-character kind 0x16 (Char_RunMotionEvents): footsteps and effects of animations 1 and 2 (and twins); kinds 0x21 and 0x2D have ... |
| `MotionEvents_005775B0` | File 2's motion events of other-character kind 0x20 (Char_RunMotionEvents): footsteps, sounds and effects of animations 1 to 6 (and twins); animation 3 also ... |
| `MotionEvents_005777D0` | File 2's motion events of other-character kind 0x21 (Char_RunMotionEvents): the same footsteps and effects as kind 0x16 (MotionEvents_00576FC0) |
| `MotionEvents_00577C20` | File 2's motion events of other-character kind 0x29 (Char_RunMotionEvents): footsteps and effects of animations 1 to 3 (and twins) |
| `MotionEvents_00578280` | File 2's motion events of other-character kind 0x2B (Char_RunMotionEvents): footsteps of animations 1 to 4 (and twins) |
| `MotionEvents_005783B0` | File 2's motion events of other-character kind 0x2C (Char_RunMotionEvents): footsteps, sounds and effects of animations 1, 5, 6, 7, 9 and 0xA (and twins) |
| `MotionEvents_00578530` | File 2's motion events of other-character kind 0x2D (Char_RunMotionEvents): the same footsteps and effects as kind 0x16 (MotionEvents_00576FC0) |
| `motion_event_callback_5a09d0_no_op` | File 2's scenario motion events of scenario 15 (Desperate Times): during animation 0x65B, at its frame 174, the character's held item does its work ... |
| `motion_event_callback_5a0a20_no_op` | File 2's scenario motion events of scenario 26 (Flashback): during animation 0x660, at its frame 0x1A, a player character plays sound 0xA or 0xB at random and ... |

### [motion_events_3_f2.c](motion_events_3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_RunMotionEvents` | File 2's motion events of a character that uses another kind of character's animations (motionSource 0xFF): the kind (motionSourceArg, byte 0xCE9) picks the ... |
| `Actor_RandomSoundAtFrame` | A motion event: when the layer-1 animation passes frame, plays sound base of bank 13, or one of the n sounds from base at random |
| `func_00576B10` | Does nothing: the motion events of other-character kind 5 (Char_RunMotionEvents; that kind has no events) |
| `MotionEvents_00570310` | File 2's scenario motion events (motion set 10): the scenario now played (gOptions.scenario) picks its own list |

### [motion_events_4_f2.c](motion_events_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_SoundAtFrame` | File 2's footstep event: when the layer-1 animation passes frame, the character's step sound (Actor_PlayKindSound, id and arg) plays, then sound 12 or 13 of ... |
| `Actor_SoundAtMainFrame` | As Actor_SoundAtFrame, on the layer-0 animation |
| `func_0056B5B0` | A motion event: when the layer-1 animation passes frame, an effect starts at a copy of pos, for owner, at the given scale (Effect_SpawnScaled) |

### [motion_events_9_f2.c](motion_events_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00576470` | File 2's motion events of other-character kind 0 (Char_RunMotionEvents): an effect (kind 0x14) at frame 0x1A of animation 3 (and its twin 0x35) |
| `func_00576B20` | File 2's motion events of other-character kind 0xC (Char_RunMotionEvents): sound 0x19 at frames 0x32 and 0x5A of animation 3 (and 0x35) |
| `func_00576F70` | File 2's motion events of other-character kind 0x14 (Char_RunMotionEvents): the same effect as kind 0 (func_00576470) |
| `func_005772D0` | File 2's motion events of other-character kind 0x1A (Char_RunMotionEvents): a footstep at frame 0x24 of animation 1 (and 0x33) and at frame 0x28 of animation 2 ... |
| `func_00577AE0` | File 2's motion events of other-character kind 0x23 (Char_RunMotionEvents): a sound at frame 0x3C of animation 2 (and 0x34) |

### [motion_events_footsteps_and_sounds.c](motion_events_footsteps_and_sounds.c)

| Function | What it does |
|---|---|
| `MotEvent_Footstep` | File 1's footstep event: the step sound se (play_footstep_sound), then sound 12 or 13 of the character's own bank at random |
| `MotEvent_Footstep0` | As MotEvent_Footstep, on the layer-0 animation |
| `MotEvent_Sound` | A sound event: sound base of the character's own bank, or one of the n sounds from base at random (n 0: just base) |
| `request_bank13_sound_on_frame` | As MotEvent_Sound, from sound bank 13 (request_class1_actor_sound_bank13) |
| `request_sound_on_frame_crossing` | A sound event: sound se through request_actor_sound_or_class1_remap (the character's bank, or a stand-in for some kinds of character) |
| `MotEvent_SetHeldWeaponEffectTimer` | An event for the item in hand: when the character holds one, it starts a task that keeps the item in the hand (Task_KeepItemInHand) and sets that task's timer ... |
| `door_sound_on_frame_crossing` | A door event: the door's sound of kind a (Door_PlayDoorSound, motion_events.c) |
| `request_bank2_sound_on_frame_crossing` | A sound event: sound a of bank 2 at the character's position (request_bank2_sound_remapped) |
| `MotEvent_Attack` | An attack event, the moment a blow or a shot lands |
| `MotEvent_SelectWeaponMotionSet` | A weapon event: what 2, 3 or 4 switches the character's weapon animations to set 1, 2 or 3 (Weapon_SelectMotionSet); what 5 switches back to set 0 once, when ... |
| `MotEvent_SpawnEffect41` | An effect event: effect 0x41 at the character (Effect_Spawn41AtActor) |
| `MotEvent_Effect14AtFrame1A` | File 1's motion events of other-character kind 0 (Char_RunMotionEvents): a contact effect at bone 0x14 at frame 0x1A of animation 3 (and its twin 0x35) |
| `MotEvent_Effect14AtFrame12` | File 1's motion events of other-character kind 0xC: a contact effect at bone 0x14 at frame 0x12 of animation 0x12 (and 0x44) |
| `start_effect_for_motion_3_or_0x35` | File 1's motion events of other-character kind 0x14: the same as kind 0 (MotEvent_Effect14AtFrame1A) |

Drafts that do not match the game yet: `MotEvent_Effect`.

### [motion_events_one_enemy_f1.c](motion_events_one_enemy_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotionEvents_00570310` | File 1's scenario motion events (motion set 10): the scenario now played (gOptions.scenario) picks its own list |

### [motion_events_paired_long_f2.c](motion_events_paired_long_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005774F0` | File 2's motion events of other-character kind 0x1D (Char_RunMotionEvents): a footstep and an effect (kind 0x41) in animations 1 and 2 at frame 0x16, and in ... |
| `func_00578840` | File 2's motion events of other-character kind 0x3F (Char_RunMotionEvents): a footstep and an effect (kind 0x41) in animations 1 and 2 at frame 0x16, and in ... |
| `func_00578900` | File 2's motion events of other-character kind 0x40 (Char_RunMotionEvents): a footstep and an effect (kind 0x41) in animations 1 and 2 at frame 0x16, and in ... |

### [motion_events_set2.c](motion_events_set2.c)

| Function | What it does |
|---|---|
| `MotionEvents_Set2` | File 1's motion events of motion set 2: footsteps, sounds, attack events and effects of the layer-1 animations, then of the layer-0 animations |

### [motion_events_set2_f2.c](motion_events_set2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set7` | File 2's motion events of motion set 7: footsteps, sounds and effects of the layer-1 animations 0x65 to 0x68, 0x6B, 0x122 to 0x124 and 0x12C. When the game ... |

### [motion_set2_events_f2.c](motion_set2_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set2` | File 2's motion events of motion set 2: footsteps, sounds, attack events and effects of the layer-1 animations, then the footsteps of the layer-0 animations |

### [motion_set7_events_f1.c](motion_set7_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set7` | File 1's motion events of motion set 7: footsteps, sounds and effects of the layer-1 animations 0x65 to 0x68, 0x6B, 0x122 to 0x124 and 0x12C. When the game ... |

### [motion_set_events_f2.c](motion_set_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlayMotionSet0Events` | File 2's motion events of motion set 0: the footsteps of the layer-0 animation, then every event of the layer-1 animation, then the list sets 0 and 1 share ... |
| `Char_PlayMotionSet1Events` | File 2's motion events of motion set 1, as Char_PlayMotionSet0Events for set 0 |

### [scenario_footsteps_f2.c](scenario_footsteps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlayMotion64A64BFootsteps` | The scenario motion events of scenario 28 (The Hive) in File 2: footsteps during animations 0x64A and 0x64B. When the game runs it: once a frame for a ... |

Made by `tools/signs.py`.
