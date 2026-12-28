# Player

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **player**

**This folder:** The players' characters: moving, getting hurt, struggling free, pushing things.

## How it works

- **In the game:** the players' characters: standing, walking, running, aiming, getting hurt, being grabbed and breaking free, pushing things, dying.
- **How:** each frame a character's work runs: head and eye turning, looking for things in view, movement, the hit shapes, bleeding, poison and breathing (`player.c`). Like an enemy, a character keeps its action and its step; action 1 is normal moving about, action 3 being hurt, action 5 being held by an enemy.
- **Not worked out yet:** several large files here (`player_26_f2.c`, `player_28_f2.c`, `player_34_f2.c`) still hold steps of monsters and pieces not sorted into their folders.
- **Read more:** the character record in [FIELDS.md](../../../docs/FIELDS.md), the player actions in [VALUES.md](../../../docs/VALUES.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [commands/](commands) | Starting, refusing and cancelling a character's actions | 83 |
| [hurt/](hurt) | Falling, getting up, being shoved and dying | 42 |
| [motion_events/](motion_events) | Sounds, attacks and effects that go with each character motion | 98 |
| [movement/](movement) | Standing, walking, running, turning and aiming from the controls | 87 |
| [push_and_scripted/](push_and_scripted) | Pushing objects, holding and releasing others, scripted walking | 126 |
| [struggle/](struggle) | Breaking free of a grab (button mashing) | 43 |

## Files here

### [action_tables_f1.c](action_tables_f1.c)

**File 1 only.**

### [action_tables_f2.c](action_tables_f2.c)

**File 2 only.**

### [actor_start_motion_track_f2.c](actor_start_motion_track_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_StartTrackOfBank` | Starts motion number motion of a set on one layer of o's model: clears the layer, gives it the motion's length, the frame it loops back to (not below 0) and ... |

### [actor_start_track_of_bank_f1.c](actor_start_track_of_bank_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_StartTrackOfBank` | Starts motion number motion of a set on one layer of o's model: clears the layer, gives it the motion's length, the frame it loops back to (not below 0) and ... |

### [actor_start_whole_model_motion_f1.c](actor_start_whole_model_motion_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_StartWholeModelMotion` | Starts motion on the whole model of o (one layer) from frame start, blended in over blend frames |

### [actor_start_whole_model_motion_f2.c](actor_start_whole_model_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_StartWholeModelMotion` | Starts motion on the whole model of o (one layer) from frame start, blended in over blend frames |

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
| `item_held` | Whether the room's item list still has an item |
| `check_hand_item` | Puts away an item in hand that is gone, and looks up which weapon the character holds |
| `aim_at_target` | !! aim_at_target |
| `raise_gun` | !! raise_gun |
| `Char_StepReadyWeapon` | The weapon is ready: what the character does next, by its buttons and what is near |
| `Char_CheckWalkWithWeapon` | Step 0x32, walking with the weapon drawn: what the character does next, by its buttons and what is near |

### [bitten_by_pattern_f1.c](bitten_by_pattern_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_BittenByPattern` | An enemy catches the character from the front or the back; once it is ready the character is bitten again and again, each time with one of two animations as ... |

### [char_action_steps_f2.c](char_action_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Lets the character stand again, its motion blended in over so many frames |
| `Char_StepHitTurned` | Motion kind 0x90: hit, the character turns its back to who hit it and staggers |
| `Char_StepStunned` | Motion kind 0x45: stunned for a time, longer by the low bits of its fourth action byte, then it falls the way the top bit says |
| `Char_StepScriptedStand` | Motion kind 0x46, the struggle inside an enemy that has taken the character: the character puts its item away and plays the motion of its group until something ... |

### [char_apply_motion_ref_f1.c](char_apply_motion_ref_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_ApplyMotionRef` | Starts motion reference `m` on a character from animation frame `a`, blending over `b` frames |

### [char_apply_motion_ref_f2.c](char_apply_motion_ref_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_ApplyMotionRefToLayers` | Starts a motion on layer `slot` (0 the whole body, 1 the upper one, 0xFF both): its set, how far it carries the body's sphere, its events and the bones that ... |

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
| `Char_CheckTakeItemStep` | Step 0x24's check: turns by the stick and, on the button, takes the item; online it asks the server and waits for the answer |
| `Char_TakeIfNearer` | Whether p is nearer than `best` in the same room and fit for what is asked (`how`): then its distance becomes `best`. Returns p, or NULL. Runs when ... |

### [char_door_spot_steps_f2.c](char_door_spot_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `Char_GetBlendByCondition` | How long a motion is mixed in, by the condition |
| `Char_StepTurnRoundAtDoor` | Step 0x1D: goes to the door's spot and goes through two motions there, which turn it round; one of three pairs by `act[3]`. Runs as entry 29 of the table that ... |

### [char_faces_f2.c](char_faces_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FaceBone_BlendSix` | Mixes six matrices of a face bone by their weights |
| `Char_StepFaceMotions` | Moves the faces of a message scene for a frame, up to eight at once |

### [char_falls_and_wall_steps_f2.c](char_falls_and_wall_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_step` | Starts a step of an action |
| `Player_CollapseOfVirus` | Collapses when the virus is at its end: healed for a time in which it can only crawl, knocked down forward or back, or left standing |
| `Char_StepToSpotAndPlay` | Motion kind 0x33: goes to the spot of a door or thing and plays the motion of the action, the second set for a condition of 2 |
| `Char_StartPickUpItem` | Starts picking an item up, by hand height or from another's hands |

### [char_find_door_pose.c](char_find_door_pose.c)

| Function | What it does |
|---|---|
| `FindDoor` | The zone of a door by its number, and by the side for one with two |
| `Char_FindDoorPose` | Where someone has to stand to use a door, and which way to look |

### [char_find_enemy_in_view_f1.c](char_find_enemy_in_view_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_FindEnemyInView` | Finds the nth enemy someone can see, nearest first, or nothing (NULL) |

### [char_find_enemy_in_view_f2.c](char_find_enemy_in_view_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LookPointOf` | Where others look at an enemy: its look bone, or its own place when it has no model or no bones |
| `Char_FindEnemyInView` | Finds the nth enemy someone can see, nearest first, or nothing (NULL) |

### [char_fire_held_weapon_f1.c](char_fire_held_weapon_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_FireHeldWeapon` | Fires the held weapon: finds the muzzle, makes the shot with the character's own spread, and the sound, flash, shell and vibration that go with it |

### [char_fire_held_weapon_f2.c](char_fire_held_weapon_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_FireHeldWeapon` | Fires the held weapon: finds the muzzle, makes the shot, and the sound, flash and effect that go with it |

### [char_get_step_to_f1.c](char_get_step_to_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_GetStepTo` | Works out the step a frame that brings a character to a place over a number of frames |

### [char_get_step_to_f2.c](char_get_step_to_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_GetStepTo` | Works out the step of each frame to reach a place in so many frames |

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

### [char_load_face_motion.c](char_load_face_motion.c)

| Function | What it does |
|---|---|
| `Char_LoadFaceMotion` | Loads the face animation of one character for one line of a talking scene |

### [char_pick_near_enemy_f2.c](char_pick_near_enemy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_GetMiddle` | Where an enemy's middle is: its part of that name, or its own place |
| `Char_PickEnemyInReach` | The nearest enemy within `range` that the character sees, near enough in height and to the front, and keeps its set; NULL when there is none |

### [char_pick_player_to_help_f2.c](char_pick_player_to_help_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PickPlayerToHelp` | Finds the nearest player that lies hurt and that the character can help |

### [char_place_at_door_f2.c](char_place_at_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceAtDoor` | Places a character at a door of the room as it comes in: at the door's room model, moved to where one stands for that shape of door, and facing the way the ... |

### [char_place_hand_item_f2.c](char_place_hand_item_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceHandItem` | Places the item in the hand: at the hand's bone, with the turn and offset of the weapon and the character's size |

### [char_place_hanging_ends_f2.c](char_place_hanging_ends_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_PlaceFourHangingEnds` | Places the ends of four parts that hang from two bones, and keeps them out of the body |

### [char_push_checks_and_sync_f2.c](char_push_checks_and_sync_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_CheckPushAnswer` | While it waits to push a thing of the room: goes on once the others have answered that it may and the thing is free, or asks again and stands when they have not |
| `Char_CheckPushTogether` | While it holds a thing of the room: lets go with the button; waits for the others who hold it too, and then pushes or lets go by the thing's state |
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

### [char_run_hurt_step_f2.c](char_run_hurt_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_RunHurtStep` | Runs the step of a character that was hit, by its action: struck, thrown, falling or dying |

### [char_send_update_f2.c](char_send_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_SendOwnUpdate` | (Online) tells the other players' machines what our own character is doing |

### [char_slide_into_spot.c](char_slide_into_spot.c)

| Function | What it does |
|---|---|
| `Char_SlideIntoSpotThenEndAction` | A character walks to a spot, settles onto it while one animation plays, and at frame 130 of that animation goes on to another step |

### [char_start_aim_pose_f1.c](char_start_aim_pose_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StartAimPose` | Starts the pose of a character aiming (mode 0) or firing (mode 1) the weapon in hand: the level pose from the weapon's hold style, then on both layers the pose ... |

### [char_start_aim_pose_f2.c](char_start_aim_pose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `StartAimTracks` | Starts the motions of the other end of the aim on both layers |
| `StartAimTrack` | Starts the motion of the other end of the aim on the upper layer |
| `Char_StartAimPose` | Starts the pose of the aim, on both layers, by how far up or down it is; step 1 is firing |
| `Char_StartAimPoseWhileWalking` | Starts the pose of the aim on the upper body alone, while the legs walk |

### [char_step_door.c](char_step_door.c)

| Function | What it does |
|---|---|
| `same` | Gives back v unchanged |
| `stop_root` | Clears the animation's own movement of this frame |
| `stand_again` | Lets the character stand again, its animation blended in over so many frames |
| `Char_StepDoor` | Goes through a door: the character gets to the door's spot, plays the door's animation while the door opens, and fades out for the room change |

### [char_step_door_align_f2.c](char_step_door_align_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepDoorAlignF2` | A character walks to a set spot, lines itself up there, and goes on to step 0x34 of the normal action (waiting in a lift: Player_LiftWait) |

### [char_step_face_motions_f1.c](char_step_face_motions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepFaceMotions` | Moves the faces of a message scene for a frame, up to eight at once |

### [char_step_fall_to_death_f2.c](char_step_fall_to_death_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `add_speed` | Moves a place by a speed |
| `Char_StepFallToDeath` | Plays the motion of losing one's hold, then sinks the body faster and faster for two seconds, then is dead: drops what it carries and tells the others |

### [char_step_net_push_f1.c](char_step_net_push_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepNetPush` | (Online) Moves another machine's player character smoothly to the place and heading it is to reach (pushEnd, pushEndHeading), by pushStep and pushTurn a frame ... |

### [char_step_pass_door_f2.c](char_step_pass_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Id` | Returns its argument |
| `Char_StepPassDoor` | Steps to the door's spot, then plays the motion that takes it through, with the body moved by the motion |

### [char_step_ready_weapon_f1.c](char_step_ready_weapon_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_step` | Starts a step of an action |
| `Char_StepReadyWeapon` | A player's ready-weapon check, every frame while they hold a weapon ready |

### [char_step_sink_to_death_f1.c](char_step_sink_to_death_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepSinkToDeath` | A character sinks and dies |

### [char_step_use_hand_item.c](char_step_use_hand_item.c)

| Function | What it does |
|---|---|
| `Char_StepUseHandItem` | Step 0x24: uses the item it holds: a motion on two layers, with an effect; it is over when the item is used up |

### [char_step_walk_in_up_to_obstacle_f1.c](char_step_walk_in_up_to_obstacle_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `lower_raised_weapon` | Lowers the weapon back to action 1 idle motion over blend frames |
| `Char_StepWalkInUpToObstacle` | Steps a contact-bounded approach walk (action 1 step 0x3A, File 2 0x3B): probes ahead up to walkOn and caps the travel 55 units short of a hit, steps ... |

### [char_step_walk_on_through_door_f1.c](char_step_walk_on_through_door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `lower_raised_weapon` | Lowers the weapon back to action 1 idle motion over blend frames |
| `Char_StepWalkOnThroughDoor` | Steps crawling under an obstacle (action 1 steps 0x43 and 0x66): shifts pos forward by walkOn, plays motion 0x2021 while pulling the model's root and bone Z ... |

### [char_step_walk_through_exit.c](char_step_walk_through_exit.c)

| Function | What it does |
|---|---|
| `Char_StepWalkThroughExit` | Steps a character through a doorway (action 1 step 0x2A in File 1, 0x2B in File 2): announces leaving the room when at a door, picks forward (sub-steps 2..3) ... |

### [char_step_walk_while_aiming_f2.c](char_step_walk_while_aiming_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepWalkWhileAiming` | Walks on while the weapon stays up: the legs play the motion of the way they go, the upper body that of the weapon |

### [char_steps_f2.c](char_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TurnRootMoveToStick` | Turns the way a motion moves a character to where the stick points: the longer of its x and z, and no less than 1.5 times its walking scale |
| `Char_StartMotionGroup20` | Starts the motion for the commands 0x2002 to 0x2051 when it is not running yet |
| `Char_AdvanceWithAimTrack` | Goes on with a character's motion and mixes its aiming layers in by how far it aims up or down (0x2000 is all the way) |
| `Char_StepMotionKind144` | Motion kind 0x90: cannot be hit, cries out, stands still and plays its motion to the end; then Char_KnockDownF2 goes on |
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
| `Char_StepHitByOwnDoor` | Motion kinds 0x38 and 0xA: goes to a door's spot and strikes the door, which then throws it back |
| `Char_StepGoIntoHiding` | Step 0x6C: puts its weapon away and goes behind a door to hide, for 1 to 10 seconds |
| `Char_StepClimbOffRoomModel` | Motion kind 0xB: climbs off a thing of the room, with another motion for a high one, and gives its place on it free |
| `Char_StartAimWalkMotion` | Starts the motion of a character who aims while walking, by how its weapon is held and how high it aims (up, level, down) |
| `Char_KeepOffWallAhead` | Moves the character back from what stands within 200 units ahead of it, 10 units off the floor: to 41 units away, or 141 when it is an object of the room (hit ... |
| `Char_FindSideOfRoomModel` | Which side of a thing of the room is within 200 units ahead, 10 units to one side: 1 to 4, or 0 when there is none |

### [char_update_face_f1.c](char_update_face_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_FaceForm` | Which list of faces fits a player's look (enum FaceList): the NPC's when it wears an NPC's model, the zombie form's in form 1, else its own |
| `Char_FaceType` | Whose rules o's face follows: its actor type, a player or an NPC. With the debug checks on (D_0023BB98) and no message up, a character counts as a player when ... |
| `Char_UpdateFace` | Moves a character's face for the frame: finds the face list that fits its look (its character, zombie form, or the NPC model it wears), moves Cindy's hanging ... |

### [char_update_face_f2.c](char_update_face_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Face_GetType` | Which look picks the face: 0 the character's own, 1 the NPC model's, others none |
| `Face_GetForm` | Which face table goes with the look: 1 for an NPC's model, 3 for the second form (zombie), 0 for the usual one |
| `Char_UpdateFace` | Moves the face of a character for this frame: finds the face that goes with its look, moves its eyes and joins the face to the head's bones |

### [char_update_hanging_bones_f1.c](char_update_hanging_bones_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_UpdateHangingBones` | Moves Cindy's hanging bones (character 7, first costume, her own model): two pairs of bones that hang between two other bones and move with them (which part of ... |

### [char_wait_by_goal_f1.c](char_wait_by_goal_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_WaitByGoalThenTurnAway` | Action 0x30 at a spot 10 in front of the goal: walks there (unless within 40), plays motion 0x2001 and slides back onto it over 20 frames (10 at half rate); ... |

### [char_walk_through_door_f1.c](char_walk_through_door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_WalkThroughDoorAndLeave` | Action one, step 0x38 (going through a door on foot): walks to the door spot (opening the door for action 0x67), then after 30 frames (15 at half rate) walks ... |

### [char_walk_to_spot_then_slide_f1.c](char_walk_to_spot_then_slide_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_WalkToSpotThenSlideWithMotion` | Action 0x25 at a door spot: (0) walks to its stand spot (unless within 40), (1) plays motion D_006D54C8, raises its event flag (unkAD6, below 0x200: ours, or ... |

### [claim_send_changes.c](claim_send_changes.c)

| Function | What it does |
|---|---|
| `Mark_SendChanges` | Once a frame: keeps the room marks (one for each player, NPC and enemy set in the game) in step with the other players' machines |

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
| `Effect_RampAndStepSheet` | A following effect of numbers 1 to 4 (four of the seven effects of room 0x14 in the scenario "Outbreak"): it waits its number times 200 frames (about 6.7 ... |

### [effect_release_copies_f1.c](effect_release_copies_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_RampAndStepSheet` | A following effect of numbers 1 to 4 (four of the seven effects of room 0x14 in the scenario "Outbreak"): it waits its number times 200 frames (about 6.7 ... |

### [face_bone_blend_six_f1.c](face_bone_blend_six_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FaceBone_BlendSix` | Blends face node n across six 8-matrix banks (0x200 bytes apart) by weights w[0..5]: blends row 0 as the look direction and row 1 as the up vector, initializes ... |

### [face_update_eyes.c](face_update_eyes.c)

| Function | What it does |
|---|---|
| `Face_UpdateEyes` | Turns the eyes of a character's face so they look ahead, moving a little with the head (up to four eyes or pairs, each a chain of bones) |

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
| `Char_HeldAndDragged` | The character is pulled to a spot in front of the enemy and turned round to face it, hurt there again and again, and when the enemy finishes with it either ... |
| `Char_HeldAtSideOfEnemy` | Action 5, step 5: the character is drawn to a spot at the side of the enemy that caught it, hurt there again and again, and stands up when the enemy lets go |

### [held_and_struggle_steps_f2.c](held_and_struggle_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_again` | Stands the character up again: action 1, step 0, with its standing motion |
| `start_step` | Starts a step of an action |
| `Char_StepThrownDown` | Motion kinds 0x27 and 0x31: is thrown down, in one of two ways, then gets up or stands again |
| `Char_CheckStruggleFree` | Step 0x81's check: mashing frees the character, to the side its wall leaves open |
| `Char_CheckHeldByMany` | Step 0xC8's check: a player nearby who helps, mashing, or the time running out ends it, the last by the scenario |
| `Char_AnswerHitByMotion` | Answers a hit by the motion kind the character is in: a new step for one who is held, crawls or hangs, or no health left |
| `Char_StepPlayAtSpot` | Motion kind 0x43: goes to its spot, plays a motion with the item in its hand put away, and stands again |
| `Char_PrioritizeControlsF2` | Step 0x4A's check of a player: what it may go on to, from nothing at all to a walk or a turn |

### [held_and_taken_away_f2.c](held_and_taken_away_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_HeldAndTakenAway` | The character is held in front of the enemy, hurt over and over, and then either let go or taken: pulled to the enemy, hidden, and put into action 1, step 186 ... |

### [held_at_bone.c](held_at_bone.c)

| Function | What it does |
|---|---|
| `Char_HeldAtBone` | A character is held up by the enemy that caught it |

### [held_by_dog.c](held_by_dog.c)

| Function | What it does |
|---|---|
| `Char_HeldByDog` | A dog has jumped at the character: it falls (one way when the dog is in front, the other when it is behind), is bitten on the floor, and then gets up, kicks ... |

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
| `hang_from_jaws` | Puts the character in the hunter's jaws |
| `Char_HeldInJaws` | Action 5, step 0x13: caught by a Gamma Hunter from the front |
| `Char_HeldInLeapingJaws` | Action 5, step 0x14: caught by a Gamma Hunter that leapt at it |

### [held_by_leechman.c](held_by_leechman.c)

| Function | What it does |
|---|---|
| `Char_HeldByLeechman` | A Leechman has hold of the character: it is pulled into place, squeezed, and then breaks free or falls dead |

### [held_by_neptune_f1.c](held_by_neptune_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_HeldByNeptune` | The shark has the character: it is turned round to face it, bitten, and then gets away, kicks free or dies |

### [held_by_zombie.c](held_by_zombie.c)

| Function | What it does |
|---|---|
| `by_side` | Picks one of two numbers by whether the zombie holds the character from the front (`front`) or from behind (`behind`, when act[3] is 1) |
| `Char_HeldByZombie` | A zombie has hold of the character |

### [initialize_scene_record_request.c](initialize_scene_record_request.c)

| Function | What it does |
|---|---|
| `Mark_RestartTimers` | Sets a room mark's timers again by what it stands for: an NPC (NpcMark_InitTimers), an enemy set (EnemySetMark_InitTimers), or a player (nothing) |

### [interaction_marker_f1.c](interaction_marker_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `InteractionJob_QueueMarker` | The first time it runs, puts the character at one of two fixed spots (gInteractionPositions), facing a set way (gInteractionHeadings), and queues its reaction ... |

### [interpolate_position_smooth.c](interpolate_position_smooth.c)

| Function | What it does |
|---|---|
| `interpolate_position_smooth` | Gives the point a fraction of the way from one place to another, eased so the move starts and ends gently (a Hermite curve: slow, fast, slow) |

### [item_hand_over_start.c](item_hand_over_start.c)

| Function | What it does |
|---|---|
| `admit_item_action_24_and_put_away_hand` | Starts the "use item" pose (action 1, step 0x24, motion kind 0x15) with the room item in slot: the character puts the item away first if it holds it, and the ... |

### [lookup_first_nonzero_motion_entry_f1.c](lookup_first_nonzero_motion_entry_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `lookup_first_nonzero_motion_entry` | Picks the variant of animation `id` from a motion set's table: the first of its `count` variants that is not 0 (or the last one read) |

### [motion_bind_and_door_walk.c](motion_bind_and_door_walk.c)

| Function | What it does |
|---|---|
| `Char_PlayQuarterTurnAtSpotF2` | Normal action, steps 0xCE and 0xCF: a character walks to a spot, plays one animation, turns a quarter turn into a second one, and goes on to step 0xCD. What ... |
| `Curve_SetOwnerMatrixF2` | Places an object on a set path: six recorded lines of numbers over time (curves) give where it is (left-right, up-down, front-back) and how it is turned, frame ... |
| `Char_WalkOutThroughDoor` | Normal action, steps 0x42 and 0x65: a character walks out through a door |
| `Char_SendOwnUpdate` | Online, tells the other players' machines what our own character is doing, so that they show it move and act |

### [motion_set_find_animation_f2.c](motion_set_find_animation_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionSet_FindMotion` | Which animation of a set belongs to motion `id`: the first that is there of the ones it has |

### [nearness_lists.c](nearness_lists.c)

| Function | What it does |
|---|---|
| `get_enemy_target` | The point of a monster that sight lines are drawn to: one bone of its skeleton, whose number the monster keeps (in its field unk551), or where it stands when ... |
| `Rel_UpdateAll` | Works out who is how far from whom, in which direction, and who cannot see whom |

### [net_recv_flag_msg_f1.c](net_recv_flag_msg_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Net_RecvFlagMsg` | Takes a message about the game's shared state from another player's machine (online only) and applies it here |

### [npc_step_motion_eight_idle_f1.c](npc_step_motion_eight_idle_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_StepMotionEightIdle` | A computer-run person waits for a signal, then plays one scripted animation (request 0x640) until it is done |

### [pair_turn_bone_by_timer_f2.c](pair_turn_bone_by_timer_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Pair_TurnBoneByTimer` | Turns a bone while two of different size hold each other, less and less as the timer runs out |

### [pickup_and_door_leave_steps.c](pickup_and_door_leave_steps.c)

| Function | What it does |
|---|---|
| `Char_AlignAndHoldForPickUpConfirm` | Normal action, step 0x1A: a character walks to its spot beside something, bends to it, and waits for the "pick this up?" answer |

### [player.c](player.c)

| Function | What it does |
|---|---|
| `Char_GetBonePos` | Gives where one bone of a character's skeleton is in the room (its position, when it has no skeleton yet) |
| `Char_TurnHead` | Turns the character's head a step towards a set turn, then poses the head bone |
| `Char_ReadHeadTurn` | Takes the head's turn from where the animation has put the head bone, and forgets any target the head was looking at |
| `Char_UpdateHeadLook` | Decides where a character's head looks this frame and turns it there |
| `Char_UpdateColourFade` | Moves a character's colour fade on by a frame: fading in (its flag 0x4000) or fading out (its flag 0x8000), if either runs |
| `Net_ReportHit` | Notes in the play log who helped whom when an enemy is hit |
| `Char_SetStopStatus` | Stops a character's walking speed (a value it keeps, unkBD0) and sets its "stopped" status bit (0x10000; File 2 0x2000000); for this machine's own character it ... |
| `Player_StepHeldStill` | Holds our player still while the game holds it (status bit 0x80, ST_HOLD: "our player is held still"): either hidden, or shown lying in the "dying" action ... |
| `Face_LinkBones` | Joins each bone of a face to its parent bone, from a list (each row: the bone, its parent, and which of three links; the list ends with bone 0xFF) |
| `Char_LinkFace` | Joins the bones of a character's face (Face_LinkBones), from the face list that fits the character: a player character's own (by character, in its normal look ... |
| `hit_cap_pk` | Gets a capsule (a rod with rounded ends: two end points and a radius) ready for touch tests: it adds its direction (end minus start), its middle, and the ... |
| `hit_sphr_sphr` | Answers 1 when two balls touch (centres a and b, radii ra and rb), else 0 |
| `Coll_SphereCapsule` | Answers 1 when a ball (centre p, radius r) touches a capsule c (see hit_cap_pk), else 0 |
| `Char_StepMove` | Moves a character for the frame: the step itself (Char_MoveCollSphere, which also bumps into others), the floor it ends on and the room's walls ... |
| `Identity_S16` | Hands back the number it is given |
| `Char_GetTurnStepTo` | Works out the turn a frame that brings a character to a heading over a number of frames (0 when frames is 0) |
| `Char_SetUpPush` | Gets a push ready: the step and the turn a frame that bring the character to where the push ends and the heading it ends on (kept in the character as pushEnd ... |
| `Char_PickEndAction` | Ends a grab: the character is let go |
| `Char_UpdateBleedPoison` | Bleeding and poison for the frame |
| `Player_UpdateVirus` | Raises our own player's virus gauge, the infection that turns a character into a zombie when it is full |
| `Char_TakeHitByKind` | A character takes an enemy's hit of a set kind: health damage, a rise in the virus gauge, and a chance of poison |
| `Char_GetCritFactor` | Decides whether a character's blow with an item is a critical hit: answers 2 (double damage) or 1 |
| `Char_KnockDown` | A character is knocked down by a hit |
| `Char_TickAuxiliary` | Moves on the character's timed items (Char_TickTimedItems: items that count down while held), except while this machine's own character has a menu page open ... |
| `Player_UpdateDyingInfection` | A character infected for good (its flag 0x1000): its virus gauge stays at 0, and once it is down (dying, status bits 0x18; File 2 0x8) a timer of 6 minutes ... |
| `Char2_IsInMotion41` | Answers 1 when the character is Jim (character 2) lying down in his special action (motion kind 0x41), else 0 |
| `Char_GuardBlockFrontHit` | Mark's guard (character 1, his special action: motion kind 0x41 or animation 0x1049) blocks a hit from in front: the hit is marked blocked (hit flag 1) and its ... |
| `Char_StartUseItem` | Starts a character using an item: action 1, step 0x2F (taking the item in hand), and shows others it is using an item (motion kind 0x17) |
| `Char_StartPickUp` | Starts a character picking up an item: action 1, step 0x16, motion kind 9 |
| `Player_UpdateStatusEffects` | Runs a player character's lasting effects for the frame, in order: bleeding and poison, the virus gauge, timed items, the infection for good, and the ... |
| `Char_StartColorFade` | Starts a character fading out (flag 0x8000): from see-through amount a (0 fully see-through to 255 solid, kept with the character's colour) over b frames (30 a ... |
| `Char_TiltToGround` | Leans a character's body to fit a sloping floor, or to lie flat on it (Jim's lie-down and the like; action flag 1 turns it on) |
| `Char_RemapStep` | Swaps a character's walking step when it walks into or out of water (floor kind 3) |
| `Angle_Ease` | Eases a heading from one angle to another over n frames: slow at the start and the end (a Hermite curve, a smooth S shape), t frames into the move |
| `Char_IsOutOfGame` | Answers 1 when a character is out of the game (not active, or one of the status bits 0x5E0 on: 0x20 dead, 0x40, 0x80, 0x100 and 0x400 not known yet; File 2 ... |
| `Char_SaveStart` | Remembers where a character stands and faces as an action step begins (startPos, startHeading) |
| `Char_ClearStart` | Clears the remembered start place and heading (as Char_SaveStart keeps them) to 0 |
| `Char_TakeMotionChange` | Takes a pending "change your animation" request from outside a step (the character's flag 4, set when something else gives it a new animation): it clears the ... |
| `Char_UpdateFloor` | Finds the floor under a character (from 50 game units above its feet) and keeps its floor height |
| `Char_DetectWater` | Looks for water (floor kind 0x81) under the character, from 1000 game units above it: inWater is 1 and waterY the water's height when there is some, else both 0 |
| `Player_ClearFrameCounterD2C` | Sets a player character's frame counter (unkD2C) back to 0 |
| `Char_RunAction` | Runs the function of the character's action (act[0]) from File 1's list of actions, once |
| `Player_CountHit` | Adds one to a player character's count of hits on enemies (kept in its field unkD30, up to 0xFFFF) |
| `Player_CountFrameD2C` | Adds one a frame to a player character's frame counter (unkD2C, the frames since it last hit an enemy; see Player_ClearFrameCounterD2C), unless the counter is ... |
| `Player_CountFrameD28` | As Player_CountFrameD2C, for a second frame counter (unkD28; what starts it again and what reads it are not known yet) |
| `Char_Recover` | Heals a character, by what: 1 full health; 2 stops bleeding; 3 stops poison; 4 and 9 all three; 5 stops bleeding and poison; 6 full health and no bleeding; 7 ... |
| `Char_CheckDeath` | A character with no health left, while moving about or using an item (actions 1 and 2), dies: - a computer character falls into the dying action at once; - a ... |
| `Char_ProbeAhead` | Looks dist game units ahead of a character (10 units above its feet) for something in the way: a wall, a door, a thing in the room (mask picks which kinds; 0 ... |
| `Char_Get` | Finds a character by its type and number: 0 a player character (gPlayers), 1 a computer character (gNpcPool), 2 the enemy of enemy-set slot n |
| `Player_ReduceMashCount` | Takes this frame's button mashing off a held character's count, for breaking free of a grab |
| `Char_TouchZones` | Sets off the room's trigger zones of a kind (Zone_Trigger) at a point by the character, by what: 0 where it stands (within 50 game units), 1 just ahead (46 ... |
| `Char_PlaceHandItem` | Puts the item in a character's hand: it takes the hand bone's matrix (its place and turn), then is turned and moved by the weapon table's angles and offset for ... |
| `Char_RunStep` | File 1's action 1 (the character's normal moving about): runs the control check of its step (gActionOneStepChecks, by act[1]), which may start a new action ... |
| `Char_StartReaction` | Starts a character's waiting reaction (reactionPending; which one is in reaction, a number into the game's list of reactions), unless one status bit says it ... |
| `Player_SetStickButtons` | Turns the analogue stick into the direction buttons the steps read (ctrl.cur's low bits: CTRL_FORWARD 1, CTRL_BACK 2, CTRL_LEFT 4, CTRL_RIGHT 8, and CTRL_RUN ... |
| `Char_IsActionFree` | Says whether a player's change of step is a small one that needs no whole-state message: 1 when its new step is one of action 1's ways of moving about ... |
| `send_own_actor_message_every_30_ticks` | Online: once a second (every 30 frames), while this machine's own player stands or moves about, tells the other machines where it is (Char_SendUpdate kind 2), ... |
| `Player_Step` | A player character's whole frame: everything that happens to it once a frame, in order |
| `Player_StepReduced` | A short frame for some computer characters: the floor under it, a request to walk as a pair (one character holding up the other on its shoulder), its own run ... |
| `Char_TakePendingHit` | Answers the hit a character took this frame (hitPending), so you see it flinch, fall or die |
| `Char_RunSecondaryAction` | Runs the step of the character's action (act[0]) from File 1's list of actions: action 0 appears, action 1 runs its step's function, and so on (docs/VALUES.md, ... |
| `Char_ActAppear` | Action 0: the character appears |
| `Char_RunKindStep` | Action 1: runs the function of the character's step (act[1]) from the list of action 1's steps (226 steps; docs/VALUES.md lists them) |
| `Char_GetTurnSpeed` | How far the character turns this frame (0x10000 is a full turn) |
| `Char_StepTurn` | Turns the character on the spot: step 1 turns one way (heading down), step 2 the other, by Char_GetTurnSpeed each frame, with the turning animation (0x2003, or ... |
| `Char_GetDistance` | How far a point is from the character, in game units |
| `Char_GetFloorDistance` | How far a point is from the character across the floor, its height left out, in game units |
| `Char_GetLinked` | The character this one is linked to (a number it keeps, unkC66: Char_GetNetId's number of the other): a player character by number, or with bit 0x8000 a ... |
| `Char_GetNetId` | The number that names a character to the other players' machines: a player character's number, or a computer character's model with bit 0x8000 |
| `Char_IsFloorKind1Ahead` | Answers 1 when the floor 30 game units ahead of the character (behind it when its animation moves it backwards) is of floor kind 1, a slope, else 0xFF. out ... |
| `Char_StartWalkMotion` | Picks the walking animation for the floor ahead: on a floor of kind 1 ahead (a slope, as Char_IsFloorKind1Ahead's callers sort it) the slope's own animation ... |
| `Char_StepWalk` | Walks the character forward with the walking animation (0x2003); step 4 also turns one way and step 5 the other, by Char_GetTurnSpeed each frame |
| `Char_StepTurnRound` | The quick turn: the character turns round on the spot (the first half of the spin, animation 0x200A; then half a turn added to its heading and the second half, ... |
| `Char_StepRun` | Runs the character forward with the running animation (0x2005); step 7 also turns one way and step 8 the other, by Char_GetTurnSpeed each frame |
| `Char_StepWalkTrack` | On a slope (a floor of kind 1 ahead), moves the slope's extra animation layer on with the main one, at the same share of its length (twice as far at 30 frames ... |
| `OffsetValF32` | Hands back the number it is given; Char_StepScriptedOffset passes the scripted move through it |
| `OffsetValS16` | As OffsetValF32, for the scripted turn added to the heading (Char_StepScriptedOffset) |
| `Char_StepScriptedOffset` | What a cutscene script asks of a character each frame: - a request to play its scripted animation (its request flags hold 2): action 1, step 0x23 starts; - ... |
| `Char_StepPickUp` | Picks up an item (pickUpItem, from Char_StartPickUp): the character bends for it at its height (or takes it from another character), asks for it (online, the ... |
| `Char_StepTakeInHand` | Takes an item in hand (useItem, from Char_StartUseItem): it plays the take-in-hand animation and puts the item in its hand (or, when it already holds that ... |
| `Char_SlideToDoorSpot` | Gets the character to a door's spot by sliding it there smoothly while it turns to the door's heading |

Drafts that do not match the game yet: `Char_FaceType`, `Char_FaceForm`.

### [player_f1.c](player_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `combine_items` | Combines two carried items after the player picks them on the item screen (the partner AI uses it too) |
| `Noop_Void` | Does nothing: the empty entry of File 1's character step table (action_tables_f1.c) |
| `Face_UpdateMotion` | Runs Char_StepFaceMotions (by its name, the characters' face animations) |
| `Enemy18_PlayMotionEvents` | The animation events of File 1's enemy type 18 (not identified yet): the sounds tied to frames of its animations |
| `Claim_TakeOrRelease` | Takes or lets go of a claim: a room thing (such as a switch or a spot to stand on) that only one player may use at a time |
| `tick_follow_effect` | The once-a-frame update of an effect (a short-lived picture such as smoke, sparks or a glow) that rides on something |
| `Effect_TickFacingCamera` | The once-a-frame update of an effect that always faces the camera (as tick_follow_effect, but kept in front of the camera: its offset is turned the way the ... |
| `func_006511E0` | Takes an NPC out of the room's list of NPCs, so the game stops running and drawing it |
| `Npc_InitCommandStep1` | Command state 0 of the NPCs with models 0x64 and 0x6A (two of File 1's computer-run survivors; which characters is not known yet; Npc64_Update runs the ... |
| `Npc_EnterCommandStep2` | Command state 1 of the NPCs with models 0x64 and 0x6A: moves on to state 2, shows the NPC and runs one turn of its conversation (Npc_StepConversationTurn, with ... |
| `Npc_StepRestorePoseCmd` | Command state 5 of the NPCs with models 0x64 and 0x6A: runs Npc_StepRestoreSavedPose, which puts back the pose the NPC had when its pose was last saved (when ... |
| `Npc64_WalkToNextRoom` | Command state 6 of the NPCs with models 0x64 and 0x6A: runs Npc_WalkRouteToNextRoom, the NPC walking its route to the next room |
| `Npc64_WaitForLife` | Command state 3 of the NPCs with models 0x64 and 0x6A, the hurt state: runs Npc_WaitForLifeToSettle |
| `Npc64_ConversationTurn` | Command state 7 of the NPCs with models 0x64 and 0x6A: runs one turn of the NPC's conversation (Npc_StepConversationTurn, with its talk record kept inside the ... |
| `Npc_DeadNoop` | Command state 4 of NPC models 0x64 and 0x6A (dead, by the name): does nothing |
| `Npc_NextPhase` | Moves an NPC's room script on to its next phase and clears the phase's own steps |
| `select_motion_nine` | A script phase of the room script of the NPC with model 0x64 (phases 0, 3, 6, 9 and 12; its list of phases is dispatch_class64_script_phases): the NPC switches ... |
| `steer_motion_seven` | A script phase of the same NPC's room script (phases 1, 4, 7, 10 and 13): the NPC walks (its seventh way of moving, way 7) to spot idx (0 to 4) of five fixed ... |
| `steer_motion_two` | Phase 20 of the same NPC's room script: the NPC walks (its second way of moving, way 2) to one fixed spot of its room (kept in D_006FB840; where in the room is ... |
| `Always_Zero` | Answers 0 at once: an entry of File 1's pointer tables (game_ptr_tables_f1.c) that has nothing to do |
| `Char_UseHandItemAtDoorSpot` | A step of File 1's character step table (game_extra_tables_f1.c; others see motion kind 0x43, not named yet): the character steps to a door spot, then plays ... |

### [player_f2.c](player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Door_ChooseSoundCode` | Picks the sound a door makes: the sound number `kind` (which of the door's sounds: opening, closing, locked and so on, by the caller) within the sound bank the ... |
| `func_00554C10` | Does nothing and answers 0: the empty entry of File 2's action 2 steps (Char_CheckAimStep runs it for steps that need no check) |
| `Player_CheckIdleOrReadyWeapon` | One of File 2's checks for action 2 (readying and using weapons and items; Char_CheckAimStep runs one by the step): answers 1 when the character breaks off ... |
| `func_00555E80` | Another of File 2's action 2 checks (Char_CheckAimStep runs it by the step): answers 1 when the character breaks off what it is doing |
| `Player_CheckIdle` | One of File 2's action 2 checks (Char_CheckAimStep runs it by the step): for a player, runs the zone and standing checks (Char_CheckZonesAndIdle: a door, a ... |
| `func_00556370` | The same as Player_CheckIdle (a second copy in the original, for other steps of action 2): for a player, runs the zone and standing checks and answers 1 when ... |
| `func_00556590` | The same as Player_CheckIdleOrReadyWeapon (a second copy in the original, for other steps of action 2): answers 1 when a player's zone and standing checks ... |
| `Player_GetStickHeading` | The way the held direction controls point a character (its heading: the way it faces, 0x10000 a full turn) |
| `Actor_IsTargetGoneOrDisabled` | Answers 1 when the character's aim target is gone: the number it keeps for it (its first colour byte, at 0xCE4, which this code reads as the target's number) ... |
| `func_005582B0` | File 2's control check of action 1, step 0xD0 (moving sideways from the sideways stance one way; Char_StepSideRoll): when right (control 8) is let go, the ... |
| `func_00558300` | File 2's control check of action 1, step 0xD1 (moving sideways the other way): when left (control 4) is let go, the character goes back to the sideways stance ... |
| `func_0055B2F0` | Sets up a File 2 monster when it is placed (the first entry of its action list D_00717900; which monster is not known yet) |
| `func_0055BA30` | File 2's control check of action 1, step 0xBF (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BA40` | File 2's control check of action 1, step 0xC0 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BA50` | File 2's control check of action 1, step 0xC1 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BA60` | File 2's control check of action 1, step 0xC2 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BB50` | File 2's control check of action 1, step 0xC4 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BCA0` | File 2's control check of action 1, step 0xC6 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BCB0` | File 2's control check of action 1, step 0xC7 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BED0` | File 2's control check of action 1, step 0xC9 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BEE0` | File 2's control check of action 1, step 0xCA (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_0055BEF0` | File 2's control check of action 1, step 0x84 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `Actor_StartTrackMotionSet1` | Starts animation number `motion` of the character's own animation set (its second set) on one animation layer (a layer moves one group of the body's parts), at ... |
| `Actor_StartTrackMotionSet2` | The same as Actor_StartTrackMotionSet1 with the character's third animation set: starts one animation on one layer and notes its number in that layer's record |
| `Actor_PlayMotionOnAllTracks` | Keeps animation `id` playing on a character: when it is in action 1 and its first animation layer already plays `id`, the animation just moves on one frame; ... |
| `Char_StartMotionIfNew` | Starts animation `id` on a monster unless it is already playing, which then just moves on one frame |
| `func_005D5510` | A step of a File 2 monster not identified yet (entry 5 of its step list D_0071C400): it plays its animation 2 once, then chooses its next move ... |
| `func_00601D60` | File 2's control check of action 1, step 0x6B (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00601D70` | File 2's control check of action 1, step 0x6C (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00601E60` | File 2's control check of action 1, step 0x6E (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00601E70` | File 2's control check of action 1, step 0x6F (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00601E80` | File 2's control check of action 1, step 0x70 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00601E90` | File 2's control check of action 1, step 0xE0 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00601EA0` | File 2's control check of action 1, steps 0x71, 0x72, 0x73 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it ... |
| `func_00602590` | File 2's control check of action 1, step 0x7D (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_006025A0` | File 2's control check of action 1, step 0x7E (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_006025B0` | File 2's control check of action 1, step 0xDE (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00602600` | File 2's control check of action 1, step 0x80 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00602810` | File 2's control check of action 1, step 0x82 (edging sideways along a wall one way, Char_EdgeSideways): when right (control 8) is let go, the character stops ... |
| `func_00602860` | File 2's control check of action 1, step 0x83 (edging sideways the other way): when left (control 4) is let go, the character stops and holds the edging stance ... |
| `func_006028B0` | File 2's control check of action 1, step 0x88 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_006028C0` | File 2's control check of action 1, step 0x89 (the character waits at a door after its work there, Char_EndInteractionAndWaitF2): when forward (control 1) is ... |
| `func_00602910` | File 2's control check of action 1, step 0x8A (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00602920` | File 2's control check of action 1, step 0x8B (holding the third animation of the door's waiting set): when forward (control 1) is no longer held, it leaves ... |
| `func_00602970` | File 2's control check of action 1, step 0x8C (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00602980` | File 2's control check of action 1, step 0x8D (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00602990` | File 2's control check of action 1, steps 0x8E, 0x8F (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is ... |
| `func_00602AC0` | File 2's control check of action 1, steps 0x92, 0x93, 0x94, 0x95 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the ... |
| `func_00620110` | File 2's control check of action 1 steps 0xC, 0xD, 0xE, 0x17, 0x18, 0x19, 0x1B, 0x1C, 0x1E, 0x1F, 0x20, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2D, 0x2E, ... |
| `Enemy_LookForTarget` | Looks for a player for a monster to go after, within 250 game units (Enemy_PickTarget), unless its enemy set (the group the room placed it in) is running a ... |
| `Actor_StartPushTo` | Starts sliding a character to the place `pos` over `frames` frames (at least 1): it sets the end place and how long the slide lasts, and clears the move and ... |
| `func_00640860` | Does nothing: the handler File 2's action table D_006DEC90 gives actions 0, 4 and 6 to 0xC, and the empty entries of other step tables (jtbl_006DECD0 and the ... |
| `func_006448A0` | Does nothing: File 2's action 1, step 0x1C (entry 0x1C of the step table jtbl_006DED10), an empty step |
| `func_00652CA0` | Does nothing: File 2's action 7, the empty one (entry 7 of the action table jtbl_006DECD0) |
| `func_00652D20` | Moves on the characters' face animations (Char_StepFaceMotions) once a frame while a message plays (GamePhase_PlayMessage), so faces keep moving during story ... |
| `func_006A3F90` | File 2's control check of action 1, step 0x12 (File 2's list of control checks, D_0071ED30, one per step; it runs every frame beside the step): it is empty and ... |
| `func_00701F00` | Answers 1 when this machine runs the monster (Enemy_IsRunByThisMachine: online, the machine of the first player in the monster's room; offline always), else 0 |
| `func_007036F0` | State 5 of a File 2 NPC: walks it back to its saved place and pose (Npc_StepRestoreSavedPose) |
| `Npc_RunLeaveRoom` | State 6 of a File 2 NPC: walks it along its route into the next room, as File 1's state 6 does |
| `func_00703710` | State 3 of a File 2 NPC, the hurt state: runs Npc_WaitForLifeToSettle |
| `Player_OwnsActorRoom` | Answers 1 when this machine runs the character (Enemy_IsRunByThisMachine: online, the machine of the first player in its room; offline always), else 0 |

### [player_3.c](player_3.c)

| Function | What it does |
|---|---|
| `Value` | Gives back the number it is given, unchanged |
| `Reciprocal` | Returns one divided by n |
| `align_actor_to_saved_goal` | File 1, action 1, steps 0xCE and 0xCF: the character walks to a spot it was given, plays an animation, turns a quarter turn (left for 0xCE, right for 0xCF) ... |
| `play_d4_d5_two_motions` | Action 1, steps 0xD4 and 0xD5 (both games' step tables): the character plays two animations one after the other, then stands |
| `play_paired_related_actor_motion` | Action 1, step 0xCB (both games): the character plays one half of a two-person animation (D_006DC2D8) while the character it is linked to plays the other half ... |
| `Actor_StartMotionTrack` | Starts animation motion of animation set ms on one layer of a character or monster, from frame start, blending in over blend animation frames (halved at 30 a ... |
| `Actor_StartMotionOnAllTracks` | Starts animation motion on every layer of a character's animation set, from frame start, blended over blend animation frames, and notes it in each layer |
| `Actor_AdvanceTrackFrame` | Moves one animation layer on by speed animation frames (backwards when below 0) |
| `advance_track_and_extract_motion` | Moves one of a character's animation layers on by speed (doubled at 30 a second) and sets the model's pose for it |
| `Actor_AdvanceMotionTracks` | Moves all of a character's or monster's animations on one frame; almost every step calls it ("move the animation on by one frame") |
| `blend_actor_motion_track` | Moves one layer's blend on a frame: mixes the new animation in over the old by a smooth curve, and on layer 0 also mixes the place the animation puts the ... |
| `consume_model_root_translation_delta` | Takes how far the animation moved the character since last frame (the model's root move, less what was already taken, kept at 0x508) into the character's move ... |
| `Model_SetPartRotation` | Turns one part of a character's or monster's model (part k: a head, a body) by three angles r (x, y, z; 0x10000 a full turn), into that part's own ... |
| `Actor_ClearTrackRestartMarks` | Takes off every animation layer's "start over" mark (on both copies of the layers, at 0x1F0 and 0x370), so the next animation change blends from where the ... |
| `Actor_SetTrackRestartMarks` | Puts a "start over" mark on every animation layer (on both copies, at 0x1F0 and 0x370), so each layer begins its next animation from the start |
| `or_primary_motion_track_flags_82` | Puts two marks (2 and 0x80) on the main animation layer's flags (0x1F1); what they do is not known yet |
| `initialize_scalar_frame_record_bind` | Starts animation ms on layer 0 of an animation at frame start and fills the layer: its frame, the animation's length, its loop point (not below 0) and whether ... |
| `Actor_AdvanceMainMotion` | Moves a character's main animation (layer 0) on by speed (doubled at 30 a second), poses the whole model, and takes the animation's move for this frame, also ... |
| `Actor_BlendTracks` | Mixes one layer of a character's main animation with its second animation (some characters play two at once, as when turning while walking): w of the first and ... |
| `Actor_AdvanceTrackAndEvaluate` | Moves one layer of a character's first (which 0) or second animation on by speed (doubled at 30 a second) and poses the model for it |
| `Char_LookUpMotionVariantEntry` | Looks up the first animation entry that is not 0 for x in the character's own animation table (at 0x518), for the hurt and edge steps: File 1 through ... |
| `evaluate_curve_matrix` | Places a thing by six animation curves at a time (where it is along x, y and z, then its three turns), at the given time, into its place-and-turn table (matrix) |
| `update_ramp_follow_effect` | One of the "Outbreak" scenario's following effects in room 0x14 (Effect_StepFollowing runs it once a frame): its strength (unk214) rises from 0 to 75/256 over ... |
| `Eff_StepFollowCurveSix` | Another of those following effects: its see-through level rises from 32/256 to 64/256 over its first 300 frames (10 seconds), then to full over 300 more; its ... |
| `Eff_StepFollowCurveSeven` | Another of those following effects: its see-through level rises from 0 to 64/256 over its first 400 frames (13 seconds), then to full over 400 more; its height ... |
| `advance_uv_grid` | Flips an animated picture on one picture: the picture is a sheet of small pictures in rows and columns, and the effect shows one at a time |
| `Player_CanOpenMap` | Whether a player may open the map now, from the in-game screen code |
| `RegisLicker_PlayMotionEvents` | The Regis Licker's animation events: the sounds tied to frames of its main animations |
| `roll_periodic_reduction` | How much an offline computer partner takes off its button-mash count this frame while a monster holds it (Player_MashReductionThisFrame): every 10th frame ... |
| `choose_actor_gauge_flag` | At the start of a struggle (Player_StepStruggle, Struggle_RunStepF2): decides whether the player may use the item in hand while held (status bit 0x800000) |
| `set_actor_d90_target_xyz` | Online: starts moving a character smoothly to the place p another machine sent (Char_ReceiveUpdate), over n frames (1 at least); its step and turn for the move ... |
| `Char_FadeColourUp` | One frame of a character fading in (Char_UpdateColourFade, flag 0x4000): its colour (fadeColor) rises by a step; when the fade's frames are spent the fade ends ... |
| `Char_FadeColourDown` | One frame of a character fading out (flag 0x8000): its colour falls by a step; when the fade's frames are spent the fade ends |
| `start_actor_ce8_highbyte_increase` | Starts a character fading in: its see-through level (the top byte of fadeColor) starts at a and rises to full over b frames (Char_FadeColourUp runs it) |
| `Char_TestPickTarget` | The target test of pick_related_actor: other, when it is in use and shown, no farther than \*bound (measured flat) and passes the mode's test, becomes the pick ... |
| `pick_related_actor_in_slots` | Asks Char_TestPickTarget (not named yet; bound is the reach) about each other player in turn, and gives the last answer that was not 0 |
| `pick_related_actor` | The same as pick_related_actor_in_slots over every other player and then every NPC. Char_PickPlayerToHelp uses it to pick a player in danger this character can ... |
| `check_yaw_opposite_heading` | Whether a character faces the wall it touched: its heading is within limit (0x10000 a full turn) of straight into the wall (opposite the wall's outward side); ... |
| `Player_ForceDead` | Kills this machine's player (the first one offline) for a room script (Script_ForcePlayerDead, Scr_Message, Script_Update) or as a room starts ... |
| `actor_gauge_threshold` | The virus count that is percent of what the character can take, plus 5 (so the gauge passes the level, not just reaches it) |
| `start_action_one_for_request` | Starts a computer partner on the step of action 1 that fits how it comes into a room (Partner_EnterOrLeaveRoom): the way it was moving (request, a motion kind) ... |
| `Char_IsMotionKind21To24` | Whether others see the character doing motion kind 0x21 to 0x24 (the door-spot steps and the ones beside them) |
| `Char_UseItemOnCharacter` | A character uses an item on another (as handing a herb to a friend), when the help code asks (run_single_reference_request_6694c0) |
| `Char_StartRequestWithNearbyActor` | A computer partner starts helping a player near it: it picks a player in danger it can help (Char_PickPlayerToHelp) and starts the joint action with them ... |
| `set_actor_xyz_and_clear_delta` | Puts a character at pos, now and as last frame's place, and stops the animation's move; a computer partner (byte 0xFF0) also gets its goal and action reset |
| `func_0063F5D0` | File 1, action 1, step 0x2B: the character goes out through a door |
| `Char_GoThroughDoor` | Action 1, steps 0x44 and 0x5B (both games): the character goes through a door from where it stands |
| `Char_StepAction6` | Action 6, a scripted animation played on a character (both games' action tables) |
| `func_0064A670` | Gets the face animations ready as a cut-scene message loads (Msg_LoadResources): it empties the three face tables (the eight playing slots D_0070F7B0, the ... |
| `Char_BindFaceMotionSlot` | Claims a free face-animation slot (one of 8 in D_0070F7B0) and sets it up: the face it plays on (the entry of D_0070F770 with this owner and kind) and the five ... |
| `GMutant_PlayMotionEvents` | The G mutant's animation events: the sounds (some by variant) tied to frames of each animation, and the frames at which its blows can hurt |
| `Item_ApplyReceivedAck` | Online: another player's machine says that player asked to skip the message (cut-scene) on screen (the message Item_SendAck sends): it marks that player's skip ... |
| `unregister_first_room_actor_matching` | Takes a person or monster group out of the room's list (64 entries; kind and number name it): the first match is emptied |
| `copy_entire_room_entity_registry_state` | Saves the room's list of people and monsters (0x848 bytes) into buf, or puts it back from buf when fromCaller is set |
| `bind_effect_resource_id_model_index` | Gives a thing its effect's number (id), finds that effect's place in the list of loaded effects (IdList_IndexOf), and sets its model from the effect's first ... |
| `Npc_ClaimAttachmentSlot` | Takes the first free one of four slots for a helper character's extra model, when a helper character is made (Npc_NewWithOptionalAttachment) |
| `release_auxiliary_actor_attachment_slot` | Frees one of the four extra-model slots (Npc_ClaimAttachmentSlot) when the room's models are let go (Npcs_ReleaseModels) |
| `func_00652B30` | Copies a room's list of 32-byte entries into the table D_00489810 and keeps how many (the first word) |
| `route_auxiliary_descriptor_position` | Online: sends the other machines (message 7) where an NPC's route mark is and which way it faces (NpcMark_UpdateRoute), so every machine moves the NPC alike |
| `QueenLeech_PlayMotionEvents` | The Queen Leech's animation events: the sounds, the marks it leaves on the floor and the frames its blows can hurt, tied to frames of each animation |
| `Rat_RunMoveAction` | The rat's action 1, moving about: runs its current step from the table D_0023B020 (0 stand still, Rat_IdleStep; 1 run about, Rat_Wander; both in ... |
| `roll_relocation_timers` | Sets the waits of a record that moves (dispatch_relocation_query asks; what moves is not worked out yet): a random roll against four weighted rows (D_0023B0D0) ... |
| `Thanatos_PlayMotionEvents` | Thanatos's animation events (enemy type 43): the sounds and the frames its blows can hurt, tied to frames of each animation |

### [player_4.c](player_4.c)

| Function | What it does |
|---|---|
| `Identity_U8` | Hands back the number it is given, unchanged; it calls nothing and changes nothing in the game |
| `Char_PlayMotion27ThenIdle` | Step 0xD6 of action 1: the character plays one animation of the sideways-stance set (the animation kept in D_006D5820; others see motion kind 0x27, the kind of ... |
| `Char_PlayMotion2AThenNext` | Step 0xB9 of action 1: the character plays the first animation of the mash hold (the animation kept in D_006D5920; others see motion kind 0x2A), then goes on ... |
| `initialize_action3b_then_play` | Step 0xCC of action 1: the character plays one animation (kept in D_006DC328; others see motion kind 0x3B, the kind Char_StepBeingRevived also uses) and then ... |
| `NpcMark_InitTimers` | Starts an NPC's mark timers again, by the mark's state |
| `EnemySetMark_InitTimers` | The enemy-set twin of NpcMark_InitTimers: starts an enemy set's mark timers again by the mark's state (1 with operation 1: wait delaySeconds times 30 frames, ... |
| `Mark_Update` | Runs one room mark's update by what the mark stands for: 0 a player (nothing to do), 1 an NPC (NpcMark_UpdateRoute), 2 an enemy set (EnemySetMark_UpdateRoute) |
| `NpcMark_UpdateRoute` | One frame of an NPC's mark, by its state |
| `EnemySetMark_UpdateRoute` | One frame of an enemy set's mark, by its state |
| `EnemySet_RunScenarioOp` | Runs the scenario's own code for a mark in state 3, chosen by the scenario being played: Outbreak and Hellfire have their own (EnemySet_RunRouteWork, ... |
| `EventFlagOwner_Set` | Records which player last changed a story flag (an event flag, such as "this door was opened") and, online, tells the others about the change |
| `Claim_RequestOrRelease` | Takes (take not 0) or lets go of claim i for our player |
| `route_claim_slot_owner_timer_update` | Online only: tells the others who now holds a claim (message type 3) |
| `service_disconnected_timed_claim_owners` | Lets go of every claim whose holder is gone, and tells the others |
| `cancel_four_pending_commands` | For each player who is no longer in the session, stops their four room-script timers (gScriptTimers, which room scripts start with op 0x05) and, for each that ... |
| `decrement_remote_claim_timers` | Counts down the time of each claim (a lock on a room-script interaction) that another player holds, one a frame (30 a second), and lets the claim go when its ... |
| `RoomSwitches_BroadcastChanges` | Once a frame: moves on the room's switches that are being worn down, and online sends the changes to the others in one message (up to 10) |
| `Switch_HoldCounter` | Online only: moves one switch (a room thing with a counter that goes down until it is done) by value, and sends the change to the others (message type 4) |
| `route_six_byte_type_six_two_argument` | Online only: tells the others one number of enemy set i (message type 6, the number v that the callers store in the set's byte 0x2E; what it stands for in the ... |
| `route_eight_byte_type_seven_three` | Online only: tells the others three small numbers about a door zone (message type 7), when a player touches or works a door (Zone_OnDoorTouched, Zone_StepDoor) |
| `Item_ShowNoticeFromMessage` | Shows the on-screen notice another player sent us, such as "&lt;name>'s request: wants &lt;item>": when the message is for our player (the player number in its 4th ... |
| `test_room_actor_registry_contains_kind` | Answers 1 when the room marks already hold a mark for this person or monster group (type: 0 a player, 1 an NPC, 2 an enemy set; id: its number), else 0 |
| `Room_RegisterActor` | Gives a person or monster group a room mark (one of 64), unless it has one |
| `Mark_FindOwner` | Works out which machine should run a mark's person or monster group: the first player in the room it is in, stored as that player's number plus 1 (so 0 is ... |
| `find_actor_registry_index_matching_kind` | Finds the room mark of one person or monster group (type and id, as for Room_RegisterActor) that the given player's machine owns (player -1: one that nobody ... |
| `Room_QueueActorMessage` | Puts a short message about one person or monster group in the queue that Mark_SendChanges sends next frame: the number of its mark and four numbers from b ... |
| `RoomMark_ApplyUpdate` | Takes one mark's news from another player's message |
| `RoomMark_ReadMessage` | Reads a room-mark message from another player |
| `Room_ActorIsOurs` | Answers 1 when our machine runs this person or monster group (type and id, as for Room_RegisterActor): its mark's owner is our player number plus 1 |
| `invalidate_registry_owner` | Every room mark owned by this player's machine is left with no owner, when that player leaves (Net_RecvFlagMsg, invalidate_local_registry_ownership) |
| `Player_SendItemChanges` | Once a frame: when our character's four items changed since the last send, tells the other players' machines (Char_SendUpdate, update kind 0xC, "my items") and ... |
| `Room_EnemyIsOurs` | Answers 1 when our machine runs the enemy set this monster belongs to: there is an enemy-set mark (type 2) whose number matches the monster's set number (the ... |
| `invalidate_local_registry_ownership` | Online, when our player leaves the game: our machine gives up every room mark it runs (invalidate_registry_owner), and, while is_session_up answers 0 (this ... |
| `IdList_IndexOf` | Finds an effect resource's number in the list of loaded effect resources (a list in the game's work memory: a count, then the numbers) |
| `Npc_SendActionToOthers` | Sends news of an NPC (a computer-run survivor) to the other players' machines and copies the same news into its record (gNpcRecords), which keeps the NPC's ... |
| `apply_auxiliary_actor_descriptor` | Takes news of an NPC from another player's machine (the kinds Npc_SendActionToOthers lists, plus kind 8 from send_descriptor_type_8_message) and puts it into ... |
| `send_descriptor_type_8_message` | Sends an NPC on to another room: stores its target room (a) as its room and the next room on its route (b, from Room_NextRoomOnRoute) in its record, tells the ... |

### [player_7.c](player_7.c)

| Function | What it does |
|---|---|
| `Mash_InterruptToStepBC` | The control check of action 1, step 0xBA (File 1's list of control checks, D_006DDB30, one per step): runs every frame beside the step |
| `Mash_EnterStepBC` | The control check of action 1, step 0xBB of the mash hold (D_006DDB30): runs every frame beside the step |
| `Char_PlayHoldMotion1` | Action 1, step 0xBA of the mash hold (File 1's step table D_006DED10): the character plays the held pose's looping animation (kept in D_006D5928; others see ... |
| `Char_PlayHoldMotion2` | Action 1, step 0xBB of the mash hold (D_006DED10): the same as step 0xBA with the second held animation (kept in D_006D5930), the one the character plays after ... |
| `Char_PlayMotionThenIdle1` | Action 1, step 0xBC of the mash hold (D_006DED10): the character breaks out, playing the closing animation (kept in D_006D5938; others see motion kind 0x2A) to ... |
| `Char_PlayMotionThenIdle2` | Action 1, step 0xBD of the mash hold (D_006DED10): the same as step 0xBC with a second closing animation (kept in D_006D5940); what makes the game pick this ... |
| `Player_StartOwnMotion` | Starts animation number `motion` of the player's own animation set (its second set) on one animation layer (a layer moves one group of the body's parts), at ... |
| `Effect_InitFollowerRender` | Sets up an effect (a short-lived picture, such as smoke or a spark) that follows a character or thing: its draw settings, a size of 1 in every direction, its ... |
| `Char_CountItem` | Counts how many items of one kind (`code`, the item number) a character carries: in its 4 hand slots and in the 32 slots of its extra item store (extraItems) |
| `Player_ActiveWithFlag1000` | Answers 1 when our player (player 0 offline, this machine's player online) is in the game and has flag 0x1000, else 0 |
| `Char_ChangeHealth` | File 1's health change |
| `Char_ChangeHealthIfOurs` | Changes a character's health (Char_ChangeHealth) only on the machine that runs it: a player on its own machine, a computer character online on the machine of ... |
| `Player_MashReductionThisFrame` | How much this frame's presses take off a held character's button-mash count: a direction pressed counts 1 in File 1 (2 in File 2), run, confirm or control ... |
| `Player_PlayOffRoomSound` | For a player in another room, so you hear what it does: mode 0 plays the sound of the item in its hand (its first item sound); mode 1 plays its second item ... |
| `Player_LeaveRoomTemporarily` | Tells the other players' machines that our character has left (a room script makes the player leave for a while): marks it out (status bit 4, File 2 0x200, and ... |
| `tick_delayed_effect_spawner` | Once a frame for an effect that sets off another effect again and again: when its delay (timer0, in frames at 30 a second) runs out, it starts the effect whose ... |

### [player_9_f2.c](player_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_FollowRoute` | Action 1, step 1 of one family of File 2 monsters (its step list f2_D_00720130; which monster it is is not known yet: one that eats items off the floor and ... |
| `Enemy_ChaseGoal` | Action 1, steps 5 and 6 of the same monster family (f2_D_00720130): the monster walks (animation 2) toward the player it chases, along the room's route points, ... |
| `Enemy_EatNearestItem` | Action 1, step 9 of the same monster family: the monster stands over the nearest item on the floor and eats it (its eating animation, 0x19 of its set); the ... |
| `func_00655F50` | Action 1, step 0xA of the same monster family: the monster grows (its growing animation, 0x1A of its set), after eating enough items (Enemy_EatNearestItem) |
| `Boss_PlayMoveClamped` | Action 1, steps 0xB and 0xC of the same monster family: a move along the room (animation 3 with sound 0xBF in step 0xB, animation 4 with sound 0xC0 in step ... |
| `Enemy_ChargeToLimit` | Action 1, step 0xD of the same monster family: the monster runs (its running animation, 5 of its set) across the room until it reaches a set line 11488 game ... |
| `Enemy_WakeUp` | Action 1, step 6 of the same family's other step list (D_00720170): the monster calls up the hidden ones of its kind, and they come out |
| `Enemy_HiddenWaitForRespawn` | Action 5, step 0 of the same family (D_007201D0): the monster is gone (dead or not come yet) and waits, unseen, to come back |
| `Enemy_Reappear` | Action 5, step 2 of the same family: the monster comes back into the room, walking in from its come-back point |
| `Crow_IdleLookout` | Action 1, step 2 of another File 2 monster family's step list (D_0074EC50; the crows, by the names their other steps were given): the bird stands looking about ... |
| `Crow_IdleLookout3` | Action 1, step 3 of the crows' step list: the same lookout as Crow_IdleLookout, with its second lookout animation (3 of its set) instead of 2; how the two look ... |
| `Crow_IdleLookout4` | Action 1, step 4 of the crows' step list: the same lookout as Crow_IdleLookout, with its third lookout animation (4 of its set); how it looks different on ... |
| `Crow_ThreePartMotion` | Steps 1 and 2 of the crows' second step list (D_0074ECB0): the bird plays three animations in a row (0x18, 0x14 and 0x16 of its set; what each shows is not ... |
| `Actor_ApplyRootMotion` | Moves a monster as far as its animation carries it this frame (rootMove, the move built into the animation), turned the way it faces, stretched by its size ... |
| `Enemy_PlayActionMotion` | Steps 0 to 2 of a File 2 monster's step list D_0074FF70 (one of the two File 2 monsters that walk from room to room through doors; which one is not known yet): ... |
| `Enemy_FindDoorPlace` | Step 0 of the same monster's door steps (step list D_0074FFB0): it finds the spot to stand at before going through door doorId (Char_FindPosePlace) and picks ... |
| `Enemy_LeaveByDoor` | Step 6 of the same monster's door steps (D_0074FFB0): it goes out through the door |
| `Enemy_PlayActionMotionB` | Steps 0 to 2 of the step list D_00750150, the second File 2 monster that walks through doors (the one whose once-a-frame choice of what to do is ... |
| `Enemy_FindDoorPlaceB` | Step 0 of the second door-walking monster's door steps (step list D_00750190): the same as Enemy_FindDoorPlace (find the spot before door doorId, then step 1 ... |
| `Enemy_LeaveByDoorB` | Step 6 of the second door-walking monster's door steps (D_00750190): the same as Enemy_LeaveByDoor (it goes out through the door over 3 seconds, then is hidden ... |
| `func_00708C60` | Online: the "may it slide to the place another machine sent?" check of File 2's enemy type 41 (its entry in gEnemyPoseChecks, enemy_handlers_f2.c; caprado's ... |

### [player_11.c](player_11.c)

| Function | What it does |
|---|---|
| `adjust_virus_gauge_with_gates` | Raises or lowers the virus gauge of this machine's player by amount (virus points) |
| `Char_StepStand` | A character stands and idles: the standing animation (0x2050) plays out, then the idle one (0x2051) loops |
| `actor_action_one_states_09_0a_0b` | Action 1, steps 9, 0xA and 0xB: the character backs away (step 9) or backs away and turns at its turn speed (0xA one way, 0xB the other), with the backing-away ... |
| `Char_StepDoorAlign` | Action 1, steps 0x33 and 0x5D (File 1's list of action 1's steps): the character lines up at a lift floor's spot, plays one animation and then waits on the ... |
| `Player_Action2Steps0FAnd10` | Action 2 (the weapon and item steps), steps 0xF and 0x10 (File 1's list of action 2's steps): the character plays one animation (named in a small table of ... |
| `initialize_claim_owner_arrays` | Clears every claim slot (a lock that lets one player at a time use something): nobody holds one (0xFF), no time left, no counts, and every byte of a fourth ... |
| `ScriptTimers_Clear` | Clears the room script's four timers (gScriptTimers) |
| `Rel_SortByDistance` | Sorts n distances from nearest to farthest, and moves the character numbers in ids along with them |

### [player_15.c](player_15.c)

| Function | What it does |
|---|---|
| `Model` | Written this way so it rebuilds the original exactly; the game plays the same |
| `init_matrix_and_start_requested_motion` | A job: step 0 sets its matrix (0x30) to identity and goes on as step 1, Actor_StartRequestedMotion; step 2 idles |
| `Actor_StartRequestedMotion` | Starts the requested motion on its timeline, updates the pose and rebuilds the model's node matrices (File 2 builds them from a copy of the actor's matrix) |
| `Players_ResetAllProgress` | Resets the progress of every player slot the game is set up for |
| `Npcs_Draw` | Draws each visible auxiliary actor that is within range, with its held object, and marks the others as not drawn |

### [player_20_f2.c](player_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005D7F70` | A monster's entrance: step 1 of its hidden action (picked from the hidden action's list of steps, after hold_actor_hidden_until_scene_ready) |
| `func_0062D980` | The scissortail coming back: step 2 of its hidden action (picked from the scissortail's list of hidden steps, run by Actor_UpdateInvulnerable) |

Drafts that do not match the game yet: `Pick_Step`.

### [player_22_f2.c](player_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_IfPlayerTestF2` | File 2's room script op 0x156: an if that asks one question about one player, as File 1's Scr_IfPlayerTest (scripts.c) |
| `Enemy41_StartMotion` | Starts a motion of an enemy of type 41 with a blend, unless that motion already plays; then it only moves the animation on one frame |
| `func_00701FE0` | Resets an enemy of type 41 for its next choice: clears two of its counters (fields unkD6B and unkD6E, not known yet) and its knock-down build-up, turns its ... |
| `Enemy41_StartMotionB` | The same as Enemy41_StartMotion with another table of layer settings, for the steps of the second kind of type 41 (Enemy41_UpdateB and the functions that end ... |
| `func_00708890` | Whether a monster may head for the next door of its route: only on the machine that owns its room (Player_OwnsActorRoom), not while its target choice is 3 or ... |
| `func_00708950` | Does a monster notice the target behind it? With its back to you it can still notice you within 500 game units |

### [player_25_f1.c](player_25_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `override_hit_reaction` | When a character is hit during some special animations, this picks the hurt step at once instead of the usual one, and answers 1 (player.c's hit handling calls ... |
| `ready_held_item_use` | While a character is held (action 5, flag 0x800000) and aims (an offline computer partner aims at once), this checks whether the gun in hand can be fired while ... |
| `prepare_contact_alignment` | Works out where a character should stand to face the wall it touches: `radius` game units out from the touch point, facing the wall |
| `initialize_custom_actor` | Sets up an NPC that has a custom id (o->npcModel, counted from 1): gives it its health, its three modifiers and its size from the tables for that id |
| `reset_player_frame_and_step` | A player's once-a-frame update: clears the things that last one frame (item events, used slot, move flags, head turn, being hit), gives it a shadow unless the ... |
| `Players_AfterUpdate` | Runs once a frame after all the players have moved: for each player in our room it checks floor switches, turns the head (by what it is doing), updates the ... |
| `advance_item_use_phase_a` | Step 0x38's round-by-round loading for loading style 0x20 (Char_StepReload): one round goes in when the hands' animation reaches a set frame (kept in the ... |
| `align_actor_up_and_build_matrix` | In action 1, step 0xF (moving forward on a lift floor), puts the character's place into its matrix (the numbers that place and turn its model), turns it to ... |
| `route_item_notice_to_peers` | Passes on the use of an item on another player (the item screen's confirm boxes call it): offline it shows the item's notice lines at once; online, for this ... |
| `Room_SendMemberNotice` | Tells the other players' machines that this player is in the game (a short member message, kind 6 with notice kind 1, "I am here") |
| `mark_member_bit` | Marks a player as present in the session's list of members (a set of yes/no marks, one bit for each player, kept in game memory); the player's number is the ... |
| `allocate_render_work` | Makes an effect from the game's list of effect pictures and models (the entry for `id`), with its size and colour reset |
| `Npc64_Update` | The once-a-frame update of NPC models 0x64 and 0x6A (the NPC pool picks it by model): runs the step for the NPC's command state (0 set up, 1 start, 2 normal, 3 ... |
| `Npc64_UpdateNormal` | Command state 2 of NPC models 0x64 and 0x6A: while the NPC is well it runs its room-script phases and its conversation turn; when it is hurt (Npc_GetLifeStatus ... |
| `dispatch_relocation_query` | Mode 0: unless `gate` is set, rolls the timers of the enemies that move between rooms (roll_relocation_timers); mode 1: unless `gate` is set, passes a and b ... |

### [player_26_f2.c](player_26_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00557680` | Puts a character back into aiming (action 2) after a shot: for our own character, or a computer-run person, holding a weapon the weapons table marks as firing ... |
| `Char_StopAtTarget` | Stops our own player from walking into its target: when it is the player on this machine, not steering with the stick (status bit 0x800000), holding forward ... |
| `Char_WaitForPartner` | Decides how a two-person wait goes on (step 0xC3 of action 1, while at its piece 2): on to piece 3 once another player is in step 0xC4 (the one who came to ... |
| `Char_StepStruggle` | A character that mashes buttons to get free (step 0xC5 of action 1): when another player waits in step 0xC3 at piece 2 it joins them instead (step 0xC4) and ... |
| `f2_func_0055C520` | Plays one animation once while the character shows others it is doing move 0x30 (its motion kind, what others see it doing; the character is in action 1), ... |
| `func_0055C870` | As f2_func_0055C520 above with another animation: plays it once while the character shows others move 0x30 (its motion kind; the character is in action 1), ... |
| `func_0055D440` | Starts one animation while the character shows others move 0x30 (its motion kind; the character is in action 1), then plays it on, one frame of animation each ... |
| `func_0055D830` | As func_0055D440 above with another animation: starts it while the character shows others move 0x30 (its motion kind; the character is in action 1) and plays ... |
| `Enemy_Step` | Runs an enemy's action for the frame: lets its knock-down build-up fade (Enemy_DecayKnockDown), answers a hit that waits (Enemy13_TakeHit judges it; for answer ... |
| `Enemy_StepDispatch` | Updates the enemy's interest in the players (how much it wants to go after each) and runs the handler for its current step |
| `func_0056A380` | Sets up a monster's wait: in action 1, step 0 a random variant (1 to 3) and a wait of 5 to 7 seconds (300 to 419 sixtieths of a second, divided by gFrameStep ... |
| `Enemy_SetAction` | Saves the monster's action and step, starts a new action and step, starts its difficulty timer (Enemy_InitDifficultyTimer) and notes message 24 as the news to ... |
| `Enemy_TiltBone` | Moves a tilt count the monster keeps (a number from 0 to 10) one up (down 0) or one down (down 1), and turns bone 3 of its model about its front-to-back line ... |
| `Enemy_StartMotionOnTrackF2` | Starts motion idx of the thing's kind on layer `layer`: points the layer at its bank with the entry's start frame, from frame `start`, blending in over `blend` ... |
| `set_first_matching_record2e` | Sets the "released" value of the first enemy set (a group of monsters placed together) of group `group` with number `sub` to v, and tells the other players' ... |
| `Enemy_ResetToIdle` | Saves the enemy's action and sends it to action 1, step 6 when its posture is set (posture, not 0), otherwise step 1, and tells the other players' machines |
| `func_0058DBF0` | Puts effect 0x89 (a splash or puff on a surface) at a fixed point beside bone 12 of the monster's model, unless the floor a little further on from that point ... |
| `func_005D4E30` | Updates the enemy's interest in the players, looks for a target in some steps (3 to 7, 9 and 0xB), shows it on its first frame, runs the handler for its ... |
| `func_005D8BC0` | Keeps the enemy hidden with no motion and no movement while it waits |
| `Enemy_ChooseApproach` | Picks the enemy's next step by the distance to its target: within 450 game units action 1, step 2 (or 3 when it was already in 2); further away step 9 |
| `Enemy_SetSpawnSpot` | Puts the actor at one of four fixed positions and facings |
| `Spots_Get` | Copies one of twelve fixed positions (door spots) into the output; returns 1 when the index is valid |
| `func_005DA960` | Returns which of six fixed pairs of rooms is a (the room the monster is in) and b (the next room on its route): the door number for that way, or -1 when no ... |
| `RegisLicker_PlayMotionEvents` | The Regis Licker's animation events (enemy type 20, ENEMY_REGIS_LICKER): the sounds tied to frames of each animation |
| `func_0062A270` | Updates the enemy's interest in the players, looks for a target in steps 4 to 8 (only while its enemy set's script step is 0, so a room script can hold it ... |
| `func_00630ED0` | Whether a monster may go to the spot it saved: the same test as Zombie_CanApproachSavedSpot |
| `Enemy_PlayMotionSounds2` | The scissortail's animation events (enemy kind 0x24): the sounds of each motion as its listed frames pass |
| `Char_StartDowned` | Knocks a character down (action 1, step 0x60: it falls, lies there and gets up), with status bit 8 (dying) set in place of bits 0x60, and tells the others; ... |
| `Char_PeriodicSync` | Once a second (every 30 frames), sends our character's state (update kind 2) to the other players' machines when Char_NeedsPeriodicSync says it should |
| `Weapon_RollBonus` | Returns the factor on an attack's damage, 1 or 2: offline by the attack's own chance (roll_eight_chances); online by the next bit of a pattern of eight yes/no ... |
| `Char_StartCombineItems` | Combines two held items (File 1's combine_items): a recipe that applies at once is done on the spot, anything else starts the combine action on the actor |
| `Char_HoldingItem13` | Tells whether the item in the character's hand is item 0x13, File 2's mine detector (ITEM_MINE_DETECTOR) |
| `func_0063E070` | In scenario 0x14 (Training Ground), with a 0, gives a character status bit 0x10000000 and sets its time (turnTime) to 6 minutes (0x2A30 frames at 30 a second) |
| `func_0064BDD0` | Holds the wading animation 0x1011 (the walk on a kind-3 floor, water as a good guess), going straight in step 0x4D and turning one way in step 0x4E and the ... |
| `func_0064BF20` | Holds animation 0x1015 (the run on a kind-3 floor), going straight in step 0x50 and turning one way in step 0x51 and the other in 0x52; an animation change ... |
| `Char_UpdateHeadAim` | Finishes a head-look request (where the character turns its head to look): when the character's "look again" flag (its flag 4) is set it clears it and runs ... |
| `func_00653F50` | In scenarios 0x15 to 0x17 (Showdown 1 to 3), when the event flag of bank 6 numbered by the room (gOptions.room) is up, hides the actor, sets its contact flag ... |
| `Enemy_StepHidden` | Hides the actor and keeps its movement flags on for this frame (walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation ... |
| `Enemy_PickIdleStep` | Puts the actor in action 1 with step 0 on one roll in four and step 1 otherwise |
| `func_00658B50` | Puts the actor in action 1 with step 0 on one roll in four and step 1 otherwise |
| `func_00658BA0` | Sends the enemy to action 1, step 0xD while it is more than 50 game units short of a fixed line across the room (x 11488, 0x2CE0 in the code, in game units), ... |
| `func_0065A050` | Throws the actor up at speed v: sets that speed and the gravity (gFrameStep, so the fall takes the same time at 30 and 60 frames a second), and the timer to ... |
| `func_0065B730` | The G mutant's animation events (enemy kind 0x1D): the sounds and attacks of each motion as its listed frames pass |
| `func_0065BE00` | Animation events of enemy kind 0x12 (which monster is not known yet): the sounds, attacks and effects of each motion as its listed frames pass |
| `func_0065C450` | Animation events of a monster: the sounds, effects and camera shake of motions 0x64, 0x65, 0xAF to 0xB1, 0x107, 0x108 and 0x147 |
| `EventFlagOwner_Set` | Records which player owns a scenario flag and, in a network game, tells the other players |
| `NpcPool_Clear` | Empties the NPC pool (the ten places for computer-run people) and lists its ten entries as free |
| `func_00663960` | Finds the record of a computer-run person (one of 64) whose two numbers (its fields unk4 and unk3, which pick the person) are a and b, and clears its "present" ... |
| `QueenLeech_PlayMotionEvents` | The Queen Leech's animation events (type 19): the sounds, attacks and hit effects tied to frames of each animation |
| `func_006FE5E0` | Clears the actor's "told the others" mark and runs the handler for its current step |
| `func_00701BC0` | Sets the actor's flag 1 (the players' aim skips it, as for 0x201 below) and runs the handler for its current step |
| `func_00702650` | Tells whether the way is clear 40 game units ahead of the actor (Enemy_IsWayToPointBlockedA tests it; the door-place step in player_9_f2.c uses the same test ... |
| `func_00703A00` | Gives a computer-run person status bit 0x4000 (what it is for is not known yet) and puts it into command state 0, set up again |
| `func_00703ED0` | Clears the actor's "told the others" mark and runs the handler for its current step |
| `func_007043D0` | Clears the actor's "told the others" mark and runs the handler for its current step |
| `func_00708010` | Sets flags 0x201 on the actor (the players' aim skips it, 1, and the partners' too, 0x200) and runs the handler for its current step |
| `func_00708AF0` | Tells whether the way is clear 40 game units ahead of the actor, as func_00702650 above, with a second copy of the test (Enemy_IsWayToPointBlockedB) for ... |

### [player_27_f1.c](player_27_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_item_use_motion_b` | One frame of a character pushing rounds into its gun one at a time, while the player holds the use-item button |
| `advance_item_use_motion_c` | The same as advance_item_use_motion_b (one round into the gun each time the hands' animation comes round, while the player holds the use-item button), for part ... |
| `Char_UpdateHeadAim` | Finishes a character's head turn for this frame, once a frame while a cutscene (message scene) plays (Players_FinishFaces) |
| `build_actor_matrix_from_deltas` | Works out where a character stands and how it is turned for this frame, and stores it in its matrix (a 4 by 4 table of numbers the game draws the model with) |
| `Item_SendAck` | Online: tells the other players' machines that this player pressed START to skip the message (cutscene) on screen, then marks this player's skip here ... |
| `func_00652820` | Room script op 0x82's job (Scr_NpcAction in scripts.c): swaps an NPC for an enemy that stands in its place |
| `dispatch_class64_script_phases` | The scripted job of NPC model 0x64 (100), once a frame while it is well (Npc64_UpdateNormal, its state 2) |
| `enter_actor_action_one_step_e1` | Reaction 0x22 in File 1's reaction table (game_extra_tables_f1.c): starts the character on action 1, step 0xE1 from its first part, remembers where it stands ... |

### [player_28_f2.c](player_28_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00561D50` | Action 2 (attacking) of enemy type 13 (its action table is D_00717C20): once a frame it runs the current attack step from jtbl_249724 (Enemy13_StepAttack is ... |
| `Enemy13_StepAttack` | An attack of the same enemy (from jtbl_249724): it plays its attack animation 0xF0 |
| `Enemy_StepHitReact1` | Hurt step 1 of the same enemy (action 3, from D_00717C20): it flinches from a hit with animation 0x12F once, then goes back to its normal moves (action 1, step ... |
| `func_00562040` | Hurt step 2 of the same enemy: the same flinch as Enemy_StepHitReact1 with animation 0x130, then back to its normal moves, or it dies with no health left |
| `func_005620F0` | Action 4 (down) of the same enemy (D_00717C20, entry 4): once a frame it runs the current step from jtbl_00717C48: step 0 knocked down ... |
| `Enemy13_StepKnockedDown` | Step 0 of the same enemy's action 4: it is knocked down and lies there for a while |
| `func_00562250` | Step 1 of the same enemy's action 4 (jtbl_00717C48, entry 1): it gets up after being knocked down |
| `Enemy_StartIdleOrDeath` | Starts the same enemy's animation on all its animation layers (the parts of the model that animate on their own) when it is set up in a room: lying down ... |
| `func_00569B70` | A step of enemy type 12's normal moves (its waits come from func_0056A380): it plays animation 0x96 or 0x97 (by the lowest bit of its way, act[3]), with ... |
| `func_00569C70` | Action 2 (attacking) of enemy type 12: once a frame it runs the current step from jtbl_249740 (two attack steps) |
| `func_00579C50` | The grab of enemy type 35 (action 2, step 0): it plays animation 0x15E with sound 0xF, its contact on |
| `func_00579FA0` | An action of the same enemy in which nothing can hit it and players' and partners' aim skips it (enemyFlags 0x201): once a frame it runs the current step from ... |
| `func_0057A140` | The same enemy gets up after being knocked down: it plays animation 0x12D once, its knock-down count goes back to 0 and its group is no longer marked down, ... |
| `func_0057A730` | Starts the same enemy's animation on all its layers when it is set up in a room: lying down (animation 0x12C at its frame 110) in action 4, else its standing ... |
| `Enemy_StartMotionLayers` | Starts animation id on every animation layer of an enemy (the parts of its model that animate on their own), each layer from its own start frame |
| `Enemy_StartMotionF2` | File 2's form of Enemy_StartMotionLayers, with the shorter animation table (8 bytes an animation): a layer marked to keep its own animation this once (byte ... |
| `func_0058B9D0` | Action 1 (normal moves) of enemy type 16, the water enemy (its action table is D_007186C0): once a frame it counts how often it came near each player ... |
| `func_0058BA50` | Step 0 of the water enemy's normal moves: it plays animation 0 once, then rests (Enemy_ResetToIdle) |
| `func_0058BCD0` | Step 2 of the water enemy's normal moves: it plays animation 0 until its wait (timer1, frames at 30 a second) runs out, then Enemy16_ChooseStep picks its next ... |
| `Enemy_StepSubmerge` | Step 5 of the water enemy's normal moves: it dives |
| `func_0058C310` | Step 6 of the water enemy's normal moves: it rises |
| `func_0058CFA0` | Action 3 (hurt) of the water enemy (D_007186C0, entry 3): once a frame it marks its group as hurt (gEnemySets flag 0x10), once its health is gone nothing can ... |
| `Enemy16_StepFlinch` | Hurt step 0 of the water enemy: it flinches above the water (animation 0xE once, posture 0), then Enemy16_ChooseStep picks its next move |
| `func_0058C570` | Action 2 (attacking) of the water enemy (D_007186C0, entry 2): once a frame it runs the current attack step from D_00718700 (Enemy16_StepLungeAndDive and four ... |
| `Enemy16_StepLungeAndDive` | Attack step 0 of the water enemy: it lunges, then swims on under the surface |
| `func_0058D080` | Hurt step 1 of the water enemy: it dies |
| `func_0058D130` | Action 4 (dead) of the water enemy (D_007186C0, entry 4): once a frame it runs the current step from jtbl_2497A0 (Enemy16_StepLieDead) |
| `Enemy16_StepLieDead` | Dead step 0 of the water enemy: it lies dead |
| `func_0058DA60` | Starts the water enemy's animation when it is set up in a room: lying dead (animation 0x10) in action 4, else its first animation (0) |
| `func_005D6720` | Step 15 of enemy type 32's normal moves (D_0071C400): it plays animation 0xF to its end, then goes on to action 1, step 5 |
| `func_005D67B0` | Step 16 of the same enemy: it plays animation 0x10 to its end, then goes on to action 1, step 5 |
| `func_005D6F60` | An attack of the same enemy (step 1 of its attack table D_0071C450): it strikes with animation 0x11, its contact on |
| `func_005D7060` | An attack of the same enemy (step 2 of D_0071C450): enemies whose unk_4 is 3 or 5 strike with animation 0x13 and sounds 0x31 and 0x32; the others with ... |
| `func_005D7900` | An attack of the same enemy (step 7 of D_0071C450): it strikes with animation 0x14, its contact on until the end; then Enemy32_ChooseNextAction picks what to ... |
| `Enemy32_StepDie` | The same enemy's death: nothing can hit it; its knock-down count goes back to 0, it plays its death animation 0x16 and goes to action 4 (dead) when that ends |
| `func_005D9E40` | Starts the same enemy's animation when it is set up in a room: lying dead (animation 0x17) in action 4, else its first animation (0) |
| `snap_actor_to_nearest_point` | Puts an enemy at the one of four fixed spots in the room (D_0071C3B0, each with its heading in D_249AC8) that is nearest to any shown player, counted only ... |
| `func_005DA710` | Finds the door a roaming enemy takes next and gets its spot (Spots_Get): from room 4 when unhurt (top flag byte 0) it is door 5; else the door toward the next ... |
| `func_0062A330` | The File 2 scissortail's step 0 of its moving action (D_0071F680): it stands with the animation numbered by its way (act[3]) for one round (or until its count ... |
| `func_0062A430` | The scissortail's step 1 of its moving action: it plays animation 7 once, then picks a new moving step; a target seen meanwhile is answered ... |
| `func_0062D0A0` | Step 1 of the File 2 scissortail's action 4 (D_0071F6F0): it gets up after being struck down |
| `Scissortail_StartMotion8Or9` | Starts the scissortail's animation for the move reactions.c chose (Scissortail_StepSurfaceTurn): animation 8 for moves 2 and 6, animation 9 for move 7, else ... |
| `func_00631CE0` | Online, for this machine's own player: once its hit count (unkFCA, set by func_00631C50 when a hit lands while it holds a weapon of gWeapons kind 8) is not 0, ... |
| `update_held_item` | Uses the item a character asked to use this frame (unkC8C), once a frame for the characters in our room |
| `Char_Heal` | Heals a character by mode, then tells the other players' machines (update kind 0xE, its health): 1 full health; 2 stops bleeding; 3 cures poison; 4 and 9 all ... |
| `Char_FindStandSpot` | Works out where a character stands to face a wall it touched: dist game units out from the touched point (unk524), on the wall's outward side (probeNormal), ... |
| `Char_IsAheadClear` | Asks Grid_FindOccupantUnder about the point 100 game units past the character's stand spot, in the way it faces (by the nearest quarter turn), with the room ... |
| `func_00654A80` | Step 0 of enemy type 18's normal moves (f2_D_00720130, entry 0): it stands with animation 0 for its count of rounds (timer1), then picks its next action ... |
| `func_00654FD0` | Step 3 of the same enemy's action 1 (and step 2 of its action 2): it stands with animation 0 until its wait (timer1, frames at 30 a second) runs out, then goes ... |
| `func_00656BF0` | An attack of the same enemy (action 2, step 3): animation 0x1B with sound 0xB, its contact on until the end; then it goes after its target again |
| `func_00656E00` | An attack of the same enemy (action 2, step 5): animation 0x1E with sounds 0xCA and 0xCB, its contact on until the end; then action 1, step 0xD (not worked out ... |
| `func_00657120` | A hurt step of the same enemy (action 3, step 0): animation 0xE to its end, then it goes down (action 4, step 0) |
| `func_00657410` | A hurt step of the same enemy (action 3, step 2): it flinches with animation 0xC once, then goes after its target again, or with no health left goes on to ... |
| `func_006574B0` | A hurt step of the same enemy (action 3, step 3): the same flinch as func_00657410 with animation 0xD. In: t, the enemy |
| `f2_func_00657550` | A hurt step of the same enemy (action 3, step 4): the same as func_00657120 (animation 0xE, then down, action 4, step 0); a second copy |
| `func_006575E0` | A hurt step of the same enemy (action 3, step 6): it flinches with animation 0x10 once, then goes after its target again, or with no health left goes to action ... |
| `func_006577B0` | Step 0 of the same enemy's action 4 (down): it falls with animation 0x11, first turned so it lies the way the last animation left it (0x71C7, about 0.44 of a ... |
| `func_006F20D0` | Action 1 of enemy type 46 (jtbl_0074E9E0), which waits for the story: it stands with animation 0 until event flag 0x55 is up (bank 6), then plays animation 1 ... |
| `func_006F3A70` | Step 7 of enemy type 49's normal moves (D_0074EC50) |
| `func_006F4DE0` | Piece 0 of type 49's take-off (func_006F4D40, func_006F5500): it levels out (no tilt), sets its climb time to 30 / gFrameStep frames (half a second) and its ... |
| `func_006F4E50` | Piece 1 of type 49's take-off: it climbs by its speed each frame, without moving by its animation (those whose unk_4 is not 0 stop 20 game units under the ... |
| `func_006F5A60` | Step 0 of type 49's hurt action (jtbl_0074ECB0): it plays animation 0x10 to its end, then animation 7 from its frame 20, and goes on to action 1, step 8 |
| `Enemy49_StepAppear` | Enemy type 49 appears (action 10, step 0; jtbl_24A410): it is shown at full colour, off the floor |
| `Enemy41_StepWaitUntouchable` | Enemy type 41, which walks between rooms, waits off the floor where nothing can hit it (action 11, step 1): it plays its animation until its wait (timer1, ... |
| `func_007000E0` | Step 2 of the same enemy's table D_0074FF80: it plays animation 0x1B (blended over 10 animation frames) with its contact off, then gets ready for its next ... |
| `func_00701AC0` | The same enemy's hurt step (all four entries of D_0074FFD0): it flinches from a hit, and nothing can hit it meanwhile |
| `Enemy41_StepWaitUntouchableB` | The second kind of type 41 (its functions end in B) waits off the floor where nothing can hit it: at piece 0 or 0xFF it counts its wait (timer1, frames) down, ... |
| `func_00705370` | Step 5 of the second kind of type 41's table D_00750170: it plays animation 0x1B (blended over 10 animation frames) to its end, then Enemy_ResetShapesAndDecide ... |
| `Enemy_AttackIsActive` | Answers 1 while an enemy's attack is at its striking frames (animation frames of its first layer): animation 0x82 frames 0 to 28, 0xC8 frames 26 to 40, 0xC9 ... |
| `func_00707F10` | The second kind of type 41's hurt step (all four entries of D_007501B0): the same flinch as func_00701AC0, with its flinches from D_24A5C8 blended over 10 ... |
| `func_00709C00` | Entry 4 of the action table D_007502E0 (a File 2 enemy not worked out yet) |
| `func_00709C60` | Starts animation motion on every animation layer of the same enemy, each layer playing its own animation picked by func_00709D40, blended over 8 x gFrameStep ... |
| `func_00709D40` | Which animation one layer of the same enemy plays for animation motion: 0x6A for 0 (and any other), 0x6B for 1, 0x6C for 3, 0x6D for 4; for 2, one of three at ... |
| `func_0070BA50` | Step 0 of enemy type 44's normal moves (D_007507F0): it plays its first animation; when that ends, Enemy44_ChooseNextStep picks its next move; if it sees a ... |
| `func_0070C2B0` | Step 6 of the same table D_007507F0: the enemy turns round |

### [player_30_f2.c](player_30_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_StepIdle` | Step 0 of the step table D_0071C400 (one File 2 monster's; which is not worked out yet): the monster stands idle with animation 0 |
| `Enemy_StepFollowRoute` | Step 1 of the same table D_0071C400: the monster walks its route through the room (animation 3) |
| `func_0058BB30` | Step 1 of the water monster's table D_007186E0: the same walk as Enemy_StepFollowRoute with animation 1 |
| `Enemy_StepTurnToFace` | Step 7 of the table D_0071C400: the monster turns to face its target |
| `func_005D6240` | Step 0xC of the table D_0071C400 |
| `func_005D6320` | Step 0xD of the table D_0071C400: the monster plays animation 0xC (two marks on its main animation: 2 and 0x80, not known yet), then animation 4 while it turns ... |
| `func_005D6BB0` | Online: the glide of the D_0071C400 monster (its step 0x12) to the place and heading another player's machine sent for it, over 20 frames (two thirds of a ... |
| `func_005D6D30` | Action 2 of the same monster (entry 2 of its action table D_0071C3E0): once a frame it runs the current step from D_0071C450 |
| `func_005D79A0` | Action 3 of the same monster (entry 3 of D_0071C3E0): the same as func_005D6D30 with the steps D_249AD0, which are also given the group's number |
| `func_005D7BF0` | Action 4 of the same monster (entry 4 of D_0071C3E0): the same as func_005D6D30 with the steps D_249AD8 |
| `func_005D8C20` | Picks the next step of the D_0071C400 monster by its variant (unk4): variant 0 walks a route (step 2) or step 9 at random; variants 4, 2 and 3 each pick by ... |
| `func_005D9440` | Variant 4's next step (func_005D8C20): nearer the room's one end than z 3900 (game units) it attacks (action 2, step 4); else action 1, step 0xD ... |
| `func_005D9490` | Variant 2's next step (func_005D8C20) |
| `Enemy_PickAttackStep` | Picks the D_0071C400 monster's next step of action 1 once it has a target: step 7 (turn to face it) when the target is more than an eighth of a turn (0x2000) ... |
| `Enemy_RollStepTimer` | Sets a monster's step time when it starts a step (Actor_SetAction): both timers back to 0, then in action 1 a random time for some steps, given in 60ths of a ... |
| `Actor_ChangeMotionSlow` | Starts a monster's animation with a slow blend of 40 animation frames (16 x gFrameStep for animation 0x10), unless it already plays; then it only moves the ... |
| `func_005DA620` | Sends a roaming monster on to its next room, on the machine that runs its group (Room_ActorIsOurs) |
| `EnemySet_NextRouteRoom` | The room an enemy group goes to next on its route through the rooms (D_00753180: five stops of two bytes, the room and the next room) |
| `func_0060FFA0` | Entry 0 of the step table D_00719220 (a File 2 thing not worked out yet), once a frame: it cannot be hit, walls do not stop it, and no one aims at it |
| `Char_WakeOnButton` | File 2's button check while a character lies in action 1's steps 0x13, 0x14, 0x47 or 0x62 (table D_0071ED30): when it may get up (unkCEA bit 0x80) and the ... |
| `func_0062A6D0` | The scissortail turns on the spot (step 3 of its moving action, D_0071F680) |
| `func_0062D320` | Step 3 of the File 2 scissortail's action 4 (D_0071F6F0): it lies still, struck down (animation 0x27) |
| `Scissortail_StepFadeOut` | Step 4 of the File 2 scissortail's action 4: it fades away |
| `reroll_actor_step` | Picks a new moving step for the scissortail (action 1), keeping the old action and step: from steps 0 to 3 it takes a new one at random (step 2 thirteen times ... |
| `choose_response_action` | The File 2 scissortail chooses what to do about its target (Scissortail_ReactToTarget asks), from the answer of Enemy_ChooseAnswerToTarget (how it sees the ... |
| `Scissortail_PickNextStep` | Picks the File 2 scissortail's next step after a hurt step (Scissortail_RecoilThenRecover and others): with health left it goes back to moving about (action 1, ... |
| `func_00630260` | Keeps a scissortail hidden in hiding until it pounces: while its group's script step is set and it is not in action 1, step 9 or 0xA, it is hidden and cannot ... |
| `func_00630BD0` | Starts the animation for a monster's step, at once: animation 0x27 in action 4 (dying), 0 in action 5 (hidden), else the animation numbered by its way ... |
| `Actor_GetPartPosition` | Gives where one part of a model is (a bone, numbered idx: a head, a hand), or the character's own place when it has no model or no parts |
| `ready_held_item_use` | Lets a player use the item in hand while a monster holds them and they struggle (action 5; Net_ReportHit and the struggle code call it) |
| `choose_actor_gauge_flag` | At the start of a struggle (Player_StepStruggle, Struggle_RunStepF2): decides whether the player may use the item in hand while held (status bit 0x800000, read ... |
| `func_0063A6B0` | Asks Char_TakeIfNearer about each other player in turn, passing the reach (range, game units, shrunk by each answer), and gives the last answer that was not 0 |
| `func_0063A750` | The same as func_0063A6B0 over every other player and then every NPC. Nothing names this function in the C yet |
| `kill_player_actor` | Kills this machine's player (the first one offline) for a room script (Script_KillPlayer, Scr_MessageF2) or as a room starts (Player_RoomStartOwn) |
| `Virus_GetPercent` | The virus gauge as a percentage of what the character can take (gVirusMax, by character) |
| `actor_gauge_threshold` | The virus count that is percent of what the player's character can take, plus 5 (so the gauge passes the level, not just reaches it) |
| `roll_eight_chances` | Rolls eight chances for a weapon's bonus (Weapon_RollBonus, Char_SendUpdate): each succeeds with the chance base, plus the character's own bonus (unkBD4), plus ... |
| `func_0063D680` | Starts a character on action 1, step 0xB8 (others see motion kind 0x3F, not named yet), unless Char_ItemActionBlocked says use 7 is blocked |
| `Player_LeaveRoomTemporarily` | Online: tells the other machines that this machine's player has left the room, as a room script sends the player out (Script_SendOutLocalPlayer) |
| `func_0063E180` | Offline, scales the damage a computer partner takes (damage and staggerDamage) by the difficulty's factor (D_00728430, by the difficulty byte at 0x49135A), ... |
| `func_0063E290` | The room object a character stands on (an object on the room's grid), for nudge_actor_by_surface_offset: the object of the grid square under it, when its ... |
| `reset_player_frame_and_step` | Runs one frame of a character while a message (cutscene) plays (MsgPlay_UpdateActors) or a helper character is made (Npc_NewWithOptionalAttachment): it clears ... |
| `func_0065A490` | Says whether a monster may not catch player id (a): when the player must be left alone (Char_CannotBeDisturbed), the two are not both on plain floor ... |
| `Claim_TakeOrRelease` | Takes or lets go of an online claim: a lock that lets only one player at a time use a thing (an item, a switch) |
| `Actor_Hide` | Hides a monster, and nothing can hit it |
| `func_006F6BE0` | A monster's action, once a frame: it runs its current step from the step table jtbl_24A410 |
| `func_006FB020` | Entry 4 of the room-job table D_0074EE20: it shows text args[2] for 60 frames (2 seconds, TimedText_ShowMode0), then ends |
| `func_006FB9F0` | Entry 8 of the room-job table D_0074EE20: for a human player it sets script counter 2 from the table D_0074EF10 by the difficulty (the first row offline, the ... |
| `func_006FE170` | Entry 0 of the action table D_0074FF30 (the monster that walks between rooms): runs its current step from jtbl_24A570, once a frame |
| `func_006FE870` | Entry 9 of the action table D_0074FF30: the monster is hidden and out of play: walls do not stop it, it keeps its floor, nothing can hit it, and its unkC55 ... |
| `func_006FF230` | Entry 2 of the action table D_0074FF30: runs its current step from jtbl_0074FF90, once a frame |
| `func_00703560` | An NPC's whole update, once a frame: its state picks the job (0 reset, 1 shown and set to mode 2, 2 talking (Npc_RunTalk), 3, 5 and 6 not named yet, 7 its turn ... |
| `func_007046A0` | Entry 9 of the action table D_00750110: the same as func_006FE870 (hidden and out of play, nothing can hit it) |
| `func_00707E90` | Starts player p on a door or pose (Char_StartDoorOrPose, way 2) with number b - 0x10 |
| `func_00708D80` | Entry 0x29 of gEnemySlideStarts (what a monster does after an online glide): action 0xA, step 0, from the first piece |
| `func_00709BF0` | Entry 3 of the action table D_007502E0 (a File 2 monster not worked out yet): hides it |
| `func_0070D200` | Entry 3 of the step table D_007507D0: marks the monster's enemy group as hurt (gEnemySets flag 0x10) |
| `func_0070DE40` | Starts a new action and step for a monster: it keeps the old action and step, starts the new one from its first piece, sets its timers (Enemy44_SetStepTimer) ... |
| `func_0070FA20` | Says whether a monster stands in the square of the room from x 6250 to 6850 and z 6550 to 7150 (game units) |
| `func_00710190` | Entry 0x2C of gEnemySlideStarts (what a monster does after an online glide): action 1, step 8, from the first piece |

### [player_32_f2.c](player_32_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RelocKey` | Gives a character's byte unkBCD (what it holds is not known yet) |
| `func_005625B0` | Starts a new action and step for the monster of the step table D_00717C20 (its steps are in player_28_f2.c) |
| `func_00562600` | Sets a monster's waits when it starts a new step, so it does not move like clockwork: in action 1, step 0 a random way (act[3] 0 to 2) and a wait of 300 to 479 ... |
| `Actor_StartMotionIfNew` | Starts an animation on all of a monster's animation layers (the parts of the model that animate on their own), blended over 10 animation frames, when it is not ... |
| `func_0056A330` | The same as func_005625B0 (start a new action and step, keep the old ones, message 0x18) for the monster whose waits come from func_0056A380 (its step ... |
| `func_0057A6E0` | A copy of Actor_StartMotionIfNew (start an animation on all layers, blended over 10 animation frames, unless it already plays), used by another monster's steps ... |
| `func_0058C3C0` | Online: the water monster's glide (step 7 of its table D_007186E0) to the place and heading another player's machine sent for it, over 20 frames (two thirds of ... |
| `func_0058D5F0` | The same as func_005625B0 for the water monster (its waits from Enemy16_SetStepTimer; message 1 marked for the other machines) |
| `Actor_SetAction` | Starts a new action and step for a monster: it keeps the old action and step so it can go back to them, starts the new one from its first piece, sets its ... |
| `func_00601BB0` | Reaction 0x29 in File 2's reaction table (game_extra_tables_f2.c): the character stands (action 1, step 0) and a script takes over its controls (status bit ... |
| `Scissortail_RecoilThenRecover` | The scissortail's hurt step 1 (in both games' step tables): when a hit lands it plays its recoil (animation 0x20) and, when that ends, picks what to do next by ... |
| `Health_GetReactChance` | The chance in per cent, by how much health is left: 4, 8, 20 or 80 |
| `Scissortail_ReactToHit` | What the scissortail does after a hit (Scissortail_PickNextStep and func_0062D0A0 hand over to it) |
| `Scissortail_CheckSideWall` | While the scissortail clings to a wall or ceiling (Scissortail_FollowSurfaceEdge), looks to one side of it for an edge: a quarter turn left (side 0) or right ... |
| `func_00630E60` | The scissortail's tilt to the wall or ceiling it clings to, once a frame (Enemy_ApplyTiltAndMoveByType) |
| `func_00630FE0` | Puts a monster in action 1, step 0xC from its first piece |
| `func_00631C50` | Notes a hit on this machine's own player, from Char_TakePendingHit |
| `func_00633B30` | Answers 1 when a poisoned character (status value 2, "poisoned") gives off its poison bubbles now (Effect_SpawnUnderOwnerPeriodically asks): not while flag ... |
| `Char_ResetHeadLook` | Stops a character's head look, so its head turns back to the front: its look mode, turn, angles, what it looks at and the wait before the next look are all ... |
| `Char_IsAiming` | Answers 1 while a character aims its gun: action 2 at step 1 or 0x32, or step 2 with a weapon of gWeapons kind 8 (what that kind is is not worked out yet) |
| `func_0063A420` | Clears a character's status bit 0x08000000 after a hit (Char_TakePendingHit) |
| `func_0063AAE0` | Clears a player's count at 0xD28 (unkD28) after a hit (Char_TakePendingHit) |
| `Actor_FindByNumber` | Finds a person or monster by the number online messages and aiming use: 0xFF none; 0x80 to 0x87 the players; 0x88 and up the computer characters ... |
| `Char_LoadWhileHeld` | One frame of a character pushing rounds into its gun one at a time, while the player holds the use-item button (File 2's copy of File 1's ... |
| `Char_LoadWhileHeldB` | A second copy of Char_LoadWhileHeld (one round in each time the hands' animation comes round, while the use-item button is held), for another loading style; ... |
| `Char_LoadWhileHeldC` | A third copy of Char_LoadWhileHeld, for a third loading style; which guns use it is not worked out yet |
| `func_006538F0` | Entry 1 of enemy type 63's action table (D_00720090; type 63 is the hidden companion of type 64): it stays hidden and sets unkC9E (what that does is not known ... |
| `func_00653E60` | Entry 3 of the same table D_00720090: the same as func_006538F0 (hidden, unkC9E set) |
| `Enemy_ChangeAction` | Starts a new action and step for a monster: it keeps the old action and step, starts the new one from its first piece, sets the waits that go with it ... |
| `func_0065B640` | Puts a monster in action 1, step 0xE from its first piece: entries 0x12 and 0x40 of gEnemySlideStarts, the table of what a monster does after a glide ... |
| `f2_func_0065B660` | Sets the two colours of a monster model's first material as it is drawn (Actor_DrawByKindF2): for a monster of def 0 with unk4 1, the colours in D_007202E0 and ... |
| `func_0065F590` | Online: keeps the host's answer to player n's request to pick something up (serverAnswer, at 0xB4C) and which request it answers (serverAnswerTo, 0xB4D), in ... |
| `Claim_ClearOwners` | Clears the online claims when a session starts (Game_InitSession) |
| `MotionEvents_00697BA0` | The lion's animation events (enemy kind 0x21, the lion in Wild Things): as each of its animations passes set frames, it plays footsteps, roars and other ... |
| `func_006F3020` | A crow's action, once a frame: it counts how often it came near each player (Enemy_UpdatePlayerInterest, which its target choice uses), then runs its current ... |
| `func_006F4D00` | A crow's action, once a frame: it runs its current step from D_0074EC88 only while it has a target |
| `func_006F4D40` | The crow's take-off (step 0xE of its table D_0074EC50), once a frame, by piece: 0 the start (func_006F4DE0), 1 the climb (func_006F4E50), 2 and 3 the next two ... |
| `func_006F5500` | The crow's step 0xF: the same take-off pieces as func_006F4D40 (step 0xE) |
| `func_006F5A10` | A monster's action, once a frame: it marks its enemy group as hurt (gEnemySets flag 0x10) and runs its current step from jtbl_0074ECB0 (the crow's fall is step ... |
| `func_006F64C0` | A falling monster lands: once its fall is under way (timer0 set) and it has come down to its landing height (0xD40), its landing runs (Effect_SpawnForEnemy) ... |
| `func_006F6510` | A monster's action while it cannot be hit, once a frame: nothing can hit it (move flag 4, no-hit timer held at 255) and players' and partners' aim skips it ... |
| `func_006F6830` | A monster's action, once a frame: it runs its current step from jtbl_0074ECD0 (Enemy_AppearAndSpin is steps 0 and 1) |
| `func_006F6B80` | Step 3 of jtbl_0074ECD0: the monster is hidden and out of play (walls do not stop it, it is not put on the floor, nothing can hit it, no one aims at it) |
| `Enemy_GoAfterTarget` | Sends a monster that has a target after it (action 1, step 7), when its wait to attack (timer3) is set or its interest in that person is 250 or more (interest ... |
| `func_006F74C0` | Puts a hit monster in action 3 (hurt): step 7 while it is off the floor (noFloor, as in flight), else step 6 |
| `Vec3_Set` | Stores x, y and z in a point (three numbers) |
| `func_006FC0C0` | Entry 0 of the room-job table D_006D5E70: the job's thing becomes kind 3 with variant 0 and number 0 (unk4 1), and the character given (other) gets reaction 5 ... |
| `func_006FC0F0` | Entry 1 of the room-job table D_006D5E70, once: for job argument 0x1D or 0x1E it gives the character a spot to walk to (4550, 0, 7740 facing half a turn, or ... |
| `Job_WaitForBitsSetFlag` | Entry 0 of the room-job table D_0074FDA0: it clears the byte D_00491192, waits until every bit of args[0] is set in it, then raises event flag args[1] as ours ... |
| `func_006FD540` | Entry 2 of the room-job table D_0074FDA0: a camera shot |
| `func_006FD630` | Entry 3 of the room-job table D_0074FDA0: as func_006FD540 (room camera args[0] for args[1] frames, the player held), but at the end it raises event flag ... |
| `func_006FE890` | Entry 1 of the action table D_0074FF30 (the monster that walks between rooms): runs its current step from jtbl_0074FF60, once a frame |
| `func_006FF600` | Works out how a monster turns to face a point: the nearer way round, at frames turn units (0x10000 a full turn) a 60th of a second (times gFrameStep a frame), ... |
| `func_00700190` | Entry 7 of the action table D_0074FF30 (the monster that walks between rooms): runs its current step from jtbl_0074FFB0 (its door steps), once a frame |
| `func_00701A70` | Entry 3 of the action table D_0074FF30: once a frame it marks the monster's enemy group as hurt (gEnemySets flag 0x10) and runs its current step from ... |
| `func_00703720` | An NPC's job while it waits in a conversation (func_00703560, NPC state 7): its turn in the room's talk (Npc_StepConversationTurn) |
| `func_00703730` | Does nothing; func_00703560 calls it for one NPC state |
| `func_007046C0` | Entry 1 of the action table D_00750110 (the second monster that walks between rooms): runs its current step from jtbl_00750140, once a frame |
| `func_00705060` | Entry 2 of the action table D_00750110: runs its current step from jtbl_00750170, once a frame |
| `func_00705530` | A copy of func_006FF600 (how a monster turns to face a point, and how many frames it takes) for the monster of D_00750110 |
| `func_00707740` | A monster leaving by a door (Enemy_LeaveByDoorB): its group moves on along its route (EnemySet_AdvanceRouteCursor), it looks up the door's route point (the ... |
| `func_00707EC0` | Entry 3 of the action table D_00750110: once a frame it marks the monster's enemy group as hurt (gEnemySets flag 0x10), clears its "told the others" byte and ... |
| `func_00708D00` | Says whether an online glide may start for a monster (func_00708C60 asks): 1 when the action the other machine sent (slideAct[0]) is 1 (moving about), 5 or 6 |

### [player_34_f2.c](player_34_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Gives back the number it is given, unchanged |
| `Char_ResetForRoomChange` | Gets a character ready for the room it has just come into, once for each character as the room starts (Players_RoomStart) |
| `Player_LiftEnterUp` | Action 1, step 0xF: the character starts riding a lift up |
| `Player_LiftEnterDown` | Action 1, step 0x10: the same as Player_LiftEnterUp for riding a lift down |
| `Player_DoorSlideOut` | Action 1, step 0x1B: the character goes through a sliding door |
| `Player_DoorExit` | Action 1, step 0x2B: the character goes out through a door |
| `Player_LiftArrive` | Action 1, steps 0x45 and 0x5C: the character comes out of a lift in the new room |
| `Player_LiftWait` | Action 1, step 0x34: the character stands in a moving lift |
| `Char_PlayScriptedMotion` | Action 1, steps 0x48 and 0x49: the character plays an animation it was given (motion unkFF0, set before the step starts; what sets it is not worked out yet) |
| `Player_DoorEnter` | Action 1, step 0x56: the character walks to a spot by a door and plays animation 0x1016 there |
| `Player_DoorEnterQuick` | Action 1, step 0x57: the character walks to a spot by a door (in Char_StepToDoorSpot's way 3) and plays animation 0x1017, then stands |
| `Player_DropIntoWater` | Action 1, step 0x58: the character walks to a spot, drops down into water and lands with a splash |
| `Char_PlayConditionMotion` | Action 1, step 0x62: the character's condition (fine, caution, danger) has just changed, and it plays the animation for that change, then stands |
| `Player_DuckOrCrouchReact` | Steps 0xF and 0x10 of File 2's second action-1 table (D_0071FFB0): the character plays a reaction animation (D_0071E018), and a second one (motion 0x307B) if ... |
| `Enemy_InitFollower` | Action 0 of enemy type 63 (the start of its update table D_00720090): sets it up the first frame it exists |
| `Actor_ApplyScaledRootMove` | Moves enemy type 63 by its animation's move for this frame, every frame from its update (Actor_UpdateByTable) |
| `Enemy_CountActiveKind3F` | Counts the shown enemies of type 63 that are in action 2 |
| `Enemy_SlideToSavedPos10` | Online: a monster glides to the place and heading another player's machine sent for it, over 10 frames (a third of a second), then takes the action, step and ... |
| `Enemy_UpdateClassA` | Action 2 of one File 2 monster family (its action table D_00720110, entry 2): runs the monster's current step of action 2 from the step table D_00720170, once ... |
| `Enemy_UpdateClassB` | Action 3 of the same monster family (D_00720110, entry 3): the same as Enemy_UpdateClassA, with the step table D_00720190 |
| `Enemy_UpdateClassC` | Action 4 of the same monster family (D_00720110, entry 4), its dying: the same as Enemy_UpdateClassA, with the step table D_007201B0 (Enemy_DeathCollapse, ... |
| `Enemy_DeathCollapse` | Action 4, step 2 of the same monster family: the monster dies |
| `Boss_DeathUnderbelly` | Action 4, step 4 of the same monster family: its death in the Underbelly scenario |
| `Enemy_Revive` | Action 5, step 1 of the same monster family (D_007201D0): a monster comes back |
| `Enemy_PickNextAction` | Picks what a monster of this family does next |
| `Boss_ChooseNextAction` | Chooses the next action for the same monster family in its fight along a room's long side (entry 0x10 of D_00720210) |
| `Enemy_OnHit` | Starts a monster's answer to a hit, when one lands on it |
| `Actor_ChangeMotion` | Starts a monster's animation from frame start, with a smooth change (blend, in animation frames) that depends on the animation it leaves and the one it starts: ... |
| `Boss_NearestMarkerLine` | Finds which of three lines across the fight room the monster stands nearest: lines at fixed depths (z, in D_007201F8), counted only within 1000 game units |
| `Boss_PickLineAttack` | Picks a move along one of the three lines, when this machine runs the room and the monster's charge wait (unkD28) is over |
| `Enemy_HideIfRoomDone` | Hides a monster (not variant 2) in a room already cleared: in the Showdown scenarios (1 to 3) when the room's event flag (bank 6, flag number = room number) is ... |
| `Actor_VariantSoundAtFrame` | Plays a monster's sound when its animation passes frame: sound number base plus 16 for each variant (variant byte unk5), plus a random 0 to count - 1 when ... |
| `Session_ReleaseGoneSlots` | Online: frees the claims held by players who are gone |
| `Enemy_WalkToGoal` | A zombie's walk back to a point it keeps (goal, at 0xD84), once a frame (second half of the step pair D_00249D88, after Zombie_ReturnHomeStart) |
| `Enemy_ChaseTarget` | A zombie's slow chase, once a frame (second half of the step pair D_00249DB8, after Zombie_WalkAfterTargetStart) |
| `Enemy_SlideToSavedPos20` | Online: the same glide as Enemy_SlideToSavedPos10 for a zombie (step 0x25 of gZombieMoveSteps), over 20 frames (two thirds of a second) |
| `Enemy_HoldTarget` | A zombie holding the player it grabbed (piece 3 of the grab Zombie_FirstGrabConnect starts; step table D_00726A60, entry 3), once a frame |
| `Enemy_SlideToSavedPos20B` | Online: the same glide as Enemy_SlideToSavedPos10 for a crow (step 0xD of the crow's table D_0074EC50), over 20 frames (two thirds of a second), with motion 7 ... |
| `Enemy_ThreePartMotion` | A crow's fall (step 6 of the crow's table D_0074ECB0), once a frame |
| `Enemy_UpdateBrain` | One action of a File 2 monster that walks between rooms (entry 5 of the action table D_0074FF30; its steps are in D_0074FF70, and func_00702220 is a copy of ... |
| `Enemy_FindPlayerInSight` | Checks whether a monster would notice any player if it turned round: it turns itself half a turn for the test, keeps the position of its kept target (D_24B2C4) ... |
| `Enemy_SlideToSavedPos10B` | Online: the same glide as Enemy_SlideToSavedPos10, over 10 frames, for the monster whose steps are D_0074FF70 (entry 0xA of D_0074FF30), with motion 5 blended ... |
| `Enemy_SlideToSavedPos10C` | Online: the same glide as Enemy_SlideToSavedPos10, over 10 frames, for another monster (entry 0xA of D_00750110): it runs (motion 4) when the place is far and ... |
| `Enemy_SlideToSavedPos20C` | Online: the same glide as Enemy_SlideToSavedPos10, over 20 frames (two thirds of a second), for another monster (entry 8 of D_007507F0); its own motion ... |

### [player_36_f2.c](player_36_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Boss_UpdateTable1` | Action 5 of one File 2 monster (entry 5 of its action table D_0071C3E0; which monster is not worked out yet): once a frame it runs the action's current step ... |
| `hold_actor_hidden_until_scene_ready` | Step 0 of the same monster's action 5: it waits hidden until the room's scene lets it come in |
| `update_pose_following_effect` | Runs once a frame for effect 0x24 or 0x25, which Effect_LinkRandomPairToActor ties to two characters so it follows their pose (Task_MoveItemAlongKeyCurves ... |
| `Scissortail_AttackTarget` | The scissortail's attack (step 0 of its attack action, in both games' step tables), once a frame while it has a target |
| `Boss_UpdateTable2` | The File 2 scissortail's action 3 (entry 3 of its action table D_0071F660): once a frame it runs the action's current step from jtbl_0071F6D0 |
| `play_category_motion_then_follow_up` | Step 0 of the File 2 scissortail's action 3: it plays one of its animations, motion 0x1C plus the way number (act[3]), then picks its next step ... |
| `Scissortail_RecoilThenFall` | The scissortail recoils (motion 0x21), then goes to action 4, step 0 (its dying action) |
| `Boss_UpdateTable3` | The File 2 scissortail's action 4, its dying (entry 4 of D_0071F660): once a frame it runs the action's current step from jtbl_0071F6F0 |
| `run_reaction_motion_steps` | Step 0 of the File 2 scissortail's action 4: it is struck down (motion 0x25), lies for a while, and either gets up (action 4, step 1, with health left) or dies ... |
| `Char_PickEndAction` | Starts a character's end when it is to die while held or grabbed: Char_CheckDeath and the hold steps (held by a zombie, a dog, at a bone, and others) call it |
| `Char_Get` | Finds a person by kind and number, for code that only has the two numbers (an online message, a grab): kind 0 a player, 1 an NPC, 2 the enemy that enemy group ... |
| `Player_GetVirusPercent` | Gives this machine's player's virus gauge as a percentage, for the item screen's virus readout, the results screen and the online updates |
| `Char_CannotBeDisturbed` | Says whether a monster may not latch onto or pick this character now (the tentacle tip, the type-30 monster ask): 1 when it is hidden, down or dying (status ... |
| `nudge_actor_by_surface_offset` | Keeps a character on a room object that pushes it, once a frame from Players_Update |
| `Enemy_Update` | Action 1 of one File 2 monster family (entry 1 of its action table D_00720110): its moving about |
| `Actors_UpdateInOurRoom` | Once a frame (Game_UpdateFrame, and once as a room finishes loading), for each NPC in the room this machine's player is in: checks the floor switches it stands ... |
| `Npc_UnplaceModel` | Room script op 0x81's last part (script_op_object_release_and_notify): marks an NPC of the given model as not in the room any more, so the room no longer ... |
| `Job_PlacePlayerAtProxy` | Entry 0x11 of the partner jobs' table (offline room-script jobs): on its first frame it looks up the trigger area (zone of kind 1) numbered proxy for the job's ... |
| `Npc_InitActor` | Action 0 of a File 2 monster (which one is not worked out yet; nothing names this function): sets it up on its first frame |
| `Actor_BeginSlide` | Starts a monster's slide: moves it on to the next piece, turns its touch test on, and sets the slide's length to 10 / gFrameStep frames (a sixth of a second) |
| `Actor_CheckSpecialFloor` | While a monster is knocked back or thrown (Enemy_StepKnockedBack, Enemy_StepThrown), once a frame: keeps it from sinking below its floor, then looks for a ... |
| `func_006F6F10` | Chooses what a monster does about its target, as Crow_ChooseActionF2 does for the crow: with its wait set (timer3), it goes on its way (action 1, step 0xA); it ... |
| `Enemy_EnterActionStep` | Starts a monster on a new action and step from its first piece, keeping the old action and step, and sets the step's timer |
| `Job_SpawnFourEffects` | Entry 0x13 of the job table D_0074EE20: starts effect 12 at four fixed places (D_0074FD70), each given the job's first two numbers, then ends the job |
| `Motion_IsInHitWindow` | Says whether a monster's attack animation is at its striking frames: animation frames 0 to 28 of motion 0x82, or 150 to 168 of motion 0xD3 (animation frames; ... |
| `Npc_PickRouteSpot` | A monster leaving by a door (Enemy_LeaveByDoor): it looks up the door's first route point (the answer is not used), then moves its group's entry to the room ... |
| `func_00702220` | A copy of Thanatos's move picker (Thanatos_PickSpottedAction) for the monster that walks between rooms (Enemy_UpdateBrain): it picks one of sixteen moves at ... |
| `Npc_IsInSpecialMotion` | Says whether a monster has just changed to motion 0x6E, 0x6F or 0x70 (its new motion, unk1F2, differs from the last one, unk212) |
| `Npc_ApplyBoneAngles` | Turns parts of a monster's model by turns it keeps: the first set (unkD2C) on the bone numbered unkD3D and on bone 4, the second (unkD3E) on the bone numbered ... |
| `func_007037C0` | Runs the phase an NPC's conversation has reached (scriptPhase), once a frame from Npc_RunTalk: 0 waits for the story to reach the talk (Npc_StartConversation), ... |
| `Npc_UpdateBrainA` | Action 5 of the monster whose action table is D_00750110 (one that walks between rooms; its steps are D_00750150) |
| `Npc_UpdateBrainB` | Action 6 of the same monster (D_00750110, steps D_00750160), once a frame: with no target it runs Enemy_ResetShapesAndDecide (not named yet) |
| `func_00705AA0` | Says whether a monster should let go of its target (kept in D_24B2EC), the same test as Caterpillar_ShouldDropTarget |
| `func_007086A0` | The same copy of Thanatos's move picker as func_00702220, for the monster of D_00750110 (Npc_UpdateBrainA, Enemy_StepAction): one of sixteen moves at random ... |
| `Npc_IsInSpecialMotion2` | The same test as Npc_IsInSpecialMotion (just changed to motion 0x6E, 0x6F or 0x70), a second copy for another monster |
| `Npc_TickLoopTimer` | Counts the frames while this machine runs the monster's room (Player_OwnsActorRoom); every 30 frames (1 second) it sets the monster's message number (unkC54) ... |
| `Npc_ApplyBoneAngles2` | The same as Npc_ApplyBoneAngles (turns two parts of the model by the turns it keeps), a second copy for another monster |
| `Actor_PlayThenHide` | Entry 1 of the action table D_007502E0 (a File 2 monster not worked out yet), once a frame |
| `Enemy_FindLinkedKinds` | Finds the two monsters this one works with: the first live enemy of type 15 (kept in unkD38) and the first of type 42 (unkD3C), each when it has none yet |
| `func_0070F8F0` | Says whether a monster in motion 0 or 1 is free to act: 1 when neither of its two partner monsters (types 15 and 42, found by Enemy_FindLinkedKinds) is in ... |
| `Enemy_CheckDeathOrHit` | Sends a monster to its action 4 when it should be: with no health left to step 2 (its death), or when Enemy44_HurtSecondPart says it was hit to step 0 |
| `func_0070FDC0` | Starts the first live enemy of type 62 whose number (unk4) is id: its timer one frame behind this monster's, its turns cleared, and, when this monster's player ... |

### [player_37_f2.c](player_37_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_StartMotion1` | Step 2 of the step table D_0071C400 (one File 2 monster's; which is not worked out yet): plays its animation 1 once (blended over 40 frames, ... |
| `Enemy_WaitThenFinish` | Step 3 of the same table D_0071C400: the monster stands with animation 0 until its wait (timer1, frames, set before the step) runs out, then ... |
| `Enemy_StartMotionC` | Step 8 of the same table D_0071C400: plays animation 0xC once, with two marks on its main animation (2 and 0x80; what they do is not known yet), then goes on ... |
| `Enemy_GetUpFromKnockdown` | A monster gets up after being knocked down: its knock-down count goes back to 0, it plays animation 0x15 once, and then Enemy32_ChooseNextAction picks what it ... |
| `init_actor_frame_counts` | Entry 0x7F of the table D_0071ED30: on a step's first frame (piece 0) it sets the monster's colour byte unkCE5 to 30 and its wait (timer3) to half a second (15 ... |
| `Effect_SpawnUnderOwnerPeriodically` | The poison effect a poisoned player carries (started by Effect_NewPoisonEffect), once a frame |
| `Enemy_FlyChaseA` | The scissortail flies after its target (step 6 of its moving action, D_0071F680), once a frame |
| `Enemy_FlyChaseB` | The same as Enemy_FlyChaseA with flying animation 9, its second turn speed and its second speed table (step 7 of D_0071F680) |
| `Actor_UpdateInvulnerable` | The File 2 scissortail's action 5 (entry 5 of D_0071F660): once a frame it runs the action's current step from jtbl_0071F708 |
| `load_spawn_table_and_place_actors` | Puts the players at the start places a room's table gives: it copies the room's table of start places (the first word is how many, 32 bytes each) and puts each ... |
| `func_006511E0` | Takes an NPC out of the room's NPC list (gNpcList, which ends at D_0023BE00), notes it in the list D_00386BA0 (room for 10; D_0023BDFC counts them) and empties ... |
| `func_00652820` | Room script op 0x82's job (Scr_NpcAction): swaps an NPC for an enemy that stands in its place |
| `Zombie_StartIdle` | Piece 0 of a File 2 zombie's idling (action 1, step 0; gZombieIdlePieces): starts its idle animation |
| `Zombie_StartMotion13` | A zombie's piece that starts its animation 0x13 and moves on to the next piece |
| `Zombie_WaitUntilNear` | A File 2 zombie waits, frozen, for a player to come near (step 0x22 of gZombieMoveSteps), once a frame; nothing can hit it and the players' aim skips it |
| `Zombie_WaitUntilNear2` | The same as Zombie_WaitUntilNear with animation 0x12, ending in action 4, step 1 (step 0x23 of gZombieMoveSteps) |
| `Zombie_StartMotion13B` | A copy of Zombie_StartMotion13: starts the zombie's animation 0x13 and moves on to the next piece |
| `Zombie_ThenMotion29` | Entry 4 of the zombie grab table D_00726A60: when the current animation ends, it starts animation 0x29, sets its count (timer1) to 4 rounds of it, and moves on ... |
| `Enemy_StartMotionBlended` | Starts a monster's animation, blended over 10 x gFrameStep animation frames (20 in normal play), or at once in its first action (action 0); when that animation ... |
| `func_006F2740` | Wild Things' own enemy-group operation (EnemySet_RunScenarioOp calls it for that scenario): runs one of two kinds of route for a group of monsters |
| `Enemy_IdleLookout` | Step 0 of the crow's table D_0074EC50: the crow idles with animation 0 for a random 2 to 6 rounds, then picks another idle step (Enemy_PickNextIdleStep) |
| `Enemy_IdleLookout2` | Step 1 of the crow's table D_0074EC50: the same as Enemy_IdleLookout with animation 1, played once |
| `Enemy_IdleLookout3` | Step 6 of the crow's table D_0074EC50: the same as Enemy_IdleLookout with animation 6, for a random 2 to 6 rounds |
| `Enemy_FloatUp` | Step 0xA of the crow's table D_0074EC50: the crow rises straight up |
| `Enemy_LoopMotion15` | A monster's piece that plays its animation 0x15 over and over |
| `Enemy_AppearAndSpin` | Steps 0 and 1 of the table D_0074ECD0: a monster stays hidden until its group is let out (gEnemySets released), then shows, plays animation 7 from its frame 20 ... |
| `Enemy_PickNextIdleStep` | Picks a monster's next idle step of action 1 when one idle ends (the crow's lookouts and others) |
| `Enemy_NoOpCheck` | Does nothing that matters: it only looks at the monster's piece when it has a target in action 1 |
| `Enemy_InitStepTimer` | Sets a monster's step timer when it starts a step: both waits back to 0, then in action 1, step 0 a random short wait (2 to 6 frames, Enemy_RandomWaitFrames) ... |
| `Enemy_EnterDamageStep` | Puts a monster that was hit into action 3 (hurt) with a step by the hit's kind k (0, 1 or 2): steps 0, 1, 2 on the floor, or 3, 4, 5 while it is off the floor ... |
| `func_007036D0` | One of an NPC's per-frame jobs (func_00703560): sets its command mode (byte 0xFEB) to 2 and shows it (visible, byte 1) |
| `Npc_RunTalk` | An NPC's per-frame job while it talks (func_00703560): while it lives it runs its conversation (func_007037C0) and its turn to speak (Npc_StepConversationTurn) |
| `func_007039B0` | Phase 2 of an NPC's conversation (func_007037C0): it sets status bit 0x4000 (what it does is not known yet) and clears bit 0 of the NPC's flags at 0x546; when ... |
| `Enemy_PlayThenFinish` | Step 2 of the table D_007507F0 (a File 2 monster not worked out yet): it starts its first animation (Enemy44_PickMotion) and plays it until its wait (timer1, ... |
| `Enemy_SetMotion` | Starts animation "motion" for an enemy from frame "start", unless it already plays that one |

### [player_38_f2.c](player_38_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_U16` | Hands back the amount it is given, kept to the range 0 to 65,535 (the most the virus gauge's amount can hold) |
| `Player_UpdateGunElevation` | Sets how far up or down this machine's player points the gun (aimPitch: 0x2000 is 45 degrees up, -0x2000 45 degrees down; 0x10000 is a full turn) |
| `Distance_ToLevel` | Turns a distance (in game units) into a number from 10 up: 10 for up to 100 game units, then one more for each 10 game units (40 at 400) |
| `EnemySet_RunScenarioOp` | File 2's copy of EnemySet_RunScenarioOp (player_4.c holds File 1's): runs the scenario's own code for a room mark in state 3 (an NPC or an enemy set, a group ... |
| `Enemy_UpdateStepA` | One frame of action 1 (its normal moves) for File 2's enemy type 35 (caprado's notes call it ivy, a plant monster; not proven) |
| `Enemy_UpdateStepB` | One frame of action 2 for the same monster (enemy type 35): shows it in full colour on the first frame of a step, runs the step's own function (from its second ... |
| `Enemy_InitDifficultyTimer` | Sets a monster's wait timer (timer1, in frames) when it starts a new move (Enemy_SetAction): 0, except at the start of action 4 (its "dead" action), where the ... |
| `Enemy_TakeCachedTarget` | Makes a monster go after the character it last noticed (the one its sight check kept, at 0xB3C), when that is a player (kind 0) or another monster (kind 1): ... |
| `Actor_RunDash` | A charge of a File 2 monster not identified yet (one that charges, strikes and falls; its sounds pick Wild Things' room 0xC, so it is likely one of that ... |
| `Actor_RunStrike` | A strike of the same monster: step 6 of its attack list |
| `Actor_RunCollapse` | The same monster's death: its health goes to 0, it plays its falling animation (animation 0x17 of its set) and stays down, and its enemy set (the group the ... |
| `Char_ChangeHealth` | Changes a character's health: mode 0 takes delta off (a negative delta heals) and answers 1 when the health reaches 0; mode 1 adds delta |
| `Char_ChangeVirusGauge` | Adds to (mode 0) or takes off (mode 1) our player's virus gauge, the one that kills the character when it fills (up to its character's maximum, gVirusMax) |
| `Player_SetStickButtons` | File 2's copy of Player_SetStickButtons (player.c holds File 1's): turns the analogue stick into the game's walking controls (forward, back, left, right and ... |
| `Char_TouchZones` | Sets off the room's trigger zones (marked areas of the room floor, such as a door or an item spot, that run their own code when a character reaches them) that ... |
| `Char_SettleAfterMove` | Runs once a frame after a character has moved: pushes it out of the walls (noting in lastMove how far it really moved), puts it on the floor, and hides its ... |
| `Char_IsFloorKind1Ahead` | Answers 1 when the floor 30 game units ahead of the character (behind it when its animation moves it backwards), looked at from 50 game units up, is of floor ... |
| `hand_actor_over_to_target` | Sends a File 2 monster after its target |
| `Effect_AllocFromId` | Starts an effect (a short-lived picture such as a spark or a splash) from loaded effect resource number `id`, with its model and size set fresh |

### [player_39_f2.c](player_39_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_AlignAction30ToGoal` | Action 1, step 0xC2 in File 2: the character lines up at a spot a room script saved for it (its place and facing, savedPos and savedYaw) and plays one ... |
| `start_motion_on_all_tracks_set_two` | Starts one animation (number `motion`) of a character's third animation set on all its animation layers, at animation frame `start`, blending into it from the ... |
| `PlayerSet_SumCounters` | Adds up how many times the four players have used the one item a room puzzle counts (gWorldState.countedItemUses) |
| `func_005DA920` | Answers the first number of row i (0 to 11) of a File 2 table of twelve rows (D_007530B2; each row is 16 bytes), or 0 for any other i |
| `Item_SendAck` | Online: tells the other players' machines that this player asked to skip the message on screen (pressed START), in a message of kind 0x10 with the five numbers ... |
| `Char_SetPartVisibility` | Picks which of a character's two swappable model parts is drawn (one of two versions of the same piece of the model; which piece, such as a hand holding or not ... |
| `CodeMenu_UpdateDisplay` | Updates the four digits shown on a number-code screen (the screen where the player dials a code, such as a lock's four-digit number) |
| `Job_End` | Ends a room-script job (one running task of a room script, such as waiting for a player to use something): when its count of uses is 0 the character stops what ... |
| `Job_DispatchA` | Runs one room job (one running task of a room script) for Showdown 1, 2 and 3 (scenarios 21 to 23; the list of room-job functions by scenario, D_006D66F0, ... |
| `Npc_Reset` | State 0 of an NPC (a computer-run survivor): starts it fresh |
| `Npc_SaveRecordPlace` | Saves an NPC's place, facing, room and phase (the part of its script it has reached) in its record (gNpcRecords), which keeps the NPC while it is in another ... |
| `Job_DispatchB` | Runs one room job for Underbelly (scenario 10; D_006D66F0 points here): the job's kind picks its function from Underbelly's list (D_00750AF0), or offline, for ... |
| `Job_DispatchC` | Runs one room job for Training Ground (scenario 20; D_006D66F0 points here): the job's kind picks its function from Training Ground's list (D_00751090), or ... |

### [player_41_f2.c](player_41_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_SlideToSavedPos` | The scissortail's movement step 12 in File 2 (entry 12 of its step list, D_0071F680): online, it slides to the place and facing another player's machine sent, ... |
| `func_0065B580` | Online: answers 1 when a monster of enemy type 18 or 64 (neither identified yet) may slide to the place another player's machine sent for it, else 0 |
| `Actor_ApplyPush` | Moves a character by the pushes waiting for it this frame and clears them |
| `Actor_ProbeForward` | Looks ahead of a character for a wall: draws an invisible line `length` game units long from where it stands, tilted up or down as the character is (its pitch) ... |
| `func_006F7F80` | A room task in End of the Road (entry 2 of that scenario's task list, D_0074ECF0): lowers one of the room's effects (a model drawn as an effect; which one is ... |
| `Job_WaitForActor` | A room-script job step (a job is one running task of a room script) that waits on a character |
| `func_006FCFF0` | A room-script job that raises an event flag once enough time has passed in the scenario |
| `Enemy_IsNearSavedPlaceB` | Online: answers 1 when a monster of enemy type 44 (not identified yet) may slide to the place another player's machine sent for it, else 0 (its entry in ... |
| `Task_FadeKindEffects` | Fades the first effect of each of eleven kinds in or out over half a second, or at once, and frees itself when all are done |

### [player_42_f2.c](player_42_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_UpdateByTable` | The once-a-frame update of File 2's enemy type 63 (not identified yet; its entry in the update list by enemy type, update_slots_f2.c) |
| `Actor_RestartMotion` | Starts a monster's animation again from the right place: in action 4, step 4 (one step of its "dead" action) it is animation 0x16 of its set from its 350th ... |
| `Enemy_TurnAroundAndReturn` | A monster turns round to walk back the way it came (entry 1 of the step list D_0074FF60, for a File 2 monster family not identified yet; its animations start ... |
| `Enemy_TurnToward` | The same monster family turns on the spot to face a point it keeps (unkC60; what sets it is not known yet) |
| `Enemy_TurnAroundAndWait` | A second File 2 monster family's turn round (entry 1 of the step list D_00750140; not identified yet; its animations start through Enemy41_StartMotionB) |
| `Enemy_TurnTowardB` | The same turn to face a point as Enemy_TurnToward, for the second monster family (entry 2 of the step list D_00750140): its animations start through ... |

### [player_46_f2.c](player_46_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TakePendingHit` | File 2's answer to the hit a character took this frame (hitPending), so you see it flinch, fall or die |
| `MotionEvents_007102B0` | The animation events of File 2's enemy type 44, a large monster not identified yet (it has two helper parts that move on their own, and its blows shake the ... |
| `Actor_ShakeCameraAtFrame` | Shakes the camera when the monster's animation passes animation frame `frame`, by one of two strengths (idx 0 or 1; the two strengths are the pair of numbers ... |
| `Enemy_TriggerHelperAtFrame` | When the monster's animation passes animation frame `frame`, starts a move of one of its two helper parts (parts of the monster that act on their own, each ... |
| `func_00710D60` | When the monster's animation passes animation frame `frame`, starts an effect (a short-lived picture, such as dust or a spark; `effect` picks which from the ... |

### [player_47_f2.c](player_47_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `actor_action_one_states21_22_motion` | Action 1's steps 0x21 and 0x22 in File 2 (entries of the step table jtbl_006DED10): the character plays a short list of animations one after another, then ... |
| `func_00703840` | Moves an NPC's conversation on to its next phase (phase) and sets the counters of its scripted action (scriptStep) back to the start, so that the next phase's ... |
| `Npc_StartConversation` | Phase 0 of an NPC's conversation: the NPC waits for the story to reach the talk |
| `func_007038F0` | Phase 1 of an NPC's conversation: sets the NPC up for it and goes on |

### [player_action_30_descriptors.c](player_action_30_descriptors.c)

| Function | What it does |
|---|---|
| `Player_InteractionMotionA` | Action 1, step 0xBF (File 1's step table D_006DED10): the character plays one animation of a room interaction (the animation kept in D_006D5958; others see ... |
| `Player_InteractionMotionB` | Action 1, step 0xC1 (D_006DED10): the same as step 0xBF (Player_InteractionMotionA) with another animation (kept in D_006D5968): the ending of step 0xBE's ... |
| `hold_action30_descriptor7092c8` | Action 1, step 0xC5 (D_006DED10): a caught character struggles (the first catch: 20 presses to break free) |
| `f2_func_0055D6D0` | File 2's action 1, step 0xC7: a character falls into a catch, like play_ba0_ba4_flagged_action30 (one animation, kept in D_007179A0, with nothing able to hit ... |
| `func_0055DD90` | File 2's action 1, step 0x84: the character plays one animation at a room spot (kept in D_007179C0; others see motion kind 0x30, an interaction at a room spot) ... |
| `play_ba0_ba4_flagged_action30` | A character falls into a catch (a trap or hold it must break out of by pressing buttons fast; which ones in the game is not known yet): it plays one animation ... |
| `hold_action30_descriptor7092d8` | Action 1, step 0xC8 (D_006DED10): the harder catch (60 presses to break free) |
| `play_ba0_ba4_flagged_action30_c5` | Action 1, step 0xC9 (D_006DED10): as play_ba0_ba4_flagged_action30 (falling into the catch) with another animation (kept in D_006D59B0); at its end the ... |
| `Player_GetHealthLevel` | Answers player i's health in four bands: 0 at 75% or more, 1 at 50% or more, 2 at 25% or more, 3 below |
| `Player_GetVirusLevel` | Answers player i's virus gauge in four bands: 0 below 50%, 1 from 50%, 2 from 80%, 3 from 90%. The partners' danger checks and fight plans and the status ... |
| `Char_IsStandingStep` | Answers whether a character is in one of the steps of action 1 the code treats as moving about freely: standing, walking, running and turning (steps 0 to 0xE), ... |
| `Virus_SendThresholdMessages` | For a character this machine plays: when the virus gauge rises from the amount `from` to the amount `to` past 50%, 70% or 90%, it records play-log event 0x21, ... |
| `Player_GetVirusPercent` | Answers this machine's player's virus gauge as a percentage (0 to 100) |
| `Virus_ToPercent` | Answers a virus amount n as a percentage of the full gauge of this machine's player's character (each character's gauge holds a different amount, gVirusMax) |
| `Player_GetVirusBandLocal` | Answers this machine's player's virus gauge in four bands: 0 below 50%, 1 from 50%, 2 from 80%, 3 from 90%. The update sent to the other machines carries it ... |
| `Player_TurnLoopA` | Action 1, steps 0x4D to 0x4F (D_006DED10), part of the set for floor kind 3 (deep water, as a good guess; see player_action_one_steps.c): the character holds ... |
| `Player_TurnLoopB` | Action 1, steps 0x50 to 0x52 (D_006DED10), the same deep-water set: as Player_TurnLoopA with another standing animation, 0x1015 (others see motion kind 0x24): ... |
| `clear_answer_and_send_item_message` | Sends the server a message about an item or a room object (item) and clears the last answer (serverAnswer) |
| `Item_SetRequestReply` | Stores the server's answer r (1 yes, 2 no) to request number req, for the player numbered `to` (1 is the first player) |
| `Claim_WhoHolds` | Answers who holds a claim (a lock that lets one player at a time use something in a room script, held for a time): 0 the owner asked about, 1 nobody (its time ... |
| `Char_AlignAction30ToGoal` | Action 1, step 0xC2 in File 1 (D_006DED10; reaction 0x14 starts it, Player_StartAction1StepC2AndTell): the character lines up at a spot a room script saved for ... |

### [player_action_one_steps.c](player_action_one_steps.c)

| Function | What it does |
|---|---|
| `State5f_Add` |  |
| `State5f_VecAdd` |  |
| `Player_LiftEnterA` | Action 1's step 0xF (File 1's step table D_006DED10): the character rides a lift going up |
| `Player_LiftEnterB` | Action 1's step 0x10 (File 1's step table D_006DED10): the same as step 0xF (Player_LiftEnterA) for a lift going down: the riding animation is 0x205E and the ... |
| `Player_UseDoor` | Action 1's step 0x18 (both games' step tables): the character opens a door |
| `Char_StepOpenDoorFromSpot` | Action one, step 0x5F: plays the door-opening motion at the stand spot, offsets the character's position by the first root travel and applies the inverse ... |
| `actor_action_one_step1b_root_distance` | Action 1's step 0x1B (File 1's step table D_006DED10): the character plays animation 0x204B, which carries it sideways, until it has moved 120 game units ... |
| `actor_action_one_step1c_motion204c` | Action 1's step 0x1C (File 1's step table D_006DED10): the character plays animation 0x204C once and then stands |
| `Player_DoorPush` | Action 1's step 0x1D (File 1's step table D_006DED10): the character walks to a door's spot and starts pushing the door: it plays the first animation of the ... |
| `actor_action_one_step1e_motion_three` | Action 1's step 0x1E (both games' step tables): the end of the door push started by step 0x1D: the character plays the push's last animation (0x203C; the other ... |
| `actor_action_one_step39_anchor` | Action 1's step 0x39 (both games' step tables): the character is put straight onto its door spot (standPos) and facing, and holds the middle animation of the ... |
| `actor_action_one_step20_motion204d` | Action 1's step 0x20 (File 1's step table D_006DED10): the character plays animation 0x204D once (others see motion kind 0x11, not named yet) and then stands |
| `actor_action_one_states21_22_motion` | File 1's action 1, steps 0x21 and 0x22: the character plays a short list of animations one after another, then stands (File 2's own copy is in player_47_f2.c) |
| `actor_action_one_step25_completion` | Action 1's step 0x25 (both games' step tables): the character plays animation 0x2057 (others see motion kind 0x15, not named yet) until the animation reaches ... |
| `Player_LiftRecover` | Action 1's step 0x2D (both games' step tables): the character is put back on its saved spot (standPos, kept at 0xABC) and plays animation 0x2054, the same ... |
| `actor_action_one_states45_5c_consume` | Action 1's steps 0x45 and 0x5C (File 1's step table D_006DED10): the character rides a lift a set distance: it plays the lift-riding animation (0x205D, going ... |
| `actor_action_one_step46_motion2018` | Action 1's step 0x46 (File 1's step table D_006DED10): the character plays animation 0x2018 once (others see motion kind 0x1D, not named yet) and then stands |
| `Char_StepHoldMotionUntilTold` | Action 1 sub-action 0x2E, a scripted pick-up: (0) plays the pick-up motion for its height (act[3]; 5 and over only wait), (1) until the frame it takes the item ... |
| `actor_action_one_step31_motion2017` | Action 1's step 0x31 (both games' step tables): the character plays the start of animation 0x2017 (others see motion kind 0x19, not named yet) and stands again ... |
| `actor_action_one_step34_motion205f_hold` | Action 1's step 0x34 (File 1's step table D_006DED10): the end of a lift ride (steps 0xF, 0x10, 0x45 and 0x5C go here): the character plays animation 0x205F ... |
| `Player_LiftBoardOnline` | Action 1's step 0x36 (File 1's step table D_006DED10): the character climbs up onto a room object (a box or the like that the player can push, kept on the ... |
| `Player_LiftLeaveOnline` | Action 1's step 0x37 (File 1's step table D_006DED10): the character climbs down from the room object it stands on (pushObject) |
| `actor_action_one_states48_49_direct` | Action 1's steps 0x48 and 0x49 (File 1's step table D_006DED10): the character plays, on all its animation layers, the animation whose number is kept at 0x522 ... |
| `actor_action_one_step4a_motion1010_hold` | Action 1's step 0x4A (both games' step tables): the character stands in deep water (floor kind 3, as a good guess; see the file's top): it blends into ... |
| `Player_TurnInPlace` | Action 1's steps 0x4B and 0x4C (both games' step tables), in the deep-water set: the character turns on the spot to the left (step 0x4B, animation 0x1013) or ... |
| `actor_action_one_states53_54_55` | Action 1's steps 0x53, 0x54 and 0x55 (both games' step tables), in the deep-water set: the character holds animation 0x1012 (others see motion kind 0x23, not ... |
| `actor_action_one_step56_door` | Action 1's step 0x56 (File 1's step table D_006DED10), in the deep-water set: the character walks to its door spot (the spot a door or zone gives it) and plays ... |
| `actor_action_one_step57_door3` | Action 1's step 0x57 (File 1's step table D_006DED10), in the deep-water set: the character walks to its door spot the third way Char_StepToDoorSpot knows (its ... |
| `actor_action_one_step58_vertical` | Action 1's step 0x58 (File 1's step table D_006DED10), in the deep-water set: the character walks to its door spot and drops down into the water: it plays the ... |
| `actor_action_one_step59_motion101a` | Action 1's step 0x59 (both games' step tables), in the deep-water set: the character stops and plays animation 0x101A once, then goes back to standing in the ... |
| `actor_action_one_step5a_halfturn` | Action 1's step 0x5A (both games' step tables), in the deep-water set: the character turns round in the water: it plays animation 0x101B, turns half round at ... |
| `Player_ConditionChangeMotion` | Action 1's step 0x62 (File 1's step table D_006DED10): when a character's health condition changes (fine, caution, danger), it plays the animation that takes ... |
| `Net_SendFlagWord` | Online: tells the other players' machines that one bit of the room state changed |
| `classify_timed_claim_slot_against_local` | Answers who holds claim i (a lock one player takes on a room-script interaction, gClaimHolders; not a room mark): 0 our player holds it (online only when our ... |

### [player_become_zombie.c](player_become_zombie.c)

| Function | What it does |
|---|---|
| `Player_BecomeZombie` | A player's virus gauge is full: the character dies and is out of play (its gauge set to the maximum) |

### [player_following_effects.c](player_following_effects.c)

| Function | What it does |
|---|---|
| `Effect_NewFollowing` | Makes a following effect: a short-lived picture drawn by the game's effect code that moves with something (target, or nothing for the room ones), with its own ... |
| `Effect_SpawnRoom14Followers` | In the scenario Outbreak, room 0x14 (20), when at least 8 effect slots are free (the count of free slots, D_0023BDC0): makes the seven following effects 1 to 7 ... |

### [player_head_look_f2.c](player_head_look_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_UpdateHeadLook` | Decides where a character's head looks this frame and turns it there (File 2's copy of player.c's) |

### [player_held_until_mashed.c](player_held_until_mashed.c)

| Function | What it does |
|---|---|
| `Player_HeldUntilMashedOrHelped20` | The control check of action 1, step 0xC5 (File 1's table D_006DDB30): a character is caught and struggles (step 0xC5 plays its struggling animation, ... |
| `Player_HeldUntilMashedOrHelped60` | The control check of action 1, step 0xC8 (D_006DDB30): the harder form of step 0xC5's catch |
| `Player_WaitForHelpers` | The control check of action 1, step 0xC3 (D_006DDB30), the helper's side of step 0xC5's catch: a character goes to help a caught one |
| `Player_ReadControlsWhileWaiting` | The control check of action 1, step 0xCD, in both games' tables (D_006DDB30, D_0071ED30) |
| `Char_CannotBeDisturbed` | Answers whether an enemy must leave this character alone now |
| `Npc_TakePartnerThroughDoor` | Offline only: when a partner (a player character played by the game, not player 0) stands at a door, it goes through into the next room and then stands |
| `Char_PoisonGivesOffEffect` | Answers whether a poisoned character's poison works this frame: only then does the poison take 5 health (Char_UpdateBleedPoison in player.c) and drip its ... |
| `Effect_StepFollowing` | Runs one following effect (an effect that stays with a character or thing) once a frame, by its number (unk4, set by Effect_NewFollowing) |
| `Target_UpdateSavedOffset` | The leechman's saved-pose check (enemy type 27, File 1's gEnemyPoseChecks): whether it can slide to the pose another machine sent ... |
| `Target_UpdateSavedOffsetB` | The dog's saved-pose check in File 1 (enemy type 2, gEnemyPoseChecks): as Target_UpdateSavedOffset, with saved steps 0, 1 and 3 to 14 of action 1 |
| `Target_UpdateSavedOffsetC` | The saved-pose check of enemy type 30 in File 1 (gEnemyPoseChecks): as Target_UpdateSavedOffset, with saved steps 1 to 7 of action 1 |
| `Eff_StepParentDelayedUvGrid` | Following effect number 0 (Effect_StepFollowing): a see-through picture that appears where the thing it follows is, then plays the 8 pictures of a 2-by-4 sheet ... |

### [player_helper_actor.c](player_helper_actor.c)

| Function | What it does |
|---|---|
| `Npc_NewWithOptionalAttachment` | Makes an extra person of NPC model `model` for a message: takes a free NPC, gives it the model's health, size and motion sets, and puts it at the origin, ... |

### [player_interaction_checks_f2.c](player_interaction_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_MayInteractWith` | Whether monster t notices character p and may go for it |
| `Char_ItemActionBlocked` | Answers 1 when the character cannot start item action `what` now, else 0 |
| `Scissortail_ReactToTarget` | File 2's scissortail picks what to do about its target |
| `set_status_bit_or_start_poison` | Gives the character a status: mode 1 bleeding (status bit 1), mode 2 poisoned, mode 4 status bit 4 (what bit 4 is in File 2 is not known yet) |

### [player_model_slots.c](player_model_slots.c)

| Function | What it does |
|---|---|
| `Player_ResetProgress` | Resets one player character for a new game: its chance of a critical hit from its character's table (D_00712280), its virus gauge and two of its three virus ... |
| `initialize_or_restore_actor_slot_models` | Sets up a player character as character `kind` when its model is loaded (model_loading.c): what the player sees is the character standing in the room with its ... |
| `Player_SetHealthClass` | Works out a person's condition, the word the status screen shows: status bit 8 (dying) gives 3, the dying condition (it has no name in the code yet); status ... |

### [player_near_misses_f2.c](player_near_misses_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Session_SendPlayerNotice` | Online: sends the other players' machines a short notice (message kind 6, five numbers): the notice's own number `id`, then 8, this machine's player number, 0 ... |
| `func_006FFC20` | Whether a monster should let go of its target (the one its step keeps in the shared slot D_24B2C4 while it runs): answers 1 for a player or a computer ... |
| `func_006FFCC0` | The other side of func_006FFC20: whether a monster may keep its target (the one kept in the shared slot D_24B2C4) |
| `func_00705B40` | The same test as func_006FFCC0 on the target kept in the other shared slot, D_24B2EC: 1 while a player or computer character target is still fit to chase (not ... |
| `Enemy_StepAction` | A monster's moving action (entry 7 of the action list D_00750110; the monster is Thanatos, by the name of the attack it starts, Thanatos_PickAttackSecondCopy), ... |
| `Enemy_StepLunge` | The crow's lunge (entry 3 of its step list D_0074ECB0), once a frame |

### [player_npc_hold_phases_f1.c](player_npc_hold_phases_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_random_motion_c_variant` | A computer-run person finds whoever it is looking for and makes one of four moves towards them, picked at random |
| `Npc_WaitForCharacterWithin300` | A computer-run person waits until someone it is looking for comes within 300 units, moves at them, then waits again |

### [player_npc_pool.c](player_npc_pool.c)

| Function | What it does |
|---|---|
| `Npc_Alloc` | Takes a free character from the NPC pool (survivors and other people the game moves) and wipes it, keeping only its kind (its slot number, which also picks its ... |
| `Npc_NewFromModel` | Makes a new NPC of model (a row of gNpcModelTable): at the origin, facing ahead, with the model's size, health, weight and animation sets, shown in the room ... |
| `put_item_in_hand` | Puts the item of room item slot number `slot` in the character's hand: only an item whose slot has flag 1 (ItemSlot_TestFlags; what flag 1 marks is not known ... |
| `func_005E91A0` | Clears 24 numbers of a character (four groups of two sets of three, at unkE58; what they hold is not known yet), so nothing left from before carries over |
| `Npc_IsRecordModelLoaded` | Answers whether NPC record i's model is one of the four NPC models the room loads (the table D_0048A010 of four models per room) |
| `Npc_PlaceFromScenario` | Places the room's NPCs from their 64 records (gNpcRecords): each placed record (flag 1) whose model the room loads becomes an NPC with the record's place, ... |
| `Actors_UpdateInOurRoom` | Once a frame, for each NPC in our player's room: the floor switches it stands on (Zone_CheckFloorSwitches), its held item (only when status bit 0x80000000 is ... |
| `Npcs_RunFrame` | Runs every NPC in our player's room for a frame; the others are hidden |
| `Npc_FindRecord` | Finds the first NPC record of `model` that is not placed yet and changes it: its health (when hp is 0 or more) and its flags |
| `func_00652360` | An empty function: it does nothing in either game |
| `Npc_PlaceModel` | Marks the first NPC record of `model` as placed, keeps the point x, y, z in its record, starts its state again, and gives it a room mark (Room_RegisterActor, ... |
| `Npc_PlaceModelVariant` | Places the NPC whose record has this model and variant, with nothing asked of it; one that only comes at times is left out by chance |
| `Npc_SetUnplacedPosition` | Sets where the first unplaced NPC record of `model` will appear: its room (the record's byte called scenario, D_003614F1), its place (D_003614F8) and its ... |
| `Npc_UnplaceModel` | Takes the first NPC record of model off the placed list (clears flag 1) |
| `Npc_FindByModel` | Answers the active NPC of model id, or NULL. The talk conditions and the room items use it |
| `Npc_DispatchCommandStep` | The default update of an NPC (its command states, state): 0 resets its steps and shows it, 1 starts it talking (Npc_StepConversationTurn), 2 keeps talking ... |

### [player_param_tables_f1.c](player_param_tables_f1.c)

**File 1 only.**

### [player_param_tables_f2.c](player_param_tables_f2.c)

**File 2 only.**

### [player_pools.c](player_pools.c)

| Function | What it does |
|---|---|
| `Char_ClearPlayerTable` | Empties the table of the eight player characters (gPlayers) when a game starts |
| `NpcPool_Clear` | Empties the pool of ten NPC records (gNpcPool) and puts every record on the free list, so the room can hand them out again |
| `Npc_ClearPersistentTable` | Empties the 64 NPC records that last for the whole game (gNpcRecords) when a game starts |
| `func_00651E10` | Clears one of ten numbers the game keeps for its whole length (the list D_003614C0; what they hold is not known yet), or all ten when i is 0xFF. Runs when a ... |
| `Room_ClearActorRegistry` | Empties the room marks (D_0070F8B0, 0x848 bytes: the mark of each person or monster in the room, read in player_4.c) when a new game is set up (func_005BA2B0, ... |

### [player_room_start.c](player_room_start.c)

| Function | What it does |
|---|---|
| `Player_RoomStartOwn` | Sets up this machine's own player (offline: player 0) as a new room starts: it is in the room and shown, and what it does next is picked from how it arrived |
| `Player_RoomStartOther` | Sets up any other player as a new room starts in File 1: another machine's player online, or a partner offline |
| `Player_RoomStart` | Resets one player for a new room in File 1: clears its animation layers, its fade, its tilt and some status bits, then sets it up as this machine's own player ... |
| `Players_RoomStart` | Sets up all the players as a new room starts, then what goes with them: offline, the offline stand-in session's room work runs before and after it ... |
| `Players_Update` | File 2's update of every player, once a frame: what each one does, its movement, and the room object it stands on |
| `Players_PlaceAtStartPoints` | Takes the room's start points (the list `f` points to holds a count, then the points) and puts each player that is in the game, not placed yet (its world-state ... |

### [player_sight_and_velocity_moves_f2.c](player_sight_and_velocity_moves_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_IsLineBlocked` | Answers whether a wall stands between two actors: 1 when the straight line from 20 game units above actor a's feet to actor b's position is blocked by the ... |
| `func_00708A50` | The same sight test as Actor_IsLineBlocked, a second copy in the program: 1 when the line from 20 game units above actor a to actor b is blocked by the room's ... |
| `Enemy_StepKnockedBack` | Piece 5 of the crow's take-off step (step 0xE, func_006F4D40), once a frame: moves the crow by its speed this frame (its velocity, kept at unkD18, in game ... |
| `Enemy_StepThrown` | Piece 4 of the crow's take-off step (step 0xE, func_006F4D40), once a frame: plays the animation on, moves the crow by its velocity and changes the velocity by ... |
| `Enemy_ChooseApproachStep` | Picks how a monster heads for one fixed place of its room (kept in D_00750850; which room is not known yet): when the room has no way points (the route points ... |

### [player_start_action_steps.c](player_start_action_steps.c)

| Function | What it does |
|---|---|
| `Actor_UpdateActiveBank` | While a message plays (gGame.msgPlaying, a story scene), moves on each of the 16 characters of a separate store of characters (the bank D_00360104 points to; ... |
| `Player_StartAction1StepCFAndTell` | Reaction slot 0x1A (an entry of File 1's reaction table D_006DDA80, which Char_StartReaction runs when a zone or script asks a character to react): starts ... |
| `Player_StartAction1StepCEAndTell` | Reaction slot 0x1B: starts action 1, step 0xCE (into the sideways stance, turning the other way from step 0xCF) and tells the other machines (update kind 3, ... |
| `Player_StartStepCDOnLeftReleased` | The control check of step 0xD0 (moving sideways one way from the sideways stance): letting go of right (control 8) goes back to the stance, step 0xCD. Answers ... |
| `Player_StartStepCDOnRightReleased` | The control check of step 0xD1 (moving sideways the other way): letting go of left (control 4) goes back to the stance, step 0xCD. Answers 1 when it did, else 0 |
| `initialize_numeric_action27_contact` | Step 0xCD: the character holds the sideways stance (others see motion kind 0x27; the first animation of the stance's list D_006D57D0), playing it on a loop |
| `Char_StepSideRoll` | Moves the character sideways from the stance of step 0xCD: step 0xD0 one way, 0xD1 the other (the stance list's 4th and 5th animations, D_006D57D0) |
| `play_d2_d3_recovery_motion` | Steps 0xD2 and 0xD3, after a sideways move stopped (Char_StepSideRoll): plays the stance list's 6th or 7th animation (D_006D57D0), then turns a quarter turn ... |
| `Char_FindSideWallForRoll` | Finds how the wall ahead of a character's side is marked, for a character that moves sideways along it: looks straight ahead for 100 units from 10 units to the ... |
| `Char_KeepOffWallAhead` | Moves a character back from a wall right in front of it |
| `Effect_SpawnRoom17Scrollers` | In the scenario "Outbreak", room 0x17, makes eight scrolling effects (scroll_room_work_effect), one per place of D_006D5890, when at least eight effects are ... |
| `scroll_room_work_effect` | One of room 0x17's sliding effects (Effect_SpawnRoom17Scrollers): it starts at its place of D_006D5890 and moves along the room's depth (z, front to back) by a ... |
| `Player_StartAction1StepB9Mash60` | Reaction slot 0x2A: starts the mash hold (action 1, step 0xB9, then 0xBA to 0xBD; player_7.c): the character is held and the player must press buttons to break ... |
| `Player_StartAction1StepBEAndTell` | Reaction slot 0x13: starts action 1, step 0xBE, the timed button press (the character steps into a spot and plays a long move; pressing the action button at ... |
| `Player_StartAction1StepC2AndTell` | Reaction slot 0x14: starts action 1, step 0xC2 (the line-up at a spot a room script saved, then one animation there: Char_AlignAction30ToGoal) and tells the ... |
| `Player_StartAction1StepC3AndTell` | Reaction slot 0x15: starts action 1, step 0xC3 (going to help a caught player; its control check is Player_WaitForHelpers) and tells the other machines (update ... |
| `func_00558920` | The empty control check of action 1, step 0xB9 (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00558A40` | The empty control check of action 1, step 0xBC (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00558A50` | The empty control check of action 1, step 0xBD (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `choose_step_3_or_4_by_chance_or_frames` | The control check of step 0xBE, the timed button press: in step 0xBE the character steps into a spot and plays one long move there ... |
| `func_00558BE0` | The empty control check of action 1, step 0xBF (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00558BF0` | The empty control check of action 1, step 0xC0 (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00558C00` | The empty control check of action 1, step 0xC1 (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00558C10` | The empty control check of action 1, step 0xC2 (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00558D00` | The empty control check of action 1, step 0xC4 (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00558E50` | The empty control check of action 1, step 0xC6 (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00558E60` | The empty control check of action 1, step 0xC7 (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00559000` | The empty control check of action 1, step 0xC9 (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `func_00559010` | The empty control check of action 1, step 0xCA (File 1's list of control checks, D_006DDB30, one per step; it runs every frame beside the step): it always ... |
| `play_hidden_flag_action30` | Step 0xC0, the too-soon ending of the timed button press (choose_step_3_or_4_by_chance_or_frames sends a press that came too early here): plays one animation ... |
| `delay_action3d_motion` | Step 0xC4, being freed from a catch with help (Player_WaitForHelpers moves the helper on when a caught player is in this step): waits a set number of frames ... |
| `play_ba0_flagged_action30` | Step 0xC6, breaking free from a catch (the mash checks of player_held_until_mashed.c send a character here when its presses wear the catch down): plays one ... |
| `Enemy_StartMotionOnAllTracks` | Starts animation number `motion` of the actor's own animation set (its third set) on every animation layer, at animation frame `start`, blending into it from ... |
| `Model_SetBoneAngles` | Sets one bone of the model (by number) to three angles (0x10000 a full turn): how a head, a neck or a body part is turned by code instead of by the animation ... |
| `tick_track_frame` | Moves one animation layer on by `speed` animation frames (twice as far at 30 frames a second, so animations keep their speed) and poses the model at the frame ... |
| `Char_StartMotionOnTrack` | Starts animation number `motion` of the character's own animation set (its third set) on animation layer `layer`, at animation frame `start`; `d` is passed on ... |
| `Char_LookUpMotionVariant` | Looks up animation number `id` in the character's own animation set (its third set): File 1 with lookup_first_nonzero_motion_entry (by its name, the first ... |
| `Items_UpdateAll` | Moves on every item lying in the room (the chain of item things, starting at gLastItemObj), once a frame, and works out the room's floor-grid collision again ... |
| `actor_action_one_ce2_f80_transition` | The control check of action 1 steps 0x13, 0x14, 0x47 and 0x62 (D_006DDB30; 0x62 is the change of look with condition, Player_ConditionChangeMotion; the others ... |
| `Char_DropHeldAndSetFlag400` | Sets status bit 0x400 (File 2: 0x10) and drops what the character holds |
| `set_status_bit_or_start_poison` | Gives the character bleeding (mode 1, status bit 1) or poison (mode 2, status bit 2) |
| `Char_SetFormAndCostume` | Sets which person a character is (`model`) and its form (`variant`: which version of the person's model it shows; form 1 shows model part 1, as ... |
| `get_actor_d90_unsigned_halfword` | Answers how many frames are left of the character's online slide (pushTime: another machine sent where its character is, and the copy here slides there over ... |
| `Char_GetHitterIndex` | Who hit the character: the owner's number (hitterOwnerIndex) when the hitter had an owner (a shot's shooter), else the hitter's own number |
| `clear_actor_ba0_bit_80000` | Clears status bit 0x80000 (STATUS_PAIRED: one of a pair, such as a character carried or helped by another); Char_TakePendingHit calls it, so a hit ends a pair |
| `Npc_FindInUseByModel` | Answers the first computer character in the room's list whose model number (npcModel) is `id`, or nothing (NULL, an empty pointer) |
| `clear_nonnull_class_zero_actor_d28_word` | For a player character, sets its frame counter at 0xD28 (unkD28; -1 is stopped) back to 0; Char_TakePendingHit calls it when a hit lands |
| `Char_ClassifyByteBCD` | While the character is firing or aiming (motion kind 0x80, as Char_StepFire and Char_StepAimAtTarget set it), answers its mode (the byte at 0xBCD; what each ... |
| `Virus_PointsForLevel` | The virus points at which the character's gauge reaches band 0 to 3 (0, 50, 80 and 90 percent of its gauge) |
| `Char_ClearTransientCommand` | Clears status bit 0x200000 (what it marks is not known yet) |
| `actor_dispatch_noop` | Does nothing: the empty entry of File 1's two action tables (the list of each action's step, D_006DEC90, for actions 0, 4 and 6 to 12; and the list of what ... |
| `actor_action_one_step0c_secondary_noop` | Does nothing: action 1, steps 0xC to 0xE in File 1's step table, three steps File 1 does not use (File 2's step 0xC stands) |
| `actor_action_one_step19_secondary_noop` | Does nothing: action 1, step 0x19 in File 1's step table, a step File 1 does not use |
| `actor_action_one_step1f_secondary_noop` | Does nothing: action 1, step 0x1F in File 1's step table, a step File 1 does not use |
| `Char_StepDoorMotion` | Gets the character to a spot by a door or room part, then plays that door's animation (the door table D_006E78F0, by doorAction: the door's own animation and ... |
| `Char_HideAtAction1Step30` | Step 0x30: the character stays where it is, not drawn and not able to be hit (others see motion kind 0x18, not named yet): it is away from the room for a while |
| `actor_action_one_step32_noop` | Does nothing: action 1, step 0x32 in File 1's step table, a step File 1 does not use |
| `actor_action_two_step11` | Action 2, step 0x11 (action 2 is readying and using weapons and items): levels the gun (aim pitch 0), plays one animation (kept in D_0023AC60; others see ... |
| `Char_StepScriptedMotionAtStep23` | Plays the cutscene's scripted animation (Char_StepScriptedMotion) while the character is in step 0x23 |
| `Char_MotionSpeedFactor` | The scripted animation's speed: 1, or a half while the character's byte unkB40 is set |
| `Char_BlendTimeFactor` | The scripted animation's blend time factor (how many times longer the change from one animation to the next takes): 1, or 2 while the character's byte unkB40 ... |
| `clear_room_queue_counts` | Empties the two queues of room-mark messages (D_0070F8B0: the queued messages and the owner changes) that Mark_SendChanges sends |
| `Char_EnterDownOrDead` | A player whose health has run out goes down: the dying and dead status bits (8, 0x10 and 0x20) are cleared and the "down" bit 0x80 goes on, deathWait (frames ... |

### [player_vibration_f1.c](player_vibration_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Player_StartVibration` | Shakes the controller (pad 0) when the character is this machine's own player, by what happened (a): 3     a hit: shake 1 for damage under 201, 2 under 700, ... |
| `classify_actor_action_A2` | Online: says how much of another machine's whole-state message to take for a character in a pair |

### [player_vibration_f2.c](player_vibration_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Player_StartVibration` | Shakes the controller (pad 0) when the character is this machine's own player, by what happened (selector): 3     a hit: shake 1 for damage under 201, 2 under ... |

### [players_after_update_f2.c](players_after_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Players_AfterUpdate` | After the players' update: what they hold, their zones, head look and face, and the numbers of the score of our own |

### [push_walk_steps.c](push_walk_steps.c)

| Function | What it does |
|---|---|
| `Char_ChoosePushStep` | Picks the walking step that fits how fast another machine's character is being moved to its place (pushStep, game units a frame) and turned (pushTurn, a frame; ... |

### [reaction_steps.c](reaction_steps.c)

| Function | What it does |
|---|---|
| `Reaction18_EnterStep12` | Reaction 0x18: puts the character into action 1, step 0x12 (the character walks to its spot and plays three animations), remembers where it starts and tells ... |
| `Reaction21_EnterAction3Step13` | Reaction 0x21: puts the character into action 3, step 0x13 (a hurt step; what it shows is not worked out), remembers where it starts and tells the other ... |
| `Reaction02_EnterStep1D` | Reaction 2: puts the character into action 1, step 0x1D (pushing a door: walks to the door spot and plays a push animation), remembers where it starts and ... |
| `Reaction03_EnterStep1A` | Reaction 3: puts the character into action 1, step 0x1A (walks to a spot beside something, bends to it and waits for the "pick this up?" answer), remembers ... |
| `Reaction04_EnterStep6B` | Reaction 4: puts the character into action 1, step 0x6B (walks to a door's spot and works the door), remembers where it starts and tells the other players' ... |
| `Reaction0F_EnterStep70` | Reaction 0xF: puts the character into action 1, step 0x70 (stands at the door's spot and heading and holds an animation there), remembers where it starts and ... |
| `Reaction11_EnterStep6C` | Reaction 0x11: puts the character into action 1, step 0x6C (plays an animation with the door's model moving along, then turns half round), remembers where it ... |
| `Reaction14_EnterStepC2` | Reaction 0x14: puts the character into action 1, step 0xC2 (lines up with a spot set for it beforehand, its standPos), remembers where it starts and tells the ... |
| `Reaction15_EnterStepC3` | Reaction 0x15: puts the character into action 1, step 0xC3 (lines up with a spot set for it beforehand, waits, then plays a two-part exit animation), remembers ... |
| `Reaction1B_EnterStepCE` | Reaction 0x1B: puts the character into action 1, step 0xCE (walks to a spot, plays an animation and turns a quarter turn), remembers where it starts and tells ... |
| `Reaction1D_EnterStep61` | Reaction 0x1D: puts the character into action 1, step 0x61 (walks to a spot, waits there, then walks on a set distance and stands), remembers where it starts ... |
| `Reaction1E_EnterStep39` | Reaction 0x1E: puts the character into action 1, step 0x39 (stands on its spot and holds the middle animation of a door push), remembers where it starts and ... |
| `Reaction1F_EnterStep7F` | Reaction 0x1F: puts the character into action 1, step 0x7F (goes to a spot and sits down against a wall there, with no shadow), remembers where it starts and ... |
| `Reaction20_EnterStep80` | Reaction 0x20: puts the character into action 1, step 0x80 (gets up from sitting against a wall, then stands), remembers where it starts and sends nothing to ... |
| `Reaction2A_EnterStep41` | Reaction 0x2A: puts the character into action 1, step 0x41 (stands idle), remembers where it starts and tells the other players' machines (update kind 3) |
| `Actor_EnterStepB6` | Puts the character into action 1, step 0xB6 (the coin toss: two animations, then standing), remembers where it starts and tells the other players' machines ... |
| `Action1_RunStep12` | The control check (the test run each frame beside a step) for action 1, step 0x12 (18), the walk to a spot and three animations ... |

### [receive_char_update.c](receive_char_update.c)

| Function | What it does |
|---|---|
| `Char_ReceiveUpdate` | Takes over a message another machine sent about its player, number `from` (1 to 4), or a computer character it runs |

### [recovery_prompt_f1.c](recovery_prompt_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FlagCode_TestBit` | Says whether flag number `n` is on in the row of flags `flags` (32 flags to a word; not 0 when it is on) |
| `FlagCode_Test` | As FlagCode_TestBit, with the word read first: the original has both orders, and each caller needs its own |
| `Job_RollRoomPairFlags` | Rolls a new game's random flags, so each play differs: player flags args[1] and args[2] are each set at random (one chance in two), then one of flags 0x40 to ... |
| `Room_StartPairCurveOnce` | The first time room pair (room, other) is used in the current room: raises the pair's event flag (0x60 plus its number in D_006D5240), starts its model's curve ... |
| `Job_AskThenRecoverPlayer` | The script asks this machine's player a question (args[1]); one answer (step 2) cures the poison (Char_Recover with 3: stop the poison) and shows text args[2] ... |
| `Job_RunCodeMenuForTwoFlags` | Runs the code menu while the room offers it (bit 22 of the second event flag word): confirm, edit, then compare the digits with the code picked by player flags ... |

### [reload_steps.c](reload_steps.c)

| Function | What it does |
|---|---|
| `Char_StepCombineItems` | Action 1, step 0x40: loading one item with another after the player combines them on the item screen |
| `Char_StepReload` | Action 1, steps 0x38, 0x3E and 0x3F: loading the gun in hand from what the character carries |

### [scripted_actor_motion.c](scripted_actor_motion.c)

| Function | What it does |
|---|---|
| `Char_StepScriptedMotion` | Plays a cutscene's scripted animation: starts it in the first frame, then moves it on each frame; a second-layer animation the script asked for (pendingTrack) ... |

### [select_hit_response_motion_f2.c](select_hit_response_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `select_hit_response_motion` | Picks the motion a character plays when hit, so that it staggers differently each time: one at random of the up to four for the hit's strength and direction ... |

### [send_char_update.c](send_char_update.c)

| Function | What it does |
|---|---|
| `Char_SendUpdate` | Tells the other machines something about a character this machine runs: this machine's own player, or a computer character marked as run here (status bit ... |

### [shoulder_partner.c](shoulder_partner.c)

| Function | What it does |
|---|---|
| `Char_ShoulderPartner` | Takes a partner on the shoulder: waits for the partner, steps beside it while both turn, plays the animations that put the partner's arm over the character's ... |

### [shoulder_partner_steps_f2.c](shoulder_partner_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_TurnWithPartner` | Turns the two about the place between them, faster for a player with status flag 0x800000, and puts both where they belong |
| `Char_StepLeanOnPartner` | Steps 0xA3 to 0xAC: is held at the shoulder by its partner, with some health back when it lay on the floor, and comes off when the partner lets go |
| `Char_StepSupportPartner` | Walks with a partner on the shoulder: stands again when the partner is gone, let go, dead or in another room; else plays both motions together, by the way it ... |

### [step_to_door_spot.c](step_to_door_spot.c)

| Function | What it does |
|---|---|
| `turn_left` | How much turn the character has still to do to face moveHeading (0x10000 is a full turn; above 0 is one way, below 0 the other) |
| `Char_StepToDoorSpot` | Brings a character to the spot (moveStart) and heading (moveHeading) from which it works a door, a little each call |

### [surface_change_and_knock_down_f2.c](surface_change_and_knock_down_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_SwapWadingWalkF2` | Swaps a character's walking step when it walks from dry floor into deep water, or out of it |
| `Char_KnockDownF2` | Knocks a character down (File 2): it ends up lying on the ground and, with health left, gets up through the hurt action |

### [turn_timer.c](turn_timer.c)

### [vec_blends_with_speed_f2.c](vec_blends_with_speed_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Vec3_BlendSpeedingUp` | Finds the point between two that is reached at a time, faster and faster |

### [walk_through_door_steps_f2.c](walk_through_door_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `stand_on_floor_at` | Finds the floor at `spot` for the character, who stays where it is |
| `hold_model_back` | Draws our own character where its model still is on the way |
| `draw_model_back` | Holds the model back by the way that is left |
| `hold_until_there` | Lets the model come after the character; there, it goes on with its next step |
| `Char_SlideToDoorSpot` | Goes to its place at a door by sliding there while its motion plays |
| `Char_StepWaitAndWalkOut` | Step 0x67: goes to the door, waits until it has opened by itself, and walks out, forwards or backwards as it stands |
| `Char_StepWalkInFromDoor` | Steps 0x2C and 0x68: comes in through a door |
| `Char_StepWalkInUpToObstacle` | Step 0x3A: comes in through a door as far as what stands ahead of it lets it |
| `Char_StepWalkOnThroughDoor` | Steps 0x43 and 0x66: goes on on the other side of a door while its model catches up |

### [walk_to_fixed_script_position_f1.c](walk_to_fixed_script_position_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `set_way` | Gives the NPC a way to go, from its first step, unless it is being moved by a script (status bit 0x80000) |
| `start_way` | Starts a scripted way to go, from its first step |
| `Npc_WalkToFixedSpot` | Walks an NPC (model 0x64) to a fixed place of the room (D_006FB850), way 2, while it is more than 50 units away |

### [walk_to_spot_steps_f2.c](walk_to_spot_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_WalkToSpotThenSlideWithMotion` | Walks to its spot, sets the event flag it was given, and slides to where its motion is to start |
| `Char_WalkToSpotAndWaitThere` | Step 0xC3: walks to its spot, waits there for five seconds unless it is told to go on, then plays the way out in two motions |

Made by `tools/signs.py`.
