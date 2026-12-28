# Leechman

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **leechman**

**This folder:** The Leech Man (enemy type 27): choosing what to do next, and where it stands against its victim.

## How it works

- **In the game:** the Leech Man walks the room, reaches out to grab, beats on what blocks it, goes through a special door, and hides (File 1 only).
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. `leechman_choose_action_f1.c` picks what it does next; the room's points where it comes out are in `leechman_leave_room_f1.c`.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_offsets_f1.c](action_offsets_f1.c)

**File 1 only.**

### [leechman_f1.c](leechman_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_WalkAlongRouteStep` | Action 1, step 3: the Leech Man walks about the room |
| `Leechman_Update` | Runs one Leech Man for one frame |
| `Leechman_IsFacingDoor` | Is the Leech Man walking into the special door? What the player sees: in the scenario "The Hive", room 0x20 (32), a Leech Man that walks up to one particular ... |
| `Leechman_ShouldLeaveRoom` | Should the Leech Man leave its room now? What the player sees: a Leech Man with nothing to do here walks off and turns up in another room |
| `Leechman_EmergeAtSpawnPoint` | Action 5, step 3: the Leech Man comes out in a room |
| `Leechman_Init` | Action 0: sets a new Leech Man up |
| `Leechman_RunAction1` | Action 1, moving about: decides whether the Leech Man should give up and leave the room, then runs the step |
| `Leechman_IdleStep` | Action 1, step 0: the Leech Man stands idle |

### [leechman_change_room_f1.c](leechman_change_room_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0069C4C0` | Counts down a leechman's two timers |

### [leechman_choose_action_f1.c](leechman_choose_action_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_PlayMotion` | Starts a motion (an animation) for the Leech Man |
| `Leechman_ChooseIdleStep` | Chooses the Leech Man's next idle step |
| `Leechman_ChooseAction` | Chooses what the Leech Man does about its target |
| `Leechman_StartAction` | Starts an action at a step, from its first piece |
| `Leechman_IsRoomClosed` | May the Leech Man not come out in this room? When the game runs it: when the Leech Man looks for a room to go to |
| `Leechman_CanAttackNearTarget` | Can the Leech Man attack its target from where it stands? In: t, the Leech Man |

### [leechman_door_waits_and_damage_f1.c](leechman_door_waits_and_damage_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_UseSpecialDoorStep` | Action 1, step 13: the Leech Man goes to the special door and uses it |
| `Leechman_StrikeDoor` | Action 1, step 14: the Leech Man beats on what stands between it and its target |
| `Leechman_TakeHit` | The Leech Man has been hit: works out the damage and what it does about it |

### [leechman_down_steps_f1.c](leechman_down_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_PlayTurnedMotionStep` | Down, step 5: after lying turned one way, the Leech Man plays its turned-over animation (0x21) to its end and goes back to the first "down" step |
| `Leechman_PlayTurnedOtherWayMotionStep` | Down, step 7: the same as Leechman_PlayTurnedMotionStep above, for the other direction (animation 0x22) |
| `Leechman_GetUpStep` | Down, step 1: the Leech Man gets back up |
| `Leechman_GetUpAfterLieStillStep` | Down, step 3: the Leech Man gets back up after lying still |
| `Leechman_HoldTurnedStep` | Down, step 4: the Leech Man turns a quarter turn where it lies and holds still for a while |
| `Leechman_HoldTurnedOtherWayStep` | Down, step 6: the same as Leechman_HoldTurnedStep above, turning the other way (animation 0x22), and going on to step 7 |
| `Leechman_WaitToEmergeStep` | Hidden, step 2: the Leech Man waits out of sight until it is let out |

### [leechman_find_target_f1.c](leechman_find_target_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_GlideStep` | Action 1, step 15: the Leech Man glides to the place another player's machine sent for it |
| `Leechman_HideForAWhileStep` | Action 5, step 4: the Leech Man stays out of sight for a minute |
| `Leechman_FindTargetOrItem` | Does the Leech Man have anything to go for? In: t, the Leech Man |
| `Leechman_ChooseItemOrPlayer` | The Leech Man looks for an item to go for, and failing that for the player it remembers |
| `Leechman_GetRememberedPlayer` | Is the last player who started bleeding in another room the Leech Man can follow them to? When the game runs it: when the Leech Man decides whether to leave ... |
| `Room_RemoveLeechmanItem` | Removes one item of the kind the Leech Man goes for (item type 0x3200; which item that is in the game is not known yet) from a room |

### [leechman_grabs_f1.c](leechman_grabs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_Grab` | The Leech Man's grab, shared by its two grab steps |
| `Leechman_GrabMotion15` | Action 2, step 2: the first of the Leech Man's two grabs, with motions 15 to 18, standing 90 units behind the victim (D_006D6FE8) |
| `Leechman_GrabMotion19` | Action 2, step 3: the second grab, with motions 19 to 22, from the same place: 90 game units behind the victim (D_006D6FF8 holds the same offset as D_006D6FE8) |
| `Leechman_ReactToHit` | The Leech Man is knocked down by a hit |

### [leechman_leave_room_f1.c](leechman_leave_room_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_TurnWhileIdleStep` | Action 1, step 2: the Leech Man turns on the spot while idle |
| `Leechman_LeaveRoomStep` | Action 1, step 12: the Leech Man leaves its room |
| `Leechman_GrabAttackStep` | Action 2, step 1: the Leech Man reaches out to grab its target |
| `Leechman_SetStepTimers` | Sets the timers of the step the Leech Man is starting |
| `Leechman_FindNearestRoomPoint` | Finds the room's Leech Man point nearest to the Leech Man |
| `Leechman_PickSpawnPoint` | Picks the point of a room where a Leech Man comes out |

### [leechman_steps_f1.c](leechman_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_ListenStep` | Action 1, step 1: the Leech Man listens |
| `Leechman_WaitStep` | Action 1, step 4: the Leech Man waits |
| `Leechman_ChaseTarget` | Action 1, step 5: the Leech Man chases its target |
| `Leechman_TurnInPlaceStep` | Action 1, step 6: the Leech Man turns on the spot |
| `Leechman_LungeStep` | Action 1, step 7: the Leech Man plays one motion (number 9), then chooses what to do |
| `Leechman_ChaseItem` | Action 1, step 8: the Leech Man goes for an item on the floor |
| `Leechman_ReachItem` | Action 1, step 9: the Leech Man stands over the item |
| `Leechman_TakeItemStep` | Action 1, step 10: the Leech Man takes the item |
| `Leechman_WalkToPoint` | Action 1, step 11: the Leech Man walks to the point where it leaves the room |
| `Leechman_Attack` | Action 2, attacking: runs the step it is in (act[1]) from its list of attack steps (jtbl_006D6F80 in step_tables_f1.c: the swipe, the reach and the two grabs) |
| `Leechman_SwipeTarget` | Action 2, step 0: the Leech Man swipes at its target |
| `Leechman_Hurt` | Action 3, hurt: runs the step it is in (act[1]) from its list of hurt steps (jtbl_23A890: the flinch and the knock-down) |
| `Leechman_Flinch` | Action 3, step 0: the Leech Man flinches |
| `Leechman_Down` | Action 4, down: runs the step it is in (act[1]) from its list of down steps (jtbl_006D6F90, step_tables_f1.c) |
| `Leechman_LieDownStep` | Action 4, step 0: the Leech Man lies on the ground |
| `Leechman_LieStillStep` | Action 4, step 2: the Leech Man lies still |
| `Leechman_Hidden` | Action 5, hidden: the Leech Man is out of sight |
| `Leechman_StayHidden` | Action 5, step 0: the Leech Man stays hidden |
| `Leechman_EnterAtPlace` | Action 5, step 1: the Leech Man comes into the room at one of its points |
| `Leechman_NoticeTarget` | The Leech Man reacts to a target it has just noticed |
| `Leechman_RollTurnSide` | Picks at random which way the Leech Man turns in its "turn while idle" step (action 1, step 2): 0 or 1, kept in act[3] |
| `Leechman_SetStartMotion` | Starts the motion that goes with the Leech Man's current action and step |
| `Leechman_GetSpawnPoint` | Gives one of the points a room has for a Leech Man to come out at |
| `Leechman_TrackFlaggedPlayers` | Keeps track of which players are bleeding (status 2), the state the Leech Man goes after |
| `Leechman_UpdatePulses` | Runs two repeating countdowns for the Leech Man and gives each as a fraction from 1 down to 0 |

### [room_points_f1.c](room_points_f1.c)

**File 1 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

Made by `tools/signs.py`.
