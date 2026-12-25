# Partner ai

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **partner ai**

**This folder:** The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking.

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aiming_and_keeping_distance.c](aiming_and_keeping_distance.c)

| Function | What it does |
|---|---|
| `Partner_RunMoveStep` | Runs row k of the fight's moving rows (jtbl_00839CA0, listed at the file top) for one frame; answers what the row answers (1 when it has finished) |
| `Partner_StepWalk` | One frame of the partner's walk along its way (advance_single_actor_navigation) |
| `AngleRad` | Turns a game angle (0x10000 is a full turn) into radians, for send_partner_near_enemy |
| `send_partner_near_enemy` | Sets the partner walking to a spot near its watched enemy, for the fight actions that walk (fighting_steps.c) |
| `Partner_RunMoveReason` | Moving step 3, the fight's moving step: runs one moving row every frame, from the table for the moving reason the task chose (moveReason 1, 4, 5, 6: ... |
| `control_primitive0_stub` | Moving row 0: does nothing and never finishes (answers 0) |
| `Partner_HoldButton400UntilAction` | Moving row 1, raise the weapon: holds the aim button until the partner stands aiming (motion kind 0x80), then until it is in step 1 of its action, or at once ... |
| `Partner_WaitForAction0` | Moving row 3, stand: holds no buttons and waits until the partner is in motion kind 0; then answers 1 |
| `Partner_StepWalkWaitFinish` | Moving row 4, aim and fire: row 1 (raise the weapon), row 2 (fire) once for each shot left in countdown, then row 3 (stand) |
| `approach_target_until_near` | Moving row 5, walk up: runs the partner toward the watched enemy (stepping backward when the enemy is behind it) until the enemy is in the weapon's reach, ... |
| `Partner_StepWalkFirstThenWait` | Moving row 6, walk up and fire: row 5 (walk up; its answer 2 ends the whole moving step), then as row 4: raise the weapon, fire for each shot in countdown, ... |
| `Partner_StepAimAndUse` | Moving row 7, aim and wait for reach: row 1 (raise the weapon), then holds the aim button and presses button 0x800 (CTRL_USE_ITEM) until the enemy is in reach, ... |
| `reason3_behavior_stub` | Rows 0 and 5 to 9 of the moving-reason-3 table: do nothing and never finish (answer 0) |
| `move_single_actor_away_from_target` | Moving-reason-3 row 1, run away: the partner turns its back on the watched enemy and runs until it is more than 1000 game units away; then answers 1 |
| `Partner_StepDone2` | Moving-reason-3 row 2: nothing to do; answers 1 (finished) at once |
| `Partner_StepDone3` | Moving-reason-3 row 3: nothing to do; answers 1 (finished) at once |
| `Partner_StepDone4` | Moving-reason-3 row 4: nothing to do; answers 1 (finished) at once |
| `single_reason_two_behavior_pending_stub` | Rows 0 and 3 to 9 of the moving-reason-2 table: do nothing and never finish (answer 0) |
| `reason2_behavior1_arrival_thunk` | Moving-reason-2 row 1: wait_within_waypoint_radius |
| `wait_within_waypoint_radius` | Waits until the partner is within 50 game units of the next place on its way (nextPos); then answers 1 |
| `dispatch_reason2_behavior` | Runs row k of the moving-reason-2 table (jtbl_00839CC0) for one frame |
| `dispatch_reason3_behavior` | Runs row k of the moving-reason-3 table (jtbl_00839CF0) for one frame |
| `single_actor_special_reason_or_slot_flag` | Whether a computer-controlled character keeps its gun level when it aims (the aiming code then sets aimPitch to 0): 1 for anything that is not a player ... |

### [choosing_a_goal.c](choosing_a_goal.c)

| Function | What it does |
|---|---|
| `HelpChanceRow` | Which row of D_007F1EB0 (the chance to go and help) to use: row 1 when the player is dying (how 1), row 0 when the player is in danger |
| `Partner_ChooseGoal` | The partner picks its next goal (the goal list is at the file top) |
| `test_single_actor_goal_interruption_mask` | Asks whether the partner's current goal should stop because something it cares about happened |
| `Partner_RunGoal` | The partner's thinking for this frame: chooses a goal when the old one has ended, runs that goal's thinking step, and repeats while the step asks for it ... |
| `dispatch_single_actor_off_room_action` | The partner's moves for this frame while it is in a room off screen (unk105B set): sets its motion kind for its moving step, then runs the step from the ... |
| `dispatch_actor_action_unless_paused` | The partner's moves for this frame in the room on screen: runs its moving step (table D_00839460, by aiStep), except while the game's option byte unk10[2] is ... |
| `Partner_StepFrame` | One frame of a computer partner's brain |
| `func_00822520` | A partner's look round, every frame before it thinks (Partner_StepFrame / update_partner_frame) |
| `Partner_ResetBrain` | Starts a computer partner's brain afresh: no goal, no moving step, mode 0, the idle remark in 60 frames, no queued ad-lib, no item kept for later |
| `Partner_SetProfile` | Gives the partner mode `mode` (0 to 19, D_00838860): the mode's wishes become its own, and the "now" and danger parts are cleared |
| `Partner_SetGoal` | Gives the partner goal v (the list is at the file top) and starts its thinking step from the beginning |
| `Partner_SetAction` | Gives the partner moving step v (D_00839460's list) and starts it from the beginning; the old one is kept in prevAiStep |
| `Partner_ClearSubSteps` | Starts the partner's moving step from the beginning: its four step counters and wayBusy back to 0 |
| `Partner_IsBusy` | Whether the partner is busy: 1 in any move but the free ones listed (no special move, walking, running, turning round, at a door, down and some others), with ... |
| `Partner_SendRoomMessage` | Sends the room a message about this partner carrying one byte, v (Room_QueueActorMessage) |
| `single_actor_goal_support_no_op` | Does nothing |
| `Partner_OtherIsBusy` | Whether the player is too busy to be handed an item: 1 in the moves listed (at doors, walking to a spot, picking up and others), with flag 0x10000, 0x20000 or ... |
| `Partner_GoalReset` | Goal 6's thinking step: ends the goal at once, so the partner chooses again next frame |
| `single_actor_goal_zero_returns_zero` | Goal 0's thinking step: does nothing, returns 0 |
| `Partner_IsNotIdle` | Whether the partner is doing something: 1 in any move but motion kinds 0 to 5 (File 2: 0 to 3 and 5), with flag 0x10000 or 0x20000, or with status bit 0x200 ... |

### [choosing_a_goal_f2.c](choosing_a_goal_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_Restart` | Starts a computer partner's brain afresh when the scenario starts: no goal, no moving step, no queued ad-lib, the idle remark in 60 frames, its level with the ... |
| `func_007E97D0` | Gives partner o the scenario's mode set n: the mode number comes from the scenario's table (D_007F23C0) by n, o's character and the lead player's character; ... |
| `Partner_SetModesForRoom` | When a room starts, gives players 0 to 2 the mode set for this room in this scenario (D_008391A0, by room and D_003137BE[0]; 0 when the room is not listed) |
| `update_partner_frame` | One frame of a computer partner's brain, File 2's copy of Partner_StepFrame |
| `run_partner_step_0b` | Goal 16's thinking step: starts moving step 11 (func_007DB970, using weapon 0x3F) and waits for it to end; then sorts the partner's items if an item event ... |

### [danger_f1.c](danger_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Players_UpdateDanger` | Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus level, and sets its danger flag from the ... |

### [danger_f2.c](danger_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Players_UpdateDanger` | Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus level, and sets its two danger flags |

### [fighting_plans.c](fighting_plans.c)

| Function | What it does |
|---|---|
| `select_single_reference_state_five_task` | A fight plan's task chooser: while the player is in action 5, picks task 100 (moving reason 5) by a 30% chance, when D_007F1EB9's byte for the partner's ... |
| `Partner_IsReadyToAct` | Whether a fight task may stop now |
| `Partner_ShouldEndFightStep` | Whether a fight task should stop: 1 when any event the mask asks about has happened, or when the partner watches no enemy |
| `select_flag_policy_task` | A fight plan's task chooser, only while the watched enemy's set has bit 2: by the plan's percent chances (D_00839500), task 210 (reason 2), else task 150 or ... |
| `select_vertical_fallback_task` | A fight plan's last task chooser (class 6 plans): when the partner stands more than 50 game units above the enemy, task 200 (reason 2, move about) |
| `Partner_RunFightThink` | Goal 5's thinking step: the fight |
| `run_policy_cat0_bucket0` | A fight plan (D_00839BA0: enemy class 0, strong) |
| `run_policy_cat0_bucket1` | A fight plan (D_00839BA0: enemy class 0, middle) |
| `run_policy_cat0_bucket2` | A fight plan (D_00839BA0: enemy class 0, weak) |
| `run_policy_cat1_bucket0` | A fight plan (D_00839BA0: enemy classes 1, 2 and 4, strong) |
| `run_policy_cat1_bucket1` | A fight plan (D_00839BA0: enemy class 1, middle) |
| `run_policy_cat1_random` | A fight plan (D_00839BA0: enemy classes 1, 2 and 4, weak) |
| `run_policy_fallback_bucket3` | The fallback fight plan, column 3 of every enemy class (risk score 200 or more, or below 0) |
| `run_policy_cat2_bucket1` | A fight plan (D_00839BA0: enemy classes 2 and 4, middle) |
| `run_policy_cat3_bucket0` | A fight plan (D_00839BA0: enemy class 3, strong, middle and weak) |
| `run_policy_cat5_bucket0` | A fight plan (D_00839BA0: enemy class 5, strong) |
| `run_policy_cat5_bucket1` | A fight plan (D_00839BA0: enemy class 5, middle) |
| `run_policy_cat5_bucket2` | A fight plan (D_00839BA0: enemy class 5, weak) |
| `run_policy_cat6_bucket0` | A fight plan (D_00839BA0: enemy class 6, strong) |
| `run_policy_cat6_bucket1` | A fight plan (D_00839BA0: enemy class 6, middle) |
| `run_policy_cat6_bucket2` | A fight plan (D_00839BA0: enemy class 6, weak) |
| `snapshot_single_actor_policy_item_status` | Before a fight plan starts: clears the fight's flags, sets flag 1 when the partner holds an item, and keeps the item's rank (get_item_priority_no_actor) so a ... |
| `mark_policy_target_changed` | Every frame of a fight plan: sets flag 2 when the most dangerous enemy is no longer the one the partner watches, or there is none |
| `Partner_ScoreRisk` | The partner's risk score for choosing a fight plan: health level 50, 30, 0 or -30 points (levels 0 to 3), virus level 10, 0, -10 or -20, bleeding (status bit ... |
| `Partner_RiskClass` | The partner's risk class from its score n, by its character's three thresholds (D_00839B20, D_00839B24, D_00839B28; character 0: 200, 61, 31): 3 at the first ... |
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
| `mark_partner_watching_other` | Every frame of a fight plan: sets aiFlags bit 2 when the most dangerous enemy (dangerEnemy) is no longer the one the partner watches, or there is none (0xFF) |
| `func_007E3A20` | Whether the partner leaves the fight to go to a place (fight step 4 in Partner_RunFightThink) |
| `ZoneAtHeight` | Whether height y fits zone z: 1 when y lies from 200 game units below its top value up to its bottom value (top - 200 &lt;= y &lt;= bottom; y equal to top always ... |
| `find_nearest_kind7_zone` | The nearest place a File 2 partner may go and stand at: a zone of kind 7 with 4 in its word at 0x4C, switched on, byte 0x3D 0, and at pos's height ... |

### [fighting_steps.c](fighting_steps.c)

| Function | What it does |
|---|---|
| `run_nested_cond13_0feee004` | Fight task 100, the one every plan runs while the player is in action 5 |
| `run_nested_cond22_0efbd004` | Fight task 60, the one every plan runs when the partner has nothing usable in hand |
| `run_nested_alt_task2_random` | Fight tasks 150, 160, 200 and 210 of the class 0 plans: move about |
| `run_nested_alt_task1_random` | Fight tasks 200 and 210 of every plan but class 0's: move about |
| `single_policy_optional_gate_always_false` | Always answers 0, so the tasks' "and not this" test before stopping never holds them back |
| `dispatch_single_policy_condition_by_id` | Runs fight action k (row k of jtbl_00839C10, listed at the file top) for one frame |
| `dispatch_alt_task_with_status` | Runs move-about row k (jtbl_00839C70: rows 1 to 3 walk on to the spot already chosen; the others finish at once) for one frame |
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
| `task_step_action4_1_or_5_units` | Fight action 1: aim and fire once, five times with a flag-8 weapon (one Partner_StepFireWeapon holds the button down for) |
| `task_step_action4_random_units` | Fight action 2: as action 1 (task_step_action4_1_or_5_units), but fires 1 to 3 times (five times as many with a flag-8 weapon) |
| `task_step_action4_3_or_15_units` | Fight action 3: as action 1 (task_step_action4_1_or_5_units), but fires 3 times (15 with a flag-8 weapon) |
| `task_step_action4_target_units` | Fight action 6: keep firing at the watched enemy (moving row 4 with 256 shots, 20 at a Thanatos whose def is 0), so in practice until the task stops it |
| `single_task_step_route_request_kind_two` | Fight action 8: walk to a spot at the enemy's far danger distance, on the partner's side (send_partner_near_enemy kind 2) |
| `eft01_set` | Walks the partner to the spot send_partner_near_enemy picks for `kind`: kinds 0 to 2 at the enemy's near, middle or far danger distance on the partner's side, ... |
| `single_task_step_route_kind_zero_thunk` | Fight action 9: walk to the enemy's near danger distance (eft01_set kind 0) |
| `single_task_step_route_kind_one_thunk` | Fight action 10: walk to the enemy's middle danger distance (eft01_set kind 1) |
| `Partner_FightStepKind2` | Fight action 11: walk to the enemy's far danger distance (eft01_set kind 2; action 8 does the same) |
| `single_task_step_request_823040_and_wait` | Fight action 12: walk to a doorway into another room (Partner_StartWalkToLink) |
| `task_step_reference_target_action6` | Fight action 13: turn on the enemy nearest the player, walk up to it, aim and fire once (five times with a flag-8 weapon), through moving row 6 |
| `task_step_action4_1_or_5_units_alt` | Fight action 14: the same as action 1 (task_step_action4_1_or_5_units), written another way: aim and fire once, five times with a flag-8 weapon |
| `task_step_active_target_action6` | Fight action 15: as action 13 (task_step_reference_target_action6), but on the enemy already watched, and only while it is still active |
| `task_step_route_request_kind3` | Fight action 16: walk to the player (send_partner_near_enemy kind 3) |
| `task_step_route_kind5_thunk_a` | Fight action 17: walk to the enemy's middle danger distance, on the far side of the enemy (eft01_set kind 5) |
| `task_step_route_kind5_thunk_b` | Fight action 18: the same as action 17 (eft01_set kind 5) |
| `single_task_step_route_kind_six_thunk` | Fight action 19: walk to the enemy's far danger distance, on the far side of the enemy (eft01_set kind 6) |
| `task_step_active_random_action6` | Fight action 20: walk up to the watched enemy, aim and fire 1 to 3 times (five times as many with a flag-8 weapon), through moving row 6 |
| `task_step_active_target_action5` | Fight action 21: walk up to the watched enemy until it is in the weapon's reach (moving row 5) |
| `task_step_action7_random_repeat` | Fight action 22: aim and press the use button until the enemy is in reach, waiting 3 seconds at most (unk1046), then fire 1 to 3 times (five times as many with ... |
| `single_alternate_task_immediate_complete` | Move-about rows 0 and 4 to 9: nothing to do; answers 1 (finished) at once |
| `alt_task_resume_waypoint_a` | Move-about row 1: walk on toward the spot already set (moving step 2) until Partner_StepWalk says the walk has ended; then answers 1 |
| `alt_task_resume_waypoint_b` | Move-about row 2: the same code as row 1 (alt_task_resume_waypoint_a) |
| `alt_task_resume_waypoint_c` | Move-about row 3: the same code as row 1 (alt_task_resume_waypoint_a) |

### [finding_the_way.c](finding_the_way.c)

| Function | What it does |
|---|---|
| `collect_sorted_room_links` | Lists the doors (links) out of a room that the partner can use and walk to, nearest first |
| `Partner_ListReachableLinks8` | The same as collect_sorted_room_links, but the links' numbers go into a list of bytes |
| `select_actor_room_route` | The partner's next two places on its way to its goal place (goalPlace in goalRoom) |
| `select_single_cross_room_route` | Plans the partner's way from place `from` of room id to place `to` of another room |
| `Partner_SearchLinkChain` | Follows doors from room to room: from the far end of door `from`, looks for a door out of that room whose other end is door `to`; else goes on through each ... |
| `dispatch_single_room_route_policy` | The way from place `from` to place `to` inside room id |
| `find_single_cross_room_link_by_triplet` | The door at a place of a room in a layout (room, variant, place), or none (NULL) |
| `find_admitted_single_cross_room_link` | The same as find_single_cross_room_link_by_triplet, but only a door whose switch lets the partner through |
| `admit_single_cross_room_link_condition` | Whether a door's switch lets the partner through (admit_single_room_condition_record with the door's switch) |
| `follow_first_ranked_room_route_recursive` | The rest of search 0's walk: from place `at` it follows each place's best way (rank 0 of the room's ranked ways) until it reaches `to`, without going back over ... |
| `Route_PickCheapestHop` | Search 2: the shortest way from place `from` to `to` in room id, trying every way from each place (search_neighbor_room_costs) |
| `search_neighbor_room_costs` | The rest of search 2: from place `at` it tries all four ways out, and on from each, without going back over a place |
| `select_room_route_from_four_rankeds` | Search 0: the way from place `from` to `to` in room id by the room's table of ranked ways (up to four per place and goal), skipping places the partner has ... |
| `follow_ranked_room_route` | The rest of search 1's walk |
| `select_room_route_from_first_ranked` | Search 1: as search 0 (select_room_route_from_four_rankeds), but it tries only the best first step |
| `BitOf` | Whether bit b of w is set (not 0: set) |
| `resolve_actor_applicable_room_condition` | Whether switch n of room id concerns this partner |
| `admit_single_room_condition_record` | Whether switch n of room id lets the partner through |
| `admit_single_room_node_edge` | Whether the partner may take the way from place `from` to `to` in room id (`to` -1: whether it may leave `from` at all) |
| `get_single_actor_cross_room_visit_mask` | Player n's list of doors it has tried (one byte per door, in gPartnerBufs.buf) |
| `clear_link_visits_and_occupancy` | Forgets the way player n has walked: clears its list of tried doors and its seen bit on every place of every room (128 rooms, 128 places each) |
| `Links_ReachableBy` | Whether the door table joins door i to a second door through other rooms (1 yes): a byte of gPartnerBufs.unk8, one per pair of doors |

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
| `Partner_StepWhileDown` | Goal 14's thinking step: the partner is down (motion kind 0x3B) and waits to be helped up |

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
| `Partner_SetActionForMoveStep2` | Sets the motion kind other players see for a partner off screen: while it walks (moving step 2), by the kind of way: 1 walk (3 run, unkFF2[0]), 0x1A for kinds ... |
| `RandBelow` | A random number from 0 to n - 1 (0 when n is 0) |
| `apply_room_transition_effects` | What a partner off screen went through in a room: run when it goes through a door from room into room here |
| `Partner_StartWalkToLink` | Starts the partner walking (moving step 2) to a door it can reach from its nearest place (the first door Partner_ListReachableLinks8 lists) |
| `WayValue` | The value in column col of the first row from r for room a, layout b; 0 when there is none (the rows end at a 0xFF) |
| `lookup_policy_value` | A room's danger value off screen: the table for scenario key (D_008391A0), then the row for room a and layout b, then column col (the difficulty) |
| `classify_single_node_reverse_edge_action` | What kind of way leads into another room from place of room: the kind of a way back into place from the places it leads to (4, 5, 8 or 9; 11 for 11 and 12), ... |
| `Partner_TakeWayToRoom` | Takes the door at the partner's nearest place into the other room: how 0 only asks, how 1 goes through |

### [helping_the_player.c](helping_the_player.c)

| Function | What it does |
|---|---|
| `Partner_TakeOfferedItem` | Goal 11's thinking step: take the item the player holds out (the player in motion kind 0x15, item wantItem) |
| `run_owned_item_reference_goal` | Goal 12's thinking step in File 1: bring the player an item (unk108C[0]) and hold it out |
| `request_reference_facing_669340` | Moving step 8: the partner takes the item the player holds out (wantItem) |
| `Partner_PickHealingItem` | Which herb Cindy would use on the player: the Green+Red mix (0x131) in her bag's place 0x1C when the player is in danger, not dying, with health above 0 and ... |
| `request_reference_facing_669270` | Moving step 9: the partner holds an item (unk108C[0]) out to the player |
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
| `does_cure_help_partner` | File 2's medicine half of File 1's classify_single_item_combine_or_consume: answers 1 when a medicine (item flag 4) cures what ails the partner (the Hemostat ... |
| `find_weapon_taking_ammo` | File 2's ammunition half of File 1's classify_single_item_combine_or_consume |
| `Identity_U16` | Gives back the number it is given; it only makes the compiler read the value at that point, as the original does |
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
| `pick_lowest_priority_item` | File 2's item-choosing rule 5 (row 4 of D_0083A1D0): of the n items, the best-ranked of the characters' own things (the Tourniquet, the Lucky Coin, the Charm; ... |
| `pick_lowest_priority_room_item` | File 2's item-choosing rule 7 (row 6 of D_0083A1D0): of the n items, the best-ranked capsule shooter (ids 0xF to 0x12: blue, red, green, white; a lower rank is ... |

### [places_and_zones.c](places_and_zones.c)

| Function | What it does |
|---|---|
| `find_clear_room_node_beyond_range` | A place to back off to: of the room's free places (in use, held by no one) at least the watched enemy's danger distance `which` (0 near, 1 middle, 2 far; ... |
| `room_node_has_action_twelve` | Whether place `place` of room id has a way of kind 12 (a zone way) |
| `Dist_AtLeast` | Whether pos is at least r game units from to: 1 yes, 0 nearer |
| `Partner_FindChosenZone` | The room's zone for switch n, when that switch concerns this partner (resolve_actor_applicable_room_condition): the first zone whose byte 0x3F is n + 1 |
| `find_region_for_actor_condition` | The same as Partner_FindChosenZone, looked for among the n zones in zones (the ones under the partner, D_0084E0A0) instead of the whole room |
| `get_single_room_node_count` | How many places room id has |
| `choose_weighted_admitted_room_node` | A place of room `room` for the partner to walk to, picked at random by the places' weights: a place with more weight is picked more often |
| `copy_single_room_node_xyz` | Copies the point of place `place` of room id into out (x, y, z, in game units) |
| `sort_nearest_active_room_nodes` | The place of the room nearest to pos: only places in use, and of group who (any when who is below 0) |
| `find_group_zero_node_with_segment_filter` | The place of group 0 nearest to pos with a clear way from pos (sort_nearest_active_room_nodes, flags 1); how 1 (climbing) adds flag 2 |
| `find_nearest_group_zero_room_node` | The place of group 0 nearest to pos, clear way or not; how 1 (climbing) adds flag 2 |
| `test_nav_segment_collision` | Whether something stands in the way from `from` to `to`: a line 10 game units above `from` to 20 above `to`, tested against the room's collision grid |
| `estimate_actor_travel_units` | How many frames the partner takes to move from `from` to `to` with motion kind `motion`: the distance over its speed (D_00839280, game units a frame, by row ... |
| `collect_actor_current_or_forward_regions` | The zones the partner is at, into a (how many it answers): every frame, as the partner looks round (choosing_a_goal.c, D_0084E0A0) |
| `collect_matching_region_objects` | The room's zones at pos, into out, sorted by priority (byte 0x32, the lowest first); answers how many |
| `select_position_node_query_mode` | The place of the partner's room nearest to pos, for the partner |
| `find_chained_action_twelve_neighbor` | Two steps on from place: the place its first way leads to, then the place that place's kind 12 way (a zone way) leads to (the last such way when there are more) |
| `get_actor_destination_node` | The place the partner heads for: its goal place when it is in its goal room, else the place of the door (link unk10AA) it is walking to |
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
| `Partner_RollObeyAdLib` | Rolls whether the partner does as the player's ad-lib of this kind asks (0 to 2, or OBEY_ONCE_PER_ROOM to try once in each room): you see it obey or ignore ... |
| `Partner_QueueAdLib` | Queues the ad-lib for a situation |
| `Partner_QueueAdLibEntry` | Queues the partner's ad-lib for a situation: the number is the table's row, and SITUATION_CALL_FLAG set is ad-lib 9 in place of the table's |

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
| `use_percent_recovery_items` | The third pass: the partner heals itself while its health is at or under its character's share of the maximum (D_0083A1B0's second byte, per cent: Kevin 35, ... |
| `single_inventory_refresh_main_thunk` | Puts the partner's items in order (Char_TidyItems): the last pass of looking over its items |
| `service_inventory_auto_actions` | Item request 2: the partner looks over its items |
| `Partner_StepUseItem` | Moving step 5 on screen (goal 8, change weapon): the partner takes its chosen weapon (wantItem) in hand |
| `func_007DB970` | File 2's moving step 11 (goal 16): the same as Partner_StepUseItem for another item action File 2 added (func_0063D680: action 1, step 0xB8, motion kind 0x3F; ... |
| `Partner_StepCombineItem` | Moving step 6 on screen (goal 9, reload): the partner loads its weapon from the rounds at itemPlace (combine_items with wantItem) |
| `Partner_StepEquipItem` | Moving step 5 off screen (goal 8, change weapon, while the partner is in another room): takes its chosen weapon (wantItem) in hand at once, with no motion, ... |
| `Partner_StepReload` | Moving step 6 off screen (goal 9, reload, while the partner is in another room): loads the weapon in hand at once (apply_item_partner_operation), with no ... |
| `change_single_actor_current_item` | Takes item in hand at once: puts the old one away, then shows the new one in the partner's hand, marks the partner as its owner and sets the weapon kind it ... |
| `should_stop_item_partner_action` | Whether the partner should stop loading its weapon (Partner_StepCombineItem asks every frame of the loading motion) |
| `apply_item_partner_operation` | Loads the weapon in hand from item at once (ItemSlot_MovePairQuantity moves as many rounds as fit); when the rounds are used up (3), they leave the partner |
| `DoneVal` | Gives back v unchanged; repeat_item_operation_bounded uses it to set its answer to 1 |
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
| `refresh_single_actor_route_and_action` | Plans the partner's next two places toward its goal (select_actor_room_route) and how it takes the way to the next one (unk1056: the way's kind, from the room ... |
| `set_single_actor_navigation_destination` | Sends the partner off to a position in a room |
| `dispatch_single_waypoint_action` | Moving step 2: takes the way to the next place |
| `run_waypoint_region_actions_3_4` | Ways of kinds 3 and 4: through a door or the like (the zone the way names) |
| `test_near_selected_waypoint_collision` | Whether something the partner can open or push stands in its way to the next place: a wall hit (Grid_ShortenSegment) of kinds 4, 8, 0x10, 0x20, 0x40, 0x80 or ... |
| `Partner_PickHeading` | Which way the partner should face (wantHeading) and how to steer |
| `apply_actor_steering_flags` | Turns the partner's wanted heading into its pad for this frame, as a player's thumbs would |
| `steer_single_waypoint_default_action` | Way kind 0: walk to the next place |
| `run_waypoint_actions_1_2_8_9` | Ways of kinds 1, 2, 8 and 9: climbing (motion kind 0x1A) |
| `single_actor_idle_action_noop` | Does nothing: an empty entry of the moving steps |
| `run_waypoint_condition_action_5` | Way kind 5: through a zone (the one the way names) |
| `run_single_waypoint_actions_six_seven` | Ways of kinds 6 and 7, taken in motion kind 0x27 |
| `run_single_waypoint_action_ten` | Way kind 10: walk through the way's zone, pressing the action button when Partner_PickHeading answers -1; the step ends at the goal |
| `run_waypoint_actions_11_12` | Ways of kinds 11 and 12: the same as kind 10 but it never ends the step itself |
| `run_single_waypoint_action_thirteen` | Way kind 13: the same as kinds 6 and 7 (run_single_waypoint_actions_six_seven) with motion kind 0x31 |
| `clear_substates_and_snap_to_node` | Stops the partner's way: clears the moving step's parts and lets go of the way, then puts the partner at its place (waitPlace), unless status bit 0x20 is set ... |
| `reset_single_actor_action_to_zero` | Ends the moving step (back to step 0, standing) |
| `Partner_WalkToNearestPlace` | Moves the partner at once to the nearest other place it can reach that has no switch, and ends its goal and moving step |

### [weapons.c](weapons.c)

| Function | What it does |
|---|---|
| `select_policy_task_random` | A fight plan's task chooser, by chance |
| `Partner_StepFireWeapon` | Moving row 2, fire: presses the buttons for one shot, as a player's pad would |
| `single_target_within_descriptor_reach` | Whether the watched enemy is in the weapon's reach, measured from the partner's bone 11 to the enemy's aimed-at bone |
| `Partner_ClassifyHeldItem` | What the partner can do with the item in hand: 0 when it holds nothing, or an item with a count left; for an item with a count of 0, 1 for Kevin and George ... |
| `select_single_empty_record_fallback_task` | A fight plan's first task chooser: when Partner_ClassifyHeldItem gives 2 (a used-up item in hand, not Kevin or George), the plan takes task 200, move about ... |
| `Partner_FindReloadItem` | Which item the partner carries that can reload weapon w |
| `get_single_inventory_priority_byte` | How much the partner wants the item in slot, as a rank (lower is better; 0xFF never) |
| `Partner_PickWeaponToReload` | Picks another weapon of the partner's to reload, when its enemy is farther than its character's keep range (gPartnerKeepRange) |
| `Partner_ChooseWeapon` | Which weapon the partner should have in hand |
| `get_single_item_signed_policy_score` | The fight bonus for the item in hand, from the weapon rank tables' last column (unk5) by its id and count: 5 with nothing in hand, 0 for anything that is not a ... |
| `get_item_priority_no_actor` | The rank (get_single_inventory_priority_byte, for no particular character) of a weapon item; 0xFF for none or no weapon |
| `sum_compatible_item_quantities` | How many rounds the partner carries for item: the counts of its other items of combine kind 1 or 12 with it |
| `select_index_by_compat_priority` | Item-choosing rule 1 (row 0 of D_0083A1D0): of the n items, the best-ranked weapon that takes rounds (flag 0x10); else the best-ranked other weapon |
| `select_single_mask_one_index_by_priority` | Item-choosing rule 2 (row 1 of D_0083A1D0): of the n items, the best-ranked weapon (item flag 1), leaving out the First Aid Spray and (File 1) the Ampoule ... |
| `select_mask4_index_by_priority` | Item-choosing rule 3 (row 2 of D_0083A1D0): of the n items, the best-ranked medicine (item flag 4) |
| `select_single_nonempty_mask_c02_index` | Item-choosing rule 4 (row 3 of D_0083A1D0): of the n items, the best-ranked ammunition (item flags 0xC02) that is not empty |
| `select_single_mask_218_index_by_priority` | Item-choosing rule 5 (row 4 of D_0083A1D0): of the n items, the best-ranked one with item flags 0x218 |

Made by `tools/signs.py`.
