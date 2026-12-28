# Movement

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **movement**

**This folder:** Standing, walking, running, turning and aiming from the controls.

## How it works

- **In the game:** standing, walking, running, turning, backing away and aiming from the controls.
- **How:** each frame the character's step runs a list of control checks; the first check that matches the buttons held picks the next step (`action_checks.c`: standing and steps 1 to 8; `step_check_chains.c`: the other steps of action 1).
- **Not worked out yet:** floors of kind 3 (step set 1, steps 0x4A to 0x5A) are probably water; `action_checks.c`'s file top says why.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_checks.c](action_checks.c)

| Function | What it does |
|---|---|
| `Char_CheckWalk` | Starts walking when forward is held: the walking step (entry 3) of the step list for the ground it is on (`set`; see the file top) |
| `Char_CheckRun` | Starts running when forward and run are held: the running step (entry 6) of the step list for the ground it is on (`set`) |
| `Char_CheckNothingBeforeRun` | An empty check: it never starts anything, so the next check runs |
| `Char_CheckBackAway` | Starts backing away when back is held: entry 9 of the step list for the ground it is on (`set`) |
| `Char_CheckAim` | Starts aiming (action 2) when an aim button is held: CTRL_AIM (0x400) aims at the nearest target (Char_PickAimTarget), CTRL_AIM_FREE (0x40) at nothing |
| `Char_CheckQuickTurn` | Starts the quick turn (step 0x15: the character spins round to face the other way) when run is pressed while back is held |
| `Char_CheckReload` | Starts step 0x38, the reload, when use item (CTRL_USE_ITEM, 0x800) is pressed while the weapon in hand is below its capacity and the inventory holds more ... |
| `Char_CheckConfirmWhileBusy` | Starts step 0xB7 when confirm (0x20) is pressed while status bit 0x80 is set |
| `Char_CheckStickFlick` | Starts step 0x11 when the left stick is flicked up and step 0x3C when it is flicked down, unless the character's character is already doing that step's move ... |
| `Char_CheckNothingAfterCondition` | An empty check: it never starts anything, so the next check runs |
| `check_action_button_for_local_player` | The action button's check: when confirm (0x20) is pressed, runs Char_CheckActionButton (doors, zones, pick-ups, helping a partner) |
| `Char_CheckNothingAfterStickFlick` | An empty check: it never starts anything, so the next check runs |
| `Char_CheckNothingAfterZonesA` | An empty check: it never starts anything, so the next check runs |
| `Char_CheckNothingAfterZonesB` | An empty check: it never starts anything, so the next check runs |
| `Char_CheckMarkRunAim` | Starts Mark's own special action when you play Mark and hold run and an aim button (0x40 or 0x400) together: action 2, step 0x15, started at piece 10 (the ... |
| `Char_CheckObstacle` | Looks at what is in front of the character and, when you press confirm (0x20) there, starts the move for it |
| `Char_DoZoneAction` | Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that the game's table of zone actions gives for that ... |
| `Char_CheckZonesAndIdle` | What a character does where it stands: it touches the zones around it, starts a pending reaction or door, takes a zone action, or leans against a pushable ... |
| `Char_CheckTurn` | Starts a turn from the turn buttons (left 4, right 8) with the turning steps of the step list for the ground it is on (`set`) |
| `Char_CheckStandActions` | The control check of standing (steps 0 and 0x46): when you press a button while the character stands still, this picks what it starts |
| `Char_CheckConditionChange` | Starts step 0x62 when the character's condition (fine, caution, danger, or 3 with no health left) is no longer the one its motion started with: the character ... |
| `Char_HandleJointRequest` | Takes a pending request to walk as a pair, one character holding up the other on its shoulder |
| `Char_ChooseActionTurningOnSpot` | The control check of steps 1 and 2 (turning on the spot) |
| `Char_ChooseActionWalking` | The control check of step 3 (walking) |
| `Char_ChooseActionTurningWalking` | The control check of steps 4 and 5 (turning while walking): walking's checks, with letting go of forward before the turn, and walking on (Char_CheckResumeWalk) ... |
| `Char_ChooseActionRunning` | The control check of step 6 (running) |
| `Char_ChooseActionTurningRunning` | The control check of steps 7 and 8 (turning while running): running's checks, with the stop before the turn, and running on (Char_CheckResumeRun) last |
| `Char_CheckWalkTurn` | When you let go of forward while walking, the character turns on the spot if a turn button is held (right 8, left 4: entries 1 and 2 of the step list for what ... |
| `Char_CheckResumeWalk` | With forward held, goes back to walking (the walking step, 3, started past its opening piece so the walk carries on) |
| `Char_CheckResumeRun` | With forward held, goes back to running (the running step, 6, started past its opening piece so the run carries on) |
| `Char_CheckStopTurn` | While running: when you let go of forward, the character turns on the spot if a turn button is held (right 8, left 4; the step list comes from its motion kind, ... |
| `Char_CheckTurnPressed` | Starts a turn on the spot when a turn button is pressed: entry 1 of the step list for the ground it is on (`set`) for right (button 8), entry 2 for left ... |
| `Char_CheckTurnReleased` | With both turn buttons (left 4, right 8) let go, ends the turn: its piece is marked 0xFF, finished, and the character stands |
| `Char_CheckZonesInStep16` | The control check of step 0x16, picking something up: for a player, runs Char_CheckZonesAndIdle, so a zone or a door can still take over while the character ... |
| `Char_ChooseActionQuickTurning` | The control check of step 0x15 (the quick turn) |
| `Char_CheckActionButton` | What the action button does where the character stands |

### [action_checks_f2.c](action_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_CheckWalk` | Starts walking when forward is held: the walking step (entry 3) of the step list for the ground it is on (`set`: 0 ordinary floors, 1 water, 2 after a climb; ... |
| `Char_CheckRun` | Starts running when forward and run are held: the running step (entry 6) of the step list for the ground it is on (`set`, as in Char_CheckWalk) |
| `Char_CheckBackAway` | Starts backing away when back is held: entry 9 of the step list for the ground it is on (`set`, as in Char_CheckWalk) |
| `Char_CheckTurnPressed` | Starts a turn on the spot when a turn button is pressed: entry 1 of the step list for the ground it is on (`set`, as in Char_CheckWalk) for right (button 8), ... |
| `Char_CheckTurn` | Starts a turn while a turn button is held or pressed, by the kind of motion the character is in: on the spot, walking, running (a walking turn while status ... |
| `resume_turn_step_from_held_button` | While the player steers with the stick (status bit 0x800000), a held turn button (right 8, left 4) starts the turn on the spot again from the step list `dir` ... |
| `Char_CheckStopTurn` | While running: when you let go of forward, the character turns on the spot if a turn button is held (right 8, left 4; the step list comes from what it is ... |
| `Char_CheckWalkTurn` | When you let go of forward while walking, the character turns on the spot if a turn button is held (right 8, left 4; the step list comes from its motion kind: ... |
| `Char_CheckZonesAndIdle` | What a character does where it stands: it touches the zones around it, starts a pending reaction or door, takes a zone action, or leans against a pushable ... |

### [char_step_lift_zones.c](char_step_lift_zones.c)

| Function | What it does |
|---|---|
| `Char_StepLiftZones` | Handles the forward and back buttons while a character is on a lift floor |

### [control_priority.c](control_priority.c)

| Function | What it does |
|---|---|
| `Char_StepClip101CRelease` | The control check of step 0x5A, the quick turn on a kind-3 floor (Char_PrioritizeControls starts it) |
| `Char_PrioritizeControls` | The control check of step 0x4A, standing on a kind-3 floor: what a button starts there |

### [step_check_chains.c](step_check_chains.c)

| Function | What it does |
|---|---|
| `Char_ChooseActionBackingAway` | The control check of step 9 (backing away) |
| `Char_ChooseActionTurningBackingAway` | The control check of steps 0xA and 0xB (turning while backing away): backing away's checks, with letting go of back before the turn, and backing away on ... |
| `Char_ChooseActionStep0C` | The control check of step 0xC (what the character does in that step is not known yet; its animation is 0x2004, the one the backing-away step also plays) |
| `Char_ChooseActionSteps0D0E` | The control check of steps 0xD and 0xE (step 0xC's turns, one each way): step 0xC's checks, then back to step 0xC while forward is held (Char_ResumeStep0C) |
| `Char_CheckNothingInStep19` | The control check of step 0x19: its only check is an empty one, so it always answers 0 |
| `Char_CheckStep1AConfirm` | The control check of step 0x1A, the character bent beside an item while the "pick this up?" question is on screen (Char_AlignAndHoldForPickUpConfirm) |
| `Char_CheckStep1DConfirm` | The control check of step 0x1D, pushing at a door (Player_DoorPush: walk to the door's spot and play the first two animations of the push): at piece 0x14, ... |
| `Char_CheckZonesInStep39` | The control check of step 0x39 (holding the middle animation of a door push, at the door's spot): for a player, runs Char_CheckZonesAndIdle, so a zone or a ... |
| `turn_actor_yaw_to_stick_heading` | Turns the character while it uses an item at a spot: holding right (8) turns it by 0x800 a frame one way, left (4) the other (0x800 is a 32nd of a turn; ... |
| `Char_CheckStep2CInterrupt` | The control check of step 0x2C (walking on through a doorway; no C for the step yet): once its second progress number (act[3]) is 1, the animation has covered ... |
| `Char_ChooseActionStopping` | The control check of step 0x32 (the stop after step 0xC; Char_CheckStep0CEnd starts it) |
| `Char_ChooseActionSteps0F1034` | The control check of steps 0xF, 0x10 and 0x34 (on a lift floor), for players only: the action button, zones and idle, then the lift's own buttons ... |
| `Char_CheckStepEndButton` | The control check of steps 0x3E to 0x40 (0x3E and 0x3F reloading the weapon in hand, 0x40 combining two items): pressing run (0x10) ends the step (its piece is ... |
| `Char_ChooseActionReadyTurningOnSpot` | The control check of steps 0x4B and 0x4C (turning on the spot in set 1) |
| `Char_ChooseActionReadyWalking` | The control check of step 0x4D (walking in set 1) |
| `Char_ChooseActionReadyTurningWalking` | The control check of steps 0x4E and 0x4F (turning while walking in set 1): step 0x4D's checks, with letting go of forward before the turn, then walking on ... |
| `Char_ChooseActionReadyRunning` | The control check of step 0x50 (running in set 1) |
| `Char_ChooseActionReadyTurningRunning` | The control check of steps 0x51 and 0x52 (turning while running in set 1): step 0x50's checks with the turn after them, then running on (step 0x50, past its ... |
| `Char_ChooseActionReadyBackingAway` | The control check of step 0x53 (backing away in set 1) |
| `Char_ChooseActionReadyTurnBackAway` | The control check of steps 0x54 and 0x55 (turning while backing away in set 1) |
| `Char_CheckObstacleInStep3A` | The control check of step 0x3A (what the character does in that step is not known yet; the step has no C yet): once its second progress number (act[3]) is 2 it ... |
| `Char_ClearJointRequest` | Turns down or clears a request to walk as a pair (one holding up the other on its shoulder): the request is forgotten and who is kept as the one it was with ... |
| `Char_TouchZonesAndAct` | Touches the zones under the character and takes a zone action if there is one (Char_DoZoneAction), telling the other players' machines (update kind 3, "a zone ... |
| `Char_ResumeBackAway` | With back held, goes back to backing away (the backing-away step, 9, started past its opening piece so it carries on) |
| `Char_ResumeStep0C` | With forward held, goes back to step 0xC, started past its opening piece so it carries on after its turn |
| `wait_for_item_action_confirmation` | The control check of step 0x24: using an item at a spot, where the server must agree (online) |
| `resume_turn_step_from_held_button` | While the player steers with the stick (status bit 0x2000), a held turn button (right 8, left 4) starts the turn on the spot again from the step list `dir` ... |
| `Char_CheckStep0CEnd` | Ends step 0xC. With forward let go, a character in danger, or on a slope (a floor of kind 1), stands (its piece is marked 0xFF, finished); otherwise it starts ... |

### [step_check_chains_f1.c](step_check_chains_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_WaitForServerAnswer` | The control check of step 0x36: online, the character has asked the server to open or push a thing (Char_CheckActionButton starts the step) and waits for the ... |
| `Char_CheckBackAwayRelease` | When you let go of back while backing away, the character turns on the spot if a turn button is held (right 8, left 4; the step list comes from what it is ... |

### [step_check_chains_f2.c](step_check_chains_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_ChooseActionBackingAway_f2` | The control check of step 9 (backing away) |
| `Char_CheckZonesInStep16` | The control check of step 0x16, picking something up: for a player, runs Char_CheckZonesAndIdle, so a zone or a door can still take over while the character ... |
| `Char_CheckZonesInStep39_f2` | The control check of step 0x39 (what the character does in that step is not known yet): for a player, runs Char_CheckZonesAndIdle, so a zone or a door can take ... |
| `Char_CheckStep2CInterrupt_f2` | The control check of step 0x2C (what the character does in that step is not known yet): once its second progress number (act[3]) is 1, the animation has ... |
| `Char_ChooseActionReadyBackingAway_f2` | The control check of step 0x53 (backing away on a kind-3 floor) |
| `Char_ChooseActionReadyTurnBackAway_f2` | The control check of steps 0x54 and 0x55 (turning while backing away on a kind-3 floor) |
| `func_00622570` | The control check of step 0x5A, the quick turn on a kind-3 floor; File 1's twin is Char_StepClip101CRelease (control_priority.c) |
| `Char_WaitForServerAnswer` | The control check of step 0x36: the character has asked the server to open or push a thing and waits for the answer |
| `Char_CheckBackAwayRelease` | When you let go of back while backing away, the character turns on the spot if a turn button is held (right 8, left 4; the step list comes from what it is ... |

Made by `tools/signs.py`.
