# Motion events

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **motion events**

**This folder:** Sounds, attacks and effects that go with each character motion.

## How it works

- **In the game:** the footsteps, sounds, hits and effects that go with each animation a character plays.
- **How:** each motion set has lists of events tied to frames of each animation; as the animation passes a frame, its event runs (`motion_events.c`'s file top says how the lists work). File 1 and File 2 keep their own lists for some motion sets.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [mot_event_effect_f1.c](mot_event_effect_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotEvent_Effect` | An effect event |

### [mot_event_effect_f2.c](mot_event_effect_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotEvent_Effect` | Makes the effect of a motion when it passes its frame: a step or blow at a bone, splashes, the flash of the weapon, or the flare of what is in the hand |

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
| `MotionEvents_Set3` | File 2's motion events of motion set 3: sounds, footsteps, attack events and effects of the layer-1 animations 0x65 to 0x68, 0x12C, 0x130, 0x133 to 0x135, ... |
| `MotionEvents_Set4` | File 2's motion events of motion set 4: the layer-1 animations 0x65 to 0x68, 0x125 and 0x12C to 0x130 |
| `MotionEvents_Set5` | File 2's motion events of motion set 5: the layer-1 animations 0x65 to 0x68 and 0x12D. In 0x12D the first attack event's sound is 121 when the character's step ... |
| `MotionEvents_Set6` | File 2's motion events of motion set 6: the layer-1 animations 0x65 to 0x68, 0x12C to 0x133, 0x172 and 0x174, then footsteps of some layer-0 animations |
| `MotionEvents_Set8` | File 2's motion events of motion set 8: the layer-1 animations 0x65 to 0x68, 0x12C to 0x131 and others |

### [motion_events.c](motion_events.c)

| Function | What it does |
|---|---|
| `MotionEvents_Dispatch` | Picks the motion-event list for a character's animations and runs it, once a frame |
| `Char_RunMotionEvents` | File 1's motion events of a character that plays another one's animations (its motion source is 0xFF): a character paired with an enemy (held by it, for ... |
| `create_class_two_actor_callback` | A motion event for Jim only: when his layer-1 animation passes the given frame, it starts a task (a small job the game then runs once a frame on its own) that ... |
| `Door_PlayDoorSound` | File 2's door sound: a sound for what the door does (kind: one of the door's own sounds; the motion lists pass 3 and the push steps 3) and which door model it ... |
| `Char_PlayMotionSet0Events` | File 1's motion events of motion set 0: first the footsteps of the layer-0 animation, then every event of the layer-1 animation, then the list sets 0 and 1 ... |
| `Char_PlayMotionSet1Events` | File 1's motion events of motion set 1, as Char_PlayMotionSet0Events for set 0: the layer-0 animation's footsteps, the layer-1 animation's events, then the ... |
| `MotEvent_RunSecondTrackMotions` | File 1's list of layer-1 animations that motion sets 0 and 1 share: their footsteps, sounds, attack events and effects |
| `dispatch_three_paired_motion_node` | The motion events of kind 2 (a dog, Cerberus; see Char_RunMotionEvents): attacks, effects and sounds of animations 2, 5 and 8 |
| `motion_event_callback_59fca0_no_op` | Does nothing: the motion events of kind 5 (a crow; Char_RunMotionEvents calls it; that kind has no events) |
| `motion1_4_node_effect_profile1_schedules` | The motion events of kind 0x10 (an enemy type not identified yet; see Char_RunMotionEvents) in File 1: an effect during animations 1 and 4 (and their twins ... |
| `dispatch_five_paired_motion_node15` | The motion events of kind 0x12 (an enemy type not identified yet; see Char_RunMotionEvents): effects during animations 1, 4, 0xC, 0xF and 0x16 (and their twins ... |
| `MotEvent_RunLongPairedMotions` | The motion events of kind 0x16 (an Alpha Hunter; see Char_RunMotionEvents) in File 1: footsteps and effects of animations 1 and 2 (and their twins 0x33 and ... |
| `motion1_2_kind2_audio_at_variant_frame` | The motion events of kind 0x1A (a Neptune, the shark; see Char_RunMotionEvents) in File 1: a footstep in animations 1 and 2 (and their twins 0x33 and 0x34) |
| `dispatch_six_paired_motion_node_audio` | The motion events of kind 0x1B (a Leech Man; see Char_RunMotionEvents): sounds, attacks and effects of animations 2, 3, 4, 6, 7 and 8 (and their twins 0x32 ... |
| `motion1_2_paired_kind2_audio` | The motion events of kind 0x1D (a G mutant; see Char_RunMotionEvents) in File 1: a footstep and an effect in animations 1 and 2 (and their twins 0x33 and 0x34) |
| `motion_event_callback_5a04e0_no_op` | Does nothing: the motion events of kind 0x23 (an enemy type not identified yet; Char_RunMotionEvents calls it; that kind has no events) |
| `dispatch_four_paired_motion_node14` | The motion events of kind 0x24 (a Scissor Tail; see Char_RunMotionEvents): effects or a sound in animations 1, 2, 3 and 6 (and their twins 0x32 higher) |
| `dispatch_four_paired_motion_kind2_audio` | The motion events of kind 0x2B (a Thanatos; see Char_RunMotionEvents) in File 1: footsteps in animations 1 to 4 (and their twins 0x33 to 0x36) |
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
| `Char_PlayMotion64A64BFootsteps` | The scenario motion events of scenario 28 (The Hive) in File 1: footsteps during animations 0x64A and 0x64B, two walking animations only that scenario uses ... |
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
| `MotEvent_RunEighteenPairedMotions` | File 1's motion events of kind 1 (a zombie: a character paired with or hit by a zombie plays animations from the zombie's set; see Char_RunMotionEvents): ... |

### [motion_events_f2.c](motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_005755B0` | File 2's list of layer-1 animations that motion sets 0 and 1 share (0xA9 to 0x39E): their footsteps, sounds, attack events and effects |
| `MotionEvents_005764C0` | File 2's motion events of kind 1 (a zombie; see Char_RunMotionEvents): footsteps, sounds, attack events and effects of animations 4 to 0x20 (and twins) |
| `MotionEvents_00576BA0` | File 2's motion events of kind 0x10 (an enemy type not identified yet; see Char_RunMotionEvents): footsteps, sounds and effects of animations 1 to 6 (and twins) |
| `MotionEvents_00576FC0` | File 2's motion events of kind 0x16 (an Alpha Hunter; see Char_RunMotionEvents): footsteps and effects of animations 1 and 2 (and twins); kinds 0x21 and 0x2D ... |
| `MotionEvents_005775B0` | File 2's motion events of kind 0x20 (an enemy type not identified yet; see Char_RunMotionEvents): footsteps, sounds and effects of animations 1 to 6 (and ... |
| `MotionEvents_005777D0` | File 2's motion events of kind 0x21 (an enemy type not identified yet; see Char_RunMotionEvents): the same footsteps and effects as kind 0x16 ... |
| `MotionEvents_00577C20` | File 2's motion events of kind 0x29 (an enemy type not identified yet; see Char_RunMotionEvents): footsteps and effects of animations 1 to 3 (and twins) |
| `MotionEvents_00578280` | File 2's motion events of kind 0x2B (a Thanatos; see Char_RunMotionEvents): footsteps of animations 1 to 4 (and twins) |
| `MotionEvents_005783B0` | File 2's motion events of kind 0x2C (an enemy type not identified yet; see Char_RunMotionEvents): footsteps, sounds and effects of animations 1, 5, 6, 7, 9 and ... |
| `MotionEvents_00578530` | File 2's motion events of kind 0x2D (an enemy type not identified yet; see Char_RunMotionEvents): the same footsteps and effects as kind 0x16 ... |
| `motion_event_callback_5a09d0_no_op` | File 2's scenario motion events of scenario 15 (Desperate Times): during animation 0x65B, at its frame 174, the character uses the item it asked to use ... |
| `motion_event_callback_5a0a20_no_op` | File 2's scenario motion events of scenario 26 (Flashback): during animation 0x660, at its frame 0x1A, a player character plays its own sound 0xA or 0xB at ... |

### [motion_events_3_f2.c](motion_events_3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_RunMotionEvents` | File 2's motion events of a character that plays another one's animations (motionSource 0xFF): a character paired with an enemy (held by it, for example) or ... |
| `Actor_RandomSoundAtFrame` | A motion event: when the layer-1 animation passes frame, plays sound number base from sound set 13 (the game's sounds are kept in numbered sets; set 13 holds ... |
| `func_00576B10` | Does nothing: the motion events of kind 5 (a crow; Char_RunMotionEvents; that kind has no events) |
| `MotionEvents_00570310` | File 2's scenario motion events (motion set 10): the scenario now played (gOptions.scenario) picks its own list |

### [motion_events_4_f2.c](motion_events_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_SoundAtFrame` | File 2's footstep event: when the layer-1 animation passes frame, the character's step sound plays (Actor_PlayKindSound picks it from the kind of step, id, and ... |
| `Actor_SoundAtMainFrame` | As Actor_SoundAtFrame, on the layer-0 animation (the main one): you hear a footstep as the foot lands |
| `func_0056B5B0` | A motion event: when the layer-1 animation passes frame, an effect (kind arg; Effect_SpawnScaled) starts at the place pos, at the given size, tied to owner ... |

### [motion_events_9_f2.c](motion_events_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00576470` | File 2's motion events of kind 0 (a Licker; see Char_RunMotionEvents): an effect (kind 0x14) at frame 0x1A of animation 3 (and its twin 0x35) |
| `func_00576B20` | File 2's motion events of kind 0xC (an enemy type not identified yet; see Char_RunMotionEvents): sound number 25 (0x19) at frames 0x32 and 0x5A of animation 3 ... |
| `func_00576F70` | File 2's motion events of kind 0x14 (a Regis Licker; see Char_RunMotionEvents): the same effect as kind 0 (func_00576470) |
| `func_005772D0` | File 2's motion events of kind 0x1A (a Neptune, the shark; see Char_RunMotionEvents): a footstep at frame 0x24 of animation 1 (and 0x33) and at frame 0x28 of ... |
| `func_00577AE0` | File 2's motion events of kind 0x23 (an enemy type not identified yet; see Char_RunMotionEvents): a sound at frame 0x3C of animation 2 (and 0x34) |

### [motion_events_footsteps_and_sounds.c](motion_events_footsteps_and_sounds.c)

| Function | What it does |
|---|---|
| `MotEvent_Footstep` | File 1's footstep event: the step sound of kind se (play_footstep_sound: 0 and 1 the left and right foot, 2 to 4 other steps; the floor adds its own sound), ... |
| `MotEvent_Footstep0` | As MotEvent_Footstep, on the layer-0 animation (the main one): you hear a footstep as the foot lands |
| `MotEvent_Sound` | A sound event: sound number base of the character's own sound set (a player's; see the file top), or one of the n sounds from base at random (n 0: just base) |
| `request_bank13_sound_on_frame` | As MotEvent_Sound, from sound set 13, the computer-run people's sounds (it plays only for such a person) |
| `request_sound_on_frame_crossing` | A sound event: when the animation reaches the frame, a hit sound se plays: for a player the sound of the item in its hand, for anyone else a sound of the ... |
| `MotEvent_SetHeldWeaponEffectTimer` | An event for the item in hand: when the character holds one, it starts a task (a small job the game then runs once a frame on its own) that keeps the item in ... |
| `door_sound_on_frame_crossing` | A door event: when the animation reaches the frame, the door makes its sound for what it does, a (0 and 1 are the door's two sounds, File 1 sounds 0xB and 0xD; ... |
| `request_bank2_sound_on_frame_crossing` | A sound event: sound a of set 2 (the scenario's general sounds; see the file top) at the character's position (request_bank2_sound_remapped) |
| `MotEvent_Attack` | An attack event, the moment a blow or a shot lands |
| `MotEvent_SelectWeaponMotionSet` | A weapon event: what 2, 3 or 4 switches the character's weapon animations to set 1, 2 or 3 (Weapon_SelectMotionSet); what 5 switches back to set 0 once, when ... |
| `MotEvent_SpawnEffect41` | An effect event: effect 0x41 at the character (Effect_Spawn41AtActor, the same effect as when a character lands from a fall: dust where it touches down) |
| `MotEvent_Effect14AtFrame1A` | File 1's motion events of kind 0 (a Licker; Char_RunMotionEvents): a contact effect (a burst where a blow meets the body) at bone 0x14 at frame 0x1A of ... |
| `MotEvent_Effect14AtFrame12` | File 1's motion events of kind 0xC (an enemy type not identified yet; Char_RunMotionEvents): a contact effect (a burst where a blow meets the body) at bone ... |
| `start_effect_for_motion_3_or_0x35` | File 1's motion events of kind 0x14 (a Regis Licker): the same as kind 0 (MotEvent_Effect14AtFrame1A) |

### [motion_events_one_enemy_f1.c](motion_events_one_enemy_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotionEvents_00570310` | File 1's scenario motion events (motion set 10): the scenario now played (gOptions.scenario) picks its own list |

### [motion_events_paired_long_f2.c](motion_events_paired_long_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005774F0` | File 2's motion events of kind 0x1D (a G mutant; see Char_RunMotionEvents): a footstep and an effect (kind 0x41) in animations 1 and 2 at frame 0x16, and in ... |
| `func_00578840` | File 2's motion events of kind 0x3F (an enemy type not identified yet; see Char_RunMotionEvents): a footstep and an effect (kind 0x41) in animations 1 and 2 at ... |
| `func_00578900` | File 2's motion events of kind 0x40 (an enemy type not identified yet; see Char_RunMotionEvents): a footstep and an effect (kind 0x41) in animations 1 and 2 at ... |

### [motion_events_set2.c](motion_events_set2.c)

| Function | What it does |
|---|---|
| `MotionEvents_Set2` | File 1's motion events of motion set 2: footsteps, sounds, attack events and effects of the layer-1 animations, then of the layer-0 animations |

### [motion_events_set2_f2.c](motion_events_set2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set7` | File 2's motion events of motion set 7: footsteps, sounds and effects of the layer-1 animations 0x65 to 0x68, 0x6B, 0x122 to 0x124 and 0x12C. What the ... |

### [motion_set2_events_f2.c](motion_set2_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set2` | File 2's motion events of motion set 2: footsteps, sounds, attack events and effects of the layer-1 animations, then the footsteps of the layer-0 animations |

### [motion_set7_events_f1.c](motion_set7_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MotionEvents_Set7` | File 1's motion events of motion set 7: footsteps, sounds and effects of the layer-1 animations 0x65 to 0x68, 0x6B, 0x122 to 0x124 and 0x12C. What the ... |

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
| `Char_PlayMotion64A64BFootsteps` | The scenario motion events of scenario 28 (The Hive) in File 2: footsteps during animations 0x64A and 0x64B, two walking animations only that scenario uses ... |

Made by `tools/signs.py`.
