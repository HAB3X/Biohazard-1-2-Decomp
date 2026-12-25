# Type 30

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **type 30**

**This folder:** Enemy type 30, probably the small creatures the G mutant lets loose: their moves, attacks, being hurt and dying.

## How it works

- **In the game:** probably the small creatures the G mutant lets loose: they jump, latch on to a character and cling to the body, roam and chase.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. When dead it shrinks away; online it slides to the pose another player's console sent.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Not worked out yet:** which creature it is is not proven yet; `GMutant_MoveWaitingOne` in `g_mutant.c` places waiting type 30 enemies.
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [enemy30_actions.c](enemy30_actions.c)

| Function | What it does |
|---|---|
| `Enemy30_RunMoveAction` | Action 1, moving: what enemy type 30 does each frame while it moves about |
| `Enemy30_Idle` | Action 1, step 1: the enemy idles (animation 0) for a number of loops, then does something else at random |
| `Enemy30_IdleTwoPart` | Action 1, step 2: the enemy idles another way (animation 1) for a number of loops, then plays animation 2 and does something else at random |
| `Enemy30_ApproachStep` | Action 1, step 5: the enemy walks (animation 3) towards its target, turning as it goes, until its wait runs out or it is within 150 game units |
| `Enemy30_TurnToTargetStep` | Action 1, step 7: the enemy turns (animation 3) until it faces its target, within 0x800 (about 11 degrees) either side, or its wait runs out |
| `Enemy30_Attack` | Action 2, attacking: shows the enemy at full height as a step starts and runs the current attack step |
| `Enemy30_RunHurtAction` | Action 3, hurt: marks its enemy set as hurt (turns on the 0x10 mark of the set's `dead` number; which code reads that mark has not been checked), shows the ... |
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
| `FlagTest` | Answers whether flag n of a block of flags is on: the flags are kept 32 to a word, so flag n is in word n / 32, at mark n % 32 (n >> 5 and n & 0x1F in the code) |
| `Enemy30_UpdateF2` | Runs one frame of enemy type 30 in File 2: what the game does for it before and after its action |
| `Enemy30_GlideToSentPoseF2` | Action 1, step 8 (online): the enemy slides over 20 frames (two thirds of a second) to the place and heading another player's machine sent, walking (animation ... |
| `Enemy30_ComeBackF2` | Action 5: the enemy waits hidden, without health, to come back, then goes for someone or stands |
| `Enemy30_PickRandomStep` | Picks the enemy's next step of action 1 (moving about) and starts it, keeping the old action and step (in unkBFC and unkBFD, prevAct): after step 2, step 1 or ... |
| `Enemy30_PickActionDetail` | Sets the spare number of the enemy's new step (act[3]): 0 or 1 at random in action 1, step 6; for the leap (action 2, step 0), how far the target is (unkBEC, ... |
| `Enemy30_SwingTurn` | Turns the enemy towards a direction, swinging from side to side as it goes; a count flips the swing's side each time it runs out |
| `Enemy30_HideInFlaggedRooms` | Hides the enemy in rooms whose event flag says so, only in the three Showdown scenarios (21 to 23): there, when the event flag numbered as the room (in ... |

### [enemy30_chase_and_roam.c](enemy30_chase_and_roam.c)

| Function | What it does |
|---|---|
| `Enemy30_ChaseTurn` | Action 1, step 6: the enemy runs at its target (animation 4), weaving from side to side as it goes, until its wait runs out or it is within 150 game units |
| `Enemy30_StandAndWait` | Action 1, step 4: the enemy stands (animation 0) until its wait runs out, then chooses again |
| `Enemy30_Roam` | Action 1, step 3: the enemy roams (animation 3), weaving round a random direction, until its wait runs out; then it does something else at random |

### [enemy30_glide_shrink_and_turn.c](enemy30_glide_shrink_and_turn.c)

| Function | What it does |
|---|---|
| `IdS32` | Hands back the number it is given |
| `Enemy30_GlideToSentPose` | Action 1, step 8 (online): the enemy slides over 20 frames (two thirds of a second) to the place and heading another player's machine sent (see ... |
| `Enemy30_ShrinkAway` | Action 4, step 3: the dead enemy shrinks into the floor over one second (its height scale runs down to 0), then goes into hiding (action 5) |
| `Enemy30_ShrinkAwayKeepHealth` | Action 4, step 7: as Enemy30_ShrinkAway, but its health is left as it is |
| `Enemy30_ComeBack` | Action 5: the enemy waits hidden, without health, to come back |
| `Enemy30_PickRandomStep` | Picks the enemy's next step of action 1 (moving about) and starts it, keeping the old action and step (prevAct) |
| `Enemy30_SwingTurn` | Turns the enemy towards a direction, swinging from side to side as it goes (a weaving walk) |

### [enemy30_lie_down.c](enemy30_lie_down.c)

| Function | What it does |
|---|---|
| `Enemy30_LieDown` | Action 4, step 0: the enemy lies on the floor (animation 0xE), then gets up or dies, by its health |

### [flight.c](flight.c)

| Function | What it does |
|---|---|
| `set_category_scale` | Gives the enemy the size its type's table sets (Enemy_GetScale), the same across, up and along |
| `Enemy30_Init` | Action 0: sets enemy type 30 up on its first frame |
| `set_flight_rate` | Sets up a jump's timing: init_vertical_flight_frames works out how many frames the jump takes from its height above a point 25 game units over its floor ... |
| `start_flight` | Starts a jump: turns "step" (a move forward, measured from the enemy) the way the enemy faces and keeps its sideways and forward parts as the jump's speed a ... |
| `reset_flight_record` | The enemy comes (back) into play: drawn, at full health, at its type's size, no longer counted dead in its room record, marked as having come in (in its own ... |
| `move_in_flight` | Moves the enemy one frame along its jump: gravity (unkD0, which is accel[1]: game units a frame, taken off each frame) pulls its up-down speed down first |
| `Enemy30_JumpIn` | Action 1, step 0: the enemy jumps into the room |
| `Enemy30_JumpAndLatch` | Action 2, step 2: the enemy jumps at its target with sound 0x15 and latches on if it touches a character on the way and a free place on that character's body ... |
| `update_attachment` | One frame of holding on to a character (piece 1 of Enemy30_HoldOn) |
| `Enemy30_HoldOn` | Action 2, step 1: the enemy holds on to a character and bites, then jumps off |
| `Enemy30_PickFreeSlot` | Looks for a free place on the target's body to cling to: the free place nearest the enemy |
| `set_attachment_pitch` | Tilts the enemy (rot[0]) to lie along a line on the target's body, so that it clings flat to an arm or the back: the line is first seen from the target's front ... |
| `Enemy30_PlaceSlotsOnBones` | Keeps a clinging enemy on its place on the target's body: places 0 to 5 follow one bone (a bone is one moving part of the model), places 6 to 9 sit midway ... |
| `Enemy30_OnHit` | What happens when enemy type 30 is hit: it takes the damage and reacts |
| `Enemy30_LeapAtTarget` | Action 2, step 0: the enemy crouches and leaps at its target; it latches on in the air when it touches a character with a free place on its body, else it lands ... |
| `Enemy30_FallOffTarget` | Action 3, step 2: the enemy is thrown off the character it held and falls to the floor (animation 13), then lies down (action 4 step 0, Enemy30_LieDown) or, ... |

### [flight_offsets.c](flight_offsets.c)

### [hit_shapes.c](hit_shapes.c)

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [type_30_falls_f2.c](type_30_falls_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy30_FallWithEffectsStep` | Action 4, step 2 (File 2): the dead enemy falls one way (animation 0x10) with its death effects, then lies dead (step 3, Enemy30_ShrinkAway, which shrinks it ... |
| `Enemy30_FallOtherWayStep` | Action 4, step 6 (File 2): as Enemy30_FallWithEffectsStep, but it falls the other way (animation 0x13) and then fades (step 7, Enemy30_ShrinkAwayKeepHealth, ... |

### [type_30_held_motions_f1.c](type_30_held_motions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy30_FallWithEffectsStep` | Action 4, step 2: the dead enemy falls one way (animation 0x10) with its death effects, then lies dead (step 3, Enemy30_ShrinkAway, which shrinks it down into ... |
| `Enemy30_FallOtherWayStep` | Action 4, step 6: as Enemy30_FallWithEffectsStep, but it falls the other way (animation 0x13) and then shrinks down into the floor (step 7, ... |

### [type_30_motion_and_target.c](type_30_motion_and_target.c)

| Function | What it does |
|---|---|
| `switch_motion_with_action_blend` | Start an animation for enemy type 30 |
| `choose_approach_or_contact_step` | Choose what enemy type 30 does about its target, then start that step |
| `set_action_and_step_keeping_previous` | Start action `act` at step `step`: remember the old pair (prevAct), set the new step's wait and tell the other players' machines |
| `init_vertical_flight_frames` | Start a jump or a fall |
| `Enemy30_GetUpOrDie` | After a fall, choose how it gets up or dies, by its health |
| `select_action_4_by_hp_or_knockdown` | After a flinch: when it has no health left or is worn down (its knock-down count, which builds up with each hit, has reached 1000), it falls down (action 4, ... |
| `derive_ballistic_duration_and_step` | Start a leap that rises and comes back down to the height it left from |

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
| `Enemy30_PickActionDetail` | Choose act[3], the variant of the step that is starting: action 1, step 6 (the chase): which side it weaves to first, at random; action 2, step 0 (the leap): ... |

Made by `tools/signs.py`.
