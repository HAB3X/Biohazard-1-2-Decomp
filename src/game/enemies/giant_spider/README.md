# Giant spider

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **giant spider**

**This folder:** Giant spider (type 7).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [giant_spider.c](giant_spider.c)

| Function | What it does |
|---|---|
| `advance_actor_6cf0c0_idle_wait` | Plays the idle motion, counts down the actor's wait and reacts when a target appears |
| `advance_actor_6cf0c0_random_direction` | Plays a turning motion and turns the actor a fixed step each frame, then chooses its next state when the wait ends |
| `interpolate_actor_6d_to_cached_pose` | Slides the actor to its saved position and heading in 20 frames while it plays motion 1, then goes back to its saved action |
| `dispatch_actor_6d_primary_two` | Runs the handler for the actor's current substate |
| `func_0069DEA0` | While the actor has a target, plays motion 9, then chooses its next peer interaction; at frame 16 spawns an effect from the model |
| `advance_actor_6d_descriptor_eleven` | While the actor has a target, plays motion 0xB, then chooses its next peer interaction; at frame 30 spawns an effect from the model |
| `choose_actor_6d_random_primary_one_substate_candidate` | Saves the actor's state and puts it in action 1 with a random substate: 0 to 2, but only 0 or 1 when it was in substate 2 |
| `randomize_actor_6d_phase_b` | In action 1, substate 2, sets the actor's phase byte to a random 0 or 1 |
| `init_action_wait_timers` | Clears the action timers of a 6D actor and arms the wait of state 1 (a random time by its step), then rolls the second phase |
| `compute_actor_6d_target_heading` | The same for the other kind of enemy, with its own two axes |

### [giant_spider_f1.c](giant_spider_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `dispatch_actor_6cf0c0_primary_one_route` | Action 1 |
| `func_0069D250` | Action 1, step 1 |
| `dispatch_actor_6d_primary_three` | Action 3 |
| `func_0069E430` | Action 3, step 0 |
| `dispatch_actor_6d_primary_four_and_descriptor_fifteen_response_candidate` | Action 4 |
| `func_0069EA80` | Action 4, step 0 |
| `advance_actor_6d_descriptor_seventeen` | Action 4, step 1 |
| `advance_actor_6d_zero_health_descriptors` | Action 4, step 2 |
| `advance_actor_6d_descriptor_sixteen` | Action 4, step 4 |
| `advance_actor_6d_zero_health_two_motion` | Action 4, step 5 |
| `consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90` | Turns its matrix as the spider is turned (with the wall or ceiling it holds on to, when it does), moves it by its own and the outside movement stored for this ... |
| `snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0` | Keeps it on its wall: looks 100 units into the wall and moves it onto the point hit, when that has bits 0 and 20 of its kind set |
| `test_forward_trace_clear` | Scenario 0x29 only: whether a spider on the ceiling that has no route point comes, within 130 units, to a surface with bit 0 of its kind set but not bit 20 |
| `select_actor_6d_base_motion` | Starts the motion of a spider that has just been set up: 0x15 in action 4, step 2, 0x14 in its other steps, else 0 |
| `derive_actor_6d_ballistic_timer` | Starts a jump: keeps its speed and gravity and sets unkE to how many frames it takes to come down h below |

### [giant_spider_f2.c](giant_spider_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `dispatch_actor_6cf0c0_primary_one` | Action 1 |
| `f2_func_006AD690` | Action 1, step 3 |
| `turn_actor_6cf0c0_toward_peer_until_bearing_or_timer_threshold_candidate` | Action 1, step 5 |
| `func_006AE560` | Action 3 |
| `func_006AEBE0` | Action 4 |
| `func_006AEC20` | Action 4, step 0 |
| `func_006AECE0` | Action 4, step 1 |
| `func_006AEFA0` | Action 4, step 4 |
| `choose_actor_6d_random_primary_one_substate_candidate` | Starts action 1 at a random step: 0 to 2, or 0 or 1 after step 2 |
| `randomize_actor_6d_phase_b` | Picks the side to turn to (act[3]) in action 1, step 2 |
| `snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0` | Keeps it on its wall: looks 100 units into the wall and moves it onto the point hit, when that has bits 0 and 20 of its kind set |
| `select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate` | Starts a motion, blending into it over 5 frames in action 1 (except from 2, 3, 5, 0xC, 0x11 and 0x16) |
| `derive_actor_6d_ballistic_timer` | Starts a jump: keeps its speed and gravity and sets unkE to how many frames it takes to come down h below |
| `func_006B1770` | Builds its tilt from the surface it holds on to and moves it for this frame |

### [giant_spider_2.c](giant_spider_2.c)

| Function | What it does |
|---|---|
| `select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate` | Starts a motion, blending into it over 5 frames in action 1 (except from 2, 3, 5, 0xC, 0x11 and 0x16) |
| `save_actor_6d_state_and_initialize_requested_action_candidate` | Starts an action at a step |
| `select_actor_6d_classified_response_state_from_alignment_and_health_candidate` | Starts what follows a hit that takes it down |
| `select_actor_6d_descriptor_one_for_modes_one_or_four_candidate` | Starts its walking motion (1) for k 1 or 4, else its standing one (0) |
| `select_actor_6d_unclassified_response_state_with_health_fallback_candidate` | Starts what follows a hit |

### [giant_spider_3.c](giant_spider_3.c)

| Function | What it does |
|---|---|
| `advance_actor_6d_descriptor_fourteen` | Starts motion 0xE, then moves the actor to action 4, substate 4 or 5 by its health when the animation ends |
| `advance_actor_6d_descriptor_twelve` | While the actor has a target, plays motion 0xC with a contact descriptor, then chooses its next peer interaction state |

### [giant_spider_4_f1.c](giant_spider_4_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_actor_6cf0c0_descriptor_zero` | Starts motion 0 on its first phase and, once its countdown ends, picks the actor's next interaction state |
| `advance_actor_6cf0c0_target_locomotion_and_limited_yaw_candidate` | Chases the target in motion 1, turning at most 0x16C units a frame, until the countdown ends or the target is close enough; a blocked path ahead moves the ... |
| `turn_actor_6cf0c0_toward_peer_until_bearing_or_timer_threshold_candidate` | Turns the actor toward its peer at a fixed speed until the bearing is nearly ahead or its timer ends |

### [giant_spider_5_f2.c](giant_spider_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006AD350` | Action 1, step 1 |
| `func_006AD730` | Action 1, step 4 |
| `func_006AE5C0` | Action 3, step 0 |
| `func_006AEDB0` | Action 4, step 2 |
| `func_006AF070` | Action 4, step 5 |
| `func_006AFCB0` | Moves the spider by its motion's movement this frame, turned and scaled as the spider is, and tilted with the wall or ceiling it holds on to |

### [giant_spider_6_f2.c](giant_spider_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006B1420` | Starts motion 0x14, 0x15 or 0 by the actor's action |

Made by `tools/signs.py`.
