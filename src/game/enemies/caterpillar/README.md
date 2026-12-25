# Caterpillar

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **caterpillar**

**This folder:** Giant caterpillar (type 10).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data_f1.c](action_data_f1.c)

**File 1 only.**

### [action_data_f2.c](action_data_f2.c)

**File 2 only.**

### [caterpillar.c](caterpillar.c)

| Function | What it does |
|---|---|
| `Identity_F32` | Hands back the number it is given |
| `Caterpillar_RunMoveAction` | Action 1 (moving about) |
| `Caterpillar_IdleStep` | Action 1, step 0: the caterpillar idles until its timer runs out, then picks what to do next |
| `Caterpillar_PlayMotionChain` | Action 1, step 1: the caterpillar plays a short chain of motions, one after the other, then picks what to do next |
| `Caterpillar_StartIdle` | Sets the caterpillar's timer to 2, 3 or 5 seconds at random (D_0023A8D8) and starts the idle motion (motion 0) unless it is playing already |
| `Caterpillar_SpitShot` | Action 2: the caterpillar spits at a near target |
| `Caterpillar_RunCrawlAction` | Action 5 (crawl at its target): runs the current step |
| `Caterpillar_CrawlToTarget` | Action 5, step 0: the caterpillar crawls at its target (motion 4), turning toward the target's place |
| `Caterpillar_ChooseMoveStep` | Picks the caterpillar's next step of action 1 (moving about) at random: idle (4 in 16), a chain of motions (6 in 16) or wait-crawl-rest (6 in 16), from ... |
| `Caterpillar_ChooseAction` | Picks what the caterpillar does once it has found a target, at random from D_006D74C0 (four bytes a choice: action, step, not used, and the "busy" mark ... |
| `Caterpillar_ChooseNearAction` | Picks what the caterpillar does when its target is close, at random from D_006D7500: the spit (action 2) ten times in 16, else a chain of motions or an idle ... |
| `Caterpillar_IdleIfNotRoomOwner` | Online, one machine runs each enemy and the others copy it |
| `Caterpillar_ApplyLocalDisplacement` | Moves the caterpillar by its slide (the CatView slip at 0xCD8), turned the way it was hit: the slip is measured from the caterpillar, and its tilt angles with ... |
| `Caterpillar_TellOthersOfAction` | In an online game, sends the other players the message the caterpillar set this frame (tellOthers; 0 is none) |
| `test_byte_is_one_or_five` | Answers 1 when the pose another player's machine sent for this enemy goes back to action 1 (moving about) or 5 (crawl at the target); else 0 |
| `Caterpillar_BeginGlide` | Puts the caterpillar in action 7, the glide to the pose another player's machine sent, from its first piece |

### [caterpillar_f1.c](caterpillar_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Caterpillar_Update` | Runs the giant caterpillar for one frame: everything it does on screen starts here |
| `Caterpillar_GlideToSentPose` | Action 7: online, the caterpillar glides to the pose another player's machine sent, over 20 frames, playing its crawl motion |
| `Caterpillar_Init` | Action 0: sets the giant caterpillar up when it comes into the room |
| `Caterpillar_ChooseNext` | Ends the caterpillar's current move and picks the next (Caterpillar_ChooseMoveStep) |

### [caterpillar_f2.c](caterpillar_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Hands back the number it is given |
| `Caterpillar_Enter` | Action 0 (set up): runs the current step (the step table jtbl_249FB0, still in asm) |
| `Caterpillar_RunAction6` | Action 6 (hang hidden, then appear): runs the current step |
| `Caterpillar_WaitThenAppear` | Action 6, step 0: the caterpillar hangs hidden until its set is let loose, waits out the set's start delay, then comes out (motion 0xA, then 0x10) and picks ... |
| `Caterpillar_RunMoveActionF2` | Action 1 (moving about): runs the current step (step_tables_f2.c, jtbl_0073C600) |
| `Caterpillar_ShouldDropTarget` | Whether the caterpillar should let go of its target (gCaterpillarTarget) |
| `Caterpillar_CanKeepTarget` | The other side of Caterpillar_ShouldDropTarget: whether the caterpillar may keep its target |
| `Caterpillar_ClimbAway` | Action 1, steps 3 and 4: the caterpillar climbs up and away |
| `Caterpillar_StartMoveStep4` | Starts action 1, step 4 (climb away), facing its saved heading (unkD78) |
| `Caterpillar_IsGoalSavedPoint` | Whether the caterpillar's goal is its saved point (unkD30, the route point Caterpillar_SetGoalToNearestNode keeps) |
| `Caterpillar_IsInZBandAtHeading` | Whether the caterpillar faces within 45 degrees (0x2000) of its saved heading and stands between z 1475 and 1505 |
| `Caterpillar_Attack` | Action 2 (attack): runs the current step (step_tables_f2.c, jtbl_0073C630) |
| `Caterpillar_AttackSingle` | Action 2, steps 0 and 1: a single blow (step 0 motion 0xD, step 1 motion 0x12) |
| `Caterpillar_AttackDouble` | Action 2, steps 5 and 6: a double blow, motion 0xD then 0x12 (step 6 the other way round) |
| `Caterpillar_LungeAttack` | Action 2, step 4: a lunge |
| `Caterpillar_NoHurtStep` | Action 3, step 0: does nothing (a hurt step that is never filled in) |
| `Caterpillar_KnockedDown` | Action 3, step 3: the caterpillar is knocked down |
| `Caterpillar_Die` | Action 4: the caterpillar dies |
| `Caterpillar_Hide` | Action 8: the caterpillar is hidden and out of play: not drawn, not moved, nothing can hit it |
| `Caterpillar_StartGlide` | Puts the caterpillar in action 7, the glide to the pose another player's machine sent, from its first piece |
| `Caterpillar_GlideToSentPose` | Action 7: online, the caterpillar glides to the pose another player's machine sent, over 20 frames, so both machines show it in the same place |
| `Caterpillar_IsInPlay` | Whether the caterpillar is in play: in any action but 0 (set up) and 4 (dying) |
| `Caterpillar_FindPlayerToCatch` | Looks for a player the caterpillar can catch |
| `Caterpillar_TryMoveAtTarget` | When its target is in a narrow view straight ahead (0x71C, 10 degrees), the caterpillar starts crawling after it: action 1, step 2 (Caterpillar_ChaseTarget) ... |
| `Caterpillar_TryCloseAttack` | A close attack: on the machine that runs it, with its target within 200 and unkD7C not 0, the caterpillar attacks 5 times in 16 (a roll from 0 to 15 above 10) |
| `Caterpillar_ChoosePatternMove` | Picks the caterpillar's next move at random from one of four patterns (D_0073C790, move_choices_f2.c): it copies the move's four act bytes, starts the step at ... |
| `Caterpillar_ChooseMove` | Picks the caterpillar's next move at random from D_0073C890 (every entry there is action 1, step 1): it copies the action, step and piece, starts the step at ... |
| `Caterpillar_ChooseMoveFromTable2` | Picks an attack at random from D_0073C8D0: action 2, step 2 eleven times in 16, else step 4 (the lunge) |
| `Caterpillar_CanGoForPlayer` | Whether the caterpillar can go for its target: not while its interest in the target is under 250, and not while it is setting up (action 0), hurt (action 3), ... |
| `Caterpillar_SetMotion` | Starts one of the caterpillar's motions (a row of its motion table, D_0073C524: six bytes a row, the first two the animation's number), from frame "start", ... |
| `Caterpillar_IsPlayerNearAfterFrame` | Whether any player in the game is within 400 of the caterpillar, once its motion has reached "frame". The attacks and climbs use it to end a motion early when ... |
| `Caterpillar_PickByMotionFrame` | Answers a number by how far animations 0x78 and 0x79 have played: frame 32, 54 and 122 split each into four parts with a number each |
| `Caterpillar_PickByMotionFrameKind` | As Caterpillar_PickByMotionFrame, for the crawl (animation 0x6E) and kind 5 or 6: frame 26, 54 and 126 split it |
| `Caterpillar_UpdateBodyTwist` | Turns the caterpillar's body: one bone of its model (the byte at 0xD55 names it) by the three angles at 0xD44 |
| `Caterpillar_PickWaitValue` | Picks one of four values at random for a wait record (every other byte of "values") and turns it on with a 2-frame timer |

### [caterpillar_chase_f2.c](caterpillar_chase_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `show_itself` | The caterpillar of the first variant (def 0) can be touched again and plays sound 0x92 |
| `start_crawl_motion` | Starts its chase motion (motion 3), or moves it on by one frame when it is playing already |
| `stop_crawling` | Stops the chase: piece 3 (slow down and rest), motion 4 |
| `next_route_node` | Goes on to the next point of its route to the target, with 10 seconds (600 frames) to reach it |
| `measure_goal_distance` | How far the caterpillar is from its goal, measured across the floor (height left out) |
| `Caterpillar_ChaseTarget` | Action 1, step 2: the caterpillar crawls after its target |

### [caterpillar_choose_next_f2.c](caterpillar_choose_next_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_ChooseNextF2` | Gives it its shapes back and has it choose: going away when it lost much health, an attack to the side its target is on, or the next move of its pattern |

### [caterpillar_crawl_f1.c](caterpillar_crawl_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Caterpillar_StepMotionAndWait` | Moves the caterpillar's animation on by one frame and answers whether the motion is over |
| `Caterpillar_IsNearSavedTarget` | The caterpillar's check before it glides to the pose another player's machine sent (online) |
| `Caterpillar_CrawlAlongRoute` | Action 1, step 2: the caterpillar crawls along its route (motion 4) toward its goal for 4 to 10 seconds, and stops when it gets within 30 of its target |

### [caterpillar_dives_f2.c](caterpillar_dives_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_TurnRound` | Turns round on the spot, to one side in step 7 and to the other in step 8 |
| `Caterpillar_DiveAndComeUp` | Dives into the floor where it stands, then comes up ahead, turning towards its goal on the way |
| `Caterpillar_WaitThenComeOut` | Hides until its set is let out and its wait is over, then comes out into the room |
| `Caterpillar_RiseAndLunge` | Rises before its target and throws itself at it |

### [caterpillar_flinch_back.c](caterpillar_flinch_back.c)

| Function | What it does |
|---|---|
| `Caterpillar_WaitAndDropIn` | Action 6: the caterpillar hangs hidden until its set is let loose, waits out its delay, then drops to the floor, lands (motion 15) and starts moving about |
| `Caterpillar_FlinchBack` | Action 3: the caterpillar flinches from a hit (motion 6) and slides back from the blow, then picks what to do next |
| `Caterpillar_DieAndShrink` | Action 4: the caterpillar dies |
| `Caterpillar_TakeHit` | Takes a hit that landed on the caterpillar: it loses the hit's damage and starts dying (action 4) |
| `Caterpillar_WaitCrawlAndRest` | Action 1, step 3: the caterpillar idles for a while, crawls along its route toward its goal, and rests again when it gets within 30 of its target |

### [caterpillar_long_crawl_f2.c](caterpillar_long_crawl_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_CrawlFarAlongRoute` | Action 1, step 8: after it climbed away, the caterpillar crawls a long way along its route, point to point, turning on the spot when the next point is not ahead |

### [caterpillar_routes_f2.c](caterpillar_routes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `keep_chasing` | Keeps it running after its target: starts the motion, with its cry, or lets it go on |
| `Caterpillar_CrawlAlongRoute` | Crawls to its goal from one nav node to the next and looks for a target on the way |
| `Caterpillar_CrawlAfterTarget` | Goes after its target, round what is in the way |
| `Caterpillar_RunToSpot` | Runs to a spot by the nav nodes |

### [caterpillar_saved_pose_f2.c](caterpillar_saved_pose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_SetGoalToNearestNode` | Makes the route point nearest the caterpillar (in route group 2) its saved point: the point's number goes to nextNode and unkD86, its place to unkD30, and its ... |
| `Caterpillar_MeasureSavedPoseDistance` | The caterpillar's check before it glides to the pose another player's machine sent (online) |

### [caterpillar_set_motion_f1.c](caterpillar_set_motion_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Caterpillar_SetMotion` | Starts one of the caterpillar's motions (a row of its motion table) on every animation layer: from frame "start", blending in from the old motion over "blend" ... |

### [caterpillar_start_and_update_f2.c](caterpillar_start_and_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_InitF2` | Sets the caterpillar up: its first target, its nav nodes for the room, and the action it starts with |
| `Caterpillar_UpdateF2` | Runs the caterpillar for a frame: its target, a hit, its action, how it moves, bleeds, turns its head and tilts to the floor, and tells the others when its ... |
| `Caterpillar_TurnHitPart` | Lets the part of its body that was hit give way to the blow, then come back over some frames |

### [caterpillar_tilt_f2.c](caterpillar_tilt_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_TiltToFloor` | Tilts the caterpillar to the floor under it: what the player sees is its long body lying along a slope, and its front bending while it rears up (animations ... |

### [caterpillar_wait_and_hurt_f2.c](caterpillar_wait_and_hurt_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Caterpillar_WaitThenRaise` | Action 1, step 7: the caterpillar waits two seconds in motion 3, then rears up (motion 4) and picks its next move |
| `Caterpillar_WaitBeforeNextMove` | The caterpillar idles (motion 0) for a second, then picks its next move |
| `Caterpillar_RunHurtAction` | Action 3 (hurt): marks its room record (0x10: the set's timer runs), keeps who hit it, and runs the current step (step_tables_f2.c, jtbl_0073C660) |
| `Caterpillar_ReactToHit` | Action 3, steps 1 and 2: the caterpillar reacts to a hit (motion 0x16) |
| `Caterpillar_IsPathBlocked` | Whether a wall stands between the caterpillar and its target (grid 0 of the room's walls) |
| `Caterpillar_WaitIfNotRoomOwner` | Online, one machine runs each enemy and the others copy it |
| `Caterpillar_IsRoomOwner` | Whether this machine runs the caterpillar (Enemy_IsRunByThisMachine) |

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

### [hit_shapes_f2.c](hit_shapes_f2.c)

**File 2 only.**

### [move_choices_f2.c](move_choices_f2.c)

**File 2 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
