# Zombie

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **zombie**

**This folder:** The zombie (enemy type 1): how it walks about, goes for a player, grabs and bites, falls when hit and gets up again.

## How it works

- **In the game:** the zombie, the most common enemy: it wanders or waits, goes for a player, grabs and bites, falls when hit and gets up again, and can follow players through doors.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Every zombie also has a kind, copied from its enemy set, that picks how it moves; it can lie, sit, knock on a door or break through a window before it starts (the starting states are from caprado's notes, not checked against our code).
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Not worked out yet:** File 2's `zombie_f2.c` also holds enemy type 45 up to func_005EA0C0; which enemy that is, is not known yet.
- **Read more:** [docs/enemies/zombie.md](../../../../docs/enemies/zombie.md), [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_checks.c](action_checks.c)

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_ApproachDetourGoal` | The zombie walks to a point to one side of its target (its detour goal, goalPos) to come at the player another way |
| `Zombie_HoldSetOffset` | The zombie stays at its post: 30 game units in front of its enemy set's place (D_006E5548, turned the way it faces), groaning now and then |
| `Zombie_StandUp` | Hurt step 4: the zombie falls to the floor after a hit |
| `Zombie_SwitchIdleByIncline` | The zombie walks for a while (timer1, in frames at 30 a second), using the fast walk for the ground under it: 8 on the flat, 0xC uphill, 0xE downhill, changing ... |
| `Z_F32` | Hands back the number it is given |
| `Zombie_RunScriptOp` | Carries out one command of a zombie's little script: some rooms give a zombie a list of commands to follow (wait, walk to a place, use a door) |
| `Zombie_HoldDoorAndStepToSpot` | Piece 7 of Zombie_GoThroughDoor (action 7, step 0): the zombie waits at a shut door, edging onto its spot |
| `Zombie_WaitSlopeAndCrossDoor` | Piece 3 of Zombie_OpenDoor (action 7, step 1): the zombie walks through the open door for timer1 frames, with the fast walk for the ground under it (8 flat, ... |
| `Zombie_ChooseBaseAction` | Chooses what a zombie of the ordinary kinds (rows 0, 8 and 10 of the choosers) does next about its target |
| `Zombie_ChooseNextAction` | Chooses the zombie's next action by its plan (unkD60, a number its room set-up gives), for zombies of kind 1 |
| `Zombie_FlagSet` | Answers whether event flag id is on |
| `Zombie_TickScriptWait` | Each frame of a zombie's little room script: is its command done? When it is, the zombie goes on to the next command (Zombie_RunScriptCommand) |
| `Zombie_WaitInitialIncline` | Action 10, step 1: the zombie comes back into the room walking |

### [chase_and_grab_data.c](chase_and_grab_data.c)

### [effect_f2.c](effect_f2.c)

**File 2 only.**

### [entrance_f1.c](entrance_f1.c)

**File 1 only.**

### [fade_f2.c](fade_f2.c)

**File 2 only.**

### [paired.c](paired.c)

### [script_patterns_f1.c](script_patterns_f1.c)

**File 1 only.**

### [script_zones_f1.c](script_zones_f1.c)

**File 1 only.**

### [step_offsets.c](step_offsets.c)

### [step_offsets_f1.c](step_offsets_f1.c)

**File 1 only.**

### [step_offsets_f2.c](step_offsets_f2.c)

**File 2 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [substeps_f1.c](substeps_f1.c)

**File 1 only.**

### [substeps_f2.c](substeps_f2.c)

**File 2 only.**

### [type_45_attack_and_doors_f2.c](type_45_attack_and_doors_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Angle_FromRadians` | An angle in radians as one of 65,536 parts of a turn |
| `Enemy45_TryAttack` | Picks an attack by how far its target is, how it stands and how hurt it is, and starts it when it notices the target |
| `Enemy45_StepAtDoor` | Is at a door: looks what the door ahead asks for and in which state its switch is, and goes to the step that fits; without one it moves on to its spot |
| `Enemy45_StepWalkToDoor` | Walks to the next door of its route, by a nav point when something is in the way, and opens it when it is there |
| `Zombie_EaseHeadLook` | Eases the head round to the angles in `ang`, a quarter of the way at a time and never past 67 degrees, and turns its bone |

### [type_45_come_through_door_f2.c](type_45_come_through_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_ComeThroughDoor` | Comes into the room through its door, or at the place the room has for it |

### [type_45_door_data_f2.c](type_45_door_data_f2.c)

**File 2 only.**

### [type_45_go_through_door_f2.c](type_45_go_through_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_GoThroughDoor` | Turns to the door, opens it and leaves the room by it |

### [type_45_hit_shapes_f2.c](type_45_hit_shapes_f2.c)

**File 2 only.**

### [type_45_motion_events_f2.c](type_45_motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_PlayMotionEvents` | Plays the steps and sounds of motions 0x64 to 0x73 on their frames; what it calls out in motion 0x69 goes by what it is doing |

### [type_45_steps_f2.c](type_45_steps_f2.c)

**File 2 only.**

### [type_45_update_and_choice_f2.c](type_45_update_and_choice_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_Update` | Updates an enemy of type 45 for one frame: hits, the step of its action, movement, knockbacks and the message of the frame; when its set belongs in another ... |
| `Enemy45_StepAttackFromAhead` | Goes to the point 50 units ahead of its target and turns round to it while its attack plays |
| `Enemy45_StepLieAtSpot` | Walks to its spot, turns as it wants and lies down there; then its set's flag says whether it is gone |

### [type_45_walk_to_door_f2.c](type_45_walk_to_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_StepWalkUpToDoor` | Turns to the door, walks up to it, and goes on to the step that opens it, or gives up |

### [type_45_walk_to_spot_f2.c](type_45_walk_to_spot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_StepWalkToSpot` | Walks to the door or the spot of its room, round what is in the way, and starts the step that belongs to it |

### [zombie.c](zombie.c)

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Tells whether an event flag is set (not 0 when it is) |
| `Enemy_PickRoutePoint` | Picks a point near a zombie's route (a route is a set of points, nodes, joined by paths that enemies walk along) |
| `Zombie_Update` | The zombie's frame: it keeps its old position and angles, looks at its target, answers a hit, runs the function of its current action, moves, applies pushes ... |
| `Zombie_SendEventOnce` | Tells the other players, once, a message about the zombie from the scenario's table (Enemy_SendScenarioMessageOnce sends it only the first time) |
| `Zombie_Init` | Sets the zombie up when it appears: its gravity, shadow and collision sphere by its variant, then its first action: its enemy set is in another room: hidden ... |
| `Zombie_RunMoveStep` | Action 1 (calm), for zombies of kind 6 (row 6 of gZombieMoveByKind in File 1; File 2 uses it for more kinds): runs the function of its current step |
| `Zombie_MoveStepOffFloor` | Action 1 (calm), for zombies of kind 7 (kinds 3 and 4 in File 2): runs the function of its current step and keeps the zombie off the floor (it is not put on ... |
| `Zombie_IdleLoop` | Action 1, step 0, piece 1 (File 2: also steps 21 and 22): plays its idle motion |
| `Zombie_WaitThenReact` | Action 1, step 0, piece 2 (File 2: also steps 21 and 22): waits a little (timer0, the two bytes at unkC); then, when it still has a target, it starts to wander ... |
| `Zombie_WalkRoute` | Action 1, step 1 (walking its route): runs the function of its current piece (gZombieWalkRoutePieces) |
| `Zombie_WalkRouteStart` | Action 1, step 1, piece 0: starts walking (motion 5 in File 1, 2 in File 2) to the next point of its route (unkB9D picks its route group) |
| `Zombie_WalkRouteTurnTimer` | Turns the zombie toward its route goal while it walks; when its walk time ends it picks what to do next |
| `Zombie_WalkRouteLoop` | Action 1, step 1, piece 3: walks along its route, turning to the next point, until this motion ends; then the next walking motion starts and it goes back to ... |
| `Zombie_Rush` | Action 1, step 5 (a short fast dash): runs the function of its current piece (gZombieRushPieces) |
| `Zombie_RushStart` | Action 1, step 5, piece 0: starts the walk motion at triple speed (unkC40, its motion speed, 3) for three plays of the motion (timer1 3); piece 1 slows it back ... |
| `Zombie_Pause` | Action 1, step 6 (a short pause): runs the function of its current piece (gZombiePausePieces) |
| `Zombie_ReachForTarget` | Action 1, step 9 (reaching for its target): runs the function of its current piece (gZombieReachForTargetPieces) |
| `Zombie_ReachForTargetStart` | Action 1, step 9, piece 0: starts the reaching motion (0x46 in File 1, 0x22 in File 2) and sets its posture to 1 (the reaching pose) |
| `Zombie_HoldPose` | Action 1, step 11 (holding a pose for a while): runs the function of its current piece (gZombieHoldPosePieces) |
| `Zombie_HoldPoseRecheck` | Action 1, step 11, piece 2: waits a little (timer0, the two bytes at unkC); then, when it has a target, it starts to wander after it (Zombie_StartWander), else ... |
| `Zombie_LieStill` | Action 1, step 12 (lying still): makes the zombie unhittable while it lies in its motion, and runs the function of its current piece |
| `Zombie_LieStillThenGetUp` | Action 1, step 12, piece 1: lies there until its wait runs out, then gets up (action 4 step 4, Zombie_GetUpPoseB); when it has a target first (enemy mark ... |
| `Zombie_LieStillRecheck` | Action 1, step 12, piece 2: after a short wait (timer0, the two bytes at unkC) it gets up (action 4 step 4, Zombie_GetUpPoseB) when it still has a target ... |
| `Zombie_ChaseAround` | Action 1, step 13 (chasing its target, around a wall if needed): runs the function of its current piece (gZombieChaseAroundPieces) |
| `Zombie_ChaseRushStart` | Action 1, step 13, piece 3: starts the walk motion at triple speed (unkC40 3) for three plays of the motion (timer1 3) |
| `Zombie_GoToPoint` | Action 1, step 14 (going to a point): runs the function of its current piece (gZombieGoToPointPieces) |
| `Zombie_GoAroundObstacle` | Action 1, step 17 (going to its destination around an obstacle): runs the function of its current piece (gZombieGoAroundObstaclePieces) |
| `Zombie_ApproachObstacle` | Action 1, step 18 (walking up to something solid ahead): runs the function of its current piece (gZombieApproachObstaclePieces) |
| `Zombie_ApproachObstacleTurn` | Action 1, step 18, piece 1: turns to the heading it stored (in turnStep, which this step uses to keep a heading, not a turn rate) by at most 0x80 a frame ... |
| `Zombie_ApproachObstacleNext` | Action 1, step 18, piece 2: when its approach motion ends, its attack is switched on (the lowest mark of byte 33 of its parts list off, the same switch ... |
| `Zombie_ReturnHome` | Action 1, step 20 (going back to where it started): runs the function of its current piece (gZombieReturnHomePieces) |
| `Zombie_FollowRoute` | Action 1, step 23 (following its route without stopping): runs the function of its current piece (gZombieFollowRoutePieces) |
| `Zombie_FollowRouteStart` | Action 1, step 23, piece 0: heads for the next point of its route (unkB9D picks its route group) and starts walking |
| `Zombie_StandAtPlacement` | Action 1, step 24 (standing where its enemy set placed it): makes the zombie unhittable and runs the function of its current piece |
| `Zombie_LieWait` | Action 1, step 25 (lying and waiting): runs the function of its current piece (gZombieLieWaitPieces) |
| `Zombie_SlowRouteWalk` | Action 1, step 26 (walking its route slowly): runs the function of its current piece (gZombieSlowRouteWalkPieces) |
| `Zombie_ReachChase` | Action 1, step 27 (chasing its target with arms out): runs the function of its current piece (gZombieReachChasePieces) |
| `Zombie_ReachChaseStart` | Action 1, step 27, piece 0: starts the reaching walk after its target |
| `Zombie_ReachChaseLoop` | Action 1, step 27, piece 1: goes after its target, turning to it; picks what to do next when it faces the target within 100 game units, and starts step 25 when ... |
| `Zombie_GoToTargetNode` | Action 1, step 29 (going to the route node nearest its target): sets its movement flags and runs the function of its current piece |
| `Zombie_LieInWait` | Action 1, step 30 (lying in wait for a target): makes the zombie unhittable and runs the function of its current piece |
| `Zombie_LieInWaitStart` | Action 1, step 30, piece 0: starts the lying-in-wait motion (0x33 in File 1, 0x13 in File 2) and sets its posture to 1 |
| `Zombie_LieInWaitForTarget` | Action 1, step 30, piece 1: stays still until a target is within 150 game units and straight ahead (within 0x1000, 22.5 degrees, either side), then grabs at it ... |
| `Zombie_WalkAfterTarget` | Action 1, step 31 (walking after its target): runs the function of its current piece (gZombieWalkAfterTargetPieces) |
| `Zombie_WalkAfterTargetStart` | Action 1, step 31, piece 0: starts walking after its target |
| `Zombie_TurnGrab` | Action 2 (grab), step 3 (turning toward its target): runs the function of its current piece (gZombieTurnGrabPieces) |
| `Zombie_ReachGrab` | Action 2 (grab), step 5 (reaching for its target): runs the function of its current piece (gZombieReachGrabPieces) |
| `Zombie_ReachGrabStart` | Action 2, step 5, piece 0: starts the reaching motion, ready to grab whoever it touches |
| `Zombie_HalfTurnGrab` | Action 2 (grab), step 6 (turning half round to its target): runs the function of its current piece (gZombieHalfTurnGrabPieces) |
| `Zombie_Drop` | Action 2, step 10 (dropping to the floor): sets its movement flags, marks it as off the floor, makes it unhittable and runs the function of its current piece ... |
| `Zombie_Swipe` | Action 2, step 11 (a swipe): sets its movement flags, makes it unhittable and runs the function of its current piece |
| `Zombie_SwipeStart` | Action 2, step 11, piece 0: starts the swipe motion (0x73 in File 1, 0x1B in File 2) without blending, and its attack is switched on (the lowest mark of byte ... |
| `Zombie_RunSpecialStep` | Action 5 (special: waiting out of play): runs the function of its current step, then turns on the 0x100 enemy mark (what it does is not known yet) |
| `Zombie_WaitForSetThenStand` | Action 5, step 6: stays still in its waiting motion until its enemy set may start, then, after that set's delay in seconds, starts action 4 step 5 ... |
| `Zombie_WaitLyingThenRise` | Action 5, step 9: hidden until its enemy set may start; then it lies in its lying motion, from a random frame, for that set's delay and gets up (action 4 step ... |
| `Zombie_HideInPlace` | Action 5, step 17: stays hidden and out of play |
| `Zombie_WaitForEventThenLeave` | Action 5, step 24: the zombie stands swaying in its waiting motion until an event flag is set, then walks off and is hidden |
| `Zombie_UseDoor` | Action 7 (door): runs the function of its current step |
| `Zombie_DoorDelay` | Action 7, step 2 (waiting by a door): makes the zombie unhittable and runs the function of its current piece (gZombieDoorDelayPieces) |
| `Zombie_DoorDelayStart` | Action 7, step 2, piece 0: starts its idle motion and a wait of two seconds |
| `Zombie_HasAltBody` | Tells whether this zombie uses the other body (other bones and hit shape): its variant's entry in the enemy type table (gThingKinds[kind].defs[def], the row ... |
| `Zombie_ApplyPushes` | Applies the zombie's two pushes: how far a hit bends its body (two turns of its body's bones) |

### [zombie_f1.c](zombie_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsBitSet` | Whether switch number `bit` (0 to 31) of a 32-bit flag word is on (a flag word holds 32 on/off switches) |
| `Zombie_Move` | Action 1, moving about |
| `Zombie_MoveKind0` | Action 1 for an ordinary zombie (kind 0): runs its current step (gZombieMoveSteps): idling, walking its route, chasing you and so on |
| `Zombie_MoveScripted` | Action 1 for a scripted zombie (kind 1), one that walks a set path and waits at set marks as the room's script says: runs the current stage of its script ... |
| `Zombie_StartScript` | Starts the next stage of a scripted zombie's script |
| `Zombie_MoveKind2` | Action 1 for kind 2, a zombie that reacts to room zones (areas of the floor the room lists) |
| `Zombie_MoveKind3` | Action 1 for kind 3: runs its current step, then sets noFloor so the game does not put it down on the floor below it this frame (the code does not say why kind ... |
| `Zombie_MoveKind4` | Action 1 for kind 4: the same as kind 3 (runs its current step, then sets noFloor so it is not put on the floor) |
| `Zombie_MoveKind5` | Action 1 for kind 5: notes in its in-zone word (kept at 0xD60) whether it stands in the zone its set names (params[3]): 1 inside, 0 outside; then runs its ... |
| `Zombie_MoveKind8` | Action 1 for kind 8 (a zombie that patrols; Zombie_ChoosePatrolStepBySlope picks its moves): runs its current step, as kind 0 does |
| `Zombie_MoveKind9` | Action 1 for kind 9 (a zombie that lies in wait): runs its current step, as kind 0 does |
| `Zombie_MoveKind10` | Action 1 for kind 10 (a zombie that looks ahead for obstacles before it picks a move, Zombie_ChooseStartStep): runs its current step, as kind 0 does |
| `Zombie_Idle` | Action 1, step 0, idling: runs its current piece (gZombieIdlePieces: 0 start, 1 idle, 2 wait then react) |
| `Zombie_IdleStart` | Step 0, piece 0: the zombie starts its idle motion, then goes on to piece 1 |
| `Zombie_WalkRouteRecheck` | Step 1 (walking its route), piece 2: the zombie walks on until timer0 runs out (a wait rolled from its set's wait row by Zombie_WalkRouteTurnTimer, 30 a second) |
| `Zombie_WalkSlopePlus` | Action 1, step 2, walking up a slope (its slope note unkD45 is 1 uphill, -1 downhill, 0 flat) |
| `Zombie_WalkSlopePlusStart` | Step 2, piece 0: starts the uphill walk (motion 0xB) and goes on to piece 1 |
| `Zombie_WalkSlopePlusRecheck` | Step 2, piece 2: the same check as Zombie_WalkRouteRecheck on the uphill walk: when timer0 runs out (a rolled wait, 30 a second) it picks its next move if it ... |
| `Zombie_WalkSlopeMinus` | Action 1, step 3, walking down a slope (its slope note unkD45 is -1) |
| `Zombie_WalkSlopeMinusStart` | Step 3, piece 0: starts the downhill walk (motion 0xD) and goes on to piece 1 |
| `Zombie_WalkSlopeMinusRecheck` | Step 3, piece 2: the same check as Zombie_WalkRouteRecheck on the downhill walk: when timer0 runs out (a rolled wait, 30 a second) it picks its next move if it ... |
| `Zombie_Chase` | Action 1, step 4, chasing its target: runs its current piece (gZombieChasePieces: 0 start, 1 first strides, 2 chase) |
| `Zombie_ChaseStart` | Step 4, piece 0: the zombie starts after its target |
| `Zombie_RushLoop` | Action 1, step 5, piece 1: the zombie rushes forward and slows down |
| `Zombie_PauseLoop` | Action 1, step 6, piece 1: the zombie stands and waits for timer1 (2 to 5 seconds, set by Zombie_SetWait), then picks its next move |
| `Zombie_ChaseSlopePlus` | Action 1, step 7, chasing you up a slope: its walk moves it by the motion's own distance (moveFlags 8), so its feet keep to the slope, and it runs its current ... |
| `Zombie_ChaseSlopeMinus` | Action 1, step 8, chasing you down a slope: its walk moves it by the motion's own distance (moveFlags 8), so its feet keep to the slope, and it runs its ... |
| `Zombie_Patrol` | Action 1, step 10, patrolling: it walks the route its enemy set gives it, point to point, until it has a target; runs its current piece (gZombiePatrolPieces) |
| `Zombie_ChaseAroundTurn` | Action 1, step 13 (going round something to reach its target), piece 1: the zombie turns on the spot to the heading the piece before stored (in the word at ... |
| `Zombie_GoSlopePlus` | Action 1, step 15, going uphill to the point its chase round an obstacle picked (Zombie_ChaseAround): its walk moves it by the motion's own distance (moveFlags ... |
| `Zombie_GoSlopeMinus` | Action 1, step 16, going downhill to the point its chase round an obstacle picked: its walk moves it by the motion's own distance (moveFlags 8), so its feet ... |
| `Zombie_ChaseDirect` | Action 1, step 19, walking straight at its target: runs its current piece (gZombieChaseDirectPieces) |
| `Zombie_ChaseDirectStart` | Step 19, piece 0: as Zombie_ChaseStart, but the zombie heads for the spot where its target stands, not along a route |
| `Zombie_WalkToMark` | Action 1, step 21, walking to its mark (a spot its script names): runs its current piece (gZombieWalkToMarkPieces) |
| `Zombie_ActAtMark` | Action 1, step 22, at its mark: it turns to the heading its script's mark gives and stays there for the mark's wait, playing motion 5, then gets up and goes on ... |
| `Zombie_ActAtMarkStart` | Step 22, piece 0: reads this script stage's mark (gZombieMarks; unkD58 is the stage number) for the heading to turn to and how long to wait there (in frames, ... |
| `Zombie_LieAfterGrab` | Action 1, step 28, on the floor after a grab: runs its current piece (gZombieLieAfterGrabPieces) |
| `Zombie_LieAfterGrabWait` | Step 28, piece 1: the same wait as Zombie_PauseLoop, on the floor |
| `Zombie_GoToTargetNodeTurn` | Action 1, step 29 (going to the route point beside its target), piece 1: the zombie steps up to 10 units a frame toward the point (goalPos) and turns, at most ... |
| `Zombie_LieForAWhile` | Action 1, step 36, lying still for a while (2 seconds, set by Zombie_SetWait): runs its current piece (gZombieLieForAWhilePieces) |
| `Zombie_Lunge` | Action 2, step 4, a lunge at its target: runs its current piece (gZombieLungePieces) |
| `Zombie_HopToSetPlace` | Action 2, step 7: the zombie hops to its enemy set's place before it attacks (kind 6 zombies start here); you see it jump across to its spot |
| `Zombie_TurnAttack` | Action 2, step 9, turning round to attack: runs its current piece (gZombieTurnAttackPieces) |
| `Zombie_TurnAttackStart` | Step 9, piece 0: the zombie stores the heading to its target and turns to attack |
| `Zombie_TurnSwipe` | Action 2, step 12, turning round to swipe: runs its current piece (gZombieTurnSwipePieces) |
| `Zombie_TurnSwipeStart` | Step 12, piece 0: as Zombie_TurnAttackStart, with the swipe motion 0x73 in place of the attack 0x6D. A target well behind it gets the half-turn (motion 0x71) ... |
| `Zombie_Downed` | Action 4, down: runs its current step (gZombieDownSteps: lying, the ways of getting up, shrinking away, fading out and coming back) |
| `Zombie_Relocate` | Action 4, step 10: a dead zombie that will come back (its set says respawn 1) fades out of play to reappear elsewhere |
| `Zombie_RelocateStart` | Step 10, pieces 0 and 4: the zombie forgets every target and lies in motion 0x32 for 20 frames (two thirds of a second) |
| `Zombie_RelocateOtherPose` | Action 4, step 11: as step 10 (Zombie_Relocate), for a zombie that fell the other way (its fall pose unkBA3 is 1; it lies in motion 0x33 instead of 0x32), with ... |
| `Zombie_RelocateStartOtherPose` | Step 11, pieces 0 and 4: as Zombie_RelocateStart, with the other lying motion 0x33 (it fell the other way), for 20 frames (two thirds of a second) |
| `Zombie_WaitThenSlowWalkIn` | Action 5, step 29: a hidden zombie that walks into view later |
| `Zombie_OpenDoor` | Action 7 (doors), step 1, opening a door: its motion moves it by the motion's own distance (moveFlags 8), so it lines up with the door, and it runs its current ... |
| `Zombie_OpenDoorStart` | Step 1, piece 0: starts the door-opening motion (motion 4) and goes on to piece 1 |
| `Zombie_ClearDoorway` | Action 7, step 3, clearing the doorway: once through a door it steps on out of the door frame; runs its current piece (gZombieClearDoorwayPieces) |
| `Zombie_ComeInDoor` | Action 7, step 4, coming in by a door |
| `Zombie_WalkOutOfDoor` | Action 7, step 5, walking out by a door: the same protection as Zombie_ComeInDoor, then its current piece (gZombieWalkOutOfDoorPieces) |
| `Zombie_ComeInLinkedDoor` | Action 7, step 6, coming in by a door linked to another room: the same as Zombie_ComeInDoor, except that its first piece (Zombie_ComeInLinkedDoorStart) finds ... |
| `Zombie_ReenterRoom` | Action 10, coming back into the room: runs its current step (gZombieReenterSteps) |
| `Zombie_ChooseStartStep` | Picks what a kind 10 zombie does next, when its last move ends (gZombieChoosersAfterMove, row 10) |
| `Zombie_EnterHitReactionByKind` | Starts action 3 (reacting to a hit) at the step that suits the zombie and the hit |

### [zombie_f2.c](zombie_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_Move` | Action 1 of a type 45 enemy, moving about: it updates how interested it is in each player it can see (by its sight range and angle; 0x1B is its notice setting) ... |
| `Enemy45_Idle` | Action 1, step 0 of a type 45 enemy: it stands idling in motion 0 for a short random number of loops of the motion (2 to 6), then picks its next move ... |
| `Enemy45_WalkRoute` | Action 1, step 1 of a type 45 enemy: it walks its route in motion 1, at its walk speed, for its timer (2 to 5 seconds, from Enemy45_SetStepTimers), then picks ... |
| `Enemy45_StandAndWatch` | Action 1, step 2 of a type 45 enemy: it stands in motion 0 with its head turned to its target until its timer runs out (1 or 2 seconds), then picks what to do ... |
| `Enemy45_WalkAfterTarget` | Action 1, step 3 of a type 45 enemy: it walks after its target in motion 1, head turned to it |
| `Enemy45_HurryAfterTarget` | Action 1, step 4 of a type 45 enemy: it hurries after its target in motion 2, head turned to it |
| `Enemy45_WalkAfterTargetBriefly` | Action 1, step 7 of a type 45 enemy (after an attack): it walks after its target in motion 1, head turned to it, for 60 frames (2 seconds), then picks what to ... |
| `glide_actor_to_stored_point` | Action 1, step 8 of a type 45 enemy: it slides back to the place it was saved at (Zombie_CanApproachSavedSpot stored the way and the turn) over 20 frames (two ... |
| `dispatch_step_5E5ED0` | Action 2 of a type 45 enemy, attacking: it is drawn, and runs its current step (jtbl_0071CCB0): 0 turn_to_target_then_play_motion, 1 Enemy45_AttackFirst, 2 ... |
| `turn_to_target_then_play_motion` | Action 2, step 0 of a type 45 enemy: an attack |
| `Enemy45_AttackFirst` | Action 2, step 1 of a type 45 enemy: an attack in motion 5, contact on, turning toward its target between frames 6 and 16 (at most 0xA00, about 14 degrees, a ... |
| `Enemy45_AttackSecond` | Action 2, step 4 of a type 45 enemy: an attack in motion 8, contact on, turning toward its target between frames 6 and 16 (at most 0xA00, about 14 degrees, a ... |
| `dispatch_step_5E6640` | Action 3 of a type 45 enemy, hurt: it sets mark 0x10 of its enemy set's dead byte (while it reacts to a hit) and runs its current step (jtbl_0071CCC8): 0 ... |
| `Zombie_TurnAndRecoil` | Action 3, step 0: a type 45 enemy is hit lightly |
| `Enemy45_HurtSecondSlot` | Action 3, step 2 of a type 45 enemy: the same as step 1 (Enemy45_Hurt: it turns on whoever hit it, plays a hurt motion, then goes down, goes for a target or ... |
| `dispatch_step_5E68A0` | Action 4 of a type 45 enemy, down: runs its current step (jtbl_0071CCE0): 0, 2, 3 and 4 still in assembly, 1 Zombie_RunUnhittablePhase (a door walk), 5 ... |
| `Zombie_DownedWait` | A type 45 enemy that is down plays its motion until its timer runs out (timer1, 30 a second), then comes back later (action 4, step 4) when its enemy set says ... |
| `Enemy45_StayDownHidden` | Action 4, step 5 of a type 45 enemy: dead for good (its set does not bring it back), it stays hidden |
| `Enemy45_StayHidden` | Action 5, steps 0 and 1 of a type 45 enemy: hidden and out of play, until something else changes its step: not drawn, not put on the floor, nothing can hit it, ... |
| `Zombie_WaitToComeOutOfDoor` | Action 5, step 2 of a type 45 enemy: it waits hidden until its enemy set is released, then the set's seconds (startDelay), and comes in by its set's door ... |
| `Zombie_WaitThenAppearB` | Action 5, step 3 of a type 45 enemy: hidden until its enemy set is released and the set's seconds (startDelay) are over; then it is shown in motion 0xD, sets ... |
| `dispatch_step_5E7790` | Action 7 of a type 45 enemy, at a door: runs its current step (jtbl_0071CD10): 0 dispatch_step_5E77B0 (its door walk), 1 and 2 still in assembly, 3 ... |
| `dispatch_step_5E77B0` | Action 7, step 0 of a type 45 enemy, its door walk: runs its current piece (the 13 in jtbl_0071CE20, listed in type_45_steps_f2.c: turn to the door, open it, ... |
| `advance_substep_and_start_tracks` | Starts a type 45 enemy's door walk: it is drawn, starts walking (motion 1), and its animation does not move it this frame; then the next piece ... |
| `Enemy45_WalkToDoor` | A type 45 enemy walks to its spot in front of a door (standPos), 5 units a frame, out of reach (nothing can hit it, players' aim and partners skip it); when ... |
| `Enemy45_ComeOutOfDoor` | Action 7, step 3 of a type 45 enemy: it comes out of its set's door (byte 0x24 of its enemy set): it is shown at the door's standing place facing in, the door ... |
| `dispatch_step_5E8AB0` | Action 10 of a type 45 enemy, coming back into the room: runs its current step (jtbl_0071CD20): 0 Zombie_ReturnThroughDoor, 1 Enemy45_ReturnWalking, 2 ... |
| `Zombie_ReturnThroughDoor` | Action 10, step 0 of a type 45 enemy coming back: hidden, it takes its set's door to come in by (byte 0x43 into byte 0x24), sets its route point to the route ... |
| `Enemy45_GoIdle` | Picks a type 45 enemy's next wander step, keeping the old action and step: three times in four it walks its route (action 1, step 1), else it idles (step 0); ... |
| `Enemy45_SetStepTimers` | Sets the waits of the step a type 45 enemy is starting: walking its route, 2 to 5 seconds (60 to 150 frames); standing and watching, 1 or 2 seconds; turning to ... |
| `Enemy45_StartHurt` | A type 45 enemy is hit: it starts its hurt action (action 3) at step 0 (Zombie_TurnAndRecoil, a recoil) for a light hit (hitStrength 0), or step 1 ... |
| `Enemy45_MoveThroughDoor` | Sends a type 45 enemy through door `x` into another room: its set moves on along its route list, the other players are told (message 0x23) where it comes out, ... |
| `Enemy45_IsStrongerHit` | 1 when a type 45 enemy is in its light-hit reaction (action 3, step 0) and the new hit is harder than light (hitStrength 1 or 2); else 0 |
| `Zombie_IsDeadToRespawnF2` | 1 when the enemy has no health left and its enemy set says it comes back (respawn 1): it will fade out and come back at a respawn point instead of lying where ... |
| `Zombie_CanApproachSavedSpot` | Whether a type 45 enemy can slide back to the place it was saved at: only when its saved action is moving about (action 1) at step 0 to 5 |
| `Enemy45_StartSlideToSavedPlace` | Starts a type 45 enemy sliding back to the place it was saved at (action 1, step 8, glide_actor_to_stored_point) |
| `Zombie_UpdateHeadLook` | Turns a type 45 enemy's head: when `track` is set and its target is under 2000 units away and less than 0x6000 (135 degrees) to either side of its front, the ... |
| `try_probe_turn_to_target` | When a type 45 enemy's target (with status 0x800, not known yet) is within 150 units, it looks 120 units ahead toward it for a door (Coll_DoorLockAhead); when ... |
| `func_005EA0B0` | Clears a type 45 enemy's countdown kept at 0xD58 (what it times is not known yet) |
| `func_005EA0C0` | Counts a type 45 enemy's countdown kept at 0xD58 down by 1 a frame, to 0 (what it times is not known yet) |
| `Zombie_MoveKind7` | Action 1 for a File 2 kind 7 zombie (one that keeps near its home spot): runs its current step, then keeps it off the floor this frame (noFloor, File 2's byte ... |
| `func_006762D0` | Action 1, step 7: empty in File 2, which has no slope chase (File 1 uses step 7 for chasing up a slope) |
| `func_006762E0` | Action 1, step 8: empty in File 2, which has no slope chase (File 1 uses step 8 for chasing down a slope) |
| `Zombie_Patrol` | Action 1, step 10, patrolling: the zombie walks the route its enemy set gives it, point to point, until it has a target; runs its current piece ... |
| `func_00677170` | Action 1, step 15: empty in File 2, which has no uphill walk to a point (File 1 uses step 15 for it) |
| `func_00677180` | Action 1, step 16: empty in File 2, which has no downhill walk to a point (File 1 uses step 16 for it) |
| `Zombie_ChaseNearHome` | Action 1, step 19: the zombie walks straight at its target, but only within a circle round its home spot (Zombie_ChaseInHomeCircle); runs its current piece ... |
| `Zombie_SecondGrab` | Action 2, step 1, the zombie's second kind of hold: it holds a player and bites |
| `Zombie_ShowBiteEffect` | Shows the blood of a bite: the contact effect (effect 0) 10 units in front of the zombie's head bone (bone 0x15, or 0xE in its second form), turned to face ... |
| `Zombie_ThirdGrab` | Action 2, step 2, the zombie's third kind of hold, carried along with the player it holds (moveFlags 0x2C) and carrying enemy flag 0x2000 (not known yet) |
| `Zombie_NoLungeStep` | Action 2, step 4: empty in File 2, which has no lunge (File 1 uses step 4 for it, Zombie_Lunge) |
| `func_0067B130` | Action 2, step 7, File 2's hop to its set's place (File 1's Zombie_HopToSetPlace): walls do not stop it, nothing hits it, its motion moves it (moveFlags 0xD), ... |
| `Zombie_TurnAttack` | Action 2, step 9, turning round to attack: runs its current piece (gZombieTurnAttackPieces): 0 Zombie_TurnAttackStart, 1 Zombie_TurnAttackHalfTurn, 2 ... |
| `Zombie_Downed` | Action 4, down or getting up: runs its current step (the 13 in gZombieDownSteps, substeps_f2.c: lying, the ways of getting up, shrinking away, fading out and ... |
| `Zombie_EndActionStep` | For the action 5 steps File 2 leaves empty in its table: ends the action at once (Enemy_EndAction), so a zombie set up with one of them just starts moving about |
| `func_0067FE80` | Action 5, step 15: empty in File 2 (File 1 uses step 15 for a zombie coming out of a door) |
| `func_0067FE90` | Action 5, step 16: empty in File 2 (File 1 uses step 16 for a hidden zombie going back to where it stands) |
| `Zombie_OpenDoor` | Action 7, step 1, opening a door: its motion moves it by the motion's own distance (moveFlags 8), so it lines up with the door; then its current piece ... |
| `Zombie_ComeInByDoor` | Action 7, step 4, coming in by a door: while it comes in, walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it (moveFlags 0xF), ... |
| `Zombie_WalkOutOfDoor` | Action 7, step 5, walking out of a doorway into the room, with the same protection as Zombie_ComeInByDoor; then its current piece (jtbl_249DE8: ... |
| `Zombie_ReturnToRoom` | Action 10, coming back into the room: runs its current step (gZombieReenterSteps): 0 Zombie_ReturnToRoomStart, 1 Zombie_EntranceWait, 2 Zombie_EntranceGetUp, 3 ... |

### [zombie_chase_f2.c](zombie_chase_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `IdS32` | Hands back the number it is given |
| `Zombie_ChaseStart` | First piece of a chase: sets the motion speed from D_249280 and picks the motion from gZombieChaseMotions |
| `Zombie_ChaseSetOff` | Chase piece: plays its motion at the chase speed, keeps its goal and turns toward it |
| `Zombie_ChaseLoop` | Chase step after Zombie_ChaseSetOff: the same, but when it no longer has a target (enemy mark 0x800 off) it goes to action 1 step 5 (Zombie_Rush), or step 0 ... |
| `Zombie_PatrolStart` | First piece of a walk: picks its motion from D_007268C0 by the timer at 0xC and byte 0xBC5, or keeps the stored one after action 1 step 10 (Zombie_Patrol) |
| `Zombie_ChaseAroundTurn` | Turns the actor toward the heading it keeps in timer2, three times as fast and with a faster animation once the mark at 0xC55 is set; when the turn is done it ... |
| `Zombie_ChaseAroundWalk` | Chase piece: plays its motion at the chase speed and counts the timer at each end of it, starting the stored motion after motion 3 |
| `Zombie_ChaseAroundSlowDown` | Slows the animation by D_249310 a frame down to 1.0; hands over to the category control handler when the animation has ended often enough (timer at 0xE) or the ... |
| `Zombie_WalkToBarrierOrPoint` | Walks the enemy toward its goal (goalPos): goes to action 1 step 18 (Zombie_ApproachObstacle) when the door ahead (probed 100 game units out at height 110) is ... |
| `Zombie_WaitAtLockedDoor` | Piece at a door: while the door ahead (probed 150 game units out at height 110) is locked (Coll_DoorLockAhead answer 1) it keeps the enemy within 40 game units ... |
| `Zombie_ChaseDirectStart` | First piece of a straight chase: like Zombie_ChaseStart at speed 1.5, except that after action 1 step 19 (Zombie_ChaseNearHome) it goes on with piece 2 and ... |
| `Zombie_ShakenOffStep` | Piece of an enemy shaken off: from timer2 on it loses 500 health once (down to 1 at the least) with a visual effect |
| `Zombie_SecondGrabConnect` | The second grab, piece 1: the zombie waits for the player to be held (the held pose, motionKind 0xB0), then starts its grab motion, works out the move to its ... |
| `Zombie_SecondGrabPullIn` | The second grab, piece 2: the zombie makes the move Zombie_SecondGrabConnect worked out, a fifth of it a frame, then starts its holding motion (0x1F) when its ... |
| `Zombie_SecondGrabHold` | Grab piece: keeps the enemy at its place beside the target and follows the target's answer (grabAnswer): 5 enters action 3 step 5 (Zombie_ThrownOff), 3 starts ... |
| `Zombie_SecondGrabHoldB` | The second grab, piece 5: the zombie keeps hold of the player |
| `Zombie_SecondGrabRelease` | The second grab, piece 6: the zombie is shaken off |
| `Zombie_ThirdGrabConnect` | Grab piece: waits for the target to reach the held pose (motionKind 0xB0), then starts motion 0x24 beside the target and answers it with 0x62 |
| `Zombie_TurnGrabReach` | Attack piece: grab answer 1 (grabAnswer) that Enemy_TakeCachedTarget accepts starts the grab, with a sound and state 2 step 0 or 1 by the side the target is on ... |
| `Zombie_TurnGrabFinish` | The same attack step at the speed from gEnemySpeedsColumn2, without the turn; it picks the next action when the motion ends |
| `Zombie_PlacedGrabWait` | Waits for the target to reach the held pose (motionKind 0xB0), then starts motion 0x3B at an offset from the place of its enemy set and answers the target with ... |
| `Zombie_CollapseWithShift` | Moves the zombie 4 game units back a frame (D_00726B98, turned to its heading) while its motion plays; when the motion ends, its reaction timer starts at step ... |
| `Zombie_FallAction` | action step of a fall: clears flag 8 of the enemy's set |
| `Zombie_FallActionFromStart` | The same steps as Zombie_FallAction (the zombie falls down after a hit), but its fall motion 0x11 starts from its first frame |
| `Zombie_RespawnAtRandomSpot` | action step: steps 0 and 1 start motion 0x12 or 19 and go to step 5; step 5 shrinks the actor's height scale and, once it reaches the limit, hides the actor, ... |
| `Zombie_AppearLaterAction` | action step of an enemy that appears later: step 0 keeps it hidden until its enemy set is released, then sets a timer of as many seconds as the set's the set's ... |
| `Zombie_WaitThenAppear` | action step of an enemy that appears later: step 0 keeps it hidden until its enemy set is released, then sets a timer of as many seconds as the set's the set's ... |
| `Zombie_OpenDoorWait` | Piece of an enemy that looks for a door: probes a 50 unit sphere 70 game units ahead |
| `Zombie_OpenDoorLeave` | Piece of leaving through a door: waits out the timer, then looks up the other side of the door it uses (doorId, 0xAD0) and goes there through ... |
| `Zombie_EntranceStart` | Entrance piece: the zombie comes in through a door |
| `Zombie_AppearAtDoorStart` | Entrance step of an enemy coming out of a door: shows it with the attached effect (and the growing model when its set has flag 8), puts it at its door spot and ... |
| `Zombie_EntranceWait` | Entrance action step: step 0 shows the enemy with the attached effect and motion 3, sets its set's halfword at 0x3E to its enemy set's start delay (0 to 7) and ... |
| `Zombie_EntranceGetUp` | Entrance action step: step 0 shows the enemy with the attached effect and starts motion 0x14; motions 3 and 0x37 follow, and after them it goes to action 4 ... |
| `Zombie_ReturnSlowWalk` | Entrance action step: step 0 shows the enemy with the attached effect and motion 6; step 1 goes to state 4 step 0xC after four passes of the motion |
| `Zombie_ChooseIdleOrPatrol` | Chooses the zombie's next step: it looks for a locked door 120 game units ahead at a height of 110 (Coll_DoorLockAhead answer 1) and then walks up to it ... |
| `Zombie_ChooseStepByProbe` | The same as Zombie_ChooseIdleOrPatrol (a second, identical copy in the original): a locked door ahead sends it to it (step 18), else idle (step 0) or patrol ... |
| `Zombie_ChooseIdleStep` | Picks the next idle step: action 1 step 18 (Zombie_ApproachObstacle) when the door ahead (probed 120 game units out at height 110) is locked ... |
| `Zombie_ChooseReachStep` | Picks the next action toward the target |
| `Zombie_PickFlinchMotion` | Picks the zombie's flinch: a random motion from one of two lists (D_249E00 or D_249E08, by the side it was hit from, hitWhere, the byte at 0xB37), turned into ... |

### [zombie_chase_and_grab_hold_f1.c](zombie_chase_and_grab_hold_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_ChaseEntryLoop` | Chases its target while its first motion plays (at its speed times unkC40, its motion speed); leaves the chase when the target is near (within 100 game units) ... |
| `Zombie_ChaseLoopTimeout` | Chases, looping its motion: steers to its goal |
| `Zombie_GoToPointLoop` | Action 1, step 14: walks to its destination (the place at 0xC44), turning to it; within 50 game units it picks what to do next, otherwise on a slope (unkD45) ... |
| `Zombie_WalkToBarrierOrPoint` | Like Zombie_GoToPointLoop, but first looks for a locked door 100 game units ahead at a height of 110 (Coll_DoorLockAhead) and starts the approach step (action ... |
| `Zombie_WalkToMarkLoop` | The same walk as Zombie_GoToPointLoop (to the place at 0xC44), used while the zombie walks to its mark: it walks on unless its motion has reached its second ... |
| `Zombie_ActAtMarkTurn` | Action 1, step 22: turns to the heading of its region (kept in timer2, which this step uses for a heading, not a time) and starts its next motion (0x69) when ... |
| `Zombie_GoToTargetNodeProbe` | Action 1, step 29: the zombie walks after the character linked to it (the pointer at 0x24 of its record) |
| `Zombie_GrabAWaitForHold` | Action 2, step 0, piece 1: waits for its target to be held (the target's motionKind 0xB0, the held pose), then starts its grab motion (0x3E) and works out the ... |
| `Zombie_GrabASnapToTarget` | Action 2, step 0: moves a fifth of the way to its place beside its target each frame (the move kept in unkCC and unkD4), for five frames, while its motion ... |
| `Zombie_GrabAHoldClose` | Action 2, step 0: keeps beside its target at the close hold place (35 game units in front of it, D_006E5460) and plays its holding motions (0x5D and 0x5E by ... |
| `Zombie_GrabAHoldFar` | Action 2, step 0: keeps beside its target at the far hold place (14 game units in front of it, D_006E5470) and plays its holding motions |
| `Zombie_GrabBWaitForHold` | Action 2, step 1, piece 1: the second grab (as Zombie_GrabAWaitForHold, with its own motion and place): waits for its target to be held (motionKind 0xB0, the ... |
| `Zombie_GrabBSnapToTarget` | Action 2, step 1: moves a fifth of the way to its place beside its target each frame (the move kept in unkCC and unkD4), for five frames, while its motion ... |
| `Zombie_GrabBHoldClose` | Action 2, step 1: keeps beside its target at the close hold place (35 game units in front of it, D_006E54C0) and plays its holding motions, as ... |
| `Zombie_GrabBHoldFar` | Action 2, step 1: keeps beside its target at the far hold place (14 game units in front of it, D_006E54D0) and plays its holding motions, as ... |
| `Zombie_ShowBiteEffect` | Shows the bite effect at the zombie's mouth: 10 game units in front of it, facing back at it |
| `Zombie_GrabCWaitForHold` | Action 2, step 2, piece 1: waits for its target to be held (the target's motionKind 0xB0, the held pose), then starts its grab motion and moves to its place by ... |
| `Zombie_PlacedGrabWait` | Action 2, step 8, piece 1: waits for its target to be held (the target's motionKind 0xB0, the held pose), then starts its grab motion (0x6F) standing at its ... |
| `Zombie_StepBackAndDie` | Moves the zombie 4 game units back a frame (D_006E5598) along its facing while its motion plays; when it ends the zombie dies: its reaction timer starts at ... |
| `Zombie_WalkToDoorSpot` | Action 7 (door): turns toward the stored heading and moves 5 game units a frame toward the stored point (the place at 0xD48) until it is within 5 game units, ... |
| `Zombie_WaitInDoorway` | Action 7 (door): holds its pose, tells the other players where it is every 2 seconds (0x3C, 60 frames at 30 a second; this count is not divided by gFrameStep) ... |
| `Zombie_AppearSequence` | Shows the zombie and plays three motions in turn (getting up, motion 0x36; its fast walk, motion 8; and motion 0x68, which has not been checked), then goes to ... |
| `Zombie_AppearTimedOrSkip` | Shows the zombie walking in (its fast walk, motion 8) for 3 seconds (180 sixtieths), then ends the action and lets it choose anew (Enemy_SaveOldActionAndEnd) |
| `Zombie_ChooseMarkStep` | Picks the next step of action 1 for a zombie on a marked route: head for its route point (step 21, Zombie_WalkToMark), or act there (step 22, Zombie_ActAtMark) ... |
| `Zombie_ChooseActionKind4` | Picks the next action for kind 4 zombies: a grab (action 2 step 12, Zombie_TurnSwipe) when it can act on its target and notices it within 150 game units, ... |
| `Zombie_ChooseActionKind5` | Picks the next action for kind 5 zombies: a step of action 1 by how interested it is in its target and how far away that is, unless the tests for acting on its ... |
| `Zombie_ChooseChaseStepByDistance` | Picks a step of action 1: lie and wait (step 25, 0x19) when its interest in its target is low, otherwise the reaching chase (step 27, 0x1B) or step 28 ... |
| `Enemy_SetScenarioEventFlag` | Sets the scenario event flag that belongs to this zombie's enemy set, for this player: the flag number comes from the tables D_006E57D0 and D_006E57E0, by the ... |
| `Zombie_ChooseHomeAction` | Chooses what a home-keeping zombie (kind 7) does next |

### [zombie_chase_in_home_circle.c](zombie_chase_in_home_circle.c)

| Function | What it does |
|---|---|
| `Zombie_ChaseInHomeCircle` | Action 1, step 19 (Zombie_ChaseDirect), piece 2: the zombie chases its target but stays inside its home circle (D_006E5380, its row picked by its variant ... |

### [zombie_choose_by_home_f1.c](zombie_choose_by_home_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Identity_F32`.

### [zombie_choose_by_home_f2.c](zombie_choose_by_home_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_ChooseStepByHomeDistance` | Chooses the step by how far it is from its home: it goes back when it is too far |

### [zombie_choose_door_step_f1.c](zombie_choose_door_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_ChooseDoorStep` | Action 7 (the door): the zombie reaches the door and picks its next piece from what the door is doing |

### [zombie_choose_step_by_home_distance_f1.c](zombie_choose_step_by_home_distance_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_ChooseStepByHomeDistance` | Picks its next step by how far it is from home (its home circle, D_006E5380, by its variant: a centre and a radius): idling (action 1, step 0) when it is ... |

### [zombie_door_f2.c](zombie_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy45_OpenDoorStart` | Type 45 at a door, first piece: for this frame walls do not stop it, it keeps its floor, nothing can hit it and its move is not scaled (move marks 0xF); ... |
| `Enemy45_LeaveByDoor` | Type 45 at a door: waits its wait (timer1, the field at 0xE) at the door it uses (doorId), then goes on by what the door's link says (read_zone_link_endpoint): ... |
| `Zombie_StartDoorScript` | The first piece of a door's own program: for this frame walls do not stop it, it keeps its floor, nothing can hit it and its move is not scaled; the players' ... |
| `Enemy45_WalkToDoorStart` | Type 45 walks to a door: its attack is switched on (mark 1 of parts[33] off), it starts motion 5 (Enemy45_GoOnWithMotion), and it moves 5 game units toward its ... |
| `Zombie_GoToPointWalk` | The zombie walks to a point: each frame its motion moves on; unless it finds a target to act on (f2_func_00687AD0, File 2, still in machine code), it turns ... |
| `Zombie_LeaveByDoor` | The zombie's copy of Enemy45_LeaveByDoor: it waits its wait (timer1) at the door it uses (doorId), then by the door's link: no link, it waits at the door ... |
| `Zombie_ChooseIdleOrWalk` | Chooses, at random, between idling (action 1, step 0) and walking its route (step 1, Zombie_WalkRoute); the choice is kept in nextStep |
| `Enemy_PickIdleMotion` | Picks one of the zombie's idle motions at random from a short list (D_249DF0: motion numbers plus 100) that this zombie has (pick_random_available_motion); the ... |

### [zombie_door_route_and_hiding_f1.c](zombie_door_route_and_hiding_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_ComeOutOfDoor` | A zombie comes into the room through its door |
| `Zombie_HideThenReturnToStandSpot` | A zombie leaves, and comes back at its standing place |

### [zombie_enemy45_f2.c](zombie_enemy45_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_PlayHalfTurn` | A type 45 attack that ends facing the other way: it plays motion 3, swings round half a turn, plays motion 4, then stands and watches (action 1, step 2, ... |
| `Zombie_PlayShortMotion7` | A short type 45 attack: plays motion 7 with its contact on (its blows can touch a player), then stands and watches (action 1, step 2, Enemy45_StandAndWatch) |
| `Enemy45_Hurt` | A type 45 enemy is hit: it turns on whoever hit it and plays a hurt motion (0xB or 0xC, by where the hit landed) |
| `Zombie_RunUnhittablePhase` | Runs the current piece of a type 45 enemy's door walk (the 13 pieces of D_0071CDE0, listed in type_45_steps_f2.c: turn to the door, open it, wait, go through), ... |
| `Enemy45_TurnToDoor` | A type 45 enemy at a door turns to face the door's way, at most 1/32 of a turn a frame, and steps toward its standing place in front of it (5 units a frame); ... |
| `Enemy45_DoorWaitStart` | A type 45 enemy at a door starts standing (motion 0) while it waits for the door, out of reach (nothing can hit it, players' aim and partners skip it); one ... |
| `Zombie_WaitForDoor` | A type 45 enemy stands at a door, out of reach, and checks the door each frame: opened by the room's flags or a kind 2 door, it goes to piece 3 ... |
| `Zombie_CountdownToPhase3` | A type 45 enemy waits at a door, out of reach, while its timer runs out (timer1, 30 a second; the piece before sets it), then goes to piece 3 ... |
| `func_005E7E20` | A type 45 enemy at a door starts standing again (motion 0), out of reach; one frame only, then the next piece (10, Enemy45_DoorRecheck) |
| `Enemy45_DoorRecheck` | A type 45 enemy stands at a door, out of reach, and checks it again: opened by the room's flags or a kind 2 door, it goes to piece 3 (Enemy45_OpenDoorStart); a ... |
| `Enemy45_ReturnWalking` | A type 45 enemy comes back into the room walking: it is shown in motion 1 at full colour, its route starts from the route node it stands in, and the other ... |
| `Enemy45_ReturnByMotion` | A type 45 enemy comes back into the room by motion 0xD (not put on the floor while it plays): it is shown at full colour, its route starts from the route node ... |
| `Enemy45_GoWatchTarget` | A type 45 enemy that has seen a target goes after it: when this machine runs the enemy (online, one machine runs each enemy) it walks after the target (action ... |
| `Enemy45_SetStep` | Moves a type 45 enemy to a new action and step (keeping the old pair), sets the new step's wait and marks the change to be sent to the other players' machines ... |
| `Enemy45_ApplyPushes` | Bends a type 45 enemy's body by its two pushes (each turns one body part a little: a push is a part number and an angle); they last one frame unless its keep ... |
| `Zombie_ChaseAroundStart` | Starts a File 2 zombie's chase round an obstacle, at 1.5 times its normal speed: when a wall is in the way it heads for the next route point on the way round, ... |
| `Zombie_EndWhenMotionDone` | A File 2 zombie at an obstacle plays its motion out, then ends its action (Enemy_EndAction picks what its kind does next) |
| `Zombie_SecondGrabStart` | Starts a File 2 zombie's second kind of grab: a one-second timer (timer2) for the reach, and its animation does not move it this frame |
| `Zombie_NextPhaseMotion29` | In a File 2 zombie's second kind of grab, when its motion ends it starts motion 0x29 (the next part of the hold) and sets a count of four plays of it (timer1) ... |
| `Zombie_ThirdGrabStart` | Starts a File 2 zombie's third kind of grab: a one-second timer (timer2) for the reach |
| `Zombie_NextPhaseMotion25` | In a File 2 zombie's third kind of grab, when its motion ends it starts motion 0x25 (the next part of the hold) and sets a count of four plays of it (timer1) ... |
| `Zombie_TurnGrabHalfTurn` | In a File 2 zombie's half-turn grab, when its turning motion ends it swings round half a turn and starts motion 0x41 (it now faces the target behind it) |
| `Zombie_PlacedGrabStart` | Starts a File 2 zombie's placed grab (the grab it makes from its set's place): a one-second timer (timer2) for the reach |
| `Zombie_TurnAttackStart` | Starts a File 2 zombie's turn-and-attack: it keeps the target's heading, then, with the target behind it (more than about 112 degrees round), starts its ... |
| `Zombie_TurnAttackHalfTurn` | In a File 2 zombie's turn-and-attack, when its turning motion ends it swings round half a turn and starts motion 0x41 (it now faces the target behind it) |
| `func_0067C150` | The end of a File 2 zombie's swipe: plays the swipe motion at 1.5 times normal speed and, when it ends, turns its contact off and ends the action ... |
| `f2_func_0067C1A0` | Runs the current piece of a File 2 zombie's turn-and-swipe (jtbl_00726BE0): 0 func_0067C1C0 picks the turn, 1 Zombie_TurnSwipeTurn swings round, 2 ... |
| `func_0067C1C0` | Starts a File 2 zombie's turn-and-swipe: the same as Zombie_TurnAttackStart, with the swipe motion 0x1B in place of 0x1A. With the target behind it, the ... |
| `Zombie_TurnSwipeTurn` | In a File 2 zombie's turn-and-swipe, when its turning motion ends it swings round half a turn and starts motion 0x41 (it now faces the target behind it) |
| `f2_func_0067C2D0` | In a File 2 zombie's turn-and-swipe, it plays motion 0x41 until frame 12 (0.4 seconds at 30 a second), then starts its swipe (motion 0x1B) and goes on to the ... |
| `Zombie_PlayMotion3FThenEnd` | A File 2 kind 6 zombie (the one that stands at its set's place) is hit: it plays its hit motion 0x3F where it stands, its contact off and walls not stopping ... |
| `Zombie_WaitToAppear` | Action 5 of a File 2 zombie, waiting out of play until its enemy set lets it in: runs its current step (the 50 in D_007266B0, step_tables_f2.c) and sets enemy ... |
| `Zombie_StayHidden` | Keeps a File 2 zombie hidden and out of play: not drawn, not put on the floor, nothing can hit it, walls do not stop it, and players' aim and partners skip it |
| `Zombie_WaitHiddenThenLieStill` | A File 2 zombie hidden until its enemy set is released |
| `Zombie_LieThenStart` | A File 2 zombie shown lying, held still in motion 0x13 (speed 0), until its enemy set is released (a room script lets the set in); it waits the set's seconds ... |
| `Zombie_LieThenStartOtherPose` | The same as Zombie_LieThenStart in its other lying motion, 0x12: held still until its enemy set is released, then the set's seconds, then action 1, step 0x23 ... |
| `Zombie_HeadTurnTestStep` | A test step left in the game by its makers: the zombie stands in motion 0, and pad button 0x100 switches a test of its head turning (Zombie_PickHeadTurn, run ... |
| `Zombie_WalkToDoorSpot` | A File 2 zombie going through a door turns to face the door's way (standHeading), at most 1/32 of a turn a frame, and steps 5 units a frame toward its spot in ... |
| `Zombie_DoorWaitStart` | A File 2 zombie at a door starts standing (motion 0) while it waits for the door; nothing can hit it |
| `Zombie_WaitForDoorB` | A File 2 zombie stands at a door and checks it each frame: opened by the room's flags or a kind 2 door, it goes to piece 3 (Zombie_OpenDoorWalkStart); an ... |
| `Zombie_CountdownToPhase3B` | A File 2 zombie waits at a door, out of reach, while its timer runs out (timer1, 30 a second; the piece before sets it), then goes to piece 3 ... |
| `func_006830A0` | A File 2 zombie at a door starts motion 0x32 (the walk on through the door) and goes on to the next piece; one frame only |
| `Zombie_DoorStandStart` | A File 2 zombie coming in by a door starts standing (motion 0) and goes on to the next piece (4, Zombie_EntryDoorCheck); one frame only |
| `Zombie_EntryDoorCheck` | A File 2 zombie about to come in by a door checks the door its enemy set names: opened by the room's flags or a kind 2 door, it comes straight in (piece 11, ... |
| `func_00683DB0` | A File 2 zombie coming in by an ordinary door starts the door's model moving (the door opens), stands in motion 0 and starts a one-second wait (30 frames); ... |
| `Zombie_CountdownToPhase11` | A File 2 zombie waits while the door it comes in by opens (timer1, 30 a second: one second from func_00683DB0), then goes to piece 11 (Zombie_EntranceStart) ... |
| `func_00683E60` | A File 2 zombie coming in by a door starts motion 0x32 (the walk in) and goes on to the next piece; one frame only |
| `Zombie_AppearAtDoorWait` | A File 2 zombie that has walked out by a door plays its motion until its timer runs out (timer1, 30 a second; set by Zombie_AppearAtDoorStart), then walks its ... |
| `Zombie_ChooseFollowRoute` | What a File 2 kind 3 zombie does next: it follows its route (action 1, step 23, Zombie_FollowRoute) |
| `Zombie_ChooseChase` | What a File 2 kind 4 zombie does when it starts wandering: it chases its target (action 1, step 4, Zombie_Chase), keeping its old action |
| `Zombie_PickStagger` | After a hard hit, picks how a File 2 zombie reacts, at random from the list for where the hit landed: a stagger one way or the other (step 4 of its hit ... |
| `Zombie_EnterHitReactionByKind` | A File 2 zombie is hit: starts its hit reaction (action 3) at the step that suits it |
| `Zombie_IsInHitStep` | 1 when a File 2 zombie is in the middle of a hit reaction (action 3) that a new hit should not cut short: step 2 or 3 (the falls), 4 (Zombie_FallBySide), 5 ... |
| `Zombie_IsDeadToRespawnB` | 1 when the zombie has no health left and its enemy set says it comes back (respawn 1): it will fade out and come back at a respawn point instead of lying where ... |
| `reset_four_target_bytes_to_ff` | File 2's Enemy_ResetColour: puts a zombie's colour back to opaque white, all four colour bytes (0xCE4 to 0xCE7 in File 2) at 255, after a fade-out, as it comes ... |
| `Zombie_IsNotInHitOrDownStep` | 1 when a File 2 zombie can start a new hit reaction: it is not in one of Zombie_IsInHitStep's steps, and not down (action 4) at step 0 (lying), 2 (lying until ... |
| `Zombie_StartStep25` | Starts a File 2 zombie sliding back to the place it was saved at (action 1, step 0x25 = 37, Enemy_SlideToSavedPos20) |

### [zombie_enter_down.c](zombie_enter_down.c)

| Function | What it does |
|---|---|
| `Zombie_EnterDown` | Puts a zombie down (action 4) at the step that suits it: kind 6 goes to step 8 (Zombie_Reappear) and kind 9 to step 9 (Zombie_FadeOutBody) |

### [zombie_fade_out.c](zombie_fade_out.c)

| Function | What it does |
|---|---|
| `Zombie_FadeOut` | Fades a dead zombie's body away: each frame its colour drops by 8 (out of 255, so about 32 frames, a second at 30 a second) while its motion stands still; when ... |

### [zombie_fade_wait.c](zombie_fade_wait.c)

| Function | What it does |
|---|---|
| `Zombie_FadeWait` | A dead zombie lies still before it fades: its motion is held on its frame (speed 0) until its timer runs out (timer1, 30 a second: 20 frames, two thirds of a ... |

### [zombie_fall_on_back_or_front_f2.c](zombie_fall_on_back_or_front_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_LieAfterFall` | After the fall it lies on that side, or is dead there |
| `Zombie_FallBySide` | Falls on its back or its front (motions 0xD and 0xE) with dust as each part of it lands, then goes to the step of action 4 in which it lies, or lies dead |

### [zombie_go_to_target_f2.c](zombie_go_to_target_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_GoToTargetWalkAndTurn` | Piece 1: the zombie steps up to 10 units a frame toward the route point (D_007267C8: 10 forward, stopping within 10) while it turns, at most 0x400 (1/64 of a ... |
| `Zombie_GoToTargetPlayTurn` | Piece 2: the zombie plays motion 0x32 out, keeping within 10 units of the route point, then starts motion 0x33 and goes on to the next piece; its contact flags ... |
| `Zombie_GoToTargetProbeAhead` | Piece 3: the zombie looks 120 units straight ahead at a height of 110 (Coll_DoorLockAhead in collision.c) |

### [zombie_grab_steps_f2.c](zombie_grab_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_FirstGrabConnect` | Piece 1 of the first grab: the zombie waits for the player to be in their being-held motion (0xB0) |
| `Zombie_FirstGrabPullIn` | Piece 2 of the first grab: the zombie makes the move Zombie_FirstGrabConnect worked out, a fifth of it a frame for five frames, and when its pull motion 0x1D ... |
| `Zombie_GrabHold` | Piece 5 of the first grab, the hold: the zombie stays 14 units in front of the player (D_00726A80, turned the way it faces) and bites |

### [zombie_hidden_waits_f1.c](zombie_hidden_waits_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether story event flag `id` is on: always looked up in bank 6 of the world's flags, with the number cut to one byte (0 to 255), word id / 32, switch id % 32 |
| `Zombie_StepTowardPoint` | Moves a zombie 5 units a frame straight toward a point, on the flat (its height is left alone), unless it is already within `threshold` units of it |
| `Zombie_ChaseGoalThenChooseStep` | A File 1 zombie walks after its target: it walks at its set's walk speed toward its chase goal, turning at a quarter of its usual speed |
| `Zombie_ShrinkAndRelocate` | A dead File 1 zombie comes back elsewhere: it lies down (motion 0x32, or 0x33 when it fell the other way) and forgets its targets, shrinks in height by 0.02 a ... |
| `Zombie_Reappear` | A File 1 kind 6 zombie that went down comes back: hidden and standing at its enemy set's place, it waits until, on the machine that runs it, its set's timer ... |
| `Zombie_FadeOutBody` | A File 1 kind 9 zombie that went down fades away: it lies (motion 0x33) for 20 frames (two thirds of a second), forgetting its targets; then its colour drops ... |
| `Zombie_WaitThenEnterByDoor` | A hidden File 1 zombie that will come in by a door: it takes its enemy set's door to come in by and a walk-in time (from bytes of its set), stays hidden until ... |
| `Zombie_WaitForRelease` | A File 1 zombie waits at a door: it stands at the spot of its set's door (door number in set byte 0x43), facing in, in its door-wait motion 0x57, until its set ... |
| `Zombie_HoldUntilReleased` | A File 1 zombie holds the first frame of its motion 0x3B (speed 0) until its enemy set is released, then the set's seconds more (the other players are told); ... |
| `Zombie_WaitThenFallIn` | A File 1 zombie that falls into the room: it stands (motion 0) until its enemy set is released, waits the set's seconds (the other players are told), then ... |
| `Zombie_SetFlagAndLeave` | A File 1 zombie shown in view plays motion 0x57, then 0x58 at params[7] / 10 times normal speed, until its enemy set is released; after the set's seconds (the ... |
| `Zombie_AppearAfterDelay` | A hidden File 1 zombie: as soon as its enemy set is released it is shown (the other players are told), it waits the set's seconds, then walks (motion 8) for ... |
| `Zombie_HideThenWalkIn` | A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown walking (motion 0xA) for four plays of the walk, then goes to ... |
| `Zombie_HideThenShowAndChoose` | A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown and picks its first step for its kind ... |
| `Zombie_HideThenGetUp` | A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown getting up (motion 0x36, then 0x68) and goes to action 4, step ... |
| `Zombie_RunMotionChain` | A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown and plays, in turn, motion 0x36 (getting up), 8 (its walk), ... |
| `Zombie_HideThenWalkForAWhile` | A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown walking (motion 8) for params[5] x 10 frames (a third of a ... |
| `Zombie_WalkToRoutePoint` | A hidden File 1 zombie: when its enemy set is released it is shown walking (one of four motions, D_0023AE18, by params[7]) to route node params[6], turning ... |
| `Zombie_DropOnFlag` | A File 1 zombie that drops from above: when its enemy set is released it is shown (motion 0x58) and waits for its story event flag (params[5]); then it starts ... |
| `Zombie_DropToFloor` | A File 1 zombie that drops to the floor: once its enemy set is released it is shown at once, standing (motion 0), and waits in view for its story event flag ... |
| `Zombie_WaitThenAttackIn` | A hidden File 1 zombie: after its enemy set is released and the set's seconds pass (the other players are told), it is shown and swipes at once (action 2, step ... |

### [zombie_hide_then_burst_up_f2.c](zombie_hide_then_burst_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `near_target` | Whether the target is near, by two distances that are kept apart |
| `Zombie_StepHideThenBurstUp` | Hides under the floor with a glint now and then, and bursts up when a target is near |

### [zombie_hit_and_wait.c](zombie_hit_and_wait.c)

| Function | What it does |
|---|---|
| `Zombie_ReactToHit` | Answers a hit on a zombie, whatever it is doing: it finds who hit it and from which side, plays the hit's effect, takes the damage (Enemy_ApplyHitDamage: it ... |

### [zombie_hold_set_offset_f2.c](zombie_hold_set_offset_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_HoldSetOffsetF2` | A zombie stays at its spot, groans now and then, and grabs a character who touches it |

### [zombie_lie_and_walk_waits.c](zombie_lie_and_walk_waits.c)

| Function | What it does |
|---|---|
| `Zombie_LieForTenUpdates` | A zombie that was hit lies in its lying motion for 10 frames (a third of a second), then picks what to do next (Zombie_ChooseAfterGetUp) |
| `Zombie_WalkRouteGoalUntilWait` | A zombie on its slow route walk walks on toward the goal on its route, turning slowly, until its wait runs out (timer1: 5 to 15 seconds, from Zombie_SetWait), ... |

### [zombie_lie_downed.c](zombie_lie_downed.c)

| Function | What it does |
|---|---|
| `Zombie_LieDowned` | Action 4, step 0: a File 1 zombie lies on the floor after it was put down |

### [zombie_lie_then_get_up.c](zombie_lie_then_get_up.c)

| Function | What it does |
|---|---|
| `Zombie_LieThenGetUp` | Action 4 (down): lies in its waiting motion; when its own wait (timer1) runs out it gets up (action 4 step 3, Zombie_GetUpNoBlend) |

### [zombie_lying_and_grab_pull_f2.c](zombie_lying_and_grab_pull_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_LieAfterGrab` | Action 1, step 28 (on the floor after a grab, when the player broke free): runs its current piece (jtbl_249DA8, kept in zombie_step_pairs_f2.c as D_00249DA8): ... |
| `Zombie_LieForAWhile` | Action 1, step 36 (lying still for a while, 2 seconds from Zombie_SetWait): runs its current piece (jtbl_249DC0, kept in zombie_step_pairs_f2.c as D_00249DC0): ... |
| `Zombie_StartGrabPull` | Starts a File 2 zombie's first kind of grab: a one-second timer (timer2) for the reach, and its animation does not move it this frame (unkC9E); then the next ... |

### [zombie_motion_events_f1.c](zombie_motion_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_PlayMotionEvents` | The zombie's frame events |

### [zombie_motion_events_f2.c](zombie_motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_PlayMotionEvents` | The zombie's frame events |
| `Zombie_FireVariantShotAtFrame` | When its animation passes frame `frame`, a zombie of variant 0x1F or 0x20 (two of the zombie's model variants, ThingKind.defs; which ones in the game is not ... |

### [zombie_moves_and_grab_f2.c](zombie_moves_and_grab_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_SendEventOnceF2` | Online, tells the other players once about a zombie their scenario counts (Enemy_SendScenarioMessageOnce): mode 2 for a kind 0 or 8 zombie whose byte at 0xBBF ... |
| `Zombie_Move` | Action 1 of a File 2 zombie, moving about |
| `Zombie_Idle` | Action 1, step 0, idling: runs its current piece (gZombieIdlePieces: 0 Zombie_StartIdle, 1 Zombie_IdleLoop, 2 Zombie_WaitThenReact) |
| `Zombie_WalkSlopePlus` | Action 1, step 2: empty in File 2, which has no uphill walk (File 1 uses step 2 to walk up a slope) |
| `Zombie_WalkSlopeMinus` | Action 1, step 3: empty in File 2, which has no downhill walk (File 1 uses step 3 to walk down a slope) |
| `Zombie_Chase` | Action 1, step 4, chasing its target: runs its current piece (gZombieChasePieces: 0 Zombie_ChaseStart, 1 Zombie_ChaseSetOff, 2 Zombie_ChaseLoop) |
| `Zombie_RunGrab` | Action 2 of a File 2 zombie, grabbing or attacking: it is drawn and runs its current step (gZombieGrabSteps), as long as it has a target; step 11, its swipe, ... |

### [zombie_obstacle_f2.c](zombie_obstacle_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_GoAroundObstacleStart` | Starts a File 2 zombie walking (motion 3) round an obstacle to its destination |
| `Zombie_StayBesideTarget` | The end of a File 2 zombie's first kind of grab, after it let go: it is kept 14 units in front of the player (D_00726A90, turned the way it faces) while its ... |
| `Zombie_StayBesideTargetB` | The same as Zombie_StayBesideTarget for the second kind of grab: its own offset table (D_00726AE0, also 14 units in front of the player), then motion 0x2E and ... |
| `Zombie_TurnGrabSettle` | In a File 2 zombie's half-turn grab, after it swings round: at frame 12 of its motion (0.4 seconds in) it starts its reach (motion 0x1C) and goes on to the ... |
| `Zombie_TurnAttackSettle` | In a File 2 zombie's turn-and-attack, after it swings round: at frame 12 of its motion (0.4 seconds in) it starts its attack (motion 0x1A) and goes on to the ... |
| `Zombie_TurnAttackFace` | In a File 2 zombie's turn-and-attack, as it strikes: it turns toward the target's heading kept in timer2 by Zombie_TurnAttackStart, at most 0x800 (1/32 of a ... |
| `Zombie_TurnAttackEnd` | The end of a File 2 zombie's turn-and-attack: when its motion ends its contact goes off and it goes back to moving about (Enemy_StartAction1ByOnline, still in ... |
| `Zombie_TurnToSavedFacingFast` | In a File 2 zombie's turn-and-swipe, as it swipes: its motion plays at 1.5 times normal speed and it turns toward the target's heading kept in timer2, at most ... |
| `Zombie_FinishMotionFast` | The end of a File 2 zombie's turn-and-swipe: its motion plays at 1.5 times normal speed; when it ends its contact goes off and it goes back to moving about ... |
| `Zombie_GetUpNoBlendF2` | File 2's Zombie_GetUpNoBlend: a zombie gets up in its get-up motion 0x14, cutting straight to it (no blend from the motion before), and goes back to idling ... |
| `Zombie_RespawnAtRoomPoint` | A dead File 2 zombie that will come back waits, hidden (and walls do not stop it this frame), until its enemy set's timer slot is free (gEnemySetTimer 0xFF, ... |
| `Zombie_GetUpBlendF2` | File 2's Zombie_GetUpBlend: the same as Zombie_GetUpNoBlendF2, but the get-up motion 0x14 blends in from the motion before: the zombie rises, its set's timer ... |
| `Zombie_WaitInDoorway` | A File 2 zombie waits in a doorway it is coming in by: it is held at its door spot (the door's place and heading), its door request is cleared each frame, and ... |

### [zombie_obstacle_reappear_f2.c](zombie_obstacle_reappear_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether story event flag `id` is on: always looked up in bank 6 of the world's flags, with the number cut to one byte (0 to 255), word id / 32, switch id % 32 |
| `Zombie_ApproachObstacleStart` | Starts a File 2 zombie walking up to a door ahead: it looks 150 units ahead, at 110 up; when a door in lock state 1 (one it can open) is there, the spot 20 ... |
| `Zombie_Reappear` | A File 2 kind 6 zombie that went down comes back: hidden and standing at its enemy set's place (D_0071A040 to D_0071A048, the set's x, y and z), it waits ... |
| `Zombie_FadeOutBody` | A File 2 kind 9 zombie that went down fades away: it lies (motion 0x13) for 20 frames (two thirds of a second), forgetting its targets; then its colour drops ... |
| `Zombie_RunWaitStepA` | Action 4, step 10: a dead File 2 zombie that will come back elsewhere lies, fades out and comes back at one of the room's respawn points |
| `Zombie_LieDownA` | A dead File 2 zombie forgets every target and lies in motion 0x12 for 20 frames (two thirds of a second), blending into it when act[3] is set (it went down ... |
| `Zombie_RunWaitStepB` | Action 4, step 11: the same as step 10 (Zombie_RunWaitStepA) for a zombie that fell the other way (it lies in motion 0x13): its pieces are jtbl_00726C40, with ... |
| `Zombie_LieDownB` | The same as Zombie_LieDownA in the other lying motion, 0x13 (it fell the other way): 20 frames, two thirds of a second |
| `Zombie_WaitThenEnterByDoor` | A hidden File 2 zombie that will come in by a door: it takes its enemy set's door to come in by and a walk-in time (from bytes of its set), stays hidden until ... |
| `Zombie_WaitForRelease` | A File 2 zombie waits at a door: it stands at the spot of its set's door (door number in set byte 0x43), facing in, in motion 0x32, until its set is released; ... |
| `Zombie_SetFlagAndLeave` | A File 2 zombie shown in view plays motion 0x32, then 0x33 at params[7] / 10 times normal speed, until its enemy set is released; after the set's seconds (the ... |
| `Zombie_HideThenGetUp` | A hidden File 2 zombie: after its enemy set is released and the set's seconds pass (the other players are told), it is shown getting up (motion 0x14, then ... |
| `Zombie_RunMotionChain` | A hidden File 2 zombie: after its enemy set is released and the set's seconds pass, it is shown and plays, in turn, motion 0x14 (getting up), 3 (its walk), ... |
| `Zombie_WalkToRoutePoint` | A hidden File 2 zombie: when its enemy set is released it is shown walking (one of four motions, D_0023AE18, by params[7]) to route node params[6], turning ... |
| `Zombie_DropOnFlag` | A File 2 zombie that drops from above: when its enemy set is released it is shown (motion 0x33) and waits for its story event flag (params[5]); then it starts ... |
| `Zombie_FadeOutAfterMotions` | A hidden File 2 zombie that appears for a scene: it waits hidden until a scene flag of the game is on (bit 0x400 of D_0048FE74); then it is shown, its hidden ... |
| `Zombie_DropToFloor` | A File 2 zombie that drops to the floor: once its enemy set is released it is shown at once, standing (motion 0), and waits in view for its story event flag ... |
| `Zombie_WaitThenAttackIn` | A hidden File 2 zombie: after its enemy set is released and the set's seconds pass (the other players are told), it is shown and swipes at once (action 2, step ... |

### [zombie_patrol_f2.c](zombie_patrol_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_PatrolSetOff` | Piece 1 of a File 2 zombie's patrol: it walks toward the goal on its route, turning as it goes, until its opening motion ends; then it starts its patrol walk ... |
| `Zombie_PatrolLoop` | Piece 2 of a File 2 zombie's patrol: it walks on along its route, turning toward its goal, while its patrol time (timer1) runs; when that is up it ends the ... |
| `Zombie_PatrolFinish` | Piece 3 of a File 2 zombie's patrol: it walks on until its motion ends; then, with a target, it starts wandering toward it (Zombie_StartWander, its kind's ... |
| `Zombie_ReachGrabTry` | Piece 1 of a File 2 zombie's reach grab: it plays its reach motion out and then ends the action (Enemy_EndAction picks the next) |
| `Zombie_OpenDoorWalkStart` | A File 2 zombie going through a door starts walking (motion 3) with a 2-second timer, out of reach, and the door's switch starts its opening move ... |
| `Zombie_DoorWalkStart` | A File 2 zombie coming in by a door starts walking (motion 3), casting a shadow again, for one of eight walk-in times (D_00726CF0, the row its set's halfword ... |
| `Zombie_ReturnToRoomStart` | The start of a File 2 zombie's return to a room (one that left by a door and now comes back) |
| `Zombie_IsStrongerHit` | 1 when a File 2 zombie is reacting to a hit (action 3) and the new hit is harder than the one it is reacting to: in step 0 (a flinch from a light hit, strength ... |

### [zombie_patrol_and_hit_f1.c](zombie_patrol_and_hit_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_PatrolLoop` | A File 1 zombie patrols: it walks on along its route, turning toward its goal, while its patrol time runs (3 to 6 seconds); when that is up it ends the move |
| `Zombie_PatrolRecheck` | A File 1 zombie on patrol that has a target walks on, turning toward its route goal, until its patrol motion ends; then it starts wandering toward the target ... |
| `Zombie_GoToPointFinish` | The end of a File 1 zombie's chase round an obstacle: when its motion ends it ends the action (Enemy_EndAction picks the next) |
| `Zombie_GoSlopePlusStart` | Starts a File 1 zombie going uphill to the point its chase round an obstacle picked: it heads straight for its goal, or for the next route point when a wall is ... |
| `Zombie_GoSlopeMinusStart` | The same as Zombie_GoSlopePlusStart downhill: straight for its goal or round a wall, in its downhill walk (0xE when it was already walking, else 0xD) |
| `Zombie_ApproachObstacleProbe` | A File 1 zombie at a door it can open (lock state 1): at the end of each loop of its motion it may grab or attack its target instead |
| `Zombie_ApproachObstacleFinish` | The end of a File 1 zombie's walk up to a door: when its motion ends it ends the action (Enemy_EndAction picks the next) |
| `Zombie_ReturnHomeLoop` | A File 1 zombie walks back to its home spot (the place kept at 0xD6C, where it started), turning toward it; on the way it may grab or attack its target instead |
| `Zombie_ActAtMarkDone` | The end of a scripted File 1 zombie's stop at its mark: when its last motion ends it ends the action, and its kind picks the next move (its script goes on) |
| `Zombie_LieUntilTargetNear` | A File 1 zombie lies still on the floor (its lying motion 0x33, held on its frame at speed 0) until a target comes within 100 x params[5] units (at least 100); ... |
| `Zombie_LieUntilTargetNearOtherPose` | The same as Zombie_LieUntilTargetNear in its other lying motion (0x32, held still): it lies until a target comes within 100 x params[5] units, waits params[6] ... |
| `Zombie_GrabAStart` | Starts a File 1 zombie's first kind of grab: a one-second timer (timer2) for its reach; then the next piece |
| `Zombie_HalfTurnGrabFace` | In a File 1 zombie's half-turn grab, after it swings round: when the one it touches is caught (grabAnswer 1) and can be its target, it grabs with its grab ... |
| `Zombie_TurnAttackFinish` | The end of a File 1 zombie's turn-and-attack: when its motion ends its contact goes off and it goes back to moving about (Enemy_StartAction1ByOnline picks the ... |
| `Zombie_TurnSwipeEnd` | The end of a File 1 zombie's swipe: its motion plays at 1.5 times normal speed; when it ends its contact goes off and it ends the move ... |
| `Zombie_SwipeFinish` | The end of a File 1 zombie's turn-and-swipe: its motion plays at 1.5 times normal speed; when it ends its contact goes off and it goes back to moving about ... |
| `Zombie_RecoverFromHit` | Action 3, step 2: a File 1 zombie hit lightly falls: it plays its fall motion 0x29 from frame 16 (on a slope it lies along it from frame 100), then goes down: ... |
| `Zombie_ReactByHitSide` | Action 3, step 3: a File 1 zombie hit harder staggers for the side it was hit on (motion 0x21 or 0x22, by hitWhere), then falls (motion 0x29; on a slope it ... |
| `Zombie_EndActionStep` | For the action 5 steps File 1 leaves empty in its table: ends the action at once (Enemy_EndAction, zombie_state.c), so a zombie set up with one of them just ... |
| `Zombie_LieThenStart` | A File 1 zombie shown lying, held still in its lying motion 0x33 (speed 0), until its enemy set is released (a room script lets the set in); it waits the set's ... |
| `Zombie_LieThenStartOtherPose` | The same as Zombie_LieThenStart in its other lying motion, 0x32: held still until its set is released, then the set's seconds, then action 1, step 35 ... |
| `Zombie_WaitAtDoorByStatus` | A File 1 zombie at a door checks the door each frame: the way open (1 or 6), it leaves by the door (piece 3, Zombie_LeaveByDoor), walking (motion 8) for 2 ... |
| `Zombie_EnterDoorStepByStatus` | A File 1 zombie about to come in by its set's door checks the door: open (1 or 6), it walks in (piece 1, motion 8, with a shadow, for one of eight walk-in ... |
| `Zombie_WaitThenWalkOn` | A File 1 zombie coming in waits while its door opens (timer1, one second), then walks in (piece 1, motion 8, with a shadow, for one of eight walk-in times: ... |
| `Zombie_NextPhaseWhenDone` | A File 1 zombie coming in by a door plays its motion out, then goes on to the next piece (Zombie_WaitForDoorSwitch) standing (motion 0) |
| `Zombie_ComeInFourCycles` | A File 1 zombie comes back into the room walking: it is shown in its walk (motion 0xA), back in play (the other players are told, event 0x1E), its colour ... |
| `Zombie_ChooseWalkStepBySlope` | What a File 1 kind 0 zombie does next when a move ends: a door in lock state 1 within 120 units ahead (looked for 110 up) sends it to walk up to it (action 1, ... |
| `Zombie_EnterFollowRoute` | What a File 1 kind 3 zombie does next: it follows its route without stopping (action 1, step 23, Zombie_FollowRoute) |
| `Zombie_ChooseStepRandomly` | What a File 1 kind 4 zombie does next when a move ends: at random it idles (action 1, step 0) or walks (the slope walk on a slope, else its route walk); it ... |
| `Zombie_ChoosePatrolStepBySlope` | What a File 1 kind 8 zombie does next when a move ends: as Zombie_ChooseWalkStepBySlope (a door it can open ahead, step 18; else idle or walk at random), but ... |
| `Zombie_EnterGoToTarget` | What a File 1 kind 4 zombie does when it starts wandering: it chases its target (action 1, step 4, Zombie_Chase) |
| `Zombie_IsTargetInZone` | 1 when the character `t` stands inside the floor rectangle the zombie keeps to (one of the room's lists of rectangles, D_006E5040, by its rectList and ... |
| `Zombie_FinishRouteToDoor` | Sends a File 1 zombie through a door into another room: a scripted zombie (kind 1) sets its set's scenario event flag; its set moves on along its route list; ... |

### [zombie_pause_f2.c](zombie_pause_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_ResetHeadLook` | Turns a type 45 enemy's head back to the front at once: its head-turn switch (byte 0xD40) and its head-turn angles (the nine numbers from 0xD46 to 0xD57, which ... |
| `Zombie_SlowToStop` | The end of a File 2 zombie's rush: its motion speed drops by 0.02 a frame (D_249310) back to normal; once it has played the motion as many times as timer1 says ... |
| `Zombie_PauseTick` | A File 2 zombie pauses: it stands for its pause (timer1, 2 to 5 seconds from Zombie_SetWait), then ends the action |
| `Zombie_PlacedGrab` | Action 2, step 8, a File 2 zombie's placed grab (the grab from its set's place): it is carried along with the player it holds and carries enemy flag 0x2000 |
| `Zombie_FinishGrab` | The end of a File 2 zombie's placed grab: it plays its motion out, out of reach; then it tells the player it lets go (answer 2), goes hidden (action 5, step ... |
| `Zombie_DoorRecheck` | A File 2 zombie at a door checks it again each frame: opened by the room's flags or a kind 2 door, it walks through (piece 3, Zombie_OpenDoorWalkStart); shut ... |
| `Zombie_OpenDoorStart` | A File 2 zombie starts opening a door: it starts motion 0 (File 1's copy uses motion 4, its door-push; the code does not show why File 2 differs), marks itself ... |
| `Zombie_MoveThroughDoor` | Sends a File 2 zombie through a door into another room: its set moves on along its route list, the other players are told (message 0x23) where it comes out, ... |
| `func_00688410` | Clears a File 2 zombie's turned-bone angles: its switch byte (0xD04) and the nine numbers from 0xCF2 to 0xD03, laid out as Zombie_ResetHeadLook's block (which ... |

### [zombie_pick_idle_motion.c](zombie_pick_idle_motion.c)

| Function | What it does |
|---|---|
| `Enemy_PickIdleMotion` | Picks one of a zombie's idle motions at random (D_0023AE38, a list of four), leaving out any its model has no motion for; 0 when none is left |

### [zombie_placed_grab.c](zombie_placed_grab.c)

| Function | What it does |
|---|---|
| `FlagTest` | Whether flag number n is on in a flag array (32 flags to a word: word n / 32, switch n % 32) |
| `Zombie_ChaseDirectLoop` | A zombie walks straight at its target: it plays its first motion at its chase rate, makes where the target stands its goal and turns toward it |
| `Zombie_HopToSetPlaceLoop` | A zombie hops to its enemy set's place: it moves by its step each frame (set by the start piece) while its hop motion plays; at frame 18 (0.6 seconds in) it ... |
| `Zombie_PlacedGrabHold` | The catch of a zombie's placed grab: it stays 42 units forward from its set's place while its catch motion plays; then it starts its bite (0x70 in File 1, 0x3C ... |
| `Zombie_HoldAtPlace` | A zombie's placed grab holds on, 42 units forward from its set's place, and bites |
| `Zombie_IdleUntilSetReleased` | A zombie that waits in view: it plays an idle motion picked at random until its enemy set is released (a room script lets the set in), then waits the set's ... |
| `Zombie_SetSideSpeedFromFacing` | Sets a zombie's step a frame (the three numbers at 0xCC) to 40 units forward along the heading kept at 0xAC8 (standHeading, the way its door's spot faces) |
| `Zombie_TurnToDoorFacing` | A zombie at a door turns to face the door's way (at most 0x80, 1/512 of a turn, a frame in File 1; 0x800, 1/32, in File 2); once it faces that way it is put on ... |
| `Zombie_ChooseActionKind6` | What a kind 6 zombie (one that stands at its set's place) does next, keeping its old action: while its event flag (bank 6, number params[3]) is off it stands ... |

### [zombie_probe_ahead_f2.c](zombie_probe_ahead_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_ProbeAhead` | Walks on and looks for a door before it |

### [zombie_route_door_and_head_f2.c](zombie_route_door_and_head_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Angle_FromRadians` | An angle in radians as one of 65,536 parts of a turn |
| `Zombie_TurnHeadBy` | Turns the head by the angles in `turn`, no more than 67 degrees and sideways by 5.6 degrees a frame, on top of its motion |

### [zombie_route_slope_and_init.c](zombie_route_slope_and_init.c)

| Function | What it does |
|---|---|
| `Zombie_AlignPoseToSlope` | Tilts a lying or crawling zombie to follow the slope of the floor |

### [zombie_route_starts_f1.c](zombie_route_starts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_PatrolStart` | Starts a File 1 zombie's patrol |
| `Zombie_ApproachObstacleStart` | Starts a File 1 zombie walking up to a door ahead: it looks 150 units ahead, at 110 up; when a door in lock state 1 is there, the spot 20 units back from it ... |
| `Zombie_WalkToMarkStart` | Starts a scripted File 1 zombie walking to its mark: the point its script's mark list gives (gZombieMarks, for the current stage unkD58 and point) becomes its ... |
| `Zombie_WaitAtDoor` | A File 1 zombie stands at a door and checks it each frame |
| `Zombie_WalkOutOfDoorStart` | Starts a File 1 zombie walking out of a door into the room: it is drawn (its model tinted again if its set says so), the door opens, it is put on the door's ... |
| `Zombie_ReturnToRoomStart` | The start of a File 1 zombie's return to a room |

### [zombie_set_wait_f1.c](zombie_set_wait_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_SetWait` | Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of frames (-1 when a downed fighter should not ... |

### [zombie_set_wait_f2.c](zombie_set_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_SetWait` | Sets how long the zombie stays in its step, by its action |

### [zombie_shape_lists_f1.c](zombie_shape_lists_f1.c)

**File 1 only.**

### [zombie_slope_and_door_f1.c](zombie_slope_and_door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_GoSlopePlusLoop` | A File 1 zombie going uphill to the point its chase round an obstacle picked: it walks on, and at any frame it may grab or attack its target instead ... |
| `Zombie_GoSlopeMinusLoop` | The same as Zombie_GoSlopePlusLoop going downhill: it walks on, may grab or attack its target at any frame, turns the same way toward its goal, and ends the ... |
| `Zombie_GoAroundObstacleStart` | Starts a File 1 zombie walking (motion 8) round an obstacle to its destination |
| `Zombie_ComeInDoorStart` | A File 1 zombie comes in by a door |
| `Zombie_ComeInLinkedDoorStart` | As Zombie_ComeInDoorStart, for a door linked to another room: it first reads where the door's link leads (read_zone_link_endpoint) |

### [zombie_start_at_door_f2.c](zombie_start_at_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_StartAtDoor` | Lets a zombie come in by the door of its set, and picks the step that opens it, breaks it or walks through |

### [zombie_state.c](zombie_state.c)

| Function | What it does |
|---|---|
| `Enemy_EnterAction` | Moves a zombie to action `act`, step `step`, from its first piece: it keeps the old pair as the previous one, sets the new step's wait (Zombie_SetWait) and ... |
| `Zombie_StartWander` | What a zombie does when it starts wandering |
| `Enemy_EndAction` | Ends a zombie's current action |
| `IdS32` | Gives back the number it is given |
| `Zombie_ChooseReactStep` | What a File 2 kind 4 zombie does when an action ends and it has a target: it turns and swipes (action 2, step 12) when it may attack (Zombie_CanAttackTarget) ... |
| `Enemy_TurnYawLimited` | Turns an enemy toward a heading by at most `step` a frame (angles: 0x10000 is a full turn); returns 1 when it has reached the heading, else 0 |
| `Zombie_RunScriptCommand` | A kind 1 zombie (one that follows a script, a list of commands such as walk to a mark or wait for a flag) reads and runs its script's commands one after ... |
| `Zombie_SetMotionBlend` | Starts a zombie motion, blending the old one into it over a time chosen by its action and the two motions (a third of a second as a rule; none during set-up; ... |
| `Enemy_ClearAndSendEvent` | A hidden File 2 zombie comes into play: its hidden-step byte and its enemy set's copy go back to 0 (not hidden), and the other players are told: event 0x32 ... |
| `Zombie_HasFinishedActionFourMotion` | 1 when a zombie is getting up (action 4, steps 1, 3, 4, 5, 6 or 12, in that step's get-up motion) and its motion is past frame 90 (3 seconds at 30 a second); ... |
| `Zombie_IsDeadToRespawn` | 1 when the zombie has no health left (FIELD 0x544, its health) and its enemy set says it comes back (respawn 1): it will fade out and come back at a respawn ... |
| `Enemy_ResetColour` | Puts the enemy's colour back to opaque white (all four colour bytes 255), after a fade-out, as it comes back |
| `Enemy_SaveOldActionAndEnd` | Ends a zombie's move |
| `Zombie_ChooseActionByTargetHeight` | A zombie close to its target picks a grab or attack by how much higher or lower the target stands, and starts it when it notices the target within reach; ... |
| `Zombie_CanChaseTarget` | 1 when a File 1 zombie may go for its target: it has one, its interest in it is 4000 or more (out of 8191), it is neither being set up (action 0) nor already ... |
| `Enemy_TurnTowardPoint` | Turns an enemy toward a point by at most `a` a frame (0x10000 is a full turn) |
| `Zombie_CanAttackTarget` | 1 when a File 2 zombie may attack its target: it has one, its interest in it (the table at 0xC00) is 4000 or more (out of 8191), it is neither being set up ... |
| `f2_func_00687AD0` | Returns 1 when a File 2 zombie may attack its target (Zombie_CanAttackTarget) and has started the grab or attack that suits where the target stands ... |
| `Enemy_SetEventCode` | Picks the message number that tells the other players' machines what a zombie just did (its next message carries it) |
| `Zombie_SetMotionFromFrame` | Starts a zombie motion at a chosen frame, or lets it run on if it is already playing |
| `Zombie_SetMotion` | Starts a zombie motion with no blend (it cuts straight to it), or lets it run on if it is already playing |
| `Zombie_EnterHitReaction` | A File 1 zombie is hit: starts its hit reaction (action 3) at the step that suits it |
| `Zombie_ChooseAfterGetUp` | What a zombie does after a hit reaction: when it notices its target's partner (Enemy_TakeNoticedTarget) it ends the action, so its kind goes for them; ... |
| `Zombie_DecayPushes` | Straightens a zombie that was tilted on a slope: its two pushes (small turns of the front and back of its body) move back toward 0 by 200 a frame each (0x10000 ... |
| `Zombie_IsInHitStep` | 1 when a File 1 zombie is in the middle of a hit reaction (action 3) that a new hit should not cut short: step 2 (recovering), 3 (staggering by side), 4 ... |
| `Zombie_IsNotInHitOrDownStep` | 1 when a File 1 zombie can start a new hit reaction: it is not in one of Zombie_IsInHitStep's steps, and not down (action 4) at step 0 (lying), 2 (lying until ... |

### [zombie_steps.c](zombie_steps.c)

| Function | What it does |
|---|---|
| `Zombie_PauseStart` | Action 1, step 6, piece 0: starts an idle motion (picking a new one unless its last step was 6 too) and a one-second wait (0x3C / gFrameStep: 60ths of a second) |
| `Zombie_ReachForTargetLoop` | Action 1, step 9, piece 1: turns toward its target and grabs at it (action 2, step 5, Zombie_ReachGrab) when it has a target (enemy flag 0x800) closer than 150 ... |
| `Zombie_HoldPoseStart` | Action 1, step 11, piece 0: goes on to the next piece, sets its wait to its enemy set's seconds and plays the motion its action argument names, and clears its ... |
| `Zombie_HoldPoseLoop` | Action 1, step 11, piece 1: steps its motion and counts its wait down; when the wait ends it picks a new action (Enemy_SaveOldActionAndEnd chooses by its kind) |
| `Zombie_LieStillStart` | Action 1, step 12, piece 0: goes on to the next piece, records its pose as 6 (lying still; the get-up steps set 0, standing), sets a wait of one second (30 ... |
| `Zombie_GoToPointStart` | Action 1, step 14, piece 0: checks whether the way to its goal is blocked, picks its next point and starts walking |
| `Zombie_ReturnHomeStart` | Action 1, step 20, piece 0: takes its home point as its goal (from the table of eight home circles, D_006E5380, row unkBA7) and starts walking |
| `Zombie_FollowRouteLoop` | Action 1, step 23, piece 1: heads for the current point of its route (from its route group, unkB9D), turning toward it |
| `Zombie_StandAtPlacementStart` | Action 1, step 24, piece 0: shows the zombie where its enemy set places it and starts its idle motion |
| `Zombie_StandAtPlacementWait` | Action 1, step 24, piece 1: steps its motion and counts its wait down; at zero it goes on to its attack (action 2, step 7, Zombie_HopToSetPlace) when it has a ... |
| `Zombie_LieWaitStart` | Action 1, step 25, piece 0: goes on to the next piece and starts its lying motion |
| `Zombie_LieWaitLoop` | Action 1, step 25, piece 1: steps its motion |
| `Zombie_LieWaitRecheck` | Action 1, step 25, piece 2: counts its wait down; when it ends, a zombie that still has a target (enemy flag 0x800) starts wandering (Zombie_StartWander), and ... |
| `Zombie_SlowRouteWalkStart` | Action 1, step 26, piece 0: goes on to the next piece, starts walking and heads for the current point of its route (from its route group, unkB9D) |
| `Zombie_SlowRouteWalkLoop` | Action 1, step 26, piece 2: steps its motion while turning slowly toward its route goal (0x40 a frame, with 0x10000 a full turn: about a thousandth of a turn) |
| `Zombie_GoToTargetNodeStart` | Action 1, step 29, piece 0: makes the route node its target stands in its goal and starts its motion, or ends the action when it has no target |
| `Zombie_GoToTargetNodeFinish` | Action 1, step 29: when its motion ends, ends the action so it picks what to do next |
| `Zombie_IdleThenHalfTurnGrab` | Starts its idle motion and clears its fast-walk mark (unkC37), then starts the half-turn grab (action 2 step 6, Zombie_HalfTurnGrab) once it has a target ... |
| `Zombie_LieForAWhileCountdown` | Action 1, step 36, piece 1: steps its motion and counts its wait down |
| `Zombie_WaitWhileHolding` | Action 2 (grab): waits while it holds its target |
| `Zombie_TurnGrabStart` | Action 2, step 3, piece 0: goes on to the next piece, starts its turning motion and notes the heading toward its target (its own facing plus the target's ... |
| `Zombie_TurnGrabTurn` | Action 2, step 3: turns toward the heading it noted, 0x800 a frame (an eighth of a turn, with 0x10000 a full turn), and, when it is there, goes on to the next ... |
| `Zombie_TurnGrabEnd` | Action 2, step 3: steps its motion at a speed that depends on the zombie and, when it ends, puts it in action 1 step 31 (Enemy_StartAction1ByOnline; File 1 ... |
| `Zombie_HalfTurnGrabStart` | Action 2, step 6, piece 0: starts one of two turning motions, by whether its target is behind it (more than 0x5000 either way, with 0x10000 a full turn: about ... |
| `Zombie_HopToSetPlaceStart` | Action 2, step 7, piece 0: starts its hop to the place of its enemy set: arms a six-second timer (0x168 / gFrameStep), raises its event flag if it is not ... |
| `Zombie_DropStart` | Action 2, step 10, piece 0: starts a fall: goes on to the next piece with a downward speed (unkD0) of 12 game units a frame, plays its motion from frame 50, ... |
| `Zombie_FallToFloor` | Action 2, step 10, piece 1: falls with its motion held, 4.5 game units a frame faster each frame, up to 300 game units a frame; when it reaches the floor it ... |
| `Zombie_LandThenGetUp` | Action 2, step 10, piece 2: lets the game keep it on the floor again (noFloor 0; the waiting step before the drop turned this off) and steps its motion; when ... |
| `Zombie_MarkSetAndRunStep` | The zombie's hit reaction: marks its enemy set "reacting" (mark 0x10 of the set's dead byte, held while its timer runs) and runs the function of its current ... |
| `Zombie_Flinch` | Action 3 (hit reaction), step 0: the zombie turns on whoever hit it (Enemy_SwitchTargetToAttacker) and plays a flinch: the low four bits of its action argument ... |
| `Zombie_PlayFallBySide` | Action 3 (hit reaction): the zombie turns on whoever hit it and plays a fall motion: one for hit side 0, another for any other side (which side 0 is, the code ... |
| `Zombie_StartDownMotion` | Action 3: while it falls, nothing can hit it (moveFlags 0x24: no hits, and it is carried along by carryMove), players' and partners' aim skip it, and its set's ... |
| `Zombie_StartDownMotionLate` | Action 3: plays its second falling motion from frame 46 of the motion, then goes down (action 4 step 9, Zombie_FadeOutBody) |
| `Zombie_GetUpPoseA` | Action 4, step 1: gets up from its first lying pose (nothing can hit it meanwhile, moveFlags 4): plays the motion, turns its set's reaction timer off (0xFF) ... |
| `Zombie_GetUpPoseB` | Action 4, step 4: gets up from its second lying pose (pose 1 while it rises): plays the motion, turns its set's reaction timer off (0xFF) and goes back to ... |
| `Zombie_GetUpPoseC` | Action 4, step 5: gets up from its third lying pose (nothing can hit it meanwhile, moveFlags 4): plays the motion, turns its set's reaction timer off (0xFF) ... |
| `Zombie_GetUpPoseD` | Action 4, step 6: gets up from the pose its parameter names (nothing can hit it meanwhile, moveFlags 4): plays the motion, turns its set's reaction timer off ... |
| `Zombie_HideAndPlayWaitMotion` | Hides the zombie, starts its waiting motion and jumps back to piece 2, the piece that waits before it comes back |
| `Zombie_WaitForSetThenGetUp` | Waits in its lying motion until its enemy set may start, tells the other players (Enemy_ClearAndSendEvent sends event 0x32), then, after the set's seconds, ... |
| `Zombie_WaitForSetThenDown` | Waits in its other lying motion until its enemy set may start, tells the other players, then, after the set's seconds, gets up (action 4, step 1, ... |
| `Zombie_WaitForSetThenDownVariant` | Waits in one of two lying motions (its parameter picks) until its enemy set may start, tells the other players, then, after the set's seconds, gets up (action ... |
| `Zombie_WaitForSetThenWalk` | Waits in its other lying motion until its enemy set may start, then, after the set's seconds, reaches for its target (action 1, step 9, Zombie_ReachForTarget) ... |
| `Zombie_WaitForSetThenReach` | Starts its lying motion and goes straight to lying in wait (action 1 step 30, Zombie_LieInWait) |
| `Zombie_EnterHoldPose` | Starts holding a pose (action 1 step 11, Zombie_HoldPose): for this frame walls do not stop it and nothing can hit it (moveFlags 5), aim skips it, and it tells ... |
| `Zombie_ShowAndWalk` | Shows the zombie and starts its walking motion, then keeps playing it without moving it: it walks on the spot |
| `Zombie_WaitThenDropIn` | Action 5, waiting step of a zombie that drops in: stays hidden until its enemy set may start, tells the other players (Enemy_ClearAndSendEvent with 1: it takes ... |
| `Zombie_StandThenStart` | Action 5, waiting step of a zombie that stands in view: plays its idle motion until its enemy set may start, waits the set's seconds, then starts action 1 step ... |
| `Zombie_GoThroughDoor` | Runs the function of its current piece while the zombie goes through a door |
| `Zombie_GoThroughDoorStart` | Piece 0 of going through a door: goes on to the next piece, keeps its animation from moving it this frame, starts its walking motion and clears its fast-walk ... |
| `Zombie_StartSidestepWhenDone` | Action 7: when its motion ends, starts its next motion and sets its sideways speed (40 game units, turned to its facing) |
| `Zombie_IdleWhenDone` | Action 7: steps its motion and, when it ends, goes on to the next piece and starts its idle motion |
| `Zombie_HideWhenTimerEnds` | Steps its motion and hides the zombie when its countdown (two seconds, set by Zombie_DoorDelayStart) runs out |
| `Zombie_WaitThenFollowRoute` | Steps its motion and, when its countdown (timer1, set by the piece before) ends, starts walking its route (action 1 step 1, Zombie_WalkRoute) |
| `Zombie_StartTimedMotion` | Action 7: goes on to the next piece, clears mark 1 of parts[33] and starts a motion with a wait of 0x3C frames (2 seconds at 30 a second) |
| `Zombie_ChooseLieOrSlowWalk` | Picks at random between lying and waiting (action 1 step 25, Zombie_LieWait) and walking its route slowly (step 26), and tells the other players ... |
| `Zombie_RandomiseChaseWait` | Action 1, step 13, piece 0: gives a zombie that has a target a random wait of 0 to 7 frames (under a quarter of a second) |
| `Zombie_PickRandomMotion` | Answers 1 when the zombie has motion 111 (the one motion in its list, D_0023AE40), else 0 |
| `Zombie_IsHitStrongerThan` | Answers 1 when the zombie is already reacting to a hit and its hit strength beats that reaction: in action 3 step 0 (Zombie_Flinch) any strength above 0, in ... |
| `Zombie_IsInDownedStep` | Tells whether the zombie is in a down step (action 4, step 0, 2, 10 or 11: in File 1 Zombie_LieDowned, Zombie_LieThenGetUp, Zombie_Relocate and ... |

### [zombie_third_grab_f2.c](zombie_third_grab_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zombie_StartDoorScriptB` | A zombie at a door starts the door moving: it goes on to the next piece, cannot be hit, sets its mark f2_unkD92 to 1 (not known yet), sets a one-second wait ... |
| `Zombie_ThirdGrabRelease` | The zombie lets go after its third kind of grab: it plays its let-go motion out, no longer carried along with the character it held (moveFlags mark 0x20, ... |

### [zombie_thrown_off_f2.c](zombie_thrown_off_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlagIsSet` | Tells whether event flag id is on |
| `Zombie_ThrownOff` | The zombie is pushed off the character it held: a grab enters this when the character answers 5 (GRAB_KICKED_OFF, "I pushed you off") |
| `Zombie_WaitThenTurnAround` | A waiting zombie that turns round |
| `Zombie_AppearWithEffect` | A hidden zombie that appears lying and gets up |
| `Zombie_WaitAtFixedSpot` | A zombie that waits at one fixed spot |
| `Zombie_WaitThenWalkIn` | A hidden zombie that appears and walks in |
| `Zombie_WaitStandingThenWalkIn` | A hidden zombie that appears and walks in, like Zombie_WaitThenWalkIn, with three differences: piece 0 records its pose as 0 and starts its idle motion; it ... |
| `Zombie_WaitThenSlowWalkIn` | A hidden zombie that appears and walks in slowly |
| `Zombie_HideThenWalkAndGetUp` | File 2's copy of the timed entrance in zombie_timed_entrances_f1.c |
| `Zombie_StandThenRaiseFlag` | File 2's copy of the entrance with an event flag |
| `Zombie_ReturnWalking` | A zombie walks back into the room |
| `Zombie_StartHurtStep` | Starts the zombie's hit reaction (action 3) and picks its step and its pose (unkBBB, the posture) |

### [zombie_tilt_body_to_floor_f2.c](zombie_tilt_body_to_floor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `part_floor` | The place of a bone, on the floor under it |
| `Zombie_TiltBodyToFloor` | Tilts the upper and the lower half of a lying zombie to the floor under them, at once or a step at a time |

### [zombie_timed_entrances_f1.c](zombie_timed_entrances_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_HideThenWalkAndGetUp` | Action 5, timed entrance: it stays hidden until its enemy set is ready, tells the other players and waits that set's delay; then it shows itself |
| `EvFlagIsSet` | Tells whether event flag id is on |
| `Zombie_StandThenRaiseFlag` | Action 5, entrance with an event flag: the zombie stands in view, waits for its enemy set, counts the set's delay down, raises its event flag, plays its next ... |

### [zombie_wait_for_event_then_leave_f2.c](zombie_wait_for_event_then_leave_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Zombie_WaitForEventThenLeave` | Waits hidden until its event flag is set, then plays its motion and goes away |

### [zombie_walk_and_grab_f1.c](zombie_walk_and_grab_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Hands the number back unchanged |
| `Zombie_ReadScriptCommand` | Kind 1 (scripted zombies): reads the next command of its script and the command's one to four values |
| `Zombie_WalkSlopePlusLoop` | Action 1, step 2, piece 1: walks up a slope and ends the action (to pick its next one) when its wait, counted in loops of the motion, runs out or it leaves the ... |
| `Zombie_WalkSlopeMinusLoop` | Action 1, step 3, piece 1: walks down a slope and ends the action (to pick its next one) when its wait, counted in loops of the motion, runs out or it leaves ... |
| `Zombie_ChaseSlopePlusStart` | Action 1, step 7, piece 0: starts chasing up a slope with the fast walking motion when its fast-walk mark (unkC37) is on, else the normal one |
| `Zombie_ChaseSlopePlusLoop` | Action 1, step 7, piece 1: turns towards its target as it goes, at half its turning speed unless its fast-walk mark is on, until its wait runs out or it is no ... |
| `Zombie_ChaseSlopeMinusStart` | Action 1, step 8, piece 0: starts chasing down a slope, in the fast walking motion when its fast-walk mark is on, else the normal one |
| `Zombie_ChaseSlopeMinusLoop` | Action 1, step 8, piece 1: turns towards its target as it goes, at half its turning speed unless its fast-walk mark is on, until its wait runs out or it is no ... |
| `Zombie_PatrolEntry` | Action 1, step 10, piece 1: turns to the next point of its route (of its route group) while its first motion plays, then starts the motion the patrol's first ... |
| `Zombie_ChaseAroundStart` | Action 1, step 13, piece 0: starts the chase: for its target, or for a route point when a wall blocks the way (the test line runs 20 game units above the floor) |
| `Zombie_ChaseAroundLoop` | Action 1, step 13, piece 4: chases, its motion slowing by a small fixed amount each frame (D_00239E78) down to normal speed, and attacks its target when it ... |
| `Zombie_ActAtMarkNext` | Action 1, step 22, piece 2: when its motion ends, starts the next one (motion 0xA), which the next piece repeats |
| `Zombie_ActAtMarkCycles` | Action 1, step 22, piece 3: plays its motion as many times as its count (timer1, set when it reached the mark) says, then starts the get-up motion |
| `Zombie_LieAfterGrabStart` | Action 1, step 28, piece 0: starts lying in its waiting motion |
| `Zombie_GoToTargetNodeLoop` | Action 1, step 29, piece 2: steps to its route point, 10 game units a frame (Zombie_StepTowardPoint), and starts the next motion when this one ends |
| `Zombie_LieForAWhileStart` | Action 1, step 36, piece 0: starts lying in its waiting motion |
| `Zombie_SlideBackToSavedPlace` | Action 1, step 37: slides back to the place it was saved at over 20 frames (two thirds of a second at 30 a second; position and heading in equal parts), in the ... |
| `Zombie_RunGrab` | Action 2 (grab): runs the function of its current step, which needs a target except for step 11 (Zombie_Swipe) |
| `Zombie_GrabA` | Action 2, step 0 (first kind of hold): runs the function of its current piece, or picks another action when its target gets free (leaves motion kind 0xB0, ... |
| `Zombie_GrabAStartBites` | Action 2, step 0, piece 4: when its motion ends, starts the biting motion, four times over |
| `Zombie_GrabABite` | Action 2, step 0, piece 6: the let-go piece (the name is older: it plays no bite) |
| `Zombie_GrabAFollowTarget` | Action 2, step 0, piece 7: stays 14 game units behind its target along its own heading (D_006E5480) and, when its motion ends, goes on to piece 6 |
| `Zombie_GrabB` | Action 2, step 1 (second kind of hold): runs the function of its current piece, or picks another action when its target gets free (leaves motion kind 0xB0, ... |
| `Zombie_GrabBStart` | Action 2, step 1, piece 0: sets a wait of one second (timer2, 0x3C / gFrameStep), which the next piece counts down while it waits for its target to be held |
| `Zombie_GrabBStartBites` | Action 2, step 1, piece 4: when its motion ends, starts the biting motion, four times over |
| `Zombie_GrabBBite` | Action 2, step 1, piece 6: the let-go piece, as Zombie_GrabABite: it plays the let-go motion to its end; when the character pushed it off, at frame 108 ... |
| `Zombie_GrabBFollowTarget` | Action 2, step 1, piece 7: stays 14 game units behind its target along its own heading (D_006E54E0) and, when its motion ends, goes on to piece 6 |
| `Zombie_GrabC` | Action 2, step 2 (third kind of hold): runs the function of its current piece, or goes to action 1 step 28 (Zombie_LieAfterGrab) when its target gets free ... |
| `Zombie_GrabCStart` | Action 2, step 2, piece 0: sets a wait of one second (timer2, 0x3C / gFrameStep), which the next piece counts down while it waits for its target to be held |
| `Zombie_GrabCStartBites` | Action 2, step 2, piece 2: when its motion ends, starts its biting motion, four times over |
| `Zombie_GrabCFinish` | Action 2, step 2, pieces 4 and 5: is no longer carried along with its target (moveFlags mark 0x20 off) and, when its motion ends, lies for a while (action 1 ... |
| `Zombie_LungeStart` | Action 2, step 4, piece 0: starts the lunge motion, ready to grab whoever it touches: it clears its grab answer, mark 1 of parts[33] (other enemies clear this ... |
| `Zombie_LungeGrab` | Action 2, step 4, piece 1: grabs whoever it touches with its grab sound: the first kind of hold for a touch on side 0 (hitWhere), the second for any other side |
| `Zombie_ReachGrabCatch` | Action 2, step 5, piece 1: grabs whoever it touches (third kind of hold) with its grab sound, or picks what to do next when its motion ends |
| `Zombie_HalfTurnGrabTurn` | Action 2, step 6, piece 1: when its motion ends, turns it half round and starts the motion that ends the turn (motion 0x72) |
| `Zombie_HalfTurnGrabLunge` | Action 2, step 6, piece 2: from frame 12 of its turning motion (well under a second in), starts the lunge motion |
| `Zombie_HalfTurnGrabCatch` | Action 2, step 6, piece 4: grabs whoever it touches with its grab sound: the first kind of hold for a touch on side 0 (hitWhere), the second for any other side |
| `Zombie_PlacedGrab` | Action 2, step 8 (grab by a zombie placed beside its target): runs the function of its current piece, or goes to step 7 when its target gets free (leaves ... |
| `Zombie_PlacedGrabStart` | Action 2, step 8, piece 0: sets a wait of one second (timer2, 0x3C / gFrameStep), which the next piece counts down while it waits for its target to be held |
| `Zombie_PlacedGrabEnd` | Action 2, step 8, piece 4: when its motion ends, tells its target the hold is over with answer 2 (GRAB_DEAD in grabbed.h: "the character is finished") and ... |
| `Zombie_TurnAttackTurn` | Action 2, step 9, piece 1: when its motion ends, turns it half round and starts the motion that ends the turn (motion 0x72) |
| `Zombie_TurnAttackStrike` | Action 2, step 9, piece 2: from frame 12 of its turning motion (well under a second in), starts its attack motion |
| `Zombie_TurnAttackFace` | Action 2, step 9, piece 3: turns to the heading it noted (timer2), 0x800 a frame (an eighth of a turn, with 0x10000 a full turn), while its attack motion plays |
| `Zombie_TurnSwipeTurn` | Action 2, step 12, piece 1: when its motion ends, turns it half round and starts the motion that ends the turn (motion 0x72) |
| `Zombie_TurnSwipeStrike` | Action 2, step 12, piece 2: from frame 12 of its turning motion (well under a second in), starts its swipe motion |
| `Zombie_TurnSwipeFace` | Action 2, step 12, piece 3: turns to the heading it noted (timer2), 0x800 a frame (an eighth of a turn), while its swipe motion plays at 1.5 times its speed |
| `Zombie_PlayHitMotion` | Action 3 (hit reaction), step 5: plays its hit motion, then picks what to do next |
| `Zombie_GetUpNoBlend` | Action 4 (down), step 3: gets up in its get-up motion, starting it at once rather than easing from the last motion (Zombie_SetMotion, not ... |
| `Zombie_RespawnAtRoomPoint` | Action 4, steps 10 and 11, piece 3: stays hidden until its set's reaction timer is off (0xFF); then, if the room has a respawn point for it ... |
| `Zombie_GetUpBlend` | Action 4, step 12: gets up in its get-up motion, easing into it from its last motion (Zombie_SetMotionBlend), and goes back to idling (action 1 step 0, ... |
| `Zombie_WaitHiddenThenLieStill` | Action 5, step 26: hidden until its enemy set may start; then it lies in its lying motion, from a random frame (0 to 69), for that set's delay, tells the other ... |
| `Zombie_LeaveByDoor` | Action 7 (door), step 0, piece 3: after a wait, goes through the door into the next room |
| `Zombie_OpenDoorAfterWait` | Action 7, step 0, piece 5: after a wait, starts its fast walk (motion 8), sets the door going (Switch_SetUpFromZone) and goes back to piece 3 with a wait of ... |
| `Zombie_ProbeZoneAhead` | Action 7, step 1, piece 2: looks 60 game units ahead for a door zone (zone check of kind 1, 50-unit radius) |
| `Zombie_ClearDoorwayStart` | Action 7, step 3, piece 0: starts its idle motion and clears its fast-walk mark |
| `Zombie_ProbeBlockedZoneAhead` | Action 7, step 3, piece 1: looks 60 game units ahead for a door (zone check of kind 4, 50-unit radius) |
| `Zombie_WaitForDoorSwitch` | Action 7, steps 4 and 6, piece 7: waits on the door its enemy set names (its states are listed at the top of zombie_enemy45_f2.c) |
| `Zombie_ChooseIdleStep` | Kind 5 zombies: picks how to idle: walk its route (step 1) when its word at 0xD60 is not 0 (it is in its zone), else patrol (step 10), and tells the other ... |
| `Zombie_ChooseGoToTargetStep` | Picks the step of action 1 for going to its target: uphill step 7 (Zombie_ChaseSlopePlus), downhill step 8 (Zombie_ChaseSlopeMinus), else the plain chase (step ... |
| `Zombie_PickFlinchMotion` | Action 3, step 0: picks one of the flinch motions at random, from one list for a hit on side 0 (hitWhere) and another for any other side |
| `Zombie_PickStagger` | Picks one of the motions for a hit that knocks it down, at random from one of two lists by where the hit landed: action 3 step 4 (Zombie_StandUp), with ... |

### [zombie_walk_route_to_next_door_f1.c](zombie_walk_route_to_next_door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zombie_WalkRouteToNextDoor` | Walks to the next door of its route: finds the door's pose (none, back to walking), then every 60 frames heads straight for it when nothing blocks the way or ... |

Made by `tools/signs.py`.
