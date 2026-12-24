# Type 30

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **type 30**

**This folder:** Enemy type 30, not identified.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [enemy30_actions.c](enemy30_actions.c)

| Function | What it does |
|---|---|
| `dispatch_actor_60bd20_primary_one_target` | Action 1, moving: what enemy type 30 does each frame while it moves about |
| `Enemy30_Idle` | Action 1, step 1: the enemy idles (animation 0) for a number of loops, then does something else at random |
| `Enemy30_IdleTwoPart` | Action 1, step 2: the enemy idles another way (animation 1) for a number of loops, then plays animation 2 and does something else at random |
| `Enemy30_ApproachStep` | Action 1, step 5: the enemy walks (animation 3) towards its target, turning as it goes, until its wait runs out or it is within 150 units |
| `Enemy30_TurnToTargetStep` | Action 1, step 7: the enemy turns (animation 3) until it faces its target, within 0x800 (about 11 degrees) either side, or its wait runs out |
| `Enemy30_Attack` | Action 2, attacking: shows the enemy at full height as a step starts and runs the current attack step |
| `Enemy30_RunHurtAction` | Action 3, hurt: marks its enemy set as hurt (bit 0x10 of `dead`), shows the enemy at full height as a step starts, and runs the current hurt step |
| `Enemy30_PlayHurtMotion` | Action 3, step 0: the enemy flinches |
| `Enemy30_Recoil` | Action 3, step 1: the enemy is thrown back (animation 0xC), facing the one who hit it (partner) |
| `Enemy30_Die` | Action 4, down and dying: shows the enemy at full height as a step starts and runs the current step |
| `Enemy30_GetUp` | Action 4, step 1: the enemy gets up (animation 0xF), turned half round, and goes back to standing and waiting (action 1, step 4) |
| `Enemy30_FallDown` | Action 4, step 4: the enemy falls down (animation 0x11), then lies and gets up or dies, by its health |
| `Enemy30_Recover` | Action 4, step 5: the enemy gets up (animation 0x12) and chooses what to do about its target |
| `Enemy30_SetStepTimers` | Set how long the step that is starting lasts (timer1, in frames), then choose its variant |

### [enemy30_actions_f2.c](enemy30_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) |
| `Enemy30_UpdateF2` | Per-frame update of an actor: saves its position and rotation, clears its transient flags, updates its target relation and timers, runs the handler of its ... |
| `Enemy30_GlideToSentPoseF2` | Moves the actor to its saved position and heading over 20 frames, playing motion 4 (far) or 3 (near), then puts its saved action back |
| `Enemy_StepHiddenReturn` | State handler for a hidden enemy that comes back for its target: step 0 hides it with no health and clears its set's byte 0x2A, step 1 waits for byte 0xC48 and ... |
| `pick_random_step` | Remembers the current action and step, enters action 1 and picks the next step: 1 or 3 after step 2, otherwise one of four ids from a table |
| `seed_actor_variant` | Seeds the fourth action byte for the current action: 0 or 1 at random for action 1 step 6, a distance class (0 to 2) for action 2 step 0, the low nibbles of ... |
| `update_swinging_turn` | Turns the actor toward `yaw` by a clamped amount, with a sideways yaw bias that swings back and forth: a countdown flips its direction each time it runs out |
| `Enemy30_HideInFlaggedRooms` | The same check as Licker_HideInFlaggedRooms, kept by another unit of the original program |

### [enemy30_chase_and_roam.c](enemy30_chase_and_roam.c)

| Function | What it does |
|---|---|
| `tick_chase_turn` | Action 1, step 6: the enemy runs at its target (animation 4), weaving from side to side as it goes, until its wait runs out or it is within 150 units |
| `Enemy30_StandAndWait` | Action 1, step 4: the enemy stands (animation 0) until its wait runs out, then chooses again |
| `tick_roam` | Action 1, step 3: the enemy roams (animation 3), weaving round a random direction, until its wait runs out; then it does something else at random |

### [flight.c](flight.c)

| Function | What it does |
|---|---|
| `set_category_scale` | Gives the enemy the size stored for its category, the same on all three axes |
| `Enemy30_Init` | Start hidden unless the record already has a saved action |
| `set_flight_rate` | The height above the landing threshold and then the playback rate share a field |
| `start_flight` | Starts a flight: turns the enemy's heading into a ground step and uses its sideways and forward parts as the flight velocity |
| `reset_flight_record` | Brings the enemy back into play: visible, at full health, at its category size, marked as having entered and not dead, and records the change |
| `move_in_flight` | Moves the enemy one frame along its flight velocity, after pulling the velocity down by the enemy's weight |
| `Type30_BallisticEntry` | Use the flight time to set the playback rate, then switch to motion 7 on landing |
| `Type30_JumpAndAttach` | Try to attach to the target during the jump |
| `update_attachment` | Steps the enemy that is attached to a target: it moves on when the target is inactive or hit hard, and lets go (health 0) when the target is in its grab state |
| `Type30_LatchAndRelease` | The last action byte packs the attachment in two nibbles |
| `Type30_PickFreeSlot` | Facing the same way opens slots 3 through 9 |
| `set_attachment_pitch` | Turns the attachment axis to the target's heading and tilts the enemy's pitch to face along it |
| `Enemy30_PlaceSlotsOnBones` | The last four slots lie midway between two bones |
| `Enemy30_OnHit` | Its hit handler: finds who hit it, shows the hit effect and plays sound 6, takes the damage (marking its set beaten when that kills it), then picks the step: ... |
| `Type30_LeapAtTarget` | Action 2, step 0: leaps toward its target, attaches in mid-air when a target bone slot opens, or lands into action 1 step 4 |
| `Type30_FallFromTarget` | Action 3, step 2: falls backward from the held partner to the floor with motion 13, then enters action 4 at step 0 or step 3 by health |

### [flight_offsets.c](flight_offsets.c)

### [hit_shapes.c](hit_shapes.c)

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [tick_offset_start.c](tick_offset_start.c)

| Function | What it does |
|---|---|
| `tick_offset_start` | Action 4, step 0: the enemy lies on the floor (animation 0xE), then gets up or dies, by its health |

### [type_30_falls_f2.c](type_30_falls_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy30_FallWithEffectsStep` | Action 4, step 2 (File 2): the dead enemy falls one way (animation 0x10) with its death effects, then lies dead (step 3) |
| `Enemy30_FallOtherWayStep` | Action 4, step 6 (File 2): as Enemy30_FallWithEffectsStep, but it falls the other way (animation 0x13) and then fades (step 7) |

### [type_30_held_motions_f1.c](type_30_held_motions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_60bd20_primary_four_effect` | Action 4, step 2: the dead enemy falls one way (animation 0x10) with its death effects, then lies dead (step 3) |
| `tick_actor_60bd20_primary_effect` | Action 4, step 6: as tick_actor_60bd20_primary_four_effect, but it falls the other way (animation 0x13) and then fades (step 7) |

### [type_30_motion_and_target.c](type_30_motion_and_target.c)

| Function | What it does |
|---|---|
| `switch_motion_with_action_blend` | Start an animation for enemy type 30 |
| `choose_approach_or_contact_step` | Choose what enemy type 30 does about its target, then start that step |
| `set_action_and_step_keeping_previous` | Start action `act` at step `step`: remember the old pair (prevAct), set the new step's wait and tell the other players' machines |
| `init_vertical_flight_frames` | Start a jump or a fall |
| `select_action_4_step_by_hp` | After a fall, choose how it gets up or dies, by its health |
| `select_action_4_by_hp_or_knockdown` | After a flinch: when it has no health left or is worn down (knockDown 1000 or more), it falls down (action 4, step 4) if alive, or dies (step 7) |
| `derive_ballistic_duration_and_step` | Start a jump that goes up and comes down to the same height |

### [type_30_setup_and_drop_f1.c](type_30_setup_and_drop_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy30_Init` | Sets up a 0x60BD20-group actor: its rotation matrix, shadow, collision and look state and the scale of its category, then action 1 when its saved state is set, ... |

### [type_30_shrink_timer.c](type_30_shrink_timer.c)

| Function | What it does |
|---|---|
| `IdS32` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Enemy30_GlideToSentPose` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 3 (4 when it is more than 200 away), then takes over the action and timers ... |
| `tick_shrink_timer` | Shrinks a dead enemy away over a second (its height scale runs to 0), then moves it to action 5 |
| `tick_fade_timer` | As tick_shrink_timer, without clearing its health |
| `Enemy30_ComeBack` | An enemy hidden without health until its state byte is set again; when its timer then ends it goes for a target within 250 or stands |
| `pick_random_step` | Remembers the current action, picks the next step (a table entry, or 1 or 3 in step 2), and restarts the action |
| `update_swinging_turn` | Turns the actor towards a yaw relative to its heading, with a bias that swings to the other side every two seconds; the step of both follows from the limit |

### [type_30_switch_motion_f2.c](type_30_switch_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `switch_motion_with_action_blend` | Start an animation for enemy type 30 (File 2's copy of the one in type_30_motion_and_target.c) |

### [type_30_update_and_seed_f1.c](type_30_update_and_seed_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy30_Update` | Enemy type 30's whole frame |
| `seed_actor_variant` | Choose act[3], the variant of the step that is starting: action 1, step 6 (the chase): which side it weaves to first, at random; action 2, step 0 (the leap): ... |

Made by `tools/signs.py`.
