# Partner ai

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **partner ai**

**This folder:** The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking.

## How it works

- **In the game:** offline, the partners the computer plays beside you: choosing what to do, walking, fighting, picking up items, changing weapon and reloading, and talking.
- **How:** a partner chooses a goal (`choosing_a_goal.c`), then runs a fight plan made of tasks (`fighting_plans.c`, `fighting_steps.c`); it picks up items and reloads on its own (`picking_up_items.c`). This code is built into SINGLE.BIN, the offline program.
- **Not worked out yet:** File 2's partner has its own modes and goal 16 (`choosing_a_goal_f2.c`); not every goal number is named.

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aiming_and_keeping_distance.c](aiming_and_keeping_distance.c)

| Function | What it does |
|---|---|
| `Partner_RunMoveStep` | Runs one of the fight's moving rows for one frame: row k of the list jtbl_00839CA0 (the rows are listed at the top of this file: 1 raise the weapon, 2 fire, 3 ... |
| `Partner_StepWalk` | One frame of the partner's walk along its way to a place (advance_single_actor_navigation) |
| `AngleRad` | Turns a game angle (0x10000 is a full turn) into radians (the unit the maths code works in, where a full turn is two pi, about 6.28), for ... |
| `send_partner_near_enemy` | Sets the partner walking to a spot near the enemy it is watching, for the fight actions that walk (fighting_steps.c) |
| `Partner_RunMoveReason` | Moving step 3, the fight's moving step: runs one moving row every frame, from the list for the moving reason the fight chose (reasons 1, 4, 5 and 6, fighting: ... |
| `control_primitive0_stub` | Moving row 0: does nothing and never finishes (answers 0) |
| `Partner_HoldButton400UntilAction` | Moving row 1, raise the weapon: holds the aim control (CTRL_AIM, 0x400: the "Button400" of the name) until the partner stands aiming (its motion kind 0x80, the ... |
| `Partner_WaitForAction0` | Moving row 3, stand: holds no controls and waits until the partner's motion kind is 0 (standing still); then answers 1 |
| `Partner_StepWalkWaitFinish` | Moving row 4, aim and fire: row 1 (raise the weapon), row 2 (fire) once for each shot still to fire (the countdown the fight set), then row 3 (stand) |
| `approach_target_until_near` | Moving row 5, walk up: runs the partner toward the watched enemy (stepping backward when the enemy is behind it) until the enemy is in the weapon's reach, ... |
| `Partner_StepWalkFirstThenWait` | Moving row 6, walk up and fire: row 5 (walk up to the enemy until it is in reach; its answer 2, no enemy or too close, ends the whole moving step), then as row ... |
| `Partner_StepAimAndUse` | Moving row 7, aim and wait for reach: row 1 (raise the weapon), then holds the aim control and presses the use-item control (CTRL_USE_ITEM, 0x800) until the ... |
| `reason3_behavior_stub` | Rows 0 and 5 to 9 of the moving-reason-3 table: do nothing and never finish (answer 0) |
| `move_single_actor_away_from_target` | Moving-reason-3 row 1, run away: the partner turns its back on the watched enemy and runs until it is more than 1000 game units away; then answers 1 |
| `Partner_StepDone2` | Moving-reason-3 row 2: nothing to do; answers 1 (finished) at once |
| `Partner_StepDone3` | Moving-reason-3 row 3: nothing to do; answers 1 (finished) at once |
| `Partner_StepDone4` | Moving-reason-3 row 4: nothing to do; answers 1 (finished) at once |
| `single_reason_two_behavior_pending_stub` | Rows 0 and 3 to 9 of the moving-reason-2 table: do nothing and never finish (answer 0) |
| `reason2_behavior1_arrival_thunk` | Row 1 of the moving-reason-2 list (walking to a place): waits until the partner reaches the next place on its way (wait_within_waypoint_radius) |
| `wait_within_waypoint_radius` | Waits until the partner is within 50 game units of the next place on its way (nextPos); then answers 1 |
| `dispatch_reason2_behavior` | Runs row k of the moving-reason-2 list (reason 2: walking to a place; jtbl_00839CC0, listed at the top of this file: row 1 waits until the partner reaches the ... |
| `dispatch_reason3_behavior` | Runs row k of the moving-reason-3 list (reason 3: running away; jtbl_00839CF0, listed at the top of this file: row 1 runs from the enemy, rows 2 to 4 finish at ... |
| `single_actor_special_reason_or_slot_flag` | Answers whether a computer-run character keeps its gun level when it aims (the aiming code then sets its tilt to 0): 1 for anything that is not a player ... |

### [choosing_a_goal.c](choosing_a_goal.c)

| Function | What it does |
|---|---|
| `HelpChanceRow` | Which row of the help-chance table (D_007F1EB0, percent chances to go and help) to use: row 1 when the player is dying (how 1), row 0 when the player is in ... |
| `Partner_ChooseGoal` | The partner picks its next goal (the goal list is at the file top) |
| `test_single_actor_goal_interruption_mask` | Asks whether the partner's current goal should stop because something it cares about happened |
| `Partner_RunGoal` | The partner's thinking for this frame: chooses a goal when the old one has ended, then runs that goal's thinking step |
| `dispatch_single_actor_off_room_action` | The partner's moves for this frame while it is in a room off screen (the off-screen mark unk105B is on): first sets the motion kind other players would see for ... |
| `dispatch_actor_action_unless_paused` | The partner's moves for this frame in the room on screen: runs its moving step from the moving-step table, except while the game is loading (gOptions.unk10[2], ... |
| `Partner_StepFrame` | One frame of a computer partner's brain |
| `func_00822520` | A partner's look round, every frame before it thinks (Partner_StepFrame / update_partner_frame) |
| `Partner_ResetBrain` | Starts a computer partner's brain afresh: no goal, no moving step, mode 0, the idle remark in 60 frames (2 seconds), no queued ad-lib, no item kept for later |
| `Partner_SetProfile` | Gives the partner mode `mode` (0 to 19, D_00838860): the mode's wishes become its own, and the "now" and danger parts are cleared |
| `Partner_SetGoal` | Gives the partner goal v (the list is at the file top) and starts its thinking step from the beginning |
| `Partner_SetAction` | Gives the partner moving step v (the moving-step table's list, D_00839460 above) and starts it from the beginning; the old one is kept in prevAiStep |
| `Partner_ClearSubSteps` | Starts the partner's moving step from the beginning: the four numbers that say how far into the step it is (moveSubStep) go to 0, and so does wayBusy (1 while ... |
| `Partner_IsBusy` | Whether the partner is busy: 1 in any move but the free ones listed (motion kinds 0 no special move, 1 walking, 3 running, 5 turning round, 0x21 to 0x24 and ... |
| `Partner_SendRoomMessage` | Queues a room message about this partner with the number v in it (Room_QueueActorMessage), so the room's other code hears of it |
| `single_actor_goal_support_no_op` | Does nothing |
| `Partner_OtherIsBusy` | Whether the player is too busy to be handed an item: 1 in the moves listed (motion kinds: 0xA busy at a door, 0xB walking to a spot, 0xD, 0x10, 0x1A, 0x25 to ... |
| `Partner_GoalReset` | Goal 6's thinking step: ends the goal at once, so the partner chooses again next frame |
| `single_actor_goal_zero_returns_zero` | Goal 0's thinking step: does nothing and answers 0 ("stop for this frame") |
| `Partner_IsNotIdle` | Whether the partner is doing something: 1 in any move but motion kinds 0 to 5 (0 no special move, 1 walking, 3 running, 5 turning round, and 2 and 4; File 2 ... |

### [choosing_a_goal_f2.c](choosing_a_goal_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_Restart` | Starts a computer partner's brain afresh: no goal, no moving step, no queued ad-lib, the idle remark in 60 frames (2 seconds), its level with the lead player ... |
| `func_007E97D0` | Gives partner o the scenario's mode set n: the mode number comes from the mode-set table (D_007F23C0) by n, o's character and the lead player's character; mode ... |
| `Partner_SetModesForRoom` | When a room starts, gives players 0 to 2 the mode set for this room in this scenario (byte 2 of the room table D_008391A0's row for the room and its layout, ... |
| `update_partner_frame` | One frame of a computer partner's brain, File 2's copy of Partner_StepFrame |
| `run_partner_step_0b` | Goal 16's thinking step: starts moving step 11 (func_007DB970, an item action File 2 added: action 1, step 0xB8, motion kind 0x3F) and waits for it to end; ... |

### [danger_f1.c](danger_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Players_UpdateDanger` | Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus level, and sets its danger mark (inDanger, 1 ... |

### [danger_f2.c](danger_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Players_UpdateDanger` | Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus level, and sets its two danger marks (1 yes, ... |

### [fighting_plans.c](fighting_plans.c)

| Function | What it does |
|---|---|
| `select_single_reference_state_five_task` | A fight plan's task chooser: while the player is held by an enemy (the player's action 5, the grabs), picks task 100, help (moving reason 5), by a 30% chance, ... |
| `Partner_IsReadyToAct` | Whether a fight task may stop yet; the task then asks Partner_ShouldEndFightStep whether it should |
| `Partner_ShouldEndFightStep` | Whether a fight task should stop: 1 when any event the task asks about has happened, or when the partner watches no enemy; else 0 |
| `select_flag_policy_task` | A fight plan's task chooser, only while the watched enemy is knocked down (its set's mark 2): by the plan's percent chances (the plan-chance table D_00839500), ... |
| `select_vertical_fallback_task` | A fight plan's last task chooser (class 6 plans): when the partner stands more than 50 game units above the enemy, task 200 (reason 2, move about) |
| `Partner_RunFightThink` | Goal 5's thinking step: the fight |
| `run_policy_cat0_bucket0` | A fight plan for enemy class 0 when the partner is strong (risk class 0; the plan table D_00839BA0 picks it) |
| `run_policy_cat0_bucket1` | A fight plan for enemy class 0 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it) |
| `run_policy_cat0_bucket2` | A fight plan for enemy class 0 when the partner is weak (risk class 2; the plan table D_00839BA0 picks it) |
| `run_policy_cat1_bucket0` | A fight plan for enemy classes 1, 2 and 4 when the partner is strong (risk class 0; the plan table D_00839BA0 picks it) |
| `run_policy_cat1_bucket1` | A fight plan for enemy class 1 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it) |
| `run_policy_cat1_random` | A fight plan for enemy classes 1, 2 and 4 when the partner is weak (risk class 2; the plan table D_00839BA0 picks it) |
| `run_policy_fallback_bucket3` | The fallback fight plan, column 3 of every enemy class (risk score 200 or more, or below 0) |
| `run_policy_cat2_bucket1` | A fight plan for enemy classes 2 and 4 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it) |
| `run_policy_cat3_bucket0` | The fight plan for enemy class 3, at every risk class but the fallback (the plan table D_00839BA0 uses it three times) |
| `run_policy_cat5_bucket0` | A fight plan for enemy class 5 when the partner is strong (risk class 0; the plan table D_00839BA0 picks it) |
| `run_policy_cat5_bucket1` | A fight plan for enemy class 5 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it) |
| `run_policy_cat5_bucket2` | A fight plan for enemy class 5 when the partner is weak (risk class 2; the plan table D_00839BA0 picks it) |
| `run_policy_cat6_bucket0` | A fight plan for enemy class 6 when the partner is strong (risk class 0; the plan table D_00839BA0 picks it) |
| `run_policy_cat6_bucket1` | A fight plan for enemy class 6 when the partner is middling (risk class 1; the plan table D_00839BA0 picks it) |
| `run_policy_cat6_bucket2` | A fight plan for enemy class 6 when the partner is weak (risk class 2; the plan table D_00839BA0 picks it) |
| `snapshot_single_actor_policy_item_status` | Before a fight plan starts: clears the fight's marks (aiFlags, and the four bytes from unk104C kept for the fight), puts on mark 1 ("had an item") when the ... |
| `mark_policy_target_changed` | Every frame of a fight plan: puts on the "target changed" mark (the 2 in aiFlags) when the most dangerous enemy is no longer the one the partner watches, or ... |
| `Partner_ScoreRisk` | The partner's risk score for choosing a fight plan (a count of points with no unit; higher is safer): health level 50, 30, 0 or -30 points (levels 0 to 3), ... |
| `Partner_RiskClass` | The partner's risk class from its score n, by its character's three limits (the limit tables D_00839B20, D_00839B24 and D_00839B28; for character 0: 200, 61, ... |
| `goal5_target_policy_adapter` | Goal 5 (fight) in the goal table: runs Partner_RunFightThink |
| `policy_cat2_bucket0_thunk` | Fight plan for enemy class 2, strong: the same as run_policy_cat1_bucket0 |
| `policy_cat2_bucket2_thunk` | Fight plan for enemy class 2, weak: the same as run_policy_cat1_random |
| `policy_cat3_bucket1_thunk` | Fight plan for enemy class 3, middle: the same as run_policy_cat3_bucket0 |
| `policy_cat3_bucket2_thunk` | Fight plan for enemy class 3, weak: the same as run_policy_cat3_bucket0 |
| `policy_cat4_bucket0_thunk` | Fight plan for enemy class 4, strong: the same as run_policy_cat1_bucket0 |
| `policy_cat4_bucket1_thunk` | Fight plan for enemy class 4, middle: the same as run_policy_cat2_bucket1 |
| `policy_cat4_bucket2_thunk` | Fight plan for enemy class 4, weak: the same as run_policy_cat1_random |

### [fighting_plans_f2.c](fighting_plans_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `mark_partner_watching_other` | Every frame of a fight plan: puts on the "target changed" mark (the 2 in aiFlags, the partner's yes-or-no marks) when the most dangerous enemy (dangerEnemy) is ... |
| `func_007E3A20` | Whether the partner leaves the fight to go to a place (fight step 4 in Partner_RunFightThink) |
| `ZoneAtHeight` | Whether height y fits zone z: 1 when y is at the zone's top height, up to 200 game units below it, or above it but not past the zone's bottom height; else 0 |
| `find_nearest_kind7_zone` | The nearest place a File 2 partner may go and stand at: a zone (an area of the room the game marks out) of kind 7 whose number at 0x4C is 4, switched on, with ... |

### [fighting_steps.c](fighting_steps.c)

| Function | What it does |
|---|---|
| `run_nested_cond13_0feee004` | Fight task 100, the one every plan runs while the player is held by an enemy |
| `run_nested_cond22_0efbd004` | Fight task 60: aim and wait for the enemy to come into reach, then fire |
| `run_nested_alt_task2_random` | Fight tasks 150, 160, 200 and 210 of the class 0 plans: move about |
| `run_nested_alt_task1_random` | Fight tasks 200 and 210 of every plan but class 0's: move about |
| `single_policy_optional_gate_always_false` | Always answers 0, so the tasks' "and not this" test before stopping never holds them back |
| `dispatch_single_policy_condition_by_id` | Runs fight action k (row k of the fight-action table jtbl_00839C10 at the bottom; the actions are listed at the file top) for one frame |
| `dispatch_alt_task_with_status` | Runs move-about row k (the move-about table jtbl_00839C70: rows 1 to 3 walk on to the spot already chosen; the others finish at once) for one frame |
| `start_single_actor_action_three_behavior` | Starts the fight's moving step (moving step 3, Partner_RunMoveReason) on its row v (file top) |
| `run_nested_cond1_0ef01004` | Fight task 50 of the class 0 plans: fire once |
| `run_nested_cond2_0ef3d004` | Fight task 160 of the class 1, 2 and 3 plans: fire a few times |
| `run_nested_cond6_0efbd004` | Fight task 50 of plan run_policy_cat1_bucket0: keep firing |
| `run_nested_cond6_0ef3d004` | Fight task 150 of the class 1, 2 and 3 plans |
| `run_nested_cond6_0efff004` | Fight task 50 or 51 of plans run_policy_cat1_bucket1, _cat1_random and _cat2_bucket1 |
| `run_nested_cond10_0ef31004` | Fight task 52 of plan run_policy_cat1_random: back off to the middle distance |
| `run_nested_cond10_0ef31004_alt` | Fight task 51 of plan run_policy_cat5_bucket2 |
| `run_nested_cond21_0ef0d004` | Fight task 52 of plan run_policy_cat5_bucket2: walk up to the enemy until it is in the weapon's reach (fight action 21) |
| `run_nested_cond10_0ef31004_alt2` | Fight task 53 of plan run_policy_cat5_bucket2 |
| `run_nested_desc_cond3_1` | Fight tasks 50, 150 and 160 of plan run_policy_cat5_bucket2: fire |
| `run_nested_random_cond12_16` | Fight task 50 of plan run_policy_cat3_bucket0 |
| `run_nested_target_relation_conds` | Fight tasks 50, 150 and 160 of plans run_policy_cat5_bucket0 and _bucket1: fire, or keep a distance |
| `run_nested_desc_random_tasks` | Fight tasks 50, 150 and 160 of plans run_policy_cat6_bucket0 and _bucket2 |
| `run_nested_desc_random_tasks_alt` | Fight tasks 50, 150 and 160 of plan run_policy_cat6_bucket1 |
| `single_task_step_immediate_complete` | Fight actions 0, 4, 5 and 7: nothing to do; answers 1 (finished) at once |
| `task_step_action4_1_or_5_units` | Fight action 1: aim and fire once, five times with a rapid-fire weapon (weapon flag 8: Partner_StepFireWeapon holds the button down for it) |
| `task_step_action4_random_units` | Fight action 2: aim and fire 1 to 3 times (five times as many with a rapid-fire weapon), through moving row 4 (aim, fire, stand) |
| `task_step_action4_3_or_15_units` | Fight action 3: aim and fire 3 times (15 with a rapid-fire weapon), through moving row 4 (aim, fire, stand) |
| `task_step_action4_target_units` | Fight action 6: keep firing at the watched enemy (moving row 4 with 256 shots; 20 at a Thanatos, enemy kind 0x2B, whose definition number, def, is 0), so in ... |
| `single_task_step_route_request_kind_two` | Fight action 8: walk to a spot at the enemy's far danger distance, on the partner's side (the spot finder send_partner_near_enemy picks it) |
| `eft01_set` | Walks the partner to the spot the spot finder (send_partner_near_enemy) picks for `kind`: kinds 0 to 2 at the enemy's near, middle or far danger distance on ... |
| `single_task_step_route_kind_zero_thunk` | Fight action 9: walk to the enemy's near danger distance (eft01_set kind 0) |
| `single_task_step_route_kind_one_thunk` | Fight action 10: walk to the enemy's middle danger distance (eft01_set kind 1) |
| `Partner_FightStepKind2` | Fight action 11: walk to the enemy's far danger distance (eft01_set kind 2; action 8 does the same) |
| `single_task_step_request_823040_and_wait` | Fight action 12: walk to a doorway into another room (Partner_StartWalkToLink) |
| `task_step_reference_target_action6` | Fight action 13: turn on the enemy nearest the player, walk up to it, aim and fire once (five times with a rapid-fire weapon), through moving row 6 |
| `task_step_action4_1_or_5_units_alt` | Fight action 14: aim and fire once, five times with a rapid-fire weapon, through moving row 4 (aim, fire, stand); the partner does the same as in action 1 |
| `task_step_active_target_action6` | Fight action 15: walk up to the enemy already watched, aim and fire once (five times with a rapid-fire weapon), through moving row 6; it finishes at once when ... |
| `task_step_route_request_kind3` | Fight action 16: walk to the player (the spot finder send_partner_near_enemy, kind 3) |
| `task_step_route_kind5_thunk_a` | Fight action 17: walk to the enemy's middle danger distance, on the far side of the enemy (eft01_set kind 5) |
| `task_step_route_kind5_thunk_b` | Fight action 18: the same as action 17 (eft01_set kind 5) |
| `single_task_step_route_kind_six_thunk` | Fight action 19: walk to the enemy's far danger distance, on the far side of the enemy (eft01_set kind 6) |
| `task_step_active_random_action6` | Fight action 20: walk up to the watched enemy, aim and fire 1 to 3 times (five times as many with a rapid-fire weapon), through moving row 6 (walk up, aim, ... |
| `task_step_active_target_action5` | Fight action 21: walk up to the watched enemy until it is in the weapon's reach (moving row 5, walk up until in reach) |
| `task_step_action7_random_repeat` | Fight action 22: aim and press the use button until the enemy is in reach, waiting 3 seconds at most (the aiming wait at unk1046, which the moving step counts ... |
| `single_alternate_task_immediate_complete` | Move-about rows 0 and 4 to 9: nothing to do; answers 1 (finished) at once |
| `alt_task_resume_waypoint_a` | Move-about row 1: walk on toward the spot already set (moving step 2) until Partner_StepWalk says the walk has ended; then answers 1 |
| `alt_task_resume_waypoint_b` | Move-about row 2: the same code as row 1 (alt_task_resume_waypoint_a) |
| `alt_task_resume_waypoint_c` | Move-about row 3: the same code as row 1 (alt_task_resume_waypoint_a) |

### [finding_the_way.c](finding_the_way.c)

| Function | What it does |
|---|---|
| `collect_sorted_room_links` | Lists the doors (links) out of a room that the partner can use and walk to, nearest first |
| `Partner_ListReachableLinks8` | The same as collect_sorted_room_links, but each door's number is kept in one byte (0 to 255) where that one keeps two; the game has both copies |
| `select_actor_room_route` | The partner's next two places on its way to its goal place (goalPlace in goalRoom) |
| `select_single_cross_room_route` | Plans the partner's way from place `from` of room id to place `to` of another room |
| `Partner_SearchLinkChain` | Follows doors from room to room: from the far end of door `from`, looks for a door out of that room whose other end is door `to`; else goes on through each ... |
| `dispatch_single_room_route_policy` | The way from place `from` to place `to` inside room id |
| `find_single_cross_room_link_by_triplet` | The door at a place of a room in a layout: the three numbers room, variant (layout) and place pick it ("triplet" in the name) |
| `find_admitted_single_cross_room_link` | The same as find_single_cross_room_link_by_triplet, but only a door whose switch lets the partner through |
| `admit_single_cross_room_link_condition` | Whether a door's switch lets the partner through (admit_single_room_condition_record with the door's switch) |
| `follow_first_ranked_room_route_recursive` | The rest of search 0's walk: from place `at` it follows each place's best way (rank 0 of the room's ranked ways) until it reaches `to`, without going back over ... |
| `Route_PickCheapestHop` | Search 2: the shortest way from place `from` to `to` in room id, trying every way from each place (search_neighbor_room_costs) |
| `search_neighbor_room_costs` | The rest of search 2: from place `at` it tries all four ways out, and on from each, without going back over a place |
| `select_room_route_from_four_rankeds` | Search 0: the way from place `from` to `to` in room id by the room's table of ranked ways (up to four per place and goal), skipping places the partner has ... |
| `follow_ranked_room_route` | The rest of search 1's walk: from place `at` it follows each place's best way (rank 0 of the room's ranked ways) until it reaches `to`, without going back over ... |
| `select_room_route_from_first_ranked` | Search 1: the way from place `from` to `to` in room id by the room's table of ranked ways, trying only the best first step and then each place's best way on ... |
| `BitOf` | Whether yes-or-no mark number b of the word w is on (not 0: on) |
| `resolve_actor_applicable_room_condition` | Whether switch n of room id concerns this partner |
| `admit_single_room_condition_record` | Whether switch n of room id lets the partner through |
| `admit_single_room_node_edge` | Whether the partner may take the way from place `from` to `to` in room id (`to` -1: whether it may leave `from` at all) |
| `get_single_actor_cross_room_visit_mask` | Player n's list of doors it has tried: a list with one entry per door (1 tried, 0 not), kept for each player one after another in the partners' shared work ... |
| `clear_link_visits_and_occupancy` | Forgets the way player n has walked: clears its list of tried doors and its "seen" mark (one yes-or-no mark per player) on every place of every room (128 ... |
| `Links_ReachableBy` | Whether door i leads on to a second door through other rooms (1 yes, 0 no), from the door-to-door table in the partners' shared work area (gPartnerBufs.unk8, ... |

### [following_and_waiting.c](following_and_waiting.c)

| Function | What it does |
|---|---|
| `roll_random_counter_times_30` | A random wait for the wander goals: 1 to hi seconds (whole seconds, never under lo), answered in frames (30 a second) |
| `Partner_StepFollowFirstPlayer` | Goal 10's thinking step in File 1 (help the player): the partner goes to the player's side and stays there |
| `run_flag8_reference_nav_goal` | Goal 13's thinking step: the partner itself is dying (status bit 8) |
| `func_00823FF0` | Goal 2's thinking step: walk to a place in its room and wait there a moment |
| `run_reference_offset_follow_goal` | Goal 3's thinking step: stay beside the player |
| `run_room_wander_follow_goal` | Goal 4's thinking step: go where the player is |
| `maintain_reference_interaction` | Moving step 7: the partner, beside the player in trouble, turns to face the player and acts |
| `run_single_actor_timed_local_wander_goal` | Goal 1's thinking step: wander about the room |
| `turn_actor_toward_reference_actor` | Moving step 1: the partner turns to face the player |
| `Partner_StepWhileDown` | Goal 14's thinking step: the partner is down and a helper holds it up (motion kind 0x3B) |

### [following_and_waiting_f2.c](following_and_waiting_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `run_partner_go_to_place_step` | Fight action 23: the partner leaves the fight, walks to the nearest place it may stand at (find_nearest_kind7_zone) and stands there |
| `run_partner_beside_lead_step` | Goal 10's thinking step in File 2 (help the player): the partner goes to the player's side and stays there |

### [going_to_other_rooms.c](going_to_other_rooms.c)

| Function | What it does |
|---|---|
| `Partner_EnterOrLeaveRoom` | Brings a partner on screen or takes it off when the room the game shows changes |
| `advance_off_room_waypoint_timer` | Moving step 2 off screen (walking, while the partner is in a room the game does not show) |
| `Partner_SetActionForMoveStep2` | Sets the motion kind (the number other code reads to know what a character is doing, as other players' machines and the enemies see it) for a partner off ... |
| `RandBelow` | A random number from 0 to n - 1 (0 when n is 0) |
| `apply_room_transition_effects` | What a partner off screen went through in a room: run when it goes through a door from room into room here |
| `Partner_StartWalkToLink` | Starts the partner walking (moving step 2) to the nearest door it can reach from its nearest place (the first in the list of reachable doors, nearest first, ... |
| `WayValue` | Finds, in the rows starting at r, the first row for room a and layout b, and answers its value number col (the difficulty's column); 0 when there is none (the ... |
| `lookup_policy_value` | A room's danger value off screen: the room table's rows for scenario key (D_008391A0), then the row for room a and layout b, then value number col (the ... |
| `classify_single_node_reverse_edge_action` | What kind of way leads into another room from `place` of `room`: the kind of a way back into `place` from the places it leads to (4, 5, 8 or 9 doors; 11 for ... |
| `Partner_TakeWayToRoom` | Takes the door at the partner's nearest place into the other room: how 0 only asks, how 1 goes through |

### [helping_the_player.c](helping_the_player.c)

| Function | What it does |
|---|---|
| `Partner_TakeOfferedItem` | Goal 11's thinking step: take the item the player holds out (the player in motion kind 0x15, item wantItem) |
| `run_owned_item_reference_goal` | Goal 12's thinking step in File 1: bring the player an item (the one kept at unk108C[0]) and hold it out |
| `request_reference_facing_669340` | Moving step 8: the partner takes the item the player holds out (wantItem) |
| `Partner_PickHealingItem` | Which herb Cindy would use on the player: the Green+Red mix (item 0x131) in place 28 of her herb case (her extra item places) when the player is in danger, not ... |
| `request_reference_facing_669270` | Moving step 9: the partner holds an item (the one kept at unk108C[0]) out to the player |
| `run_single_reference_request_6694c0` | Moving step 10: the partner uses its item (wantItem) on the player |
| `run_char_reference_item_goal` | Goal 15's thinking step: Cindy takes the player a herb and uses it on them |

### [helping_the_player_f2.c](helping_the_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `choose_partner_item_for_lead` | Which of the n items in slots the partner brings the player, in this order (each pick the best-ranked for the player: a lower ... |
| `pick_partner_item_for_request` | What the partner does with a medicine it is given (picking_up_items.c): Recovery Medicine (0x136), Hemostat (0x137), Antidote (0x13A) or Antivirus (0x13C) |
| `run_partner_bring_item_step` | A computer-run partner brings the lead player an item |

### [partner_items_f2.c](partner_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_RankCapsuleShooter` | How useful is this capsule shooter right now? What the player sees: a partner holding a capsule shooter takes it out only when you need what it fires |
| `Partner_TakeItem` | A partner takes an item |
| `Partner_ChooseCapsuleMedicine` | What should the partner load an empty capsule shooter with? What the player sees: a partner with an empty capsule shooter loads it with the medicine you need ... |

### [partner_zone_tables_f1.c](partner_zone_tables_f1.c)

**File 1 only.**

### [partner_zone_tables_f2.c](partner_zone_tables_f2.c)

**File 2 only.**

### [picking_up_items.c](picking_up_items.c)

| Function | What it does |
|---|---|
| `classify_item_capacity_or_combine` | Whether the partner has room for a room item, and how it would take it |
| `plan_single_inventory_keep_or_replace` | With no room for an item it wants: which of its own items the partner gives up for it |
| `Partner_FindItemInZones` | Looks through the room's item spots for an item the partner wants |
| `Partner_TakeItem` | Puts an item into the partner's hands: a free item slot (Char_AddItem), or Yoko's extra slots |
| `classify_single_item_combine_or_consume` | Whether a room item helps the partner right now |
| `does_cure_help_partner` | File 2's medicine half of File 1's classify_single_item_combine_or_consume: answers 1 when a medicine (item flag 4, a medicine) cures what ails the partner ... |
| `find_weapon_taking_ammo` | File 2's ammunition half of File 1's classify_single_item_combine_or_consume |
| `Identity_U16` | Gives back the number it is given |
| `acquire_or_replace_single_inventory_item` | The partner takes an item: picks it up (at 0), or swaps it for its own item at |
| `apply_inventory_admission` | Carries out the way of taking an item that was chosen before |
| `select_item_partner_action` | Whether the partner should load the weapon in its hand now |
| `Partner_ServiceInventoryEvents` | The partner's item requests: whether to pick up, change weapon, reload or look over its items now |
| `Partner_GoalUseItemA` | Goal 7: pick up an item |
| `run_single_actor_goal_eight_action_five` | Goal 8: change to the weapon Partner_ChooseWeapon picked |
| `run_single_actor_goal_nine_action_six` | Goal 9: load the weapon in hand |
| `run_single_actor_request_669340` | Moving step 4 in the room on screen: pick up the item |
| `run_single_off_room_request_824120` | Moving step 4 while the partner is in a room off screen: it takes the item at once (apply_inventory_admission), and the step ends on the next frame |
| `select_nearby_unclaimed_room_record` | Finds an item lying where the partner waits, for a partner in a room off screen (it has no real position there, so it uses its waiting place, waitPlace) |
| `admit_single_inventory_item` | Whether the partner can take one room item, and how |
| `acquire_char6_extra_item` | Yoko takes an item into her extra slots (her backpack) |
| `func_007E74C0` | What the partner does with one of its own items (f2_unk10B6) when request 0x20 asks about it |

### [picking_up_items_f2.c](picking_up_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `pick_lowest_priority_item` | File 2's item-choosing rule 5 (row 4 of the rule table D_0083A1D0): of the n items, the best-ranked of the characters' own things (the Tourniquet, the Lucky ... |
| `pick_lowest_priority_room_item` | File 2's item-choosing rule 7 (row 6 of the rule table D_0083A1D0): of the n items, the best-ranked capsule shooter (items 15 to 18: blue, red, green, white; a ... |

### [places_and_zones.c](places_and_zones.c)

| Function | What it does |
|---|---|
| `find_clear_room_node_beyond_range` | A place to back off to: of the room's free places (in use, held by no one) at least the watched enemy's danger distance `which` (0 near, 1 middle, 2 far; the ... |
| `room_node_has_action_twelve` | Whether place `place` of room id has a way of kind 12 (a zone way: one that goes through a trigger area of the room) |
| `Dist_AtLeast` | Whether pos is at least r game units from to: 1 yes, 0 nearer |
| `Partner_FindChosenZone` | The room's zone for switch n: the first zone whose switch byte (byte 0x3F, the zone's switch number plus 1) is n + 1 |
| `find_region_for_actor_condition` | The same as Partner_FindChosenZone, looked for among the n zones in the list `zones` (the ones under the partner, the zone list D_0084E0A0) instead of the ... |
| `get_single_room_node_count` | How many places room id has |
| `choose_weighted_admitted_room_node` | A place of room `room` for the partner to walk to, picked at random by the places' weights: a place with more weight is picked more often |
| `copy_single_room_node_xyz` | Copies the point of place `place` of room id into out (x, y, z, in game units) |
| `sort_nearest_active_room_nodes` | The place of the room nearest to pos: it sorts the room's places by distance, nearest first, then answers one |
| `find_group_zero_node_with_segment_filter` | The place of group 0 nearest to pos with a clear way from pos (sort_nearest_active_room_nodes with mark 1); how 1 (climbing) also turns on mark 2 (nearest by ... |
| `find_nearest_group_zero_room_node` | The place of group 0 nearest to pos, clear way or not; how 1 (climbing) turns on mark 2 (nearest by height) |
| `test_nav_segment_collision` | Whether something stands in the way from `from` to `to`: a line from 10 game units above `from` to the point above `to` at `from`'s height plus 20 (the end's ... |
| `estimate_actor_travel_units` | How many frames the partner takes to move from `from` to `to` with motion kind `motion`: the distance over its speed (the speed table D_00839280, game units a ... |
| `collect_actor_current_or_forward_regions` | The zones the partner is at, into a (how many it answers): every frame, as the partner looks round (choosing_a_goal.c, D_0084E0A0) |
| `collect_matching_region_objects` | The room's zones at pos, into the list `out`, sorted by priority (the zone's priority byte, byte 0x32, the lowest first); answers how many |
| `select_position_node_query_mode` | The place of the partner's room nearest to pos, for the partner |
| `find_chained_action_twelve_neighbor` | Two steps on from place: the place its first way leads to, then the place that place's zone way (kind 12) leads to (the last such way when there are more) |
| `get_actor_destination_node` | The place the partner heads for: its goal place when it is in its goal room, else the place of the door it is walking to (the door's number kept in unk10AA) |
| `copy_actor_destination_xyz` | The point of the place the partner heads for (get_actor_destination_node), into out |

### [talking_f1.c](talking_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Partner_QueueAdLib` | Queues the partner's ad-lib for a situation (0 to 12; the file top lists them) |
| `Partner_RollObeyAdLib` | Rolls whether the partner does as the player's ad-lib asks: you see it obey or ignore your call |

### [talking_f2.c](talking_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_RollObeyAdLib` | Rolls whether the partner does as the player's ad-lib of this kind asks (kinds 0 to 2, or 3, OBEY_ONCE_PER_ROOM, to try once in each room): you see it obey or ... |
| `Partner_QueueAdLib` | Queues the ad-lib for a situation |
| `Partner_QueueAdLibEntry` | Queues the partner's ad-lib for a situation: the number is the table's row, and the "call this ad-lib" mark (SITUATION_CALL_FLAG, 0x80) on it gives ad-lib 9 in ... |

### [using_items.c](using_items.c)

| Function | What it does |
|---|---|
| `find_single_carried_item_id_by_type` | Which of the partner's items is of kind id (an item id such as ITEM_GREEN_HERB): answers that item's number in the room's item list, or 0 when it carries none |
| `combine_inventory_pair` | Combines two of the partner's items, a and b (Item_Combine), as a player does in the item menu: you see a herb mixed into another, or two stacks joined |
| `flatten_single_actor_carried_item_ids` | File 2 clears the max slots first |
| `combine_preferred_pairs_and_stacks` | The partner mixes its herbs and joins its part-full stacks; you see its items change in its item list |
| `combine_char_specific_items` | The partner uses the item only its character has: George his Medical Set, David his Junk Parts, Cindy her herb bag |
| `service_inventory_combinations` | The first pass of the partner looking over its items: herb mixes and stacks, then its character's own item |
| `use_status_recovery_items` | The second pass: the partner cures itself |
| `use_percent_recovery_items` | The third pass: the partner heals itself while its health is at or under its character's share of the maximum (its medicine rules' second number, per cent: ... |
| `single_inventory_refresh_main_thunk` | Puts the partner's items in order (Char_TidyItems): the last pass of looking over its items (item request 2) |
| `service_inventory_auto_actions` | Item request 2: the partner looks over its items |
| `Partner_StepUseItem` | Moving step 5 on screen (goal 8, change weapon): the partner takes its chosen weapon (wantItem) in hand |
| `func_007DB970` | File 2's moving step 11 (goal 16): the same as Partner_StepUseItem for another item action File 2 added (func_0063D680, in player_30_f2.c, starts it: normal ... |
| `Partner_StepCombineItem` | Moving step 6 on screen (goal 9, reload): the partner loads its weapon from the rounds at itemPlace (combine_items with wantItem) |
| `Partner_StepEquipItem` | Moving step 5 off screen (goal 8, change weapon, while the partner is in another room): takes its chosen weapon (wantItem) in hand at once, with no motion, ... |
| `Partner_StepReload` | Moving step 6 off screen (goal 9, reload, while the partner is in another room): loads the weapon in hand at once (apply_item_partner_operation), with no ... |
| `change_single_actor_current_item` | Takes item in hand at once: puts the old one away, then shows the new one in the partner's hand, marks the partner as its owner and sets the weapon kind it ... |
| `should_stop_item_partner_action` | Whether the partner should stop loading its weapon (Partner_StepCombineItem asks every frame of the loading motion) |
| `apply_item_partner_operation` | Loads the weapon in hand from item at once (ItemSlot_MovePairQuantity moves as many rounds as fit); when the rounds are used up (ItemSlot_MovePairQuantity ... |
| `DoneVal` | Gives back v unchanged |
| `repeat_item_operation_bounded` | Spends up to n rounds of the weapon in hand (Item_UseOne, one shot each), as if the partner had fought while in a room off screen ... |
| `combine_item_with_partner` | Joins a room item to one of the partner's own (ItemSlot_CombinePair), for an item that tops up a stack it carries: you see the item vanish into the partner's ... |

### [using_items_f2.c](using_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `can_partner_use_item_entry` | Whether a partner may pick up room item e |
| `load_partner_carried_items` | Puts burst rounds back in the partner's grenade launchers: each launcher it carries (not the one in hand) that holds flame, acid, extinguisher or gas rounds ... |
| `choose_partner_item_to_load` | Which item the partner brings the player for goal 12 (Partner_ChooseGoal, by chance) |
| `func_007EE0E0` | Which lockpick Alyssa uses on a lock: you see her pick it with that one |

### [walking.c](walking.c)

| Function | What it does |
|---|---|
| `advance_single_actor_navigation` | One frame of the partner's walk to its goal |
| `refresh_single_actor_route_and_action` | Plans the partner's next two places toward its goal (select_actor_room_route) and how it takes the way to the next one (it writes the way's kind to unk1056, ... |
| `set_single_actor_navigation_destination` | Sends the partner off to a position in a room |
| `dispatch_single_waypoint_action` | Moving step 2: takes the way to the next place |
| `run_waypoint_region_actions_3_4` | Ways of kinds 3 and 4: through a door or the like (the zone the way names) |
| `test_near_selected_waypoint_collision` | Whether something the partner can open or push stands in its way to the next place: the room's collision grid (its map of walls and objects; ... |
| `Partner_PickHeading` | Which way the partner should face (wantHeading) and how to steer |
| `apply_actor_steering_flags` | Turns the partner's wanted heading into its pad for this frame, as a player's thumbs would |
| `steer_single_waypoint_default_action` | Way kind 0: walk to the next place |
| `run_waypoint_actions_1_2_8_9` | Ways of kinds 1, 2, 8 and 9: climbing (motion kind 0x1A) |
| `single_actor_idle_action_noop` | Does nothing: an empty entry of the moving steps |
| `run_waypoint_condition_action_5` | Way kind 5: through a zone (the one the way names) |
| `run_single_waypoint_actions_six_seven` | Ways of kinds 6 and 7, taken in motion kind 0x27 (a way move the room data marks; not named yet) |
| `run_single_waypoint_action_ten` | Way kind 10: walk through the way's zone, pressing the action button once the partner faces the zone's heading (Partner_PickHeading answers -1); the step ends ... |
| `run_waypoint_actions_11_12` | Ways of kinds 11 and 12: the same as kind 10 but it never ends the step itself |
| `run_single_waypoint_action_thirteen` | Way kind 13: the same as kinds 6 and 7 (run_single_waypoint_actions_six_seven) with motion kind 0x31 |
| `clear_substates_and_snap_to_node` | Stops the partner's way: clears the moving step's parts and lets go of the way, then puts the partner at its place (waitPlace), unless it is dead (status bit ... |
| `reset_single_actor_action_to_zero` | Ends the moving step (back to step 0, standing) |
| `Partner_WalkToNearestPlace` | Moves the partner at once to the nearest other place it can reach that has no switch, and ends its goal and moving step |

### [weapons.c](weapons.c)

| Function | What it does |
|---|---|
| `select_policy_task_random` | A fight plan's task chooser, by chance |
| `Partner_StepFireWeapon` | Moving row 2 of the fight's moving rows (jtbl_00839CA0, aiming_and_keeping_distance.c: 0 nothing, 1 raise the weapon, 2 fire, 3 stand, 4 to 7 the combined ... |
| `single_target_within_descriptor_reach` | Whether the watched enemy is in the weapon's reach, measured from bone 11 of the partner's body model (one fixed point of the model) to the enemy's aimed-at ... |
| `Partner_ClassifyHeldItem` | What the partner can do with the item in hand: 0 when it holds nothing, or an item with a count left (it can fire); for an item with a count of 0 (used up), 1 ... |
| `select_single_empty_record_fallback_task` | A fight plan's first task chooser: when Partner_ClassifyHeldItem gives 2 (a used-up item in hand, not Kevin or George), the plan takes task 200, move about ... |
| `Partner_FindReloadItem` | Which item the partner carries that can reload weapon w |
| `get_single_inventory_priority_byte` | How much the partner wants the item in slot, as a rank (lower is better; 255, 0xFF, never) |
| `Partner_PickWeaponToReload` | Picks another weapon of the partner's to reload, when its enemy is farther than its character's keep range (gPartnerKeepRange) |
| `Partner_ChooseWeapon` | Which weapon the partner should have in hand |
| `get_single_item_signed_policy_score` | The fight bonus for the item in hand (points added to the risk score), from the weapon rank tables' last column (byte 5 of each row) by its number and count: 5 ... |
| `get_item_priority_no_actor` | The rank (get_single_inventory_priority_byte, for no particular character) of a weapon item; 0xFF for none or no weapon |
| `sum_compatible_item_quantities` | How many rounds the partner carries for item: the counts of its other items whose combine kind with it is 1 or 12 (loose rounds or a magazine for it) |
| `select_index_by_compat_priority` | Item-choosing rule 1 (row 0 of the rule table D_0083A1D0): of the n items, the best-ranked weapon that takes rounds (weapon flag 0x10); else the best-ranked ... |
| `select_single_mask_one_index_by_priority` | Item-choosing rule 2 (row 1 of the rule table D_0083A1D0): of the n items, the best-ranked weapon (item flag 1), leaving out the First Aid Spray and (File 1) ... |
| `select_mask4_index_by_priority` | Item-choosing rule 3 (row 2 of the rule table D_0083A1D0): of the n items, the best-ranked medicine (item flag 4) |
| `select_single_nonempty_mask_c02_index` | Item-choosing rule 4 (row 3 of the rule table D_0083A1D0): of the n items, the best-ranked ammunition (any of the item flags 2, 0x400 and 0x800) that is not ... |
| `select_single_mask_218_index_by_priority` | Item-choosing rule 5 in File 1 (row 4 of the rule table D_0083A1D0; File 2: row 5, rule 6): of the n items, the best-ranked one with any of the item flags 8, ... |

Made by `tools/signs.py`.
