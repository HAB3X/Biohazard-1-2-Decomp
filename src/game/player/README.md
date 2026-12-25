# Player

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **player**

**This folder:** The players' characters: moving, getting hurt, struggling free, pushing things.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [commands/](commands) | Starting, refusing and cancelling a character's actions | 80 |
| [hurt/](hurt) | Falling, getting up, being shoved and dying | 38 |
| [motion_events/](motion_events) | Sounds, attacks and effects that go with each character motion | 96 |
| [movement/](movement) | Standing, walking, running, turning and aiming from the controls | 82 |
| [push_and_scripted/](push_and_scripted) | Pushing objects, holding and releasing others, scripted walking | 103 |
| [struggle/](struggle) | Breaking free of a grab (button mashing) | 41 |

## Files here

### [action_tables_f1.c](action_tables_f1.c)

**File 1 only.**

### [action_tables_f2.c](action_tables_f2.c)

**File 2 only.**

### [actor_start_motion_track_f2.c](actor_start_motion_track_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_StartTrackOfBank` | Starts motion `id` of a set on one track, in the first or the second set of tracks: its length, where it starts over, and its first pose |

### [aim_action_checks_f2.c](aim_action_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Strike_GetEndFrame` | The frame up to which a new press goes on with the blow |
| `Char_CheckNextBlow` | While it strikes: a press at the right time goes on with the next blow, one too early or too late spoils it |
| `Char_CheckAimStep` | Runs the check that goes with the step of action 2 |

### [aim_and_strike_checks_f2.c](aim_and_strike_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_step` | Starts a step of an action |
| `Char_CheckReadyWeapon` | From a weapon held ready: an automatic one (flag 8) is lowered when its button is let go or it is empty; else what the weapon does next |
| `Char_CheckAimTurnLeft` | While aiming and turning left: fire, step, aim at another target, reload while moving, or stop turning |
| `Char_CheckAimTurnRight` | Char_CheckAimTurnLeft for turning right |
| `Char_CheckNextStrike` | After a strike: the button pressed in time makes the next one follow, pressed at another time spoils it |

### [bitten_by_pattern_f1.c](bitten_by_pattern_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_BittenByPattern` | Action 5, step 16: the enemy catches the character from the front or the back; once it is ready the character is hurt with one of two motions after another, as ... |

### [char_action_steps_f2.c](char_action_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Lets the character stand again, its motion blended in over so many frames |
| `Char_StepHitTurned` | Motion kind 0x90: hit, the character turns its back to who hit it and staggers |
| `Char_StepToDoorAndOpen` | Motion kind 0x31: the character steps to its spot at a door, opens it and goes on with action 0x81 |
| `Char_StepWaitAtDoor` | Motion kind 0x32: the character holds a door until it is let go |
| `Char_StepStunned` | Motion kind 0x45: stunned for a time, longer by the low bits of its fourth action byte, then it falls the way the top bit says |
| `Char_StepScriptedStand` | Motion kind 0x46: the character puts its item away and plays the motion of its group until something else starts |

### [char_checks_f2.c](char_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_GetSideOfRange` | Which side of the range ahead of t (width wide) the character is on: 0 inside it, 1 past its positive end, 0xFF past its negative end |
| `Char_StepStandingReady` | A character standing ready: a player first looks for something to do in its zones |

### [char_death_and_door_walk_f2.c](char_death_and_door_walk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_RunDeathAction` | Runs action 4, dying or leaving the game: lets go of everything, notes it for the end screen, and runs its step |
| `Char_StepWalkOnFromSpot` | Motion kinds 0x38 and 0x40: goes to its spot, waits as long as the door asks, then walks on for so many units |
| `Char_StepTakeHoldToPush` | Motion kind 8: takes hold of a thing of the room to push it, while the thing is still there |
| `Char_CheckTakeItemStep` | Step 0x24's check: turns by the stick and, on the button, takes the item; online it asks the server and waits for the answer |
| `Char_TakeIfNearer` | Whether p is nearer than `best` in the same room and fit for what is asked (`how`): then its distance becomes `best`. Returns p, or NULL |

### [char_door_spot_steps_f2.c](char_door_spot_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `Char_GetBlendByCondition` | How long a motion is mixed in, by the condition |
| `Char_StepThroughSlidingDoor` | Steps 0x71 to 0x73: goes to the door's spot and opens it, sliding it or swinging it, with a motion |
| `Char_StepTurnRoundAtDoor` | Step 0x1D: goes to the door's spot and goes through two motions there, which turn it round; one of three pairs by `act[3]` |
| `Char_StepTurnAsideAtDoor` | Steps 0xCE and 0xCF: goes to the door's spot, goes through three motions there, which turn it by a quarter to one side, and goes on with step 0xCD |

### [char_falls_and_wall_steps_f2.c](char_falls_and_wall_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_step` | Starts a step of an action |
| `Char_FallByHitSide` | Falls to the side the hit came from: at no health for good (a computer-run one drops what it holds), else it is knocked down |
| `Player_CollapseOfVirus` | Collapses when the virus is at its end: healed for a time in which it can only crawl, knocked down forward or back, or left standing |
| `Char_StepTurnAlongWall` | Motion kind 0x31: turns to the left or right along a wall; stops for a wall on that side, or goes on past the end of it |
| `Char_StepToSpotAndPlay` | Motion kind 0x33: goes to the spot of a door or thing and plays the motion of the action, the second set for a condition of 2 |
| `Char_StartPickUpItem` | Starts picking an item up, by hand height or from another's hands |

### [char_hang_on_enemy_f2.c](char_hang_on_enemy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceOnHoldingEnemy` | Puts a character where the enemy that holds it carries it: on another part, and another way from it, for each player |

### [char_hits_bleeding_and_head_turn_f2.c](char_hits_bleeding_and_head_turn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_GuardBlockFrontHit` | Mark in his guard: a hit from the front does a third of the damage and does not throw him, or does not move him at all |
| `Char_TakeHitByKind` | Applies hit kind `kind` to the character: health and virus from tables by difficulty, twice as much when rule bit 8 is set, and perhaps poison unless it ... |
| `Char_UpdateBleedPoison` | Updates bleeding, poison and what a room does to a character: they take health now and then, and poison ends by itself |
| `Char_TurnHead` | Turns the head bone by the angles, a step a frame, within limits that are wider upwards for character 5 (Alyssa) |
| `classify_actor_action_A2` | What a request for a new action does to steps 0xA2, 0xA3 and 0xAD: 3 it is refused, 1 it is taken, 0 it is about something else |

### [char_hold_fire_step_f2.c](char_hold_fire_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepHoldFire` | While a weapon of hold style 9 is fired: stops when it is empty or the button is let go, and sets an event flag when enemies of two types were close for long ... |

### [char_leave_shoulder_f2.c](char_leave_shoulder_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StandUp` | Has the character stand again |
| `Char_StepComeOffShoulder` | Comes down from the shoulder of the one who carried it, with some health when it had none, and stands |

### [char_pick_near_enemy_f2.c](char_pick_near_enemy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_GetMiddle` | Where an enemy's middle is: its part of that name, or its own place |
| `Char_PickEnemyInReach` | The nearest enemy within `range` that the character sees, near enough in height and to the front, and keeps its set; NULL when there is none |

### [char_place_at_door_f2.c](char_place_at_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceAtDoor` | Places a character at door `door` of the room, with the action that fits the door; `how` 5 is walking on through it |

### [char_push_checks_and_sync_f2.c](char_push_checks_and_sync_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_CheckPushAnswer` | While it waits to push a thing of the room: goes on once the others have answered that it may and the thing is free, or asks again and stands when they have not |
| `Char_CheckPushTogether` | While it holds a thing of the room: lets go with the button; waits for the others who hold it too, and then pushes or lets go by the thing's state |
| `Char_StepUseHandItem` | Step 0x24: uses the item it holds: a motion on two layers, with an effect; it is over when the item is used up |
| `Char_NeedsPeriodicSync` | Whether the others have to be told again and again where the character is: in the steps in which it moves by itself |
| `Char_PlaceInNewRoom` | Puts a character into the room that has been loaded: at its place when nobody else plays, else on with its step or back to standing |
| `Char_CheckPushWhileHolding` | What a character who holds an object does next: joins the one who pushes it already, begins to push, or lets go |
| `Char_CheckPushWhilePushing` | What a character who pushes does next: when two push, the one with the lower number leads; it lets go when the stick is let go, the object is stuck or the ... |

### [char_pushed_and_progress_f2.c](char_pushed_and_progress_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Player_StepBeingMoved` | Moves a player that another machine runs along to where that machine says it is |
| `Player_ResetProgressF2` | Starts a player's chances and virus over: the virus by character and difficulty when online, and what the scenario adds |

### [char_steps_f2.c](char_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TurnRootMoveToStick` | Turns the way a motion moves a character to where the stick points: the longer of its x and z, and no less than 1.5 times its walking scale |
| `Char_StartMotionGroup20` | Starts the motion for the commands 0x2002 to 0x2051 when it is not running yet |
| `Char_AdvanceWithAimTrack` | Goes on with a character's motion and mixes its aiming layers in by how far it aims up or down (0x2000 is all the way) |
| `Char_StepMotionKind144` | Motion kind 0x90: cannot be hit, cries out, stands still and plays its motion to the end; then Char_FallByHitSide goes on |
| `Players_GiveStartItems` | Gives every character the item it starts with, by who it is; in scenario 0x14 item 0xF comes empty |
| `Grid_FindOccupantUnder` | Finds the thing on the room's grid that a character at pos stands on: within 10 of its top |
| `Npc_StandByThenHide` | Has an NPC stand by (way 3) until our player's flag 0x02000000 is set or the NPC is done, then hides it |
| `Npc_RunPhaseHandler` | Runs the handler of the NPC's phase: one set while its record says 0, another while it says 1 |
| `Script_CallForPlayers` | Script op: calls func_7E97D0 with the op's value for one player, for all (4), or for the player of a given character |

### [char_swept_push_and_door_steps_f2.c](char_swept_push_and_door_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_StepSweptOff` | Step 0x90: is swept off by who hit it: falls into the water where there is some, else takes a hit; then gets up |
| `Char_StepLetGoOfRoomModel` | Motion kind 8: lets go of the thing of the room it pushed, and stands |
| `Char_StepHoldRoomModel` | Motion kind 8: holds a thing of the room, turned to one of its four sides, while the thing is still there |
| `Char_StepHitByOwnDoor` | Motion kinds 0x38 and 0xA: goes to a door's spot and strikes the door, which then throws it back |
| `Char_StepGoIntoHiding` | Step 0x6C: puts its weapon away and goes behind a door to hide, for 1 to 10 seconds |
| `Char_StepClimbOffRoomModel` | Motion kind 0xB: climbs off a thing of the room, with another motion for a high one, and gives its place on it free |
| `Char_StartWeaponKindMotion` | Starts a motion by the kind of weapon and the condition: the first of two (`how` 0), the second (1), or none (2) |
| `Char_KeepOffWallAhead` | Moves the character back from what stands within 200 units ahead: 41 units away from it, or 141 from a thing of the room |
| `Char_FindSideOfRoomModel` | Which side of a thing of the room is within 200 units ahead, 10 units to one side: 1 to 4, or 0 when there is none |

### [climb_and_push_steps_f2.c](climb_and_push_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepClimbOnto` | Steps 0x13 and 0x47: walks to its spot at an object and climbs over the low or the high one |
| `Char_StepClimbDown` | Steps 0x14, 0x3B and 0x41: walks to its spot and climbs down, one motion for each |
| `Char_StepClimbOntoRoomModel` | Step 0x36: walks to the object it is to climb, waits until it may when others play along, and climbs onto it; by a height of 100 or 200 units |
| `Char_StepPushRoomModel` | Step 0xB2: pushes an object, faster when someone helps; whoever comes second keeps in step with the first |
| `Char_StepLeaveLadder` | Steps 0x35, 0x5E and 0x63: climbs the rungs that are left, then steps off the ladder |
| `Char_StepLieThenGetUp` | Step 0x60: lies down when it does not yet, waits, and gets up to the side its head is at |
| `Char_StepHoldMotionUntilTold` | Step 0x2E: plays one of five motions up to a frame, waits there until it is told to go on, and plays the rest |

### [delayed_render_ramp_and_uv_sequence_f2.c](delayed_render_ramp_and_uv_sequence_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_RampAndStepSheet` | Update of a delayed effect: a scalar ramps from 0 to 1 over 60 frames after a variant-set delay, while a 2 by 4 texture sheet steps |

### [effect_release_copies_f1.c](effect_release_copies_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_RampAndStepSheet` | Update of a delayed effect: a scalar ramps from 0 to 1 over 60 frames after a variant-set delay, while a 2 by 4 texture sheet steps |

Drafts that do not match the game yet: `lookup_first_nonzero_motion_entry`.

### [fall_and_collapse_steps_f2.c](fall_and_collapse_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_StepFall` | Falls: into water, to the floor or into a pit, and gets up, swims or is gone there |
| `Char_DieFromBlowAhead` | Action 4, step 4: turns to whoever hit it, staggers and dies; a blow from behind only knocks it down |
| `Char_StepCollapse` | Goes down with no health left and lies there |

### [ground_vectors.c](ground_vectors.c)

### [held_and_dragged_f2.c](held_and_dragged_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_HeldAndDragged` | Action 5, step 13: the character is drawn to a spot in front of the enemy and turned round to face it, hurt there again and again, and when the enemy finishes ... |
| `Char_HeldAtSideOfEnemy` | Action 5, step 5: the character is drawn to a spot at the side of the enemy that caught it, hurt there again and again, and stands up when the enemy lets go |

### [held_and_struggle_steps_f2.c](held_and_struggle_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_StepThrownDown` | Motion kinds 0x27 and 0x31: is thrown down, in one of two ways, then gets up or stands again |
| `Char_RunHeldAction` | Runs action 5, being held: the step for what holds the character |
| `Char_CheckStruggleFree` | Step 0x81's check: mashing frees the character, to the side its wall leaves open |
| `Char_CheckHeldByMany` | Step 0xC8's check: a player nearby who helps, mashing, or the time running out ends it, the last by the scenario |
| `Char_AnswerHitByMotion` | Answers a hit by the motion kind the character is in: a new step for one who is held, crawls or hangs, or no health left |
| `Char_StepWaitThenLeaveDoor` | Motion kind 0x33: waits at a door for up to a minute, then goes on to the step that leaves it |
| `Char_StepPlayAtSpot` | Motion kind 0x43: goes to its spot, plays a motion with the item in its hand put away, and stands again |
| `Char_CheckLyingStep` | Step 0x4A's check of a player: what it may go on to, from nothing at all to a walk or a turn |

### [held_and_taken_away_f2.c](held_and_taken_away_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_HeldAndTakenAway` | Action 5, step 22: the character stands in front of the enemy until it is reached, then is hurt over and over; it is let go, or taken: drawn to the enemy, ... |

### [held_at_bone.c](held_at_bone.c)

| Function | What it does |
|---|---|
| `Char_HeldAtBone` | Action 5, step 4: the character is drawn under bone HOLD_BONE of the enemy over a few frames, blending in by how far it was, and hurt there; when the enemy ... |

### [held_by_dog.c](held_by_dog.c)

| Function | What it does |
|---|---|
| `Char_HeldByDog` | Action 5, step 8: a dog has jumped at the character: it falls on its back or its face, is bitten while it struggles with the dog, and gets up, kicks the dog ... |

### [held_by_enemy_steps_f2.c](held_by_enemy_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_HeldByLicker` | Step 0: turned the way a licker stands; free again, it staggers and stands, or falls when its health is gone |
| `Char_HeldFacingEnemy` | Step 2: turned to the enemy, who is told once the character is in place, and what its last movement was |
| `Char_HeldWhereItStands` | Step 6: held where it stands, bitten at each end of its motion |
| `Char_HeldFaceToFace` | Step 7: eased round to face the enemy, bitten, then pushes it away |
| `Char_HeldInWater` | Step 14: held in the water; after four bites it is dead |
| `Char_HeldAtBoneThenThrown` | Step 15: kept at a bone of the enemy, and thrown back at the end |
| `Char_HeldAtSpotOfEnemy` | Step 17: eased to a spot before the enemy or behind it, and turned as that one stands |
| `Char_HeldThenDroppedInWater` | Step 18: held as the enemy stands, then dropped into the water |

### [held_by_gamma_hunter.c](held_by_gamma_hunter.c)

| Function | What it does |
|---|---|
| `hang_from_jaws` | Puts the character in the jaws (bone 19), at an offset in their space |
| `Char_HeldInJaws` | Action 5, step 19: caught by a gamma hunter from the front |
| `Char_HeldInLeapingJaws` | Action 5, step 20: caught by a gamma hunter that leapt at it; otherwise as Char_HeldInJaws, but a hunter that is hurt before it bites lets the character go ... |

### [held_by_leechman.c](held_by_leechman.c)

| Function | What it does |
|---|---|
| `Char_HeldByLeechman` | Action 5, step 11: a Leechman has hold of the character: it is pulled into place, squeezed, and lets itself go or falls dead |

### [held_by_neptune_f1.c](held_by_neptune_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_HeldByNeptune` | Action 5, step 3: the shark has the character: it is turned round to face it, dragged along (the shark follows the character's motion) and bitten until the ... |

### [held_by_zombie.c](held_by_zombie.c)

| Function | What it does |
|---|---|
| `by_side` | Picks a number by whether the zombie holds the character from the front or from behind |
| `Char_HeldByZombie` | Action 5, step 1: a zombie has hold of the character |

### [initialize_scene_record_request.c](initialize_scene_record_request.c)

| Function | What it does |
|---|---|
| `initialize_scene_record_request` | Runs the setup for a scene record by its type |

### [interaction_marker_f1.c](interaction_marker_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `InteractionJob_QueueMarker` | Sets where the character stands and which way to face, then queues the reaction once |

### [nearness_lists.c](nearness_lists.c)

| Function | What it does |
|---|---|
| `Rel_UpdateAll` | Works out who is how far from whom, in which direction and out of whose sight: the players from each other (offline), from the enemies and from the NPCs, and ... |

### [npc_step_motion_eight_idle_f1.c](npc_step_motion_eight_idle_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_StepMotionEightIdle` | Starts movement way 8 with request 0x640 when the NPC's 0x114C flag is set, then returns to way 0 once done |

### [player.c](player.c)

| Function | What it does |
|---|---|
| `Char_GetBonePos` | Where o's bone b is (its position when it has no skeleton) |
| `Char_TurnHead` | Turns the head toward ang (x, y; limited to +-0x17FF and +-0x1FFF) over the frames left in unkBD2, a step a call, and poses the head bone (its matrix kept at ... |
| `Char_ReadHeadTurn` | The head's turn (from the skeleton's head bone) as angles |
| `Char_UpdateHeadLook` | Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on motions with 0x211 bits 0x18 it is taken as already done): 0 back to ... |
| `Char_UpdateColourFade` | Runs Char_FadeColourUp for flag 0x4000 (unkBA4), else Char_FadeColourDown for 0x8000 |
| `Net_ReportHit` | o was hit by its attacker (unkB24) on behalf of player 0x149 (or 0x14B): an online hit counts (D_00389692) and is reported (messages 7 and 8) unless both are ... |
| `Char_SetStopStatus` | o stops (unkBD0) with status 0x10000; for our own player D_003065A8 is set |
| `Player_StepHeldStill` | Our player's control step while it is held still (ST_HOLD): hidden, or shown standing (action 4, 1) |
| `Face_LinkBones` | Links the face's bones (a list ended by 0xFF) to their parents |
| `Char_LinkFace` | Links the bones of the character's face, picked by kind, costume, NPC model and the zombie form (0x54D); nothing for a character without one (0xFF) |
| `hit_cap_pk` | Copies a capsule into a hit record: end points, radius, direction (end minus start), midpoint and the radius of a sphere that bounds it |
| `hit_sphr_sphr` | Whether spheres (a, ra) and (b, rb) touch |
| `Char_StepMove` | A character's move for the frame (ours, or anyone's with D_0048BF88): the step itself (Char_MoveCollSphere, noting how far it went in 0xCF4), the floor it ends ... |
| `Identity_S16` | An s16 read into a local: the call loads it before its other arguments (as the original does) |
| `Char_GetTurnStepTo` | The turn per frame from o's heading to to over frames frames |
| `Char_SetUpPush` | Sets up o's push (0xD74 and 0xD8C over 0xD90 frames) |
| `Char_PickEndAction` | o is put down (status 0x18) with action 1 step 0x60 (sub-step step); one that is out (0x800) or held (0x143 bit 8) instead goes to action 4 (status 0x40000800, ... |
| `Char_UpdateBleedPoison` | Bleeding (0xBA0 & 1: 1 damage every 20 frames) and poison (& 2: 5 every 60, for a random 40-150 seconds, then it wears off), while above 1 health; 0x18 cleared ... |
| `Player_UpdateVirus` | Raises our own player's virus gauge each frame at the character's rate, changed by its status bits and some motions (and in File 2 by holding item 0x1A4), and ... |
| `Char_TakeHitByKind` | Character o is hit by kind: our own player (or, online, a character we run) takes damage from the kind's sets, picked at random by difficulty, and staggers by ... |
| `Char_GetCritFactor` | Damage factor of o's hit with item: 2 on a critical (the weapon's chance plus o's unkBB0, sure with status 0x800), else 1 |
| `Char_KnockDown` | o is knocked down: facing the hit (from model point 0x874) or not picks the motion; already hurt (unk544) or out (status 0x80) it goes to action 3 step 0x11 / ... |
| `Char_TickAuxiliary` | Char_TickTimedItems for o, unless it's ours and the map's request is on, or in motion 0x15 |
| `Player_UpdateDyingInfection` | Infected for good (0xBA4 & 0x1000): no virus gauge, and once dying (0xBA0 & 0x18) it turns after 3 (6 at 60 fps) minutes |
| `Char2_IsInMotion41` | Whether o (character 2) is in motion 0x41 |
| `Char_GuardBlockFrontHit` | Mark (character 1) guarding, in motion kind 0x41 or motion 0x1049, blocks a hit from in front unless it is of strength 2: the hit comes along the line from the ... |
| `Char_StartUseItem` | o starts to use item (motion 0x17, action 1/0x2F) unless it's gone or o can't now |
| `Char_StartPickUp` | o starts to pick up item (motion 9, action 1/0x16) at the height it lies (or 2: carried by someone); 1 if it can't |
| `Player_UpdateStatusEffects` | A player's status effects each frame: bleeding and poison, the virus, timed items and the dying infection, then the held-still step |
| `Char_StartColorFade` | Starts o's colour fade (status 0x8000): alpha a over b frames, as 0xFFFFFF \| a &lt;&lt; 24 and the step (a / b) &lt;&lt; 24 |
| `Char_RemapStep` | Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A bit 1) whose step is in the other floor's table takes the same step ... |
| `Angle_Ease` | h eased (Hermite, 0 to 1) from \*from to \*to over n frames, t in |
| `Char_IsOutOfGame` | Whether the character is out of the game (gone, or status 0x5E0); with a != 0 always 0 |
| `Char_SaveStart` | Remembers o's position and heading as where its action started |
| `Char_ClearStart` | Clears the remembered start (0xD94-0xDA0) |
| `Char_TakeMotionChange` | Takes o's pending motion change (unkBA4 4): 0 none (or the step is 0xFF), 2 with flag 0x80, else 1 |
| `Char_UpdateFloor` | The floor under a character (50 above its feet), and its fall: on kind-3 ground the height it falls from (0x170) is reset; when it is hit (status 0x88) there, ... |
| `Char_DetectWater` | Looks for water (floor kind 0x81) under a point 1000 above o: sets inWater, and waterY to its height (0 when there is none) |
| `Player_ClearFrameCounterD2C` | Clears a player's unkD2C |
| `Char_RunAction` | Runs o's action handler (D_006DEC90) |
| `Player_CountHit` | Counts a hit on player o (unkD30, up to 0xFFFF) |
| `Player_CountFrameD2C` | A player's frame counters (0xD2C, 0xD28): counting unless stopped (-1) |
| `Player_CountFrameD28` | A player's second frame counter (0xD28), as Player_CountFrameD2C's |
| `Char_Recover` | Restores o's health (1), clears status bits 1 / 2, or both, by what; then Char_SendUpdate 0xE |
| `Char_CheckDeath` | Out of health, standing or walking (action 1, 2): NPCs die at once (action 4/0); players die (4/3, 0xBA0 \|= 0x120) unless something holds them (0x1F0: 0x80 ... |
| `Char_ProbeAhead` | Probes dist ahead of o (10 up) for what is there (mask, 0: all but walls): its kind (0x528 the point, 0x534 the surface), 0 for nothing |
| `Char_Get` | Character n of type 0 (a player), 1 (an NPC) or 2 (the thing of enemy set slot n) |
| `Player_ReduceMashCount` | Takes Player_MashReductionThisFrame (twice with bit 7 set) from the low 7 bits of unkCDD, down to 0; returns what is left |
| `Char_TouchZones` | Sets off the trigger zones at the player (what 0), just ahead of it (1, 3) or what is in front of it (2, dispatch_first_proxy_outside_polygon), for zone kind ... |
| `Char_RunStep` | Action 1 (standing, walking): its step, unless held (0xBA4 & 4) |
| `Char_StartReaction` | A pending reaction (0xAD4, which 0xAD5) starts, unless the player is busy (0xBA0 & 0x80) |
| `Player_SetStickButtons` | File 2's copy of Player_SetStickButtons (src/game/player/player.c has both games in one function) |
| `Char_IsActionFree` | likely: Char_IsMinorStepChange (medium; Player_Step sends no message for these changes) File 2 does not let action 1 steps 0xC to 0xE or 0x32 through, and in ... |
| `send_own_actor_message_every_30_ticks` | likely: Player_SendWalkUpdate (medium; every 30 frames Char_SendUpdate(o, 2) while walking) |
| `Player_Step` | A player's frame: the position and angles before the move kept, controls and the action's step (for those we run), then the after-step, breathing and 0xBA0 & ... |
| `Player_StepReduced` | The reduced per-frame step: the floor, a pending event, death and the action, breathing |
| `Char_TakePendingHit` | Applies the hit this character took this frame: a fall into a pit kills it, a bleeding character loses reserve health, otherwise it takes the damage and reacts ... |
| `Char_RunSecondaryAction` | Runs the action's after-step (jtbl_006DECD0 by act[0]) |
| `Char_ActAppear` | Action 0: the character appears (then the action's kind runs at once) |
| `Char_RunKindStep` | Clears the status bit before calling the handler for this step of the action |
| `Char_StepTurn` | Kind 1/2 of action 1: turning on the spot (act[1] 1 one way, else the other) |
| `Char_GetDistance` | How far pos is from o |
| `Char_GetFloorDistance` | How far pos is from o across the floor (the height left out) |
| `Char_GetLinked` | The character 0xC66 names (a player's number, or with 0x8000 Npc_FindInUseByModel's); NULL for 0xFFFF |
| `Char_GetNetId` | o's identity for the network: a player's number, or an NPC's model + 1 with bit 0x8000 |
| `Char_IsFloorKind1Ahead` | Whether the floor 30 ahead of o (50 up; behind it when it moves backwards, 0x4EC &lt; 0) is of kind 1; out gets the point |
| `Char_StartWalkMotion` | Starts walk motion n (0-2) unless it already plays (act[2] = 1), carrying the frame over when the walk kind is the same; on a floor of another kind (or while ... |
| `Char_StepWalk` | Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed |
| `Char_StepTurnRound` | Action 1, step 0x15 (?): turning round on the spot (motion 0x200A, then 0x200B), then standing |
| `Char_StepRun` | The run steps of action 1: runs ahead with motion 0x2005 (turning left in step 7 and right in step 8 at the turn speed), and goes back to standing when the ... |
| `Char_StepWalkTrack` | Steps an extra motion layer along with the main one (twice as fast with gOptionsHalfRate set) |
| `OffsetValF32` | Preserves float expression evaluation order before accumulating into pos |
| `OffsetValS16` | Preserves short expression evaluation order before accumulating into rot |
| `Char_StepScriptedOffset` | Steps a scripted motion's pending 0x23 request, chest bone interpolation, and local displacement vector |
| `Char_StepPickUp` | Action 1/0x16: picking up item unkC7A (Char_StartPickUp): (0-2) the motion for its height (or a carried one's), (3) until the frame it's taken, then asks for ... |
| `Char_StepTakeInHand` | Action 1/0x2F: taking item unkC7F in hand (Char_StartUseItem): (0) the motion, the item into the hand (or put away if it's the one held), its effect's frames; ... |

Drafts that do not match the game yet: `Face_UpdateEyes`, `Coll_SphereCapsule`, `Char_UpdateHangingBones`, `Char_FaceType`, `Char_FaceForm`, `Char_UpdateFace`, `Char_GetStepTo`, `Char_TiltToGround`, `Char_StepNetPush`, `Char_PlaceHandItem`, `Char_GetTurnSpeed`, `Char_StepDoor`, `Char_SlideToDoorSpot`.

### [player_f1.c](player_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `combine_items` | Combines two held items: a recipe that applies at once is done on the spot, anything else starts the combine action on the actor |
| `Noop_Void` | (empty) |
| `Face_UpdateMotion` | Calls advance_face_motion_weights_and_apply_node_matrices_candidate |
| `Enemy_PlayMotionSounds` | Plays the sounds of the primary motions of the 67d440 actor family as their listed frames pass |
| `Claim_TakeOrRelease` | Claims or releases a player's timed slot and, in a running session, sends the new state to the other players |
| `tick_follow_effect` | Tick of an effect that follows a matrix and carries parts: copies the followed matrix, applies the offset, restarts when asked and evaluates the parts' scalar ... |
| `Effect_TickFacingCamera` | Tick of an effect that faces the camera: its offset is turned by a basis built from the camera's view direction and up vector and placed at the camera, and its ... |
| `func_006511E0` | Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1170 bytes, keeping its kind |
| `Npc_InitCommandStep1` | Marks the actor's record (gNpcRecords) with flags 9, clears the action bytes and the held state, and selects the script start from the byte-0x1040 word: 0x28 ... |
| `Npc_EnterCommandStep2` | Sets the NPC's command state to 2, shows it and steps its conversation turn (Npc_StepConversationTurn) |
| `Npc_StepRestorePoseCmd` | Calls Npc_StepRestoreSavedPose with its arguments |
| `Npc64_WalkToNextRoom` | Calls Npc_WalkRouteToNextRoom with its arguments |
| `Npc64_WaitForLife` | Calls Npc_WaitForLifeToSettle with its arguments |
| `Npc64_ConversationTurn` | Steps the NPC's conversation turn (Npc_StepConversationTurn) |
| `Npc_DeadNoop` | (empty) |
| `Npc_NextPhase` | Moves an NPC's script on one phase and clears its sub-phase state |
| `select_motion_nine` | Puts the actor in action 2, mode 9 and, when its partner is within 300 units, tells the others and moves the script on |
| `steer_motion_seven` | Walks to one of five fixed script positions chosen by idx; when within 100 units, publishes the transition message and advances the class 64 script phase |
| `steer_motion_two` | Walks to the fixed script position (D_006FB840); within 100 units it publishes the transition message and advances the class 64 script phase |
| `Always_Zero` | Returns 0 |
| `Char_UseHandItemAtDoorSpot` | The last entry of the player's scripted action table: walks to the door spot (standPos, standHeading), plays motion D_0023B3E8 with the top flag of the item in ... |

### [player_f2.c](player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Door_ChooseSoundCode` | Returns a door sound of a kind for a door model slot: kind combined with the bank the scenario gives for the model's kind (D_00472F10) |
| `func_00554C10` | Returns 0 |
| `Player_CheckIdleOrReadyWeapon` | Tells whether the actor may break off its action: when the zone and idle checks start another one, or when a control in mask 0xB3F is held and its policy ... |
| `func_00555E80` | Tells whether the player breaks off its action: when the zone and idle checks or the reload check start another one, or, once its motion passed its mark, when ... |
| `Player_CheckIdle` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00556370` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00556590` | Tells whether the actor may break off its action: when the zone and idle checks start another one, or when a control in mask 0xB3F is held and its policy ... |
| `Player_GetStickHeading` | The heading the held direction buttons give a character: the stick's when none is held (or with status 0x800000), otherwise its own plus the turn D_00717620 ... |
| `Actor_IsTargetGoneOrDisabled` | Tells whether the character's aim target (0xCE4) is gone: no longer there, or an enemy with flag 1 |
| `func_005582B0` | When control bit 8 is released, puts the actor in action 1, substate 0xCD, and returns 1 |
| `func_00558300` | When control bit 4 is released, puts the actor in action 1, substate 0xCD, and returns 1 |
| `func_0055B2F0` | Sets an enemy up: turns its matrix to its angles, then starts it in action 1 with 1 health and its four timers at 0, or leaves it hidden in action 4 when it ... |
| `func_0055BA30` | Returns 0 |
| `func_0055BA40` | Returns 0 |
| `func_0055BA50` | Returns 0 |
| `func_0055BA60` | Returns 0 |
| `func_0055BB50` | Returns 0 |
| `func_0055BCA0` | Returns 0 |
| `func_0055BCB0` | Returns 0 |
| `func_0055BED0` | Returns 0 |
| `func_0055BEE0` | Returns 0 |
| `func_0055BEF0` | Returns 0 |
| `Actor_StartTrackMotionSet1` | Sets an animation track of the actor from its resource and records the chosen motion on that layer |
| `Actor_StartTrackMotionSet2` | Sets an animation track of the actor from its second resource and records the chosen motion on that layer |
| `Actor_PlayMotionOnAllTracks` | Keeps motion id playing on o: advances it when it is already the second motion of a character in state 1, otherwise starts it (with a slower blend for 0x15F) |
| `Char_StartMotionIfNew` | Starts motion id on o unless it is already the current one, which it then just advances |
| `func_005D5510` | Starts motion 2, then runs the actor's next step when the animation ends |
| `func_00601D60` | Returns 0 |
| `func_00601D70` | Returns 0 |
| `func_00601E60` | Returns 0 |
| `func_00601E70` | Returns 0 |
| `func_00601E80` | Returns 0 |
| `func_00601E90` | Returns 0 |
| `func_00601EA0` | Returns 0 |
| `func_00602590` | Returns 0 |
| `func_006025A0` | Returns 0 |
| `func_006025B0` | Returns 0 |
| `func_00602600` | Returns 0 |
| `func_00602810` | When control bit 8 is released, puts the actor in action 1, substate 0x81, and returns 1 |
| `func_00602860` | When control bit 4 is released, puts the actor in action 1, substate 0x81, and returns 1 |
| `func_006028B0` | Returns 0 |
| `func_006028C0` | While control bit 1 is not held, puts the actor in action 1, substate 0x8A, and returns 1 |
| `func_00602910` | Returns 0 |
| `func_00602920` | While control bit 1 is not held, puts the actor in action 1, substate 0x8A, and returns 1 |
| `func_00602970` | Returns 0 |
| `func_00602980` | Returns 0 |
| `func_00602990` | Returns 0 |
| `func_00602AC0` | Returns 0 |
| `func_00620110` | Returns 0 |
| `Enemy_LookForTarget` | Looks for a target for the enemy, unless byte unk39 of its enemy set is on; returns 0 when there is none |
| `Actor_StartPushTo` | Sets the actor a push to pos that lasts frames frames (at least 1), with no step or turn of its own yet |
| `func_00640860` | Empty function |
| `func_006448A0` | Empty function |
| `func_00652CA0` | Empty function |
| `func_00652D20` | Calls advance_face_motion_weights_and_apply_node_matrices_candidate |
| `func_006A3F90` | Returns 0 |
| `func_00701F00` | Whether this player owns the actor's room, where the session asks for an owner |
| `func_007036F0` | State 5 of an NPC: steps its return to the saved place |
| `func_00703700` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_00703710` | State 3 of an NPC (dying): looks for a change of its command |
| `Player_OwnsActorRoom` | Whether this player owns the actor's room, where the session asks for an owner |

### [player_3.c](player_3.c)

| Function | What it does |
|---|---|
| `Value` | x itself |
| `Reciprocal` | Returns one divided by n |
| `align_actor_to_saved_goal` | Walks to a spot, plays a motion, turns a quarter turn with the next one and goes on to step 0xCD (steps 0xCE and 0xCF turn opposite ways) |
| `play_d4_d5_two_motions` | Plays two motions one after the other (a pair each for steps 0xD4 and 0xD5), then holds still until told to stand up |
| `play_paired_related_actor_motion` | Plays one half of a paired motion while the character it is linked to plays the other, then runs the zone's action |
| `Actor_StartMotionTrack` | Starts motion (in ms) on layer of o from frame start, blending over blend frames |
| `Actor_StartMotionOnAllTracks` | Starts motion on every layer the set has (from start, blending over blend frames) and notes it in each layer |
| `Actor_AdvanceTrackFrame` | Advances layer l by speed (backwards when negative) |
| `advance_track_and_extract_motion` | Advances o's motion layer by speed (twice as fast at 30 fps) and poses the model; layer 0 also moves the root (0x4E4) by the motion's root travel |
| `Actor_AdvanceMotionTracks` | Advances o's motion layers by speed (layer 0 last); the result is layer 0's (-1 when it is held) |
| `blend_actor_motion_track` | Advances layer's blend: mixes the motion in (and, on layer 0, the root position) |
| `consume_model_root_translation_delta` | Takes the root's motion since the last frame (from where it was, 0x508) into o's 0x4E4, and clears it |
| `Model_SetPartRotation` | Builds the rotation r (x, y, z) into o's model part k's matrix (+0x40) |
| `Actor_ClearTrackRestartMarks` | Clears the start-over mark of every motion layer of o (both copies, 0x1F0 and 0x370) |
| `Actor_SetTrackRestartMarks` | Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over |
| `or_primary_motion_track_flags_82` | Sets bits 1 and 7 of the first motion layer's flags (0x1F1) |
| `initialize_scalar_frame_record_bind` | Starts motion set ms on anim's layer 0 at frame start and fills layer l: the start, the motion's length, its loop frame (not below 0) and loop flag |
| `Actor_AdvanceMainMotion` | Advances o's layer 0 motion by speed, adds the root travel across a wrap and poses it; the frame advance's result |
| `Actor_BlendTracks` | Mixes layer's motion into o's other motion by w (and inv), when it has one |
| `Actor_AdvanceTrackAndEvaluate` | Advances layer of o's first (which 0) or second motion by speed (twice at 30 fps) and poses it; Actor_AdvanceTrackFrame's result, -1 when there is no such ... |
| `Char_LookUpMotionVariantEntry` | lookup_first_nonzero_motion_entry with o's motion set (0x518) |
| `evaluate_curve_matrix` | Sets the owner's matrix from six curves at a time (translation x y z, then rotation x y z); returns 1 once a curve has run out of keys |
| `update_ramp_follow_effect` | Update of a follow effect: for its first 600 frames a scalar rises from 0 to 75/256, then it eases to 128/256 over 200 frames and stays at 0.5; two other ... |
| `Eff_StepFollowCurveSix` | Ramps a follow effect's opacity and y-scale over 300 frames while stepping two looped key curves |
| `Eff_StepFollowCurveSeven` | Ramps a follow effect's opacity and y-scale up to 1.5 over 400 frames while stepping two looped key curves |
| `advance_uv_grid` | Steps a texture sheet by one frame: after an initial delay it moves one cell every interval frames, a column along u and a row along v, and starts again from ... |
| `Player_CanOpenMap` | Whether player p may open the map now (in one of its plain standing or moving actions): 0 no, 1 yes, 2 yes but hurt (status 0x480; File 2: 0x30, or control bit ... |
| `dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate` | Plays the sounds of the 61c3e0 actor's primary motions as their listed frames pass |
| `roll_periodic_reduction` | Every 10th frame (every 5th with gOptionsHalfRate set) returns 10 with the character's chance in percent (D_006E6C30), else 0 |
| `choose_actor_gauge_flag` | Sets or clears flag 0x800000 of a computer-controlled partner at random, with the chance (in percent) the character table gives; every other actor always gets ... |
| `set_actor_d90_target_xyz` | Starts a push of the actor to p over n frames (one at least), without a step or a turn yet |
| `Char_FadeColourUp` | Counts down the actor's colour fade and raises its colour value by a step each call; at the end, clears the fade flag |
| `Char_FadeColourDown` | Counts down the actor's colour fade and lowers its colour value by a step each call; at the end, clears the fade flag |
| `start_actor_ce8_highbyte_increase` | Starts a fade-up of the actor's top colour byte from a value over a number of steps |
| `pick_related_actor_in_slots` | Offers each player of another kind to the target test and returns the last result that is not 0 |
| `pick_related_actor` | Like pick_related_actor_in_slots, then goes on through the list of NPCs in use |
| `check_yaw_opposite_heading` | Whether the actor's heading is within limit of the opposite of the direction it pushes against; a zero limit always passes |
| `Player_ForceDead` | Puts our player in its terminal state (health 0, status flags set, held items dropped, action 4, substate 7) and sends it to the others; with restore 1 the ... |
| `actor_gauge_threshold` | The integer count of virus points a percentage of the character's full gauge is worth, plus 5 |
| `start_action_one_for_request` | Starts the substate of action 1 that fits a requested state code (on floor kind 4 always the one for 0x2D) |
| `Char_IsMotionKind21To24` | Tells whether the actor's action code is 0x21 to 0x24 |
| `Char_UseItemOnCharacter` | Starts o using item slot on p: turns towards p over a few frames and applies the effect; an item used up is taken from o |
| `Char_StartRequestWithNearbyActor` | Starts a request with a nearby eligible actor and clears the interaction bytes; returns 0 when it started and 1 when no actor was found |
| `set_actor_xyz_and_clear_delta` | Puts the actor at pos, now and for the last frame, and clears its speed; an AI partner (byte 0xFF0) also gets its goal and action reset |
| `func_0063F5D0` | Goes through a door: walks to its spot, plays motion 0x2053, marks the player as leaving at frame 500, then fades out and changes room |
| `Char_GoThroughDoor` | Goes through a door from where it stands: plays motion 0x205D (step 0x44) or 0x205E for the frames the door type's row gives, then fades out and changes room |
| `Char_StepAction6` | Runs action 6, a scripted motion: clears the movement and the motion layers at step 0, shows the actor at step 1, then plays the script's motion and its ... |
| `func_0064A670` | Empties the tables at 0x70F670, 0x70F770 and 0x70F7B0 and sets the first word of 0x70F670 to the options' word at 0x74 plus 0x6000 |
| `dispatch_actor_67ce70_primary_motion_sound_variant_and_collision_crossings_candidate` | Plays the sounds, variant sounds and collision events of the 67ce70 actor's motions as their listed frames pass |
| `Item_ApplyReceivedAck` | A player told us it got an item (byte 2 who, byte 4 on which): marks it, online only |
| `unregister_first_room_actor_matching` | Removes the first room entity with the given kind and id from the registry |
| `copy_entire_room_entity_registry_state` | Copies the room entity registry (0x848 bytes) to the caller's buffer, or back from it when the flag is set |
| `bind_effect_resource_id_model_index` | Binds an effect resource id to the actor and finds its model index in the catalogue |
| `Npc_ClaimAttachmentSlot` | Claims the first free of four attachment slots and returns its index, or 0xFF when all are taken |
| `release_auxiliary_actor_attachment_slot` | Frees one of the four actor attachment slots when the index is valid |
| `func_00652B30` | Copies a list of 32-byte records into the room table and stores their count |
| `route_auxiliary_descriptor_position` | Sends the position and heading of an auxiliary descriptor to the other players |
| `dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate` | Requests the sounds and attack and collision events of the actor's motions as their listed frames pass |
| `dispatch_idle_wander_secondary` | Runs the handler for the actor's current substate |
| `roll_relocation_timers` | Rolls a percentage against the weighted wait table to set the record's wait time, then sets its resource refresh time |
| `MotionEvents_006C5480` | Plays the sounds and applies the collision events of the 6f18a0 actor as its motions pass their listed frames; one placed by a variant other than 0 is left to ... |

### [player_4.c](player_4.c)

| Function | What it does |
|---|---|
| `Identity_U8` | A u8 read into a local: the call loads it before m->targetRoom (as the original does) |
| `Char_PlayMotion27ThenIdle` | Plays the motion D_006D5820 of action 0x27, then puts the actor in action 1, substate 0xCD |
| `Char_PlayMotion2AThenNext` | Plays the motion D_006D5920 of action 0x2A, then puts the actor in action 1, substate 0xBA |
| `initialize_action3b_then_play` | Plays the motion D_006DC328 of action 0x3B and holds its last frame |
| `EnemySetMark_InitTimers` | Sets the timers of a compact record by its state |
| `Mark_Update` | Runs the update for a scene record by its type |
| `NpcMark_UpdateRoute` | A thing mark's step: 1 places it after its wait, 2 moves it round 7 spots every 150 frames |
| `EnemySetMark_UpdateRoute` | An enemy mark's step: 1 after its wait, 3  |
| `EnemySet_RunScenarioOp` | The scenario's own handler for a mark (by gOptions.scenario); 0 when it has none |
| `EventFlagOwner_Set` | Sets a scenario flag's owner byte and, in an online session, sends the change to the others |
| `Claim_RequestOrRelease` | Takes or releases a timed claim slot for this player and, in an online session, sends the change to the others |
| `route_claim_slot_owner_timer_update` | Online: tells the others about a thing's holder |
| `service_disconnected_timed_claim_owners` | Releases the timed claims of players who have left the session |
| `cancel_four_pending_commands` | Cancels the four pending commands of each player slot and tells the others, unless the session is idle |
| `decrement_remote_claim_timers` | Counts down the timers of claims held by other players and releases a claim when its timer runs out |
| `RoomSwitches_BroadcastChanges` | Once a frame: for each switch whose value (D_00470090) reached 1, lowers that room counter and, when the switch bit is still clear, adds the change to one ... |
| `Switch_HoldCounter` | Moves a held switch's counter by value (a fifth of it for a room's column 1 bit) and tells the others as message 4 when the switch is still not done |
| `route_six_byte_type_six_two_argument` | Tells the others enemy i's unk2E (v) |
| `route_eight_byte_type_seven_three` | Tells the others three bytes (a, b, c) as message 7 |
| `Item_ShowNoticeFromMessage` | For a message about our player (its byte 3): show_item_notice_lines with its word at 4 and bytes 2 and 6 |
| `test_room_actor_registry_contains_kind` | Tells whether the room's registry already holds an entry with the given type and id |
| `Room_RegisterActor` | Adds a type and id to the room's registry of 64 entries, unless it is already there |
| `derive_actor_registry_owner` | Returns the owner of a room entity (its room's first owner plus 1), 0xFF when it has none, or 0 for unknown types |
| `find_actor_registry_index_matching_kind` | The mark (type, id) of a player (-1: none), or -1 |
| `Room_QueueActorMessage` | Queues a 5-byte message about that mark: its index and b[0..3] |
| `RoomMark_ApplyUpdate` | One mark's state from a message: kind 0 the four state bytes, kind 1 (unless is_session_up) the owner |
| `RoomMark_ReadMessage` | A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest |
| `Room_ActorIsOurs` | Whether (type, id) is marked by us (owner is the player number plus one) |
| `invalidate_registry_owner` | Player's marks lose their owner (0xFF) when it leaves |
| `Player_SendItemChanges` | Once a frame: when our character's items (or Yoko's extra items) differ from the copies last sent, sends update 0xC (or 0xF) with Char_SendUpdate and keeps the ... |
| `Room_EnemyIsOurs` | Whether o's enemy slot (type 2, id unkB98) has a mark of our player's (owner is the player number plus one) |
| `invalidate_local_registry_ownership` | (Online) tells the others we are leaving the game |
| `IdList_IndexOf` | Where id is in the frame scratch's list of s16s (count at 0x820, ids from 0x824); -1 when it is not there |
| `Npc_SendActionToOthers` | Sends an NPC's state (kinds 0-7) to the other players, keeping its gNpcRecords record up to date |
| `apply_auxiliary_actor_descriptor` | Receives an NPC's state message (Npc_SendActionToOthers's kinds) into its gNpcRecords record and the NPC |
| `send_descriptor_type_8_message` | Sends the descriptor's position and id with two parameter bytes as message 9 (type 8), then publishes the actor transition for the gNpcRecords record carrying ... |

Drafts that do not match the game yet: `Claim_SendChanges`.

### [player_7.c](player_7.c)

| Function | What it does |
|---|---|
| `Mash_InterruptToStepBC` | Puts the actor in substate 0xBC when a control bit is held, or in 0xBB when its metric has changed; returns 1 for 0xBC and 0 otherwise |
| `Mash_EnterStepBC` | Puts the actor in action 1, substate 0xBC once its metric has run out and a flag is set; returns 0 |
| `Char_PlayHoldMotion1` | Plays the motion D_006D5928 of action 0x2A and stays in it |
| `Char_PlayHoldMotion2` | Plays the motion D_006D5930 of action 0x2A and stays in it |
| `Char_PlayMotionThenIdle1` | Plays the motion D_006D5938 of action 0x2A, then puts the actor back in action 1, standing (motion 0x2050) |
| `Char_PlayMotionThenIdle2` | As Char_PlayMotionThenIdle1, with the motion D_006D5940 |
| `Player_StartOwnMotion` | Starts a motion of the player's own set (motions[1]) on a layer and records its id there |
| `Effect_InitFollowerRender` | Sets up a follower's render fields (scale 1, visible), moves it to its next action and clears a 22-byte scratch area |
| `Char_CountItem` | How many items of id code are among the character's 4 extra items and the 32 at 0xC88 |
| `Player_ActiveWithFlag1000` | Whether our player is active and has flag 0x1000 |
| `Char_ChangeHealth` | Takes delta off the health (mode 0, not with status 0x400000) or adds it (mode 1), up to the maximum; returns 1 when none is left |
| `Char_ChangeHealthIfOurs` | Changes the health of a character that is ours to run; for one in another room also its condition |
| `Player_MashReductionThisFrame` | How much this frame's buttons take off the button-mash count: a direction 1 (File 2: 2) and an action button 2 (File 2: 1) |
| `Player_PlayOffRoomSound` | For a player in another room, plays the sound of the item in hand (mode 0), or sound 1 while in action 2, step 2 (mode 1) |
| `Player_LeaveRoomTemporarily` | Tells the other players that our character is out: sends its state as room 0 and action 1, substate 0x30, then what it drops, and puts back its status, action ... |
| `tick_delayed_effect_spawner` | Counts down a delay and, when it runs out, starts an effect at its own position and reloads the delay |

### [player_9_f2.c](player_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_FollowRoute` | Walk action handler: step 0 starts motion 2 and refreshes the route goal |
| `Enemy_ChaseGoal` | Chase action handler: step 0 starts motion 2 and sets the chase goal; step 1 turns toward it (or straight at the target when the room has no route points) and ... |
| `Enemy_EatNearestItem` | Action handler of an enemy at an item pickup: step 0 starts motion 0x19 at the nearest pickup with a timer of 300 ticks |
| `func_00655F50` | Action handler of an enemy that grows: step 0 starts motion 0x1A, sets its colour to full and its size to D_00239D14 when the motion is at frame 0, and starts ... |
| `Boss_PlayMoveClamped` | Action handler: step 0 starts motion 3 or 4 by the action's step and attaches a contact descriptor, step 1 plays it inside the z limits D_007201F8 and ... |
| `Enemy_ChargeToLimit` | Action handler: step 0 starts motion 5, step 1 plays it at the speed from gEnemySpeeds, keeps the actor's x position at or below 11488 and hands the actor over ... |
| `Enemy_WakeUp` | Action handler: step 0 starts motion 0x1F and calls Enemy_PlaceFourOfKind63 and Enemy_WakeHiddenEnemy, step 1 starts motion 1 at frame 100, and step 2 waits ... |
| `Enemy_HiddenWaitForRespawn` | Action handler of a hidden enemy: step 0 hides and resets it and raises flag 1 of its set |
| `Enemy_Reappear` | Action handler of an enemy that comes out: step 0 shows it with full health, clears its set's flags, starts motion 2 and remembers its position; step 1 clears ... |
| `Crow_IdleLookout` | Idle action handler: step 0 starts motion 2 |
| `Crow_IdleLookout3` | The same steps as Crow_IdleLookout with motion 3 |
| `Crow_IdleLookout4` | The same steps as Crow_IdleLookout with motion 4 |
| `Crow_ThreePartMotion` | Action handler with four steps that play motions 0x18, 0x14 and 0x16 in turn and finish with motion 7 |
| `Actor_ApplyRootMotion` | Moves the actor by its speed at 0x4E4 turned to its heading, scaled by its size (unless flag 8 at 0x546 skips that once) and multiplied by the factor at 0xF0 |
| `Enemy_PlayActionMotion` | Action handler: step 0 starts the motion numbered like the action's step, step 1 counts down the timer at 0xE while it plays, step 2 waits for the animation to ... |
| `Enemy_FindDoorPlace` | Action handler: step 0 finds the pose for the door (0xAD0) and picks the next step: 1 when the actor is within 40 of it and 2 when not, plus 3 for the numbers ... |
| `Enemy_LeaveByDoor` | Action handler: step 0 sets the timer at 0xE to 180 ticks over gFrameStep and starts motion 5, step 1 plays it and, when the timer ends, hides the actor, goes ... |
| `Enemy_PlayActionMotionB` | The same steps as Enemy_PlayActionMotion for the enemy kind that uses func_00708360 and Enemy_ResetShapesAndDecide |
| `Enemy_FindDoorPlaceB` | The same steps as Enemy_FindDoorPlace for another enemy kind; it also clears the counter at 0xD66 and starts motion 3 unless motion 0x6E already plays |
| `Enemy_LeaveByDoorB` | The same steps as Enemy_LeaveByDoor for the enemy kind that uses func_00708360, func_00707740 and Enemy41_GlideToDoorB |
| `func_00708C60` | The same measurement as Enemy_CheckNearSavedPoint, allowed by func_00708D00 |

### [player_11.c](player_11.c)

| Function | What it does |
|---|---|
| `adjust_virus_gauge_with_gates` | Changes the progression gauge (unkBAC) of o by amount: mode 0 adds it, when none of unkBB6/BB8/BBA, status bit 0x400000 or flag 0x1000 holds, and returns 1 ... |
| `Char_StepStand` | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up |
| `actor_action_one_states_09_0a_0b` | Turns the character while it walks forward, with the walk motion running at its own speed |
| `Char_StepDoorAlign` | Walks to the door spot, then eases the character onto it, facing it, before going on to the next state |
| `Player_Action2Steps0FAnd10` | Action two, steps 0xF and 0x10: plays D_006DC4A8, then waits for the event byte 0x116 and plays 0x3089 before going back to idle |
| `initialize_claim_owner_arrays` | Clears the claim owner tables and the four pending command slots |
| `ScriptTimers_Clear` | Clears the script timers (gScriptTimers) |
| `Rel_SortByDistance` | Sorts n distances, and their ids alike, nearest first |

Drafts that do not match the game yet: `admit_item_action_24_and_put_away_hand`.

### [player_15.c](player_15.c)

| Function | What it does |
|---|---|
| `init_matrix_and_start_requested_motion` | A job: step 0 sets its matrix (0x30) to identity and goes on as step 1, Actor_StartRequestedMotion; step 2 idles |
| `Actor_StartRequestedMotion` | Starts the requested motion on its timeline, updates the pose and rebuilds the model's node matrices (File 2 builds them from a copy of the actor's matrix) |
| `Players_ResetAllProgress` | Resets the progress of every player slot the game is set up for |
| `Npcs_Draw` | Draws each visible auxiliary actor that is within range, with its held object, and marks the others as not drawn |

### [player_18.c](player_18.c)

| Function | What it does |
|---|---|
| `initialize_actor_parity_idle_motion64` | Shows the actor, sets its start values and starts idle motion 0x64 |
| `func_00691C40` | Plays a random idle motion with a random wait and puts the actor in substate 1 when the longer timer ends |
| `Actor_WanderRandomly` | The actor wanders for a random time, changing its turning speed now and then and turning sharply while it touches a wall |

### [player_20_f2.c](player_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005D7F70` | Step handler: step 0 shows the enemy, sets event flag 0x43 unless it is already set, plays sound 0x34 and motion 0x19 and attaches contact descriptor 0x4A; ... |
| `func_0062D980` | Step handler of an enemy that comes back: step 0 shows it with motion 8, full colour and full health, clears its set's flags (byte 0x45) and arms a timer of ... |

Drafts that do not match the game yet: `Pick_Step`, `func_0070D990`.

### [player_22_f2.c](player_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_IfPlayerTestF2` | Op 0x156 (File 2): as File 1's, with one more test: 8 passes when the player is in the game and the room that D_003065B2 names is args[3], else it falls into ... |
| `func_00701F10` | Starts the motion on the actor with the given blend, or only advances it if it already plays that motion; same as GMutant_SetMotion with the tables D_0071A0A4 ... |
| `func_00701FE0` | Resets the thing for its next choice: clears its counters at 0xD6B and 0xD6E and its knock-down build-up, leaves it out of hits, runs Enemy_ChaseOrPickStepA, ... |
| `func_00708360` | Same as func_00701F10 with the layer table D_007501F0 |
| `func_00708890` | Whether it may head for the next door of its route: only on the machine that owns its room, not while its target choice is 3 or 5 or it wants any player more ... |
| `func_00708950` | With a target in D_24B2EC closer than 500, sets its route goal to the target and tests (turned round for the test) whether it notices it from behind: 1 when it ... |

### [player_25_f1.c](player_25_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `override_hit_reaction` | Replaces the pending hit reaction of some hit classes with a fixed action (a fall, a recoil or a stagger), returning 1 when it did; class 0x28 just clears the ... |
| `ready_held_item_use` | While in action 5, presses the 0x440 buttons for a computer-controlled partner, and when the held item's row allows it sets the 0x80 bit of unkCDD and returns 1 |
| `prepare_contact_alignment` | Prepares an alignment target at the given radius from the contact point, facing the contact normal's direction; with a tolerance it refuses (returning 0) when ... |
| `reset_player_frame_and_step` | Clears the transient per-frame fields of a player (draw flags, held item slot, item action, hit counters), gives it a shadow unless the room has none, wipes a ... |
| `Players_AfterUpdate` | Once a frame, after the players' update: their motions, and the play record |
| `advance_item_use_phase_a` | Uses the held item when the use animation reaches its event frame, then ends the action early once the item stack is full or its use is done |
| `align_actor_up_and_build_matrix` | Copies the actor's position into its matrix when it is in action 1, substate 0xF, and rebuilds its up-direction alignment |
| `route_item_notice_to_peers` | Offline, applies a resource notice; online, sends our own player's notices to the others and, when the link is idle and the other player is in the same room, ... |
| `Room_SendMemberNotice` | Sends a type-1 member state notice for our player |
| `mark_member_bit` | Sets one member's bit in the session mask |
| `allocate_render_work` | Creates a render work item for an effect resource id and returns it, or NULL when the resource is not found |
| `Npc64_Update` | The update of NPC models 0x64 and 0x6A (the NPC pool sets it by model): runs the handler for the NPC's current command state, then its common updates |
| `Npc64_UpdateNormal` | State 2 of NPC model 0x64: while it lives, runs its script phases and its conversation turn; when it is hurt or dead, sets its state, zeroes its health and ... |
| `dispatch_relocation_query` | While the gate byte is 0, mode 0 rolls the relocation timers and mode 1 runs func_0069C4C0; returns the result, or 0 |

Drafts that do not match the game yet: `Motion_IsLayoutCompatible`, `advance_motion_with_temp_track_ids`, `interpolate_position_smooth`, `initialize_custom_actor`.

### [player_26_f2.c](player_26_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00557680` | Starts action 2 of a character: substate 9 with the gun raised or lowered for our own character or an NPC whose gWeapons entry has flag 2, otherwise substate 1 |
| `Char_StopAtTarget` | Stops a player's movement when it is the local one, not frozen, holding button 1 and within 20 of its target |
| `Char_WaitForPartner` | Decides how a wait in step 2 goes on: to step 3 once a character is in action 1, step 0xC4; no change while one is in 0xC5, 0xC8 or 0xC9; otherwise step 0xFF. ... |
| `Char_StepStruggle` | A character that mashes free: joins a character waiting in step 0xC3 (as 0xC4) and returns 1; otherwise step 0 sets the count unkCDD to 0x14, then the presses ... |
| `f2_func_0055C520` | Plays one motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion 0x2050; a motion change on the way ends it ... |
| `func_0055C870` | Plays another motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion 0x2050; a motion change on the way ends it ... |
| `func_0055D440` | Plays one motion of action 0x30 and ticks its animation |
| `func_0055D830` | Plays another motion of action 0x30 and ticks its animation |
| `Enemy_Step` | Runs an enemy's action for the frame: ticks its timer, answers a hit (func_00562600 for answer 1), runs the handler for the action, queues its drawing and ... |
| `Enemy_StepDispatch` | Updates the enemy's interest in the players and runs the handler for its current substate |
| `func_0056A380` | Sets up a thing's wait: in action 1 step 0 a random variant (1 to 3) and a long random wait, in step 1 a coin toss |
| `Enemy_SetAction` | Saves the actor's action and substate, enters a new action and substate and sets its control value to 24 |
| `Enemy_TiltBone` | Steps the count at 0xC57 up to 10 (down 0) or down to 0 (down 1), and turns model bone 3 about Z by it |
| `Enemy_StartMotionOnTrackF2` | Starts motion idx of the thing's kind on layer `layer`: points the layer at its bank with the entry's start frame, from frame `start`, blending in over `blend` ... |
| `set_first_matching_record2e` | Sets unk2E of the first enemy set entry of group `group` with number `sub` to v and tells the other players |
| `Enemy_ResetToIdle` | Saves the enemy's action and sends it to action 1, substate 6 when unkBA3 is set, otherwise 1 |
| `func_0058DBF0` | Puts effect 0x89 where the point D_00718728 of model bone 12 is, unless the floor under that point moved on by D_00718738 is above the enemy's level (0x184) |
| `func_005D4E30` | Updates the enemy's interest in the players, looks for a target in some phases, shows it on its first frame, runs the handler for its current phase and hides ... |
| `func_005D8BC0` | Keeps the enemy hidden with no motion and no movement while it waits |
| `Enemy_ChooseApproach` | Picks the enemy's next step by the distance to its target: within 450 units action 1, substate 2, or 3 when it was in 2; further away substate 9 |
| `Enemy_SetSpawnSpot` | Puts the actor at one of four fixed positions and facings |
| `Spots_Get` | Copies one of twelve fixed positions into the output; returns 1 when the index is valid |
| `func_005DA960` | Returns which of the six entries of D_007530B0 starts with a and b, or -1 |
| `dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate` | Motion events of things of kind 0x14: the sounds of each motion as its listed frames pass |
| `func_0062A270` | Updates the enemy's interest in the players, looks for a target in phases 4 to 8, shows it on its first frame and runs the handler for its current phase |
| `func_00630ED0` | Same test as Zombie_CanApproachSavedSpot for nine modes, only for a visible actor, with the near limit at 10 units |
| `Enemy_PlayMotionSounds2` | Motion events of things of kind 0x24: the sounds of each motion as its listed frames pass |
| `Char_StartDowned` | Knocks a character down (action 1, substate 0x60, status 8 in place of 0x60) and tells the others; returns 0 |
| `Char_PeriodicSync` | Once every 30 frames, sends our character's state (message 2) to the others when Char_NeedsPeriodicSync asks for it |
| `Weapon_RollBonus` | Returns the factor on an attack's damage, 1 or 2: offline by the attack's own chance, online by the next bit of the character's pattern unkBBF, which is turned ... |
| `Char_StartCombineItems` | Combines two held items (File 1's combine_items): a recipe that applies at once is done on the spot, anything else starts the combine action on the actor |
| `Char_HoldingItem13` | Tells whether the item in the character's hand is item 0x13 |
| `func_0063E070` | In scene 0x14, case 0 gives a character flag 0x10000000 and 6 minutes of frames (by the frame rate) in unkC62 |
| `Dir_ToBits` | Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x |
| `func_0063E600` | Returns which of the sides in the actor's mask unk2B (bits as in Dir_ToBits) a direction points to |
| `func_0064BDD0` | Holds motion 0x1011, turning the actor one way in substate 0x4E and the other in 0x4F; a motion change sends it to substate 0x4A |
| `func_0064BF20` | Holds motion 0x1015, turning the actor one way in substate 0x51 and the other in 0x52; a motion change sends it to substate 0x4A |
| `Char_UpdateHeadAim` | Finishes a head-look request: when the flag at 0xB54 bit 2 is set it clears it and re-runs Char_UpdateHeadLook (mode 0 while 0xB48 is 2, else mode 4 and the ... |
| `func_00653F50` | In rooms 0x15 to 0x17, when the event flag numbered by the room variant is up, hides the actor and puts it in action 1; in room 0xA variant 0x20 it only hides ... |
| `Enemy_StepHidden` | Hides the actor and keeps it flagged; its first phase also clears unk4E4 |
| `Enemy_PickIdleStep` | Puts the actor in action 1 with substate 0 on one roll in four and substate 1 otherwise |
| `func_00658B50` | Puts the actor in action 1 with substate 0 on one roll in four and substate 1 otherwise |
| `func_00658BA0` | Sends the enemy to action 1, substate 0xD while it is more than 50 units short of x 0x2CE0, otherwise to substate 0 once Boss_PickLineAttack returns 0 |
| `func_0065A050` | Throws the actor up at speed v: sets that speed and the gravity (the frame rate's factor), and the timer to the frames until it is h below where it started |
| `func_0065B730` | Motion events of things of kind 0x1D: the sounds and attacks of each motion as its listed frames pass |
| `func_0065BE00` | Motion events of things of kind 0x12: the sounds, attacks and effects of each motion as its listed frames pass |
| `func_0065C450` | Motion events of a thing: the sounds, effects and camera shake of motions 0x64, 0x65, 0xAF to 0xB1, 0x107, 0x108 and 0x147 |
| `EventFlagOwner_Set` | Records which player owns a scenario flag and, in a network game, tells the other players |
| `NpcPool_Clear` | Empties the NPC pool and lists its ten entries as free |
| `func_00663960` | Clears bit 0 of byte 7 in the non-player character record with the given unk4 and unk3; returns 1 if there is one |
| `dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate` | Motion events of things of kind 0x13: the sounds, attacks and hit effects of each motion as its listed frames pass |
| `func_006FE5E0` | Clears the actor's "told the others" byte and runs the handler for its current substate |
| `func_00701BC0` | Sets flag 1 on the actor and runs the handler for its current substate |
| `func_00702650` | Tells whether the check of the way 40 units ahead of the actor succeeds |
| `func_00703A00` | Gives an NPC flag 0x4000 and puts it into state 0 |
| `func_00703ED0` | Clears the actor's "told the others" byte and runs the handler for its current substate |
| `func_007043D0` | Clears the actor's "told the others" byte and runs the handler for its current substate |
| `func_00708010` | Sets flags 0x201 on the actor and runs the handler for its current substate |
| `func_00708AF0` | Tells whether the check of the way 40 units ahead of the actor succeeds |

### [player_27_f1.c](player_27_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_item_use_motion_b` | Plays an item-use motion: uses the item at the event frame and advances the motion; when the track ends the actor moves on to the next step if the item is at ... |
| `advance_item_use_motion_c` | Plays an item-use motion: uses the item at the event frame and advances the motion; when the track ends the actor moves on to the next step if the item is at ... |
| `Char_UpdateHeadAim` | Finishes a head-look request: when the flag at 0xB3C bit 2 is set it clears it and re-runs Char_UpdateHeadLook (mode 0 while 0xB48 is 2, else mode 4 and the ... |
| `build_actor_matrix_from_deltas` | Rebuilds the actor matrix from its rotation (times the quaternion at 0xD18 when 0xBA3 is set), moves the position by the local delta (rotated) plus the world ... |
| `Item_SendAck` | Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the local slot has not acknowledged, then applies ... |
| `func_00652820` | Finds the active entry of the first list (gNpcList) whose character byte is who |
| `dispatch_class64_script_phases` | In room 0x64, runs the handler for the NPC's script phase (0x1150): phases 0 to 13 repeat a wait, a walk and a random motion for points 0 to 4, and 14, 20 and ... |
| `enter_actor_action_one_step_e1` | Puts the actor in action 1, substate 0xE1, saves its start state and publishes the change |

### [player_28_f2.c](player_28_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00561D50` | Shows the actor with full colour as its step 0 begins, then runs the step from jtbl_249724 (func_00561D90) |
| `func_00561D90` | Starts motion 0xF0; once its frame reaches 100 it runs Effect_SpawnAboveActor once (flagged in hasGoal), joins hits and collision again and plays sound 0xD; ... |
| `Enemy_StepHitReact1` | Starts motion 0x12F, then returns the actor to action 1 or moves it to action 4, substate 2 by its health when the animation ends |
| `func_00562040` | Starts motion 0x130, then returns the actor to action 1 or moves it to action 4, substate 2 by its health when the animation ends |
| `func_005620F0` | Runs the actor's step from jtbl_00717C48: func_00562110, func_00562250, Enemy13_StepDie |
| `func_00562110` | Step 0: starts motion 0x131, forgets its targets and plays sound 3, and waits its motion's length over the frame step more; then plays the motion out, counts ... |
| `func_00562250` | Starts motion 0x132 and clears the actor's counters, then returns it to action 1 when the animation ends |
| `Enemy_StartIdleOrDeath` | Starts motion 0x131 from frame 150 in action 4, or motion 0x64 otherwise, on all tracks |
| `func_00569B70` | Plays motion 0x96 or 0x97 with model bone 4 squashed to three quarters of its height, then returns the enemy to action 1 when it ends |
| `func_00569C70` | Action 2: runs its step from jtbl_249740 (two steps) |
| `func_00579C50` | Starts a motion with a contact descriptor, then moves the actor to its next state, or to a flagged one when its flag is set |
| `func_00579FA0` | Sets the actor's byte 0x32 to 0xFF and flags 0x201, runs the handler for its current substate and then Enemy_TiltBone |
| `func_0057A140` | Starts motion 0x12D and clears the actor's counters, then returns it to action 1 when the animation ends |
| `func_0057A730` | Starts motion 0x12C from frame 110 in action 4, or motion 0x64 otherwise, on all tracks |
| `Enemy_StartMotionLayers` | Starts motion id of the thing's kind on each layer of its bank, each at its start frame (layers past two use the first) |
| `Enemy_StartMotionF2` | Starts motion id of the thing's kind on each layer of its bank that is not marked (byte 0x1FF of the layer), each at its start frame; a marked layer is only ... |
| `func_0058B9D0` | Tracks the actor's target, picks a new one in the chase substates and runs the handler for its current substate |
| `func_0058BA50` | Starts motion 0, then moves the actor on when the animation ends or reacts to a target, with a sound for some actors |
| `func_0058BCD0` | Plays motion 0 until the actor's timer runs out, then runs Enemy16_ChooseStep |
| `Enemy_StepSubmerge` | Starts motion 8 with the actor 108 below the height at 0x184, then runs its next step when the animation ends |
| `func_0058C310` | Starts motion 7 with the actor 108 below the height at 0x184, then runs its next step when the animation ends |
| `func_0058CFA0` | Action 3 (hurt): cannot be hit once its health is gone, raises the hurt flag of its set and runs the step from jtbl_249798 (func_0058D000, func_0058D080) |
| `func_0058D000` | Hurt step 0: starts motion 0xE (unless already playing) standing, then hands over to Enemy16_ChooseStep when it ends |
| `func_0058C570` | Action 2: runs its step from D_00718700 (func_0058C590, Enemy16_StepWaitForGrab, Enemy16_StepHoldTarget, Enemy16_StepLungeToBank, Enemy16_StepBiteHeldTarget) |
| `func_0058C590` | Step 0 of action 2: plays motion 9 with two sounds and hides part 0 meanwhile, then comes up out of the water (158 below the water line) with motion 2, ... |
| `func_0058D080` | Starts motion 0xF with the actor flagged, then moves it to action 4 when the animation ends |
| `func_0058D130` | Action 4 (dead): runs its step from jtbl_2497A0 (func_0058D150) |
| `func_0058D150` | Dead step 0: unhittable and out of others' notice; with no health left it starts motion 0x10 (turned back from motion 0xF's heading), marks its set dead and ... |
| `func_0058DA60` | Starts motion 0x10 (or motion 0 outside action 4) on all tracks and activates the track banks |
| `func_005D6720` | Plays motion 0xF to its end, then moves the actor to action 1, substate 5 |
| `func_005D67B0` | Plays motion 0x10 to its end, then moves the actor to action 1, substate 5 |
| `func_005D6F60` | Attacks with motion 0x11, with contact body 0xCD in scenes 0x15 to 0x17 and in room 0xC of scene 0x28, 0x2E elsewhere; runs the next step when it ends |
| `func_005D7060` | Attacks with motion 0x12, or 0x13 for variants 3 and 5, with two contact bodies, then runs the enemy's next step when the motion ends |
| `func_005D7900` | Starts motion 0x14, then runs the actor's next step when the animation ends |
| `func_005D7B00` | Starts motion 0x16 with a timer and, in room 0x1B, sets event flag 0x3C when the timer ends |
| `func_005D9E40` | Starts motion 0x17 (or motion 0 outside action 4) on all tracks and activates the track banks |
| `snap_actor_to_nearest_point` | Finds which of the four fixed points is closest to any visible player, within 1000 units, and puts the actor there with the point's yaw |
| `func_005DA710` | Finds the door an enemy takes next: in room 4 with byte 0xBBB clear it is 5, otherwise the one toward the next room on its set's route (EnemySet_NextRouteRoom, ... |
| `func_0062A330` | Loops the motion in act[3] for the actor's count (once unless it is motion 0), then picks another step, or answers a target found meanwhile |
| `func_0062A430` | Plays motion 7 once: picks another step when it ends, or answers a target found meanwhile |
| `func_0062D0A0` | Starts motion 0x28, then runs the actor's next step or moves it to action 4 by its health when the animation ends |
| `Scissortail_StartMotion8Or9` | Starts motion 8 for response 2 or 6, motion 9 for 7 and motion 0 for any other |
| `func_00631CE0` | Sends our character's state (message 6) once after flag unkFCA is set, when the entry of gWeapons for what it holds has bit 8 |
| `update_held_item` | Per-frame work of the item in hand (bit 31 of the status word asked for it): clears that bit, then uses the item by the actor's class, whether the actor is the ... |
| `Char_Heal` | Heals the actor by mode: restores its full health and/or clears its status bits 1 and 2, then sends the actor state message |
| `Char_FindStandSpot` | Works out where to stand `dist` away from the point at 0x524, along the direction at 0x530, and stores that spot and the heading back toward the point (0xABC ... |
| `Char_IsAheadClear` | Asks Grid_FindOccupantUnder about the point 100 units beyond the spot at 0xABC, in the quarter turn the actor faces, for the room object record 0xCC0, and ... |
| `func_00654A80` | Starts motion 0, counts down the actor's wait and moves it on, or reacts to a target |
| `func_00654FD0` | Plays motion 0 until the actor's timer runs out, then hands it over to its target |
| `func_00656BF0` | Starts motion 0x1B with a contact descriptor, then runs the actor's next step when the animation ends |
| `func_00656E00` | Starts motion 0x1E with two contact descriptors, then moves the actor to action 1, substate 0xD when the animation ends |
| `func_00657120` | Plays motion 0xE to its end, then moves the actor to action 4, substate 0 |
| `func_00657410` | Starts motion 0xC, then runs the actor's next step or moves it to action 3, substate 4 by its health when the animation ends |
| `func_006574B0` | Starts motion 0xD, then runs the actor's next step or moves it to action 3, substate 4 by its health when the animation ends |
| `f2_func_00657550` | Plays motion 0xE to its end, then moves the actor to action 4, substate 0 |
| `func_006575E0` | Starts motion 0x10, then runs the actor's next step or moves it to action 4, substate 4 by its health when the animation ends |
| `func_006577B0` | Turns the actor by its previous state, starts motion 0x11, then moves it to action 4, substate 1 or 2 by its health when the animation ends |
| `func_006F20D0` | Plays motion 0 until event flag 0x55 is set, then motion 1 to its end, and fades the enemy out by 8 a frame into action 4 |
| `func_006F3A70` | Starts motion 7, then moves the actor to action 1, substate 8 once it passes frame 20 |
| `func_006F4DE0` | Moves to the next phase, clears the actor's tilt, sets a countdown and a speed and starts motion 9 |
| `func_006F4E50` | The same step as the crow's func_005B7A30 through its own copy of Crow_SetMotion: rises by its speed, kept 20 below the room's ceiling for variants other than ... |
| `func_006F5A60` | Starts motion 0x10, then starts motion 7 and moves the actor to action 1, substate 8 when the animation ends |
| `func_006F6C00` | Shows the actor, sets a wait from its data and starts its motion, then moves it on when the wait ends |
| `func_006FE7E0` | Waits out the actor's timer in its current motion, then runs func_00701FE0 |
| `func_007000E0` | Starts motion 0x1B on the actor and ticks it until its animation ends, then runs the next step |
| `func_00701AC0` | Reacts to a hit with the motion D_24A590 gives for its direction (0xB37), turning it half round first when motion D_0071A0D4 was playing, then runs ... |
| `func_00704610` | Counts down the actor's wait and, when it ends, moves it to its next step |
| `func_00705370` | Starts motion 0x1B on the actor and ticks it until its animation ends, then runs the next step |
| `Enemy_AttackIsActive` | Tests whether the first motion layer is inside the strike window of one of four motions, like Thanatos_IsInStrikeFrames with this actor's own motions and frames |
| `func_00707F10` | Reacts to a hit with the motion D_24A5C8 gives for its direction (0xB37), turning it half round first when motion D_0071A0D4 was playing, then runs ... |
| `func_00709C00` | Starts a motion in its first substate and steps the animation in its second |
| `func_00709C60` | Starts `motion` on each of the thing's layers, each layer's motion picked by func_00709D40, blended over 8 frames (no blend when no motion played yet), and ... |
| `func_00709D40` | The motion layer `layer` plays for func_00709C60's motion: 0x6A to 0x6D, and for motion 2 a random one of three from the kind's row (kind 0xF D_00750300, kind ... |
| `func_0070BA50` | Starts a motion and ticks it, then moves the actor on when the animation ends or a target appears |
| `func_0070C2B0` | Plays motion 0 with motion 0x29 on layers 4 and 5, then turns the actor half a turn and returns it to action 1 in the substate kept in act[3], unless ... |

### [player_30_f2.c](player_30_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_StepIdle` | Idle step handler: step 0 starts motion 0 and, right after action 0, arms a wait of 60 ticks; a variant 4 enemy goes to step 2 |
| `Enemy_StepFollowRoute` | Walk step handler: step 0 starts motion 3 and, when the room has route points, refreshes the route goal (keeping the old one when the previous action was the ... |
| `func_0058BB30` | Enemy_StepFollowRoute's walk step for another enemy: step 0 starts motion 1 (unless it is already playing) and sets its route goal; step 1 hands over to ... |
| `Enemy_StepTurnToFace` | Turn step handler: step 0 picks motion 8 or 7 and a turn rate by the side its target is on (the bearing at 0xBF4); step 1 turns the actor each frame and hands ... |
| `func_005D6240` | Sets player flag 0x2B while the actor is below 4500 on the Z axis |
| `func_005D6320` | Step handler: step 0 sets track flags and starts motion 0xC, step 1 starts motion 4 when it ends, and step 2 turns the actor toward the fixed point at ... |
| `func_005D6BB0` | Slides the actor back to a saved place: step 0 divides the move at 0xCC8 and the turn by 20 frames and starts motion 3; step 1 applies them each frame and, ... |
| `func_005D6D30` | Step handler: runs the per-step function (second action byte) from the table, and hides the actor and ends it in action 5, step 6 once it is no longer in its ... |
| `func_005D79A0` | The same step handler for the kind that raises flag 0x10 of its set (byte 0x45) and passes the set's number to the step function |
| `func_005D7BF0` | The same step handler for the kind that also sets flags 0x301 at 0xCB0 and, on its first step, bit 0 of byte 0x115 |
| `func_005D8C20` | Picks the actor's next step by its variant (byte 4): 0 chooses step 9 or 2 at random, 4, 2 and 3 run their own start functions, anything else starts step 1 |
| `func_005D9440` | Calls Actor_SetAction with 2 and 4 while the actor is below 3900 on the Z axis, otherwise with 1 and 0xD |
| `func_005D9490` | Picks the step for Actor_SetAction |
| `Enemy_PickAttackStep` | Picks the next step in action 1: step 7 when the target is more than 0x2000 to either side, a random one of two steps from a table when it is within 600 units, ... |
| `Enemy_RollStepTimer` | Arms the actor's timers for its next step: clears 0xC and 0xE, then in action 1 sets 0xE to a random wait (180 to 299 ticks for steps 1 and 0x11, 60 to 119 for ... |
| `Actor_ChangeMotionSlow` | Starts motion `motion` with a 40 frame blend (16 times gFrameStep for motion 0x10) unless it is already playing, in which case it only advances the animation ... |
| `func_005DA620` | Moves an enemy that is ours to run along its room route: its set's route position is looked up from the room (in room 4 with byte 0xBBB 0) or advanced, then ... |
| `EnemySet_NextRouteRoom` | The room after the set's current one on its route (D_00753180, two bytes a stop), looking from the set's route position (byte 0x40) on and wrapping after five ... |
| `func_0060FFA0` | Shows the actor on its first step and starts motion 0x64 on every track bank; after that it advances the animation tracks |
| `Char_WakeOnButton` | When flag 0x80 of the actor's byte at 0xCEA is set and one of the buttons 0xF3F is held, sets flag 0x20, enters action 1 with motion 0x2050, sends the state ... |
| `func_0062A6D0` | Turn step handler: step 0 picks the turn direction and motion 0x11 or 0x10 by the fourth action byte; step 1 turns the actor each frame, rerolls its step when ... |
| `func_0062D320` | The same step handler with motion 0x27, for the kind that also sets byte 0x32 to 0xFF; it hands over to action 4, step 1 |
| `Scissortail_StepFadeOut` | Fade-out step handler: step 0 sets the timers to 60 ticks (over gFrameStep); step 1 fades the actor's colour and alpha to 0 as the timer runs down, then hands ... |
| `reroll_actor_step` | Saves the actor's action and step and restarts it in action 1: steps 0 to 3 are followed by a new one of them at random (mostly 2), any other by step 0, with ... |
| `choose_response_action` | Picks the actor's next action from the interaction response code for its target: code 1 gives action 1 step 6 or 7 by chance; code 3 runs ... |
| `Scissortail_PickNextStep` | Picks the actor's next step: while it has health left, restarts action 1 or hands over to Scissortail_ReactToHit by its second action byte; otherwise starts ... |
| `func_00630260` | While its set's byte 0x39 is set and it is not in action 1 step 9 or 0xA, keeps the enemy hidden |
| `func_00630BD0` | Starts the motion for the actor's step: 0x27 in action 4, 0 in action 5, otherwise the one named by its fourth action byte, then activates the track banks |
| `Actor_GetPartPosition` | Copies the position of bone `idx` of the actor's model into `out`, or the actor's own position when it has no model or no bones |
| `ready_held_item_use` | In action 5 with flag 0x800000 set, lets a player use the item in hand (an offline partner counts as holding the buttons 0x440): when the weapon's flags at ... |
| `choose_actor_gauge_flag` | Sets or clears flag 0x800000 of a player |
| `func_0063A6B0` | Runs Char_TakeIfNearer against every player other than the actor itself and returns the last non-zero result |
| `func_0063A750` | Runs Char_TakeIfNearer against every actor of another kind in the table and every actor of the linked list, and returns the last non-zero result |
| `kill_player_actor` | Kills our own player (the first one offline): drops what they hold, sets action 4 step 7 with the dead status flags and sends that state |
| `Virus_GetPercent` | The actor's virus count as a percentage of what its character can take |
| `actor_gauge_threshold` | The virus count that is `percent` of what the player's character can take, plus 5 |
| `roll_eight_chances` | Rolls eight times against a percentage (the argument plus the value at 0xBD4, plus 5 when the actor has item 0x1A3, kept between 0 and 100) and returns a byte ... |
| `func_0063D680` | Starts action 1, step 0xB8 unless the blocking test 7 says no; returns 1 when blocked, 0 when started |
| `Player_LeaveRoomTemporarily` | For the local player's actor: sends its full state and, if it carries held-item flags, an item event, while the actor is briefly in action 0x30; then restores ... |
| `func_0063E180` | Offline, scales a partner's two counters at 0x138 and 0x14E by the difficulty's factor (D_00728430) |
| `func_0063E290` | The room object record under the actor, when its height is within 90 units of the actor's; NULL otherwise |
| `GridRecord_GetPosition` | Works out where a room object stands: the grid's origin plus 50 units a tile and 25 a half tile |
| `func_0063E440` | Finds how far a room object's item object must move to stand 51 units from the object's place, along the line between them on the ground: writes the move to ... |
| `reset_player_frame_and_step` | Clears the actor's per-frame fields, then runs the start-of-frame helpers (position displacement and matrix) |
| `func_0065A490` | Whether player `id` cannot be caught: not in the game or down, failing the id's flag test, in state 0x1A, 0xA0 or 0xB0 (byte 0x54B), in state 0x90 with byte ... |
| `Claim_TakeOrRelease` | Claims or releases a player's timed slot and, in a running session, sends the new state to the other players |
| `Actor_Hide` | Hides the actor and sets its byte 0x32 to 0xFF |
| `func_006F6BE0` | Runs the handler for the actor's current substate |
| `func_006FB020` | Job: shows the message of the job's third argument for 60 frames and ends the job; unless Player_IsBusyOrFlagged allows the local player, the map cannot be ... |
| `func_006FB9F0` | Job: ends at once for a computer partner; otherwise sets script counter 2 to the difficulty's entry of D_0074EF10 (the first row offline, the second online), ... |
| `func_006FE170` | Runs the handler for the actor's current substate |
| `func_006FE870` | Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0 |
| `func_006FF230` | Runs the handler for the actor's current substate |
| `func_00703560` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_007046A0` | Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0 |
| `func_00707E90` | Runs the interaction update of mode 2 for player p with b - 0x10 |
| `func_00708D80` | Puts the actor in action 0xA, step 0 |
| `func_00709BF0` | Hides the actor |
| `func_0070D200` | Sets bit 4 of byte 0x45 of the actor's enemy set |
| `func_0070DE40` | Saves the actor's action and step, starts the given ones with their timers (Enemy44_SetStepTimer) and sets its message number (0xC54) to 1 |
| `func_0070FA20` | Whether the actor stands in the box x 6250 to 6850, z 6550 to 7150 |
| `func_00710190` | Puts the actor in action 1, step 8 |

### [player_32_f2.c](player_32_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005625B0` | Saves the actor's action and step, starts the given ones with their timers (func_00562600) and sets its message number (0xC54) to 0x18 |
| `func_00562600` | Sets the timers of a new step: action 1 step 0 picks one of three variants and waits 300 to 479 frames; action 3 step 0 picks a variant; action 4 step 0 waits ... |
| `Actor_StartMotionIfNew` | Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation |
| `func_0056A330` | Saves the actor's action and step, starts the given ones with their timers (func_0056A380) and sets its message number (0xC54) to 0x18 |
| `func_0057A6E0` | Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation |
| `func_0058C3C0` | Moves an actor over 20 frames along a stored offset and turn while it plays motion 1 or 2, then restores its saved position, heading and action |
| `func_0058D5F0` | Saves the actor's action and step, starts the given ones with their timers (Enemy16_SetStepTimer) and sets its message number (0xC54) to 1 |
| `Actor_SetAction` | Saves the actor's action and step, starts the given ones with their timers (Enemy_RollStepTimer) and sets its message number (0xC54) to 1 |
| `func_00601BB0` | Puts the actor in action 1, step 0, with flag 0x1000 and its byte at 0xBE8 set, and sends its state to the other players |
| `Scissortail_RecoilThenRecover` | Plays reaction motion 0x20 and, when it ends, picks the recovery that matches the actor's health |
| `Health_GetReactChance` | The chance in per cent, by how much health is left: 4, 8, 20 or 80 |
| `Scissortail_ReactToHit` | Rolls a chance from the actor's health fraction (4, 8, 20 or 80 per cent); on success the actor starts action 1 step 9 or 4 (and phase 2 in two states), ... |
| `Scissortail_CheckSideWall` | Traces a segment of the preset length sideways from the actor (to the left or right of `yaw` by a quarter turn); when it hits something, turns the actor ... |
| `func_00630E60` | In action 1, step 0xB, takes the actor's position as that of the last frame; then builds its tilt (the quaternion at 0xD30) from the vector at 0xD18 and ... |
| `func_00630FE0` | Puts the actor in action 1, step 0xC |
| `func_00631C50` | For a player-kind actor, counts a point at 0xFCA up to 255 while its weapon has flag 8; otherwise copies the actor's byte at 0xC8C to 0xC8F, sets bit 0x20 of ... |
| `func_00633B30` | Tells whether an action state may be left: true for the listed kinds in byte 0x54B, for kind 0x1A unless step 0x34 is current, and for action 2 step 0x32 |
| `Char_ResetHeadLook` | Stops a character's head look: clears its mode, its turn, its angles, the one it looks at and the wait before it looks for another |
| `Char_IsAiming` | Tells whether the actor in action 2 is in step 1, 0x32, or step 2 with flag 8 on its weapon |
| `func_0063A420` | Clears flag 0x08000000 of the actor |
| `func_0063AAE0` | Clears a player's frame count at 0xD2C |
| `Actor_FindByNumber` | Finds an actor by its number: 0xFF is none, 0x80 to 0x87 the players, from 0x88 the actors Npc_FindInUseByModel finds, and below 0x80 the thing of that enemy ... |
| `Char_LoadWhileHeld` | Plays an item-use motion: uses the item at the event frame and advances the motion; when the track ends the actor moves on to the next step if the item is at ... |
| `Char_LoadWhileHeldB` | Plays an item-use motion: uses the item at the event frame and advances the motion; when the track ends the actor moves on to the next step if the item is at ... |
| `Char_LoadWhileHeldC` | Plays an item-use motion: uses the item at the event frame and advances the motion; when the track ends the actor moves on to the next step if the item is at ... |
| `func_006538F0` | Hides the actor and sets its byte at 0xC9E |
| `func_00653E60` | Hides the actor and sets its byte at 0xC9E |
| `Enemy_ChangeAction` | Saves the actor's action and step, starts the given ones with their timers (Enemy18_SetStepTimer) and sets its message number (0xC54) to 1 |
| `func_0065B640` | Puts the actor in action 1, step 0xE |
| `f2_func_0065B660` | Sets the colours of the model's first material: for kind 0 with unk4 1 the first colour from D_007202E0 and the second from D_007202F0, otherwise grey (0.1 ... |
| `func_0065F590` | Online, stores the server's answer to a pick-up (0xB4C) and the request it answers (0xB4D) in player n - 1 |
| `Claim_ClearOwners` | Clears the claim owner tables (File 1's initialize_claim_owner_arrays without the pending commands) |
| `MotionEvents_00697BA0` | Motion events of things of kind 0x21: the sounds and attacks of each motion as its listed frames pass; some attacks depend on the variant (0xBD2) |
| `func_006F3020` | Picks the actor's target and runs the handler for its current substate |
| `func_006F4D00` | Runs the handler for the actor's current substate when it has a target |
| `func_006F4D40` | Runs the handler for the actor's current step (six steps) |
| `func_006F5500` | Runs the handler for the actor's current step (six steps) |
| `func_006F5A10` | Flags the actor's slot and runs the handler for its current substate |
| `func_006F64C0` | When the actor's timer is set and it has fallen to its resting height, runs its landing step and clears the timer |
| `func_006F6510` | Sets the actor's flags (4 in unk54A, 0x201 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its current substate |
| `func_006F6830` | Runs the handler for the actor's current substate |
| `func_006F6B80` | Hides the actor and sets the flags and values that keep it out of play |
| `Enemy_GoAfterTarget` | Sends an enemy that has a target after it: action 1, substate 7, or Enemy_PickNextIdleStep's idle step while its interest in that player is under 250 and no ... |
| `func_006F74C0` | Puts the actor in action 3 with substate 7 or 6, by a flag |
| `Vec3_Set` | Stores x, y and z in a vector |
| `func_006FC0C0` | Resets the actor to kind 3 and tells the other actor to wait for an interaction (code 5) |
| `func_006FC0F0` | Once per job: for args[0] 0x1D or 0x1E, gives the character its stand position (4550, 0, 7740 facing 0x8000, or 4550, 0, 7550 facing 0) with a walk-on of 170, ... |
| `Job_WaitForBitsSetFlag` | Job: clears the byte at 0x491192, waits until it has every bit of args[0], then sets event flag args[1] as ours and ends |
| `func_006FD540` | Job: shows room camera args[0] for args[1] frames with the player held (reaction 5) and the status menu closed, then gives the camera and the player back and ... |
| `func_006FD630` | Job: as func_006FD540, but at the end sets event flag args[2] as ours and leaves the camera forced |
| `func_006FE890` | Runs the handler for the actor's current substate |
| `func_006FF600` | Works out the turn step and the number of frames the actor needs to face a target point |
| `func_00700190` | Runs the handler for the actor's current substate |
| `func_00701A70` | Flags the actor's slot and runs the handler for its current substate |
| `func_00703720` | Steps the NPC's conversation turn (Npc_StepConversationTurn) |
| `func_00703730` | Empty function |
| `func_007046C0` | Runs the handler for the actor's current substate |
| `func_00705060` | Runs the handler for the actor's current substate |
| `func_00705530` | Works out the turn step and the number of frames the actor needs to face a target point |
| `func_00707740` | Moves the actor's record along its route to the next point and updates its position |
| `func_00707EC0` | Flags the actor's enemy set, clears its "told the others" byte and runs the handler for its current substate |
| `func_00708D00` | Tells whether the actor's saved action (0xCDA) is 1, 5 or 6; the two branches on its definition test the same |

Drafts that do not match the game yet: `interpolate_position_smooth`, `Vec3_BlendSpeedingUp`.

### [player_34_f2.c](player_34_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_ResetForRoomChange` | Resets an actor's per-room state when it changes rooms: clears its flags and speed, clears its twelve motion layers, clears the link words at 0xCF0 to 0xCF8 ... |
| `Player_LiftEnterUp` | Action handler of a player: step 0 enters state 0x1A (byte 0x54B) and falls into step 1, which starts motion 0x205D, blending over 6 frames unless it comes ... |
| `Player_LiftEnterDown` | The same steps as Player_LiftEnterUp with motion 0x205E, asking Zone_CheckLiftFloor with 1 |
| `Player_DoorSlideOut` | Action handler: step 0 enters state 0xD, step 1 starts motion 0x204B and starts adding up the root motion's x, step 2 adds each frame's move until the sum ... |
| `Player_DoorExit` | Action handler for entering a door: step 0 enters state 0xB, requests the room owner when the actor has the byte at 0xABA, remembers the door spot from the ... |
| `Player_LiftArrive` | Action handler: step 0 refreshes the actor's class, moves it to its saved position and starts the effect, step 1 starts motion 0x205D or 0x205E by the action ... |
| `Player_LiftWait` | Action handler of a player: starts motion 0x205F (blending over 6 frames, or at once from motion 0x205C) and then plays it at the speed at 0xBC0 |
| `Char_PlayScriptedMotion` | Action handler: steps 0 and 1 pick the motion by the action's step (0x48 or 0x49, the second possibly swapped for the value at 0xFF2 and with a random wait of ... |
| `Player_DoorEnter` | Action handler of a player going to a door: step 0 keeps the spot at 0xABC and the heading at 0xAC8 and starts walking there, and steps go on until the player ... |
| `Player_DoorEnterQuick` | Action handler for leaving a door: on a motion change it restarts the action 1 step 0x4A; otherwise step 0 remembers the door spot from the actor's members and ... |
| `Player_DropIntoWater` | Action handler for a door jump: step 0 remembers the door spot and steps toward it; later steps start motion 0x1018, wait for it, fall until the actor reaches ... |
| `Char_PlayConditionMotion` | Action handler: picks the motion from the table D_00728F40 by the byte at 0xBB3 and the actor's condition (column 3 while flag 8 is set), starts it and waits ... |
| `Player_DuckOrCrouchReact` | Action handler: step 0 enters state 0x80 and clears the speed vector, step 1 starts the motion reference D_0071E018; step 2 jumps to step 3 (motion 0x307B) ... |
| `Enemy_InitFollower` | Start of an actor that belongs to an enemy of kind 0x40: builds its matrix, hides it, sets its defaults and takes the first active enemy of that kind as its ... |
| `Actor_ApplyScaledRootMove` | Moves the actor by its speed at 0x4E4, turned by its rotation, with only the height kept and scaled by 0xC58, times the factor at 0xF0 |
| `Enemy_CountActiveKind3F` | Counts the visible enemies of kind 0x3F that are in action 2, for an actor whose variant byte at 5 is 2; 0 for any other |
| `Enemy_SlideToSavedPos10` | Action handler that slides the actor to a saved place: step 0 divides the move at 0xCC8 and the turn by 10 frames and starts motion 2; step 1 applies them each ... |
| `Enemy_UpdateClassA` | State dispatcher: on the first step it shows the enemy at its type's size and sets its collision mask and its value from D_00720940; every frame it runs the ... |
| `Enemy_UpdateClassB` | The same state dispatcher for the state with the handlers at D_00720190; every frame it also raises flag 0x10 of the enemy's set and sets byte 0x32 to 0xFF ... |
| `Enemy_UpdateClassC` | The same state dispatcher for the state with the handlers at D_007201B0; it sets byte 0x32 to 0xFF once the health is gone and only sizes the enemy in steps 0 ... |
| `Enemy_DeathCollapse` | Action handler of a dead enemy: step 0 clears its health and starts motion 0x13, turning it round when it came from motion 0x18; step 1 starts motion 0x14 ... |
| `Boss_DeathUnderbelly` | Action handler: step 0 clears the actor's health, marks its enemy set and, in room 0xA variant 0x20, puts the actor at its fixed spot and raises event flag ... |
| `Enemy_Revive` | Action handler: step 0 shows the actor, restores its full health, sends the action record and, when Enemy18_ClingToWall accepts, starts motion 0xA, otherwise ... |
| `Enemy_PickNextAction` | Picks the enemy's next action: remembers the current action and step, clears the phases, runs the chooser for its variant (byte 5) and arms its timers |
| `Boss_ChooseNextAction` | Picks the enemy's next state: 1 step 0xD while it is more than 50 short of the x limit 11488, 2 step 5 when the player passes the interaction test, 2 step 6 ... |
| `Enemy_OnHit` | Starts the answer to a hit: remembers the player the enemy holds, passes a pending 1 at 0xB36 on to that player as 6, works out which side the player is on, ... |
| `Actor_ChangeMotion` | Starts the given motion on the actor with the given start frame and a blend picked by the motion it comes from and goes to (20 into or out of 0x1F or from ... |
| `Boss_NearestMarkerLine` | Finds which of the three z positions in D_007201F8 is nearest to the actor, within 1000 |
| `Boss_PickLineAttack` | When the room is ours to run and the timer at 0xD28 is spent, notes which of the three z positions the enemy is nearest to and picks action 1 step 0xB or 0xC ... |
| `Enemy_HideIfRoomDone` | Hides the actor, unless its variant byte at 5 is 2: while Options.scenario is 0x15 to 0x17 and the event flag numbered like the current room is set, and in ... |
| `Actor_VariantSoundAtFrame` | Plays a sound once the actor's motion crosses `frame`: the base number plus 16 times the actor's variant (byte 5), plus a random offset below `count` when that ... |
| `Session_ReleaseGoneSlots` | Frees the claim slots whose owner is gone: offline a character that is out of the game, online one that has left the session |
| `Enemy_WalkToGoal` | Walks the actor toward the point at 0xD84 and picks its next action when it is within 50 of it |
| `Enemy_ChaseTarget` | Step of a slow chase: plays its motion, keeps its goal and turns toward it at a quarter of the turn limit |
| `Enemy_SlideToSavedPos20` | The same steps as Enemy_SlideToSavedPos10 over 20 frames, starting motion 3 when byte 0xCE2 says the place is far and motion 2 when it is near |
| `Enemy_HoldTarget` | The same grab step as Zombie_SecondGrabHold, for the grab that Zombie_FirstGrabConnect (zombie/substeps_f2.c) starts |
| `Enemy_SlideToSavedPos20B` | The same steps as Enemy_SlideToSavedPos10 over 20 frames, starting motion 7 through func_006F7500 |
| `Enemy_ThreePartMotion` | Action handler of a fall: plays motions 0x11, 0x14 and 0x17 in turn and then goes to action 4, step 1 when its set's byte 0x44 is 1 and step 0 otherwise |
| `Enemy_UpdateBrain` | Runs the handler for the actor's current step, unless byte 0xD6B is 0 and it can pick a target: then Enemy41_PickCloseAttack may start the next action when ... |
| `Enemy_FindPlayerInSight` | Looks behind the actor: takes the position of the player at D_24B2C4 as its goal (0xC60) and returns the number of the first of the four players that the ... |
| `Enemy_SlideToSavedPos10B` | The same steps as Enemy_SlideToSavedPos10, starting motion 5 through func_00701F10 |
| `Enemy_SlideToSavedPos10C` | The same steps as Enemy_SlideToSavedPos10, starting motion 4 or 3 by byte 0xCE2 unless motion 0x6E or 0x6F already plays |
| `Enemy_SlideToSavedPos20C` | The same steps as Enemy_SlideToSavedPos10 over 20 frames, with the motion routines Enemy44_PickMotion and Enemy44_AdvanceMotions |

### [player_36_f2.c](player_36_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Boss_UpdateTable1` | Runs the handler for the actor's current step; on the first tick it first sets the actor's alpha (0xCE7) to full and its 0x115 flag |
| `hold_actor_hidden_until_scene_ready` | Holds the actor hidden: step 0 hides it, step 1 ends the action when the scene flags ask for it, otherwise, once we own its room and the flag of its enemy set ... |
| `update_pose_following_effect` | Render work that follows an actor's pose: it starts with a 60 tick pause, then shows only while the source actor is in action 1 step 0xB6 or 0x40 with motion ... |
| `Scissortail_AttackTarget` | While the actor has a target, plays motion 0x12 with a contact descriptor, waits for the animation (timed from a table) and then responds to the target |
| `Boss_UpdateTable2` | Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health left and, on the first tick, showing it ... |
| `play_category_motion_then_follow_up` | Starts a category motion chosen by the action's variant, waits for the animation to end, then switches to the follow-up action |
| `Scissortail_RecoilThenFall` | Plays reaction motion 0x21 and, when the animation ends, switches to action 4 step 0 |
| `Boss_UpdateTable3` | Runs the handler for the actor's current step after marking it when it has no health left and, on the first tick, showing it with full colour |
| `run_reaction_motion_steps` | Reaction action: step 0 starts the motion (turning the actor a little when it was playing motion 0x23 or 0x24; an actor with no health left goes to step 2), ... |
| `Char_PickEndAction` | Sends the actor to its dying state or to a recovery state by its flags, drops what it holds and tells the others |
| `Char_Get` | Returns a character by type and number: 0 a player, 1 an NPC, 2 the enemy that an enemy set placed |
| `Player_GetVirusPercent` | Returns the current player's virus percentage |
| `Char_CannotBeDisturbed` | Tells whether the actor is hidden, flagged out, or in one of the action 1 states that must not be broken off |
| `nudge_actor_by_surface_offset` | Carries the actor along with the room object it stands on (one whose word at 0x2C is set), unless its flags forbid it; returns whether it moved |
| `Enemy_Update` | State dispatcher of an enemy's free actions: runs Enemy_UpdatePlayerInterest, which counts how often it came close to a player, looks for a target in steps 3 ... |
| `Actors_UpdateInOurRoom` | Once a frame, for each NPC in our player's room: its floor switches, held item, step, head and face |
| `Npc_UnplaceModel` | Marks the first free record of an NPC model as not placed (File 2 skips records with the byte at 3 set) |
| `Job_PlacePlayerAtProxy` | Once, hands the player's actor the interaction proxy named by the job (its own position and heading become the place to stand), then waits 150 frames and ends ... |
| `Npc_InitActor` | Puts the actor into its start pose: builds its matrix from its rotation, clears its counters and flags and starts action 4 (hidden) when event flag 0x55 is up, ... |
| `Actor_BeginSlide` | Moves to the next action step, sets a blend length from the frame rate and spreads its velocity and the return to level pitch over that time |
| `Actor_CheckSpecialFloor` | Keeps the actor at or above its floor limit, finds the floor 500 units above its position down to it, and starts Effect_SpawnForEnemy when it dropped through ... |
| `func_006F6F10` | Chooses what the actor does about its target, as Crow_ChooseActionF2 does for the crow: keeps going (action 1, step 8) when the target is in a state it ... |
| `Enemy_EnterActionStep` | Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in action 10, 1 otherwise) |
| `Job_SpawnFourEffects` | Starts effect 12 at four positions, giving each the job's first two values, then ends the job |
| `Motion_IsInHitWindow` | Returns 1 while motion 0x82 is between frame 0 and 28 or motion 0xD3 is between frame 150 and 168, otherwise 0 |
| `Npc_PickRouteSpot` | Samples a node's first route point, which it does not use, and updates the actor's record with a random descriptor index 0 to 7 |
| `func_00702220` | Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2C8) and counter (D_24B2D0): picks one of sixteen actions at random ... |
| `Npc_IsInSpecialMotion` | Tells whether the actor's motion at 0x1F2 is 0x6E, 0x6F or 0x70 and differs from the one at 0x212 |
| `Npc_ApplyBoneAngles` | Applies the actor's two stored angle triples (at 0xD2C and 0xD3E) to model nodes (the first to the node at 0xD3D and to node 4, the second to the node at ... |
| `func_007037C0` | Runs the handler for the NPC's current phase (four phases) |
| `Npc_UpdateBrainA` | Runs the handler of the actor's current step; while the byte at 0xD6B is 0 and it finds a target it goes to Enemy_PickStepFromTable or func_007086A0 instead |
| `Npc_UpdateBrainB` | Follows the actor's target: with no target runs Enemy_ResetShapesAndDecide; when the target gate admits it hands over to Enemy_PickStepFromTable; otherwise ... |
| `func_00705AA0` | 1 when the target in D_24B2EC should be dropped: a player or NPC who is out of the game, has bit 0x400 or 8 of 0xBB8 set or is in motion kind 0xA; any other ... |
| `func_007086A0` | Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2F0) and counter (D_24B2F8): picks one of sixteen actions at random ... |
| `Npc_IsInSpecialMotion2` | Same test as Npc_IsInSpecialMotion, for another kind's table |
| `Npc_TickLoopTimer` | Counts the frames in which Player_OwnsActorRoom holds and after 30 of them sets byte 0xC54 to 0x47 and starts again |
| `Npc_ApplyBoneAngles2` | Same as Npc_ApplyBoneAngles, for another kind |
| `Actor_PlayThenHide` | Step 0 sets the x and z scales to 1.0 and calls func_00709C60, step 1 runs Enemy_AdvanceTracksAndLoop, any other step hides the actor |
| `Enemy_FindLinkedKinds` | Looks up the first live actors of kind 0xF and 0x2A in the actor list and links them at 0xD38 and 0xD3C when not linked yet |
| `func_0070F8F0` | Whether, in motion 0 or 1, neither linked actor (kinds 0xF and 0x2A) is in motion 1 or 2 (a missing one counts as not) |
| `Enemy_CheckDeathOrHit` | Switches the actor to action 4 (step 2 when it has no health left, step 0 when Enemy44_HurtSecondPart allows); returns 1 when it switched |
| `func_0070FDC0` | Wakes the first live actor of kind 0x3E whose unk4 is id: one frame less on its timer than this one, its angles cleared and, when byte 0xC56 names a player in ... |

### [player_37_f2.c](player_37_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_StartMotion1` | Starts motion 1, then sends the actor to action 1, substate 9 when the animation ends |
| `Enemy_WaitThenFinish` | Starts motion 0 and counts down the actor's wait, then runs its next step |
| `Enemy_StartMotionC` | Starts motion 0xC, then sends the actor to action 1, substate 6 when the animation ends |
| `Enemy_GetUpFromKnockdown` | Starts motion 0x15 and clears the actor's counter, then runs its next step when the animation ends |
| `init_actor_frame_counts` | In step 0 sets the byte at 0xCE5 to 30 and the timer at 0x12 to half a second (15 or 30 frames, by the 30-frames option); always returns 0 |
| `Effect_SpawnUnderOwnerPeriodically` | Render work that, while its owner is flagged 2, in this room and above the height at 0x184 (tested when unk188 is 1), creates effect 7 at the owner's floor ... |
| `Enemy_FlyChaseA` | Walks after the target in motion 8: turns toward the goal (or the target, when gNavNodeCount is 0) by at most unkBDA a frame, and answers the target when the ... |
| `Enemy_FlyChaseB` | Walks after the target in motion 9: turns toward the goal (or the target, when gNavNodeCount is 0) by at most unkBDC a frame, and answers the target when the ... |
| `Actor_UpdateInvulnerable` | Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its full colour |
| `load_spawn_table_and_place_actors` | Loads the table of start positions and places every active actor that has not started yet at the position and heading its slot names |
| `func_006511E0` | Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1180 bytes, keeping its kind |
| `func_00652820` | Finds the active entry of the first list (gNpcList) whose character byte is who |
| `Zombie_StartIdle` | Starts the actor's chosen motion (re-picking it unless the actor came from the matching state) and clears its counters |
| `Zombie_StartMotion13` | Moves to the next phase and starts motion 0x13 |
| `Zombie_WaitUntilNear` | Plays motion 0x13 and waits for the target to be near, then counts down a wait and moves the actor to action 4 |
| `Zombie_WaitUntilNear2` | Plays motion 0x12 and waits for the target to be near, then counts down a wait and moves the actor to action 4 |
| `Zombie_StartMotion13B` | Moves to the next phase and starts motion 0x13 |
| `Zombie_ThenMotion29` | When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4 |
| `Enemy_StartMotionBlended` | Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing |
| `func_006F2740` | Wild Things' enemy-set operation: runs a route record of kind x 0 or 1; y 0 starts it, y 1 moves it on (as Route_StepKind0Record, with a second kind) |
| `Enemy_IdleLookout` | Idles with motion 0 for a random number of loops, then picks the next idle step (Enemy_PickNextIdleStep) |
| `Enemy_IdleLookout2` | Idles with motion 1 once, then picks the next idle step (Enemy_PickNextIdleStep) |
| `Enemy_IdleLookout3` | Idles with motion 6 for a random number of loops, then picks the next idle step (Enemy_PickNextIdleStep) |
| `Enemy_FloatUp` | Slides the actor up to a height limit while its rotation eases back, then moves to action 5, substate 3 |
| `Enemy_LoopMotion15` | Plays motion 0x15 on the actor and restarts it when told to |
| `Enemy_AppearAndSpin` | Keeps the actor hidden until its record is active, then shows it, starts motion 7 and turns it each frame |
| `Enemy_PickNextIdleStep` | Saves the actor's action and picks the next substate of action 1: one of the other two in its D_0074ECE0 row (by unkB9F), or 9 when the substate was 7 or more |
| `Enemy_NoOpCheck` | Reads the enemy's step when it has a target and is in action 1; nothing uses it |
| `Enemy_InitStepTimer` | The same timer set-up for the other actor kind |
| `Enemy_EnterDamageStep` | Puts the actor in action 3 and picks its substate from the given kind and whether it has a flag set |
| `func_007036D0` | Sets the actor's mode to 2 and its first state byte to 1 |
| `Npc_RunTalk` | Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change |
| `func_007039B0` | Sets flag 0x4000 on the actor and clears bit 0 of its control value, then runs the next step when the actor is idle |
| `Enemy_PlayThenFinish` | Starts motion 0 and counts down the actor's wait, then runs its next step |
| `Crow_SetMotionCopyF2` | File 2's second copy of Crow_SetMotion, which this actor calls: changes motion only when it is playing a different one; action 1 blends for five frames per ... |

### [player_38_f2.c](player_38_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_U16` | Returns its argument as an unsigned 16-bit value |
| `Player_UpdateGunElevation` | Sets our player's gun elevation: towards the enemy it aims at (bone unk551, 80 lower for an item with flag 0x1000000) when the auto-aim applies, otherwise from ... |
| `Distance_ToLevel` | Returns 10 for a distance up to 100 units and one more for every 10 units beyond that (40 at 400) |
| `EnemySet_RunScenarioOp` | Runs the scene's own record operation for the five scenes (6, 10, 15, 26 and 40) that have one |
| `Enemy_UpdateStepA` | Updates the enemy's interest in the players, shows it in full colour on its first frame, runs the handler for its substate and turns model bone 3 one step ... |
| `Enemy_UpdateStepB` | Shows the enemy in full colour on its first frame, runs the handler for its substate and turns model bone 3 one step back |
| `Enemy_InitDifficultyTimer` | Clears the enemy's wait; in action 4, substate 0 it gets the wait gGameDifficulty's difficulty gives for byte 0xC47 |
| `Enemy_TakeCachedTarget` | Takes the cached candidate as the target when it is a player or an enemy (class 0 or 1) and answers 1, else clears byte 0xB36 and answers 0 |
| `Actor_RunDash` | Dashes ahead in motion 0xA with its contact bodies attached |
| `Actor_RunStrike` | Strikes with the contact bodies attached for the length of the motion; when the hit lands it goes to action 1, substate 0xF (before frame 60 of the motion) or ... |
| `Actor_RunCollapse` | Collapses: on entering it clears the health, sets the room flag 0x34 (outside room 27) and the reaction settings, then waits out the motion |
| `Char_ChangeHealth` | Changes a character's health by delta: mode 0 hurts (returns 1 when it reaches 0), mode 1 heals up to the maximum |
| `Char_ChangeVirusGauge` | Adds (mode 0) or removes (mode 1) virus gauge for the player character being updated; a type 1 character is ignored |
| `Player_SetStickButtons` | File 2's copy of Player_SetStickButtons (src/game/player/player.c has both games in one function) |
| `Char_TouchZones` | Triggers the zones around a character: what 0 at its feet, 1 in front (further for kind 6), 2 the polygon-exit proxy in front, 3 close in front |
| `Char_SettleAfterMove` | Settles a character after its move: pushes it out of the walls (keeping how far it moved in unkCF4), puts it on the floor under it, half way there each frame ... |
| `Char_IsFloorKind1Ahead` | Checks the floor at a point 30 units ahead of the character (behind it while it moves backwards) and 50 up: 1 when it is a kind-1 floor within 50 of the ... |
| `hand_actor_over_to_target` | Hands the actor over to its target: saves its action, clears its steps and runs the handler its byte at 5 selects; with a score below 250 (0xC00) it calls ... |
| `Effect_AllocFromId` | Makes an effect of the kind that resource id has in the resource table; returns it, or NULL |

### [player_39_f2.c](player_39_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_motion_on_all_tracks_set_two` | Starts the motion on every track of the actor's bank |
| `PlayerSet_SumCounters` | Returns the sum of four 16-bit counters |
| `func_005DA920` | Returns entry i (0 to 11) of a halfword table, or 0 when out of range |
| `Item_SendAck` | Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the local slot has not acknowledged, then applies ... |
| `Char_SetPartVisibility` | Sets the two flags that tell whether the actor is far from or close to its target, by its motion and the distance |
| `CodeMenu_UpdateDisplay` | Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit |
| `Job_End` | Ends a job: tells the actor it is done when the job's count is 0, clears the player flags it set and clears the job |
| `Job_DispatchA` | Runs the job's handler for its kind: from the second table offline for players other than the first |
| `Npc_Reset` | Clears the NPC's counters and command bytes, puts it in action 0 and shows it |
| `Npc_SaveRecordPlace` | Saves the NPC's position, facing, room and value unk1150 in its gNpcRecords record |
| `Job_DispatchB` | Runs the job's handler for its kind: from the second table offline for players other than the first |
| `Job_DispatchC` | Runs the job's handler for its kind: from the second table offline for players other than the first |

Drafts that do not match the game yet: `choose_step_3_or_4_by_chance_or_frames`.

### [player_41_f2.c](player_41_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_SlideToSavedPos` | Moves the actor to its saved position and heading over 20 frames, playing motion 9 (far) or 8 (near), then puts its saved action back |
| `func_0065B580` | When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the saved position; returns 1 when it is between 10 ... |
| `Actor_ApplyPush` | Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the ... |
| `Actor_ProbeForward` | Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, ... |
| `func_006F7F80` | A task that sinks an effect: after `delay` frames it finds the effect of kind `id` and moves it down by -200 / 60 a frame for 60 frames, then ends |
| `Job_WaitForActor` | Job: goes on to state 3, keeping the state it was in as its step, while the character has flag 0x40 of unkBA4 (a partner also has to be in room unk22); ... |
| `func_006FCFF0` | Job: ends at once for a computer partner; otherwise sets event flag args[0] as the player's when script counter 0 has reached the time D_0074FD60 gives for the ... |
| `Enemy_IsNearSavedPlaceB` | When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the saved position; returns 1 when it is between 10 ... |

### [player_42_f2.c](player_42_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_UpdateByTable` | Sets the actor's flags, runs the handler for its action, and then its next step when its flag byte is clear |
| `Actor_RestartMotion` | Starts the actor's motion: motion 0x16 from frame 350 in action 4, substate 4, otherwise motion 0 |
| `Enemy_TurnAroundAndReturn` | The same steps as Enemy_TurnAroundAndWait for another enemy kind, with a one frame wait at the end, after which it goes back to action 1 |
| `Enemy_TurnToward` | Action handler: step 0 turns the actor toward the point at 0xC60 by the shorter way (motion 6 or 7), step 1 keeps turning until the point is in view and then ... |
| `Enemy_TurnAroundAndWait` | Action handler of a turn round: plays motion 8, waits a frame, flips the heading and plays motion 9 from frame 4, waits 60 ticks (over gFrameStep) and then ... |
| `Enemy_TurnTowardB` | Same as Enemy_TurnToward for another actor kind, starting the motions through func_00708360 and ending with motion 3 |

### [player_46_f2.c](player_46_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TakePendingHit` | Applies the hit this character took this frame: a fall into a pit kills it, a bleeding character loses reserve health, otherwise it takes the damage and reacts ... |
| `MotionEvents_007102B0` | Motion events of things of kind 0x2C (D_00718320): the sounds, attacks, effects and camera shakes of each motion as its listed frames pass, then, while it ... |
| `Actor_ShakeCameraAtFrame` | Shakes the camera by entry idx of D_0024A610 when the thing's motion passes the frame |
| `Enemy_TriggerHelperAtFrame` | Moves the first or second phase of the thing into its next mode when its motion passes the frame: kinds 0 and 1 start mode 2 (when it was in mode 1), kind 2 ... |
| `func_00710D60` | Starts effect `effect`, at full size and tinted by D_00750AE0, at the thing's bone `bone` (at its own height) when its motion passes the frame |

### [player_47_f2.c](player_47_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `actor_action_one_states21_22_motion` | Plays the list of motions of action 1 step 0x21 or 0x22, turning a remote player by the stored step meanwhile, then returns the character to idle |
| `func_00703840` | Clears the actor's transition bytes and counts one more transition |
| `Npc_StartConversation` | Raises flag 0x4000, resets the step and shows the actor when flag 0x8000000 is clear, and runs the two follow-up steps when bit 0x400 of the global flags is set |
| `func_007038F0` | Sets the actor up for the pose 0x65B in state 8 and runs the two follow-up steps |

### [player_action_30_descriptors.c](player_action_30_descriptors.c)

| Function | What it does |
|---|---|
| `Player_InteractionMotionA` | Plays the motion D_006D5958 of action 0x30, ends the player's job that waits for it and puts the actor back in action 1, standing (motion 0x2050); a pending ... |
| `Player_InteractionMotionB` | As Player_InteractionMotionA, with the motion D_006D5968 |
| `hold_action30_descriptor7092c8` | Plays the motion D_006D5998 of action 0x30 and stays in it |
| `f2_func_0055D6D0` | play_ba0_ba4_flagged_action30's copy with its own motion (D_007179A0); it ends in action 1, substate 0xC8 |
| `func_0055DD90` | Action 0x30 with motion D_007179C0: plays it with all five move flags, status bit 0x2000 and flag 0x40, no shadow and no hits, then finishes the player's ... |
| `play_ba0_ba4_flagged_action30` | Plays the motion D_006D59A0 of action 0x30, then puts the actor in action 1, substate 0xC8 |
| `hold_action30_descriptor7092d8` | Plays the motion D_006D59A8 of action 0x30 and stays in it |
| `play_ba0_ba4_flagged_action30_c5` | As play_ba0_ba4_flagged_action30, with the motion D_006D59B0 and substate 0xC5 |
| `Player_GetHealthLevel` | likely: Player_GetHealthLevel (high; a player's health in four steps; not applied: another overlay has its own function at this address) |
| `Player_GetVirusLevel` | Player i's virus gauge in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3 |
| `Char_IsStandingStep` | Whether o (action 1) is in one of the steps that count as standing for the others |
| `Virus_SendThresholdMessages` | (Online) the message for our virus passing 50, 70 or 90% (0x21-0x23) going from to to |
| `Player_GetVirusPercent` | Our player's virus gauge, in % (o isn't used) |
| `Virus_ToPercent` | A virus count n as our player's % |
| `Player_GetVirusBandLocal` | That in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3 |
| `Player_TurnLoopA` | Action 1, substates 0x4D to 0x4F: holds motion 0x1011 while standing still (0x4D) or turning one way (0x4E) or the other (0x4F); a pending motion change goes ... |
| `Player_TurnLoopB` | As Player_TurnLoopA, for substates 0x50 to 0x52 and motion 0x1015 |
| `clear_answer_and_send_item_message` | About item: online, our player tells the server (kinds 1, 3, 5 are new requests, answered in unkB34); offline those are granted at once |
| `Item_SetRequestReply` | The server's answer r (1 yes, 2 no) to player to's (1-based) item request req |
| `Claim_WhoHolds` | Tells who holds a timed claim slot: 0 the owner (online: us, with its two values at 0x48AE50 and 0x48AE70 equal), 1 nobody (its value at 0x48AE30 is 0), 2 ... |
| `Char_AlignAction30ToGoal` | Action 0x30: eases the character to its saved goal plus motion root travel, plays out the motion, and finishes |

### [player_action_one_steps.c](player_action_one_steps.c)

| Function | What it does |
|---|---|
| `Player_LiftEnterA` | Plays motion 0x205D, then waits on the lift floor check and moves to step 0x34 when the lift is not moving |
| `Player_LiftEnterB` | Plays motion 0x205E, then waits on the lift floor check and moves to step 0x34 when the lift is not moving (the 0x205D twin) |
| `Player_UseDoor` | Walks the actor to its door spot, plays the door's own motion and starts the door model at its frame, then returns to idle |
| `actor_action_one_step1b_root_distance` | Plays motion 0x204B until its root motion has moved 120 units sideways, then plays 0x2024 and returns to idle |
| `actor_action_one_step1c_motion204c` | Plays motion 0x204C, then returns the actor to its idle state when it ends |
| `Player_DoorPush` | Walks to the door spot, then plays the first two motions of one of three sets (0x203A, 0x203D or 0x2040 by act[3]) and turns the actor round |
| `actor_action_one_step1e_motion_three` | Plays the last motion of one of three sets (0x203C, 0x203F or 0x2042 by act[3]), then stops the actor and returns to idle |
| `actor_action_one_step39_anchor` | Puts the actor on its stand point and heading, then holds the middle motion of one of three sets (0x203B, 0x203E or 0x2041) |
| `actor_action_one_step20_motion204d` | Plays motion 0x204D, then returns the actor to its idle state when it ends |
| `actor_action_one_states21_22_motion` | Plays the list of motions of action 1 step 0x21 or 0x22, turning a remote player by the stored step meanwhile, then returns the character to idle |
| `actor_action_one_step25_completion` | Plays motion 0x2057, then at the end of its animation plays motion 0x2051 and returns the actor to action 1 |
| `Player_LiftRecover` | Puts the actor back at its saved spot and plays motion 0x2054, then returns to idle with a short guard time |
| `actor_action_one_states45_5c_consume` | Plays motion 0x205D (step 0x45) or 0x205E, using up the actor's walk distance by its root motion; at 0 it goes to step 0x34 |
| `actor_action_one_step46_motion2018` | Plays motion 0x2018, then returns the actor to its idle state when it ends |
| `actor_action_one_step31_motion2017` | Plays motion 0x2017, then returns the actor to its idle state when it ends or passes frame 18 |
| `actor_action_one_step34_motion205f_hold` | Starts motion 0x205F and holds it, ticking the animation |
| `Player_LiftBoardOnline` | Walks the actor to the grid slot it pushes, counts it onto the slot in session modes 1 and 2, and plays the slot's lift motion (0x202B or 0x2053) |
| `Player_LiftLeaveOnline` | Takes the actor off its grid slot (counting it off in session modes 1 and 2), plays the slot's lift-down motion (0x202C or 0x2054) and returns to idle |
| `actor_action_one_states48_49_direct` | Plays the actor's motion-set 1 (step 0x48) or set 2 (step 0x49) motion on all tracks, counting each loop |
| `actor_action_one_step4a_motion1010_hold` | Starts motion 0x1010 and holds it, ticking the animation |
| `Player_TurnInPlace` | Turns the actor left (step 0x4B) or right (step 0x4C) at its turn speed while playing motion 0x1013 or 0x1014 |
| `actor_action_one_states53_54_55` | Turns the actor at its turn speed (right for steps 0x53 and 0x54, left for 0x55) while playing motion 0x1012 |
| `actor_action_one_step56_door` | Walks the actor to its door spot and plays motion 0x1016, then goes to step 0x4A |
| `actor_action_one_step57_door3` | Walks the actor to its door spot (way 3) and plays motion 0x1017, then returns to idle |
| `actor_action_one_step58_vertical` | Walks to the door spot and plays a drop (motion 0x1018) until the actor reaches the floor, then lands with a footstep, a splash and motion 0x1019 |
| `actor_action_one_step59_motion101a` | Stops the actor and plays motion 0x101A with a short guard time, then goes to step 0x4A |
| `actor_action_one_step5a_halfturn` | Plays motion 0x101B, turns the actor round, plays 0x101C, then goes to step 0x4A |
| `Player_ConditionChangeMotion` | Plays the motion that changes the actor's look from its last health condition to its present one (table D_006E77B0), or returns to idle |
| `Net_SendFlagWord` | A flag word change of gRoomState (row, bit, on, col) told to the others (online) |
| `classify_timed_claim_slot_against_local` | Mark i's state for us: 0 ours (online, only when its value is up to date), else 2 when gClaimTimes has it, 1 when not |

Drafts that do not match the game yet: `Net_RecvFlagMsg`.

### [player_become_zombie.c](player_become_zombie.c)

| Function | What it does |
|---|---|
| `Player_BecomeZombie` | Takes a player out of play: releases its room ownership and held grid object, then starts its down action (dropping its held items), and announces the state ... |

### [player_following_effects.c](player_following_effects.c)

| Function | What it does |
|---|---|
| `Effect_NewFollowing` | A new effect in list 1 for target, updated by Effect_StepFollowing, with b |
| `Effect_SpawnRoom14Followers` | In room 0x14 of scenario 1, with at least 8 effects free: makes the seven effects 1 to 7 of Effect_NewFollowing (stopping when one can't be made) |

### [player_head_look_f2.c](player_head_look_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_UpdateHeadLook` | Turns the head for a frame, by mode: 0 back to the motion's own turn, 1 at the nearest enemy in view within 1000, another one after a while, 2 at the room's ... |

### [player_held_until_mashed.c](player_held_until_mashed.c)

| Function | What it does |
|---|---|
| `Player_HeldUntilMashedOrHelped20` | Held until the player works the 20 units of unkCDD down (step 0xC6) or another character helps from step 0xC3 (step 0xC4) |
| `Player_HeldUntilMashedOrHelped60` | As Player_HeldUntilMashedOrHelped20 with 60 units and 1200 frames (600 at double speed), after which step 0xCA follows |
| `Player_WaitForHelpers` | In sub-step 2: goes on and tells the others when a character is in step 0xC4, waits while one is in 0xC5, 0xC8 or 0xC9, and with none of these ends (sub-step ... |
| `Player_ReadControlsWhileWaiting` | Reads the controls in a waiting step: the action button and zones first, then step 0xD0 or 0xD1 by direction, or action 3 step 0x14 on controls 0x440 |
| `Char_CannotBeDisturbed` | Whether a character cannot be disturbed now: hidden, out of action, or in one of thirteen motions of action 1 |
| `Npc_TakePartnerThroughDoor` | Offline, takes a partner through the door it is at; out of our room it is hidden and its colour fade ended |
| `Char_PoisonGivesOffEffect` | Whether a poisoned character gives off its effect: not in flag 0x10000, and only in some motions |
| `Effect_StepFollowing` | Update of a following effect, by its number (0 to 7); any other ends it |
| `Target_UpdateSavedOffset` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 9 and 11 to 13), less than 500 away |
| `Target_UpdateSavedOffsetB` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0, 1 and 3 to 14), less than 500 away |
| `Target_UpdateSavedOffsetC` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (1 to 7), less than 500 away |
| `Eff_StepParentDelayedUvGrid` | Caches a follow effect's parent position and steps its 2x4 UV grid every two frames after a 22-frame delay |

### [player_helper_actor.c](player_helper_actor.c)

| Function | What it does |
|---|---|
| `Npc_NewWithOptionalAttachment` | Creates an auxiliary actor of kind `kind` (health, size and look from gNpcModelTable); mode 1 also claims one of the four attachment slots |

### [player_interaction_checks_f2.c](player_interaction_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_MayInteractWith` | Tells whether a related actor may start interacting with character p: it must be in range and view, not blocked, and either close and flagged or not hidden by ... |
| `Char_ItemActionBlocked` | Tells whether the character cannot start the resource action `what` now: a busy status, a wrong action step, or a step that blocks it |
| `Scissortail_ReactToTarget` | Reacts to the character's target: an idle or roaming step while the set is quiet or its score for the target is low, else the chosen response, then the ... |
| `set_status_bit_or_start_poison` | Sets the state bit for mode 1, 2 or 4 of the character's status; mode 2 also seeds its two random countdowns (halved in the second room variant) and starts the ... |

### [player_model_slots.c](player_model_slots.c)

| Function | What it does |
|---|---|
| `Player_ResetProgress` | Resets an active actor's progress and temporary modifiers from its category table and, offline, its AI state |
| `initialize_or_restore_actor_slot_models` | Sets up actor obj as a character of the given type: its slot's model and parts, health, size, speeds and motions |
| `Player_SetHealthClass` | Sets the actor's health class (0 to 3) from its flags and its health percentage; returns 0 |

### [player_near_misses_f2.c](player_near_misses_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Session_SendPlayerNotice` | Sends the 5-byte message (id, 8, local player, 0, local player) with command 6 |
| `func_006FFC20` | Returns 0 while the player record in D_24B2C4 is in play and not busy, else 1; for a record whose type is not 0 or 1, 1 when the actor's byte at 0xC4A is 0 |
| `func_006FFCC0` | Returns 1 when the player record in D_24B2C4 is in play and not busy, or the actor's byte at 0xC4A when that record's type is not 0 or 1 |
| `func_00705B40` | Returns 1 when the player record in D_24B2EC is in play and not busy, or the actor's byte at 0xC4A when that record's type is not 0 or 1 |
| `Enemy_StepAction` | Moves the actor toward its target when one is picked, otherwise runs the handler for its current phase |

Drafts that do not match the game yet: `func_00661020`.

### [player_npc_hold_phases_f1.c](player_npc_hold_phases_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_random_motion_c_variant` | Keeps the place of the character the NPC found, starts way 0xC with one of four variants at random and, when that ends, tells the others and moves the script on |
| `Npc_WaitForCharacterWithin300` | Waits in way 9 until a character is within 300 units, then starts way 0xC toward it (variant 1) and goes back to waiting when that ends |

### [player_npc_pool.c](player_npc_pool.c)

| Function | What it does |
|---|---|
| `Npc_Alloc` | A free NPC (keeping its kind), put first in the list (last with back) |
| `Npc_NewFromModel` | A new NPC of model, at the origin with its model type's size, health and motions |
| `put_item_in_hand` | Puts item slot `slot` in the character's hand: checks the slot has flag 1, records the owner (the player number, or the NPC model plus 5), shows the item and ... |
| `func_005E91A0` | Zeroes the NPC's table of four pairs of three-number records |
| `Npc_IsRecordModelLoaded` | Whether NPC record i's model is one the scenario loads (1) or not (-1) |
| `Npc_PlaceFromScenario` | Places the scenario's NPCs from their records: each enabled one is built, registered when marked, set up and given the step routine of its model |
| `Actors_UpdateInOurRoom` | Once a frame, for each NPC in our player's room: its floor switches, held item, step and face |
| `Npcs_RunFrame` | Runs every NPC in our scenario for a frame: flags from its record, its step routine, floor triggers, movement, collision and the floor it stands on |
| `Npc_FindRecord` | The (first unplaced) NPC record of a model: its hp (if >= 0) and its flags (top bits: 0x80000000 clear, 0x40000000 set, 0x20000000 assign the low byte); flags2 ... |
| `func_00652360` | An empty function: it does nothing in either game |
| `Npc_PlaceModel` | The NPC of a model (in this variant) is placed at (x, y, z); its map mark shown |
| `Npc_PlaceModelVariant` | Places the NPC whose record has this model and variant, with nothing asked of it; one that only comes at times is left out by chance |
| `Npc_SetUnplacedPosition` | Where an unplaced NPC of a model will be: its scenario, position and heading |
| `Npc_UnplaceModel` | The NPC of a model is no longer placed |
| `Npc_FindByModel` | The NPC with model id (0xBB4), or NULL |
| `Npc_DispatchCommandStep` | @bug: case 0 lacks a break and falls into case 1, and case 2's hurt/dead branch falls into case 3 |

### [player_param_tables_f1.c](player_param_tables_f1.c)

**File 1 only.**

### [player_param_tables_f2.c](player_param_tables_f2.c)

**File 2 only.**

### [player_pools.c](player_pools.c)

| Function | What it does |
|---|---|
| `Char_ClearPlayerTable` | Clears the table of the eight primary actors |
| `NpcPool_Clear` | Clears a pool of ten records and lists each one in its free table |
| `Npc_ClearPersistentTable` | Clears the 64 persistent descriptors of the auxiliary actors |
| `func_00651E10` | Clears one entry of a table, or the whole table when the index is 0xFF |
| `Room_ClearActorRegistry` | Clears the registry of the room's entities and its pending message buffers |

### [player_room_start.c](player_room_start.c)

| Function | What it does |
|---|---|
| `Player_RoomStartOwn` | Us (or, online, a player of this machine) |
| `Player_RoomStartOther` | The others |
| `Player_RoomStart` | A player's state when a room starts |
| `Players_RoomStart` | The players when a room starts, then what goes with them |
| `Players_Update` | Once a frame: the players (offline, each one is "us" in turn while it runs) |
| `Players_PlaceAtStartPoints` | Takes the room's start points from f and puts each player not yet placed (and not in one of the 0x5E0 states) on its own |

Drafts that do not match the game yet: `Players_AfterUpdate`.

### [player_sight_and_velocity_moves_f2.c](player_sight_and_velocity_moves_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_IsLineBlocked` | Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first collision grid |
| `func_00708A50` | Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first collision grid |
| `Enemy_StepKnockedBack` | Moves the actor by its velocity (0xD18) and the velocity by its acceleration (0xCC); when the animation ends, turns it half a circle and starts the next motion |
| `Enemy_StepThrown` | Moves the actor by its velocity (0xD18) and the velocity by its acceleration (0xCC) and tips it by its pitch step; when the count at 0xE runs out it levels the ... |
| `Enemy_ChooseApproachStep` | Sends the actor to func_0070D990 when gNavNodeCount is not above 0 or it is within 500 units of the fixed point; otherwise starts step 4 when the point is ... |

### [player_start_action_steps.c](player_start_action_steps.c)

| Function | What it does |
|---|---|
| `Actor_UpdateActiveBank` | Updates the objects in use among the 16 at D_00360104, when GameState.unk28 is set |
| `Player_StartAction1StepCFAndTell` | Starts action 1, step 0xCF and tells the others (message 3) |
| `Player_StartAction1StepCEAndTell` | Starts action 1, step 0xCE and tells the others (message 3) |
| `Player_StartStepCDOnLeftReleased` | Letting go of left starts action 1, step 0xCD; returns 1 when it did |
| `Player_StartStepCDOnRightReleased` | Letting go of right starts action 1, step 0xCD; returns 1 when it did |
| `initialize_numeric_action27_contact` | Plays the looping motion of action 0x27 and ticks its animation |
| `Char_StepSideRoll` | Rolls to one side (substate 0xD0 or 0xD1); by what the probe finds there it rolls on, stops after one of two distances and enters that follow-up substate, or ... |
| `play_d2_d3_recovery_motion` | Plays the motion of step 0xD2 or 0xD3, turns a quarter turn to that step's side and goes back to step 0xCD |
| `Effect_SpawnRoom17Scrollers` | Makes the eight scrolling effects of scenario 1's room 0x17, when eight are free |
| `scroll_room_work_effect` | An effect that starts at a position of the table by its number and moves along z; every 150 frames, if it has reached 0 or less, it jumps back to a fixed far z |
| `Player_StartAction1StepB9Mash60` | Starts action 1, step 0xB9 with the button-mash count at 60 |
| `Player_StartAction1StepBEAndTell` | Starts action 1, step 0xBE and tells the others (message 3) |
| `Player_StartAction1StepC2AndTell` | Starts action 1, step 0xC2 and tells the others (message 3) |
| `Player_StartAction1StepC3AndTell` | Starts action 1, step 0xC3 and tells the others (message 3) |
| `func_00558920` | Returns 0 |
| `func_00558A40` | Returns 0 |
| `func_00558A50` | Returns 0 |
| `func_00558BE0` | Returns 0 |
| `func_00558BF0` | Returns 0 |
| `func_00558C00` | Returns 0 |
| `func_00558C10` | Returns 0 |
| `func_00558D00` | Returns 0 |
| `func_00558E50` | Returns 0 |
| `func_00558E60` | Returns 0 |
| `func_00559000` | Returns 0 |
| `func_00559010` | Returns 0 |
| `play_hidden_flag_action30` | Plays motion D_006D5960 without a shadow, then goes on to step 0xC8 |
| `delay_action3d_motion` | Waits D_0023A7F8 frames, plays motion D_006D5980 without a shadow, completes the event job's request and stands |
| `play_ba0_flagged_action30` | Plays motion D_006D5988 without a shadow, completes the event job's request and stands |
| `Enemy_StartMotionOnAllTracks` | Starts a motion of the actor's own motion set on all layers |
| `Model_SetBoneAngles` | Sets the local matrix of one of the model's bones from three angles |
| `tick_track_frame` | Advances one animation track by the frame speed (doubled when the flag is set) and applies the frame it reaches to the model |
| `Char_StartMotionOnTrack` | Starts a motion of the character's own set (motions[2]) on a layer, from frame start |
| `Char_LookUpMotionVariant` | Looks up a motion's variant in the actor's own motion set |
| `Items_UpdateAll` | Calls the update of every item object in the list unless a game flag is set, then rebuilds the grid collision if one of them asked for it |
| `actor_action_one_ce2_f80_transition` | Once the motion is past its cancel frame (0xCE2 & 0x80), any held button of 0xF3F ends it: action 1, step 0 starts and runs at once |
| `Char_DropHeldAndSetFlag400` | Sets status 0x400 (File 2: 0x10) and, for our own player, drops what it holds |
| `Char_SetFormAndCostume` | Sets the character and its form (0x54D), with its first costume and a shadow |
| `get_actor_d90_unsigned_halfword` | The frames left of the push (0xD90) |
| `Char_GetHitterIndex` | Who hit the character: the owner's index (hitterOwnerIndex) when the hitter has an owner, else the hitter's own index (hitterIndex) |
| `clear_actor_ba0_bit_80000` | Clears status 0x80000 |
| `Npc_FindInUseByModel` | The NPC in use with model number id (their model + 1), or NULL |
| `clear_nonnull_class_zero_actor_d28_word` | Clears a player's word at 0xD28 |
| `Virus_PointsForLevel` | The virus points at which o's gauge reaches level 0 to 3 (0, 50, 80 and 90 percent) |
| `Char_ClearTransientCommand` | Clears status 0x200000 |
| `actor_dispatch_noop` | Empty function |
| `actor_action_one_step0c_secondary_noop` | Empty function |
| `actor_action_one_step19_secondary_noop` | Empty function |
| `actor_action_one_step1f_secondary_noop` | Empty function |
| `Char_StepDoorMotion` | Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event frame |
| `Char_HideAtAction1Step30` | Action 1, step 0x30: the character stays where it is, hidden |
| `actor_action_one_step32_noop` | Empty function |
| `actor_action_two_step11` | Levels the gun, plays motion D_0023AC60 and stands |
| `Char_StepScriptedMotionAtStep23` | Runs the scripted motion while the actor is in step 0x23 |
| `Char_MotionSpeedFactor` | The animation speed: 1, or a half while byte 0xB40 is set |
| `Char_BlendTimeFactor` | The factor for blend times: 1, or 2 while byte 0xB40 is set |
| `clear_room_queue_counts` | Sets both counts of the room's actor payload and owner-change queues to zero |
| `Char_EnterDownOrDead` | Enters downed state (or action 4 death when idle) after clearing poison/bleed and setting the down timer |

Drafts that do not match the game yet: `choose_step_3_or_4_by_chance_or_frames`.

### [player_vibration_f1.c](player_vibration_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_actor_action_A2` | An action request (kind 1) for action 0xA2 or 0xAD: 3 when the actor's byte 0x54F is not 0x16 (0x3B) or it already runs that action, else 1; 0 for every other ... |

### [player_vibration_f2.c](player_vibration_f2.c)

**File 2 only.**

### [players_after_update_f2.c](players_after_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Players_AfterUpdate` | After the players' update: what they hold, their zones, head look and face, and the numbers of the score of our own |

### [push_walk_steps.c](push_walk_steps.c)

| Function | What it does |
|---|---|
| `Char_ChoosePushStep` | Picks the walking step that fits how a character is moved to a place (pushStep a frame, pushTurn for its heading): standing, turning on the spot, walking ... |

### [reaction_steps.c](reaction_steps.c)

| Function | What it does |
|---|---|
| `Reaction18_EnterStep12` | Puts the character into step 0x12 of action 1, saves where it starts and sends its state to the other players; slot 24 (0x18) of the reaction table |
| `Reaction21_EnterAction3Step13` | Puts the character into step 0x13 of action 3, saves where it starts and sends its state to the other players; slot 33 (0x21) of the reaction table |
| `Reaction02_EnterStep1D` | Puts the character into step 0x1D of action 1, saves where it starts and sends its state to the other players; slot 2 of the reaction table |
| `Reaction03_EnterStep1A` | Puts the character into step 0x1A of action 1, saves where it starts and sends its state to the other players; slot 3 of the reaction table |
| `Reaction04_EnterStep6B` | Puts the character into step 0x6B of action 1, saves where it starts and sends its state to the other players; slot 4 of the reaction table |
| `Reaction0F_EnterStep70` | Puts the character into step 0x70 of action 1, saves where it starts and does not send its state; slot 15 (0xF) of the reaction table |
| `Reaction11_EnterStep6C` | Puts the character into step 0x6C of action 1, saves where it starts and does not send its state; slot 17 (0x11) of the reaction table |
| `Reaction14_EnterStepC2` | Puts the character into step 0xC2 of action 1, saves where it starts and sends its state to the other players; slot 20 (0x14) of the reaction table |
| `Reaction15_EnterStepC3` | Puts the character into step 0xC3 of action 1, saves where it starts and sends its state to the other players; slot 21 (0x15) of the reaction table |
| `Reaction1B_EnterStepCE` | Puts the character into step 0xCE of action 1, saves where it starts and sends its state to the other players; slot 27 (0x1B) of the reaction table |
| `Reaction1D_EnterStep61` | Puts the character into step 0x61 of action 1, saves where it starts and sends its state to the other players; slot 29 (0x1D) of the reaction table |
| `Reaction1E_EnterStep39` | Puts the character into step 0x39 of action 1, saves where it starts and sends its state to the other players; slot 30 (0x1E) of the reaction table |
| `Reaction1F_EnterStep7F` | Puts the character into step 0x7F of action 1, saves where it starts and sends its state to the other players; slot 31 (0x1F) of the reaction table |
| `Reaction20_EnterStep80` | Puts the character into step 0x80 of action 1, saves where it starts and does not send its state; slot 32 (0x20) of the reaction table |
| `Reaction2A_EnterStep41` | Puts the character into step 0x41 of action 1, saves where it starts and sends its state to the other players; slot 42 (0x2A) of the reaction table |
| `Actor_EnterStepB6` | Puts the character into step 0xB6 of action 1, saves where it starts and sends its state (message kind 1); it is not in the table, func_0061FFC0 calls it ... |
| `Action1_RunStep12` | File 1 only |

### [receive_char_update.c](receive_char_update.c)

| Function | What it does |
|---|---|
| `Char_ReceiveUpdate` | Takes over a message another machine sent about character number `from` (1 to 4) or an NPC it runs, by kind: 1 its whole state, 2 where it is, 3 the door it ... |

### [recovery_prompt_f1.c](recovery_prompt_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RollRoomPairFlags` | Job: rolls this game's random flags |
| `Job_AskThenRecoverPlayer` | args[1] is the question |

### [reload_steps.c](reload_steps.c)

| Function | What it does |
|---|---|
| `Char_StepCombineItems` | Loads one item with another, both picked on the item screen (loadItem, loadWith; action 1, step 0x40) |
| `Char_StepReload` | Loads the weapon in hand (action 1, steps 0x38, 0x3E and 0x3F) from what the character carries: a whole magazine if it has one, else round by round, with the ... |

### [scripted_actor_motion.c](scripted_actor_motion.c)

| Function | What it does |
|---|---|
| `Char_StepScriptedMotion` | Starts a scripted actor's motion on its first step and advances it afterwards, applying a pending second track motion |

### [send_char_update.c](send_char_update.c)

| Function | What it does |
|---|---|
| `Char_SendUpdate` | Sends the other machines a message of a kind about a character this one runs (our player, or an NPC whose status says so): 1 its whole state, 2 where it is, 3 ... |

### [shoulder_partner.c](shoulder_partner.c)

| Function | What it does |
|---|---|
| `Char_ShoulderPartner` | Action 1, step 0x97: waits for the partner, steps beside it while both turn, plays the motions that put its arm over the character's shoulder, and goes on to ... |

### [shoulder_partner_steps_f2.c](shoulder_partner_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TurnWithPartner` | Turns the two about the place between them, faster for a player with status flag 0x800000, and puts both where they belong |
| `Char_StepLeanOnPartner` | Steps 0xA3 to 0xAC: is held at the shoulder by its partner, with some health back when it lay on the floor, and comes off when the partner lets go |

### [step_to_door_spot.c](step_to_door_spot.c)

| Function | What it does |
|---|---|
| `turn_left` | How far a character still has to turn |
| `Char_StepToDoorSpot` | Brings a character to the spot (moveStart) and heading (moveHeading) from which it goes through a door, a step a call; `how` is 0 when it walks, 1 to slide ... |

### [turn_timer.c](turn_timer.c)

### [walk_through_door_steps_f2.c](walk_through_door_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_on_floor_at` | Finds the floor at `spot` for the character, who stays where it is |
| `hold_model_back` | Draws our own character where its model still is on the way |
| `draw_model_back` | Holds the model back by the way that is left |
| `hold_until_there` | Lets the model come after the character; there, it goes on with its next step |
| `Char_SlideToDoorSpot` | Goes to its place at a door by sliding there while its motion plays |
| `Char_StepWalkOutThroughDoor` | Steps 0x42 and 0x65: goes to the door, opens it unless it stands open, and walks out; the picture fades when it leads to another room |
| `Char_StepWaitAndWalkOut` | Step 0x67: goes to the door, waits until it has opened by itself, and walks out, forwards or backwards as it stands |
| `Char_StepWalkInFromDoor` | Steps 0x2C and 0x68: comes in through a door |
| `Char_StepWalkInUpToObstacle` | Step 0x3A: comes in through a door as far as what stands ahead of it lets it |
| `Char_StepWalkOnThroughDoor` | Steps 0x43 and 0x66: goes on on the other side of a door while its model catches up |

### [walk_to_spot_steps_f2.c](walk_to_spot_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_WalkToSpotThenSlideWithMotion` | Walks to its spot, sets the event flag it was given, and slides to where its motion is to start |
| `Char_WalkToSpotAndWaitThere` | Step 0xC3: walks to its spot, waits there for five seconds unless it is told to go on, then plays the way out in two motions |
| `Char_WalkToSpotThenPart` | Step 0xBE: walks to its spot and plays a motion, and at its frame 130 goes on with one of three steps |
| `Char_WalkToDoorThenWait` | Step 0x88: walks to its place at a door, plays the motion for that door, then waits at it (step 0x89) |
| `Char_StepSearchSpot` | Step 0x1A: walks to a spot, bends down to it and searches; the menu of what lies there comes up while it does |

Made by `tools/signs.py`.
