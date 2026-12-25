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
| `mark_partner_watching_other` | Flags the partner (unk1048 & 2) when its watched character isn't the enemy unk106E names |
| `func_007E3A20` | Without a target (0x106E) and with find_nearest_kind7_zone at its place: half the time |
| `ZoneAtHeight` | Whether height y is within zone z (200 under it at most) |
| `find_nearest_kind7_zone` | The nearest on kind 7 zone of id 4 at pos's height (within 10000); pos moves to its centre |

### [fighting_steps.c](fighting_steps.c)

| Function | What it does |
|---|---|
| `run_nested_cond13_0feee004` | Thinking step 0xD (0x12C frames, 0x258 on normal) |
| `run_nested_cond22_0efbd004` | Thinking step 0x16 |
| `run_nested_alt_task2_random` | Thinking step 2 (as step 1) |
| `run_nested_alt_task1_random` | Thinking step 1 |
| `single_policy_optional_gate_always_false` | A step that never finishes |
| `dispatch_single_policy_condition_by_id` | Runs step k of the table at 0x839C10 |
| `dispatch_alt_task_with_status` | Runs step k of the table at 0x839C70; with flag 0x10, sets status bit 0x2000000 first |
| `start_single_actor_action_three_behavior` | Ends the current step: clears flag 4, keeps v, and switches to step 3 |
| `run_nested_cond1_0ef01004` | Thinking step 1 (needs single_target_within_descriptor_reach first, else task 200, moving reason 2) |
| `run_nested_cond2_0ef3d004` | Thinking step 2 (needs single_target_within_descriptor_reach first, else task 200, moving reason 2) |
| `run_nested_cond6_0efbd004` | Thinking step 0x6: needs single_target_within_descriptor_reach (else task 200, moving reason 2); then on to its second stage |
| `run_nested_cond6_0ef3d004` | Thinking step 0x6: needs single_target_within_descriptor_reach (else task 200, moving reason 2); then on to its second stage |
| `run_nested_cond6_0efff004` | Thinking step 0x6: needs single_target_within_descriptor_reach (else task 200, moving reason 2); then on to its second stage |
| `run_nested_cond10_0ef31004` | Thinking step 0xa |
| `run_nested_cond10_0ef31004_alt` | Thinking step 0xa: set up, then once set up (stage 1) looks for its chance |
| `run_nested_cond21_0ef0d004` | Thinking step 0x15: set up, then once set up (stage 1) looks for its chance |
| `run_nested_cond10_0ef31004_alt2` | Thinking step 0xa: set up, then once set up (stage 1) looks for its chance |
| `run_nested_desc_cond3_1` | Thinking step 3: set up, then stage 1 (a weapon that needs loading, flag 0x10) or 2 |
| `run_nested_random_cond12_16` | Thinking step 0x10: when waiting (unkFF6 3 or 4) stage 1 half the time, stage 2 30%, else step 4 for 160 frames; otherwise stage 3 |
| `run_nested_target_relation_conds` | Attack step: picks sub-step 1-4 by reach, the watched character and unk104C[4]; 1 when done |
| `run_nested_desc_random_tasks` | Attack step: picks sub-step 1-5 by the weapon (flag 0x10), unk104C[4] and chance; 1 when done |
| `run_nested_desc_random_tasks_alt` | The same with other odds |
| `single_task_step_immediate_complete` | Nothing to do: done |
| `task_step_action4_1_or_5_units` | Sub-step: one attack (five with a weapon of flag 8) through step 4 |
| `task_step_action4_random_units` | The same with one to three attacks (times five with flag 8) |
| `task_step_action4_3_or_15_units` | The same with three |
| `task_step_action4_target_units` | Sub-step: attacks the watched thing 0x14 times (enemy type 0x2B with def 0), else 0x100 |
| `single_task_step_route_request_kind_two` | Sub-step: send_partner_near_enemy kind 2 (when it takes over: task 200, moving reason 2), then wait for Partner_StepWalk |
| `eft01_set` | The same with the caller's kind |
| `single_task_step_route_kind_zero_thunk` | eft01_set kind 0 |
| `single_task_step_route_kind_one_thunk` | eft01_set kind 1 |
| `Partner_FightStepKind2` | eft01_set kind 2 |
| `single_task_step_request_823040_and_wait` | Sub-step: Partner_StartWalkToLink, then wait for Partner_StepWalk |
| `task_step_reference_target_action6` | Sub-step: watch the enemy that gEnemiesNearPlayer lists for the lead player's kind and attack it (step 6) once, or five times when the weapon has flag 8 |
| `task_step_action4_1_or_5_units_alt` | Sub-step: one attack (five with flag 8) through step 4 |
| `task_step_active_target_action6` | The same on the thing already watched, while it is there |
| `task_step_route_request_kind3` | single_task_step_route_request_kind_two with kind 3 |
| `task_step_route_kind5_thunk_a` | eft01_set kind 5 |
| `task_step_route_kind5_thunk_b` | eft01_set kind 5 |
| `single_task_step_route_kind_six_thunk` | eft01_set kind 6 |
| `task_step_active_random_action6` | Sub-step: one to three attacks (times five with flag 8) on the watched thing (step 6) |
| `task_step_active_target_action5` | Sub-step: step 5 on the watched thing, until its sub-step ends (flag 4) |
| `task_step_action7_random_repeat` | Sub-step: one to three shots (times five with flag 8) through step 7, with a time limit by the room |
| `single_alternate_task_immediate_complete` | Nothing to do: done |
| `alt_task_resume_waypoint_a` | Sub-step: moving step 2 until Partner_StepWalk gives a result |
| `alt_task_resume_waypoint_b` | The same |
| `alt_task_resume_waypoint_c` | The same |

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
| `roll_random_counter_times_30` | A random wait: 1-hi (at least lo) half-seconds, in frames |
| `Partner_StepFollowFirstPlayer` | Thinking step following the first player, by unkFFF as maintain_reference_interaction by unk100B: walks to it (to select_position_node_query_mode's place when ... |
| `run_flag8_reference_nav_goal` | The partner's step to the player's place: every 90 frames counts unkFFC[1] up (Partner_QueueAdLib 4 once it has), starts toward the player's nearest place when ... |
| `func_00823FF0` | Thinking step: go to a place (0: pick and set off, 1: on the way, 2: wait there) |
| `run_reference_offset_follow_goal` | @bug: mask is not set when unk1000[0] has just run out; test_single_actor_goal_interruption_mask gets what the register held |
| `run_room_wander_follow_goal` | The partner's step to the player: starts for a place in its own room, or for the player's nearest place from another room; walks there, giving up when the ... |
| `maintain_reference_interaction` | Following step toward the first player, by unk100B: 0 (and others) while the status 8 holds, 1 while that player is in action 0x30 with flag 0x1000000, 2 while ... |
| `run_single_actor_timed_local_wander_goal` | Thinking step: wait, walk to another of the room's places (not unk100C), and repeat until the step's time (unk1000[1]) is used up or something calls for ... |
| `turn_actor_toward_reference_actor` | While in our room (not action 0x3B): turns until it faces away enough from player 0 |
| `Partner_StepWhileDown` | Thinking step while down (action 0x3B): every 180 frames (first after 10) Partner_QueueAdLib 2, then 3 |

### [following_and_waiting_f2.c](following_and_waiting_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `run_partner_go_to_place_step` | The thinking step towards the place it stands at: heads there, waits near it, and ends when Partner_ShouldEndFightStep allows |
| `run_partner_beside_lead_step` | The partner's step beside the lead: while what the lead does matches unkFFC[3], goes to him, remarks on arriving and waits there up to 300 frames |

### [going_to_other_rooms.c](going_to_other_rooms.c)

| Function | What it does |
|---|---|
| `Partner_EnterOrLeaveRoom` | A partner entering (in our scenario's room) or leaving the room; mode 1 also resets its AI (Script_StartPartnerThread) |
| `advance_off_room_waypoint_timer` | The moving step: waits the move's frames (estimate_actor_travel_units) out, arrives on unk101C's point at unk100E, and for a door (unk1054 4, 5, 8, 9, 11, 12) ... |
| `Partner_SetActionForMoveStep2` | Sets the action that goes with moving step 2 (by unk1054's low byte) |
| `RandBelow` | A random number below n (0 when n is) |
| `apply_room_transition_effects` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Partner_StartWalkToLink` | Asks Partner_ListReachableLinks8 for a way from the nearest place; moves to the link it gives (1: no way) |
| `WayValue` | Written this way so it rebuilds the original exactly; the game plays the same |
| `lookup_policy_value` | The value in column col for (a, b) under key; 0 when there is none |
| `classify_single_node_reverse_edge_action` | What the way into place of room is: 4, 5, 8, 9 or 11 from the ways of the places it leads to, else by its switch; -1 when nothing |
| `Partner_TakeWayToRoom` | Takes the way from the partner's place by what it is (classify_single_node_reverse_edge_action: 4 and 5 doors, 8 and 9 passages, 11 a pair of places): how 1 ... |

### [helping_the_player.c](helping_the_player.c)

| Function | What it does |
|---|---|
| `Partner_TakeOfferedItem` | The partner takes an item the player offers it (the player in motion kind 0x15): walks within 80 of the player and, when admit_single_inventory_item finds room ... |
| `run_owned_item_reference_goal` | Thinking step bringing the player the item unk108C: within 80 of it, holds it out (movement 9), giving up after 0x96 frames or when the player, the room or the ... |
| `request_reference_facing_669340` | Fetching step: (0) goes to the first player while it faces it, until Char_StartPickUp stops asking for item unk1090, (1) once the item's owner isn't that ... |
| `Partner_PickHealingItem` | Which item the partner obj (a medic, 7) would use on player: its own healing item (slot 0x1C, item 0x131) when the player is in danger with health under that ... |
| `request_reference_facing_669270` | Moving step: admit_item_action_24_and_put_away_hand (action 0x15) facing player 0 |
| `run_single_reference_request_6694c0` | Moving step: Char_UseItemOnCharacter on player 0 (action 0x12) with Partner_QueueAdLib 0xC |
| `run_char_reference_item_goal` | The partner's step following the player: walks to it while it can (Partner_PickHealingItem), waits near it (within 80) for 300 frames and gives up; 1 while ... |

### [helping_the_player_f2.c](helping_the_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `choose_partner_item_for_lead` | The item among slots the partner should pick for the lead: for characters 3 and 7 first by the lead's state (low health, status, the partner's status), then by ... |
| `pick_partner_item_for_request` | For a lead's request item (0x136, 0x137, 0x13A, 0x13C), picks the partner's item among its 0xF-0x12 (the one asked for first, an empty one at once) into \*out; ... |
| `run_partner_bring_item_step` | A computer-run partner brings the lead player an item |

### [partner_items_f2.c](partner_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_RankCapsuleShooter` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Partner_TakeItem` | Written this way so it rebuilds the original exactly; the game plays the same |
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
| `find_clear_room_node_beyond_range` | Of room's places anyone may use within the watched enemy's danger distance `which` of obj, the nearest to pos that nothing hides from it (-1: none) |
| `room_node_has_action_twelve` | Whether place `place` of room id has a way of kind 12 |
| `Dist_AtLeast` | 0 when pos is within r of to |
| `Partner_FindChosenZone` | The room's zone that resolve_actor_applicable_room_condition's choice n names (by unk3F, + 1); NULL if none |
| `find_region_for_actor_condition` | The same among zones[0..n) |
| `get_single_room_node_count` | How many places room id has |
| `choose_weighted_admitted_room_node` | A place of room `room` to go to (not `not`; with check 1 only ones find_single_cross_room_link_by_triplet allows) that the partner can reach, picked at random ... |
| `copy_single_room_node_xyz` | Place `place` of room id's: its point |
| `sort_nearest_active_room_nodes` | The nearest place of the room (for who, any when &lt; 0) to pos; with flags & 1 the nearest that test_nav_segment_collision says is free to reach |
| `find_group_zero_node_with_segment_filter` | Finds the nearest active room nodes of group 0 to a position, keeping only those with a segment (flag 1, plus flag 2 when how is 1) |
| `find_nearest_group_zero_room_node` | Finds the nearest active room nodes of group 0 to a position (flag 2 added when how is 1) |
| `test_nav_segment_collision` | Whether the way from `from` to `to` (10 up, `to` 20 up) is blocked by something other than the kinds a partner can pass (hit gets what it hit) |
| `estimate_actor_travel_units` | How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row (rows 0-6 also by unkB9B); half as many while gOptionsHalfRate |
| `collect_actor_current_or_forward_regions` | collect_matching_region_objects at a point by the partner (by its action: where it stands, or ahead) |
| `collect_matching_region_objects` | The zones (on, and not unk3D) at pos (kind 0x85: at the partner; 0x80/0x81 within r) whose top is near pos's height, into out by priority (unk32); how many |
| `select_position_node_query_mode` | The place (of the room's, for id unk1E2) at pos: by mode 2, 1 or (0) as the partner's state says |
| `find_chained_action_twelve_neighbor` | The place after place's first way on, along its kind 12 way; -1 when there is none |
| `get_actor_destination_node` | The place the partner heads for: its own in this room, else the link's (unk10AA) |
| `copy_actor_destination_xyz` | That place's position |

### [talking_f1.c](talking_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Partner_QueueAdLib` | Queues the ad-lib for a situation, by the chance (in 100) for the partner's character |
| `Partner_RollObeyAdLib` | Written this way so it rebuilds the original exactly; the game plays the same |

### [talking_f2.c](talking_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_RollObeyAdLib` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Partner_QueueAdLib` | Queues the ad-lib for a situation |
| `Partner_QueueAdLibEntry` | Written this way so it rebuilds the original exactly; the game plays the same |

### [using_items.c](using_items.c)

| Function | What it does |
|---|---|
| `find_single_carried_item_id_by_type` | The item slot (in the character's four, 0xC84) holding item id; character 6 asks Char_FindItemSlot |
| `combine_inventory_pair` | Combines item slots a and b (Item_Combine): 2 used a up, 3 used b up (then dropped from the partner, Char_LetGoOfItem) |
| `flatten_single_actor_carried_item_ids` | File 2 clears the max slots first |
| `combine_preferred_pairs_and_stacks` | The partner tidies its items: refills each of D_0083A238's from D_0083A228's, then merges pairs of part-full stacks that combine (Item_GetCombineKind 3) |
| `combine_char_specific_items` | Written this way so it rebuilds the original exactly; the game plays the same |
| `service_inventory_combinations` | Combines the partner's items by preferred pair, by stack and by character (File 2 also reloads what it carries) |
| `use_status_recovery_items` | Request 2's second pass: the partner uses item 0x137 when bleeding, a cure when poisoned (0xBA0 & 1), item 0x138 or (unhurt otherwise and its health low) a ... |
| `use_percent_recovery_items` | Request 2's third pass: while its health is under its character's share, the partner uses healing items (0 from Item_UseOnCharacter stops it) |
| `single_inventory_refresh_main_thunk` | Tidies the partner's items |
| `service_inventory_auto_actions` | Request 2: the partner looks over its items (four passes) |
| `Partner_StepUseItem` | Thinking step: the same with Char_StartUseItem and motion 0x17, without apply_actor_steering_flags |
| `func_007DB970` | File 2: as Partner_StepUseItem, for weapon 0x3F |
| `Partner_StepCombineItem` | Moving step: combines item wantItem with the one at itemPlace (combine_items; action 0x1C), pressing button 0x10 once should_stop_item_partner_action agrees |
| `Partner_StepEquipItem` | Moving step: takes unk1090 in hand, then step 0 |
| `Partner_StepReload` | Moving step: apply_item_partner_operation with unk1090, then step 0 |
| `change_single_actor_current_item` | Takes item in hand: puts the old one back, makes the new one ours and loads its weapon |
| `should_stop_item_partner_action` | Whether to switch weapons: nothing usable in hand, or the enemy within the character's range |
| `apply_item_partner_operation` | ItemSlot_MovePairQuantity of the item in hand with item; 3 also runs Char_LetGoOfItem |
| `DoneVal` | Written this way so it rebuilds the original exactly; the game plays the same |
| `repeat_item_operation_bounded` | Runs Item_UseOne on the item in hand up to n times (2: the item is used up); 1 when it did anything |
| `combine_item_with_partner` | Combines item with at (ItemSlot_CombinePair; 2: its owner gives it up first); 1 when it did, noted in unkD92 |

### [using_items_f2.c](using_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `can_partner_use_item_entry` | Whether item entry e can be used here: not a kind with unk16 while unk28 is 0, nor entry 0x54 in stage 6 |
| `load_partner_carried_items` | For each of the four items on the partner (unkC84) other than the one in hand: loads the first of 0x101-0x105 its kind (0x18-0x1B) allows |
| `choose_partner_item_to_load` | The item the partner should load: choose_partner_item_for_lead's (while talk state 2) or the one of its own (below 0x190) with the most ... |
| `func_007EE0E0` | Of D_00725530's row, which of four columns is greatest for p's id (Char_FindItemSlot 0x19E on) |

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
| `select_policy_task_random` | Picks the next thinking step by the character's odds (the facing row when mode is 1 and the watched character looks our way): task 50 (moving reason 1), or ... |
| `Partner_StepFireWeapon` | The attack step (sub-step unk1008[2]): holds button 0x400, presses 0x800 when ready, then by what is in hand (Partner_ClassifyHeldItem) 0x20 or 0x10, and keeps ... |
| `single_target_within_descriptor_reach` | Whether the watched character (unk1068) is within reach: 100 for Partner_ClassifyHeldItem's 1, else the weapon's reach (at least 200 for character kind 0x13; ... |
| `Partner_ClassifyHeldItem` | What the partner can do with the item in hand: 0 nothing in hand, or one with a count (unk24) left; else 1 for characters 0 and 3, 2 for the others |
| `select_single_empty_record_fallback_task` | When Partner_ClassifyHeldItem gives 2: task 200, moving reason 2 |
| `Partner_FindReloadItem` | Which carried item reloads weapon w: the fullest ammunition that holds more than the weapon does, else the fullest box that combines with it; File 2 lets ... |
| `get_single_inventory_priority_byte` | How good the item in slot is to the partner in hand (lower better, 0xFF never): breakable ones by what's left of them, others by D_00839D50's tables of id and ... |
| `Partner_PickWeaponToReload` | With its enemy out of gPartnerKeepRange's range: the best (get_single_inventory_priority_byte) of the partner's other weapons that can be loaded ... |
| `Partner_ChooseWeapon` | The weapon the partner should hold (the best get_single_inventory_priority_byte ranks of the weapons it has, not 0x135 or 0x20) into \*item: 1 to change to it, ... |
| `get_single_item_signed_policy_score` | The bonus for the item in hand: by its class (ItemSlot_TestFlags 0xF000) and count; 5 with nothing |
| `get_item_priority_no_actor` | get_single_inventory_priority_byte's score of weapon item (0xFF: none or no weapon) |
| `sum_compatible_item_quantities` | The rounds the partner carries that go with item (Item_GetCombineKind 1 or 12) |
| `select_index_by_compat_priority` | The best weapon among items (not 0x135, 0x20): those with weapon flag 0x10 first; -1 when none |
| `select_single_mask_one_index_by_priority` | The best weapon among items (not 0x135, 0x20) by get_single_inventory_priority_byte; -1 when none |
| `select_mask4_index_by_priority` | The best of items with flag 4 by get_single_inventory_priority_byte; -1 when none |
| `select_single_nonempty_mask_c02_index` | The best loaded one of items with flags 0xC02 |
| `select_single_mask_218_index_by_priority` | The best of items with flags 0x218 |

Made by `tools/signs.py`.
