# Player

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **player**

**This folder:** The players' characters: moving, getting hurt, struggling free, pushing things.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [commands/](commands) | Starting, refusing and cancelling a character's actions | 81 |
| [hurt/](hurt) | Falling, getting up, being shoved and dying | 40 |
| [motion_events/](motion_events) | Sounds, attacks and effects that go with each character motion | 96 |
| [movement/](movement) | Standing, walking, running, turning and aiming from the controls | 85 |
| [push_and_scripted/](push_and_scripted) | Pushing objects, holding and releasing others, scripted walking | 120 |
| [struggle/](struggle) | Breaking free of a grab (button mashing) | 43 |

## Files here

### [action_tables_f1.c](action_tables_f1.c)

**File 1 only.**

### [action_tables_f2.c](action_tables_f2.c)

**File 2 only.**

### [bitten_by_pattern_f1.c](bitten_by_pattern_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_BittenByPattern` | An enemy catches the character from the front or the back; once it is ready the character is bitten again and again, each time with one of two animations as ... |

### [char_load_face_motion.c](char_load_face_motion.c)

| Function | What it does |
|---|---|
| `Char_LoadFaceMotion` | Loads the face animation of one character for one line of a talking scene |

### [char_slide_into_spot.c](char_slide_into_spot.c)

| Function | What it does |
|---|---|
| `Char_SlideIntoSpotThenEndAction` | A character walks to a spot, settles onto it while one animation plays, and at frame 130 of that animation goes on to another step |

### [char_step_door_align_f2.c](char_step_door_align_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepDoorAlignF2` | A character walks to a set spot, lines itself up there, and goes on to step 0x34 of the normal action |

### [char_step_sink_to_death_f1.c](char_step_sink_to_death_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepSinkToDeath` | A character sinks and dies |

### [delayed_render_ramp_and_uv_sequence_f2.c](delayed_render_ramp_and_uv_sequence_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_RampAndStepSheet` | A following effect of numbers 1 to 4: it waits its number times 200 frames, then its strength (ramp) rises from 0 to 1 over 60 frames, while its picture steps ... |

### [effect_release_copies_f1.c](effect_release_copies_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_RampAndStepSheet` | A following effect of numbers 1 to 4: it waits its number times 200 frames, then its strength (ramp) rises from 0 to 1 over 60 frames, while its picture steps ... |

Drafts that do not match the game yet: `lookup_first_nonzero_motion_entry`.

### [ground_vectors.c](ground_vectors.c)

### [held_and_dragged_f2.c](held_and_dragged_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_HeldAndDragged` | The character is pulled to a spot in front of the enemy and turned round to face it, hurt there again and again, and when the enemy finishes with it either ... |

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

### [held_by_gamma_hunter.c](held_by_gamma_hunter.c)

| Function | What it does |
|---|---|
| `hang_from_jaws` | Puts the character in the jaws (bone 19), at an offset in their space |
| `Char_HeldInJaws` | Action 5, step 19: caught by a gamma hunter from the front |
| `Char_HeldInLeapingJaws` | Action 5, step 20: caught by a gamma hunter that leapt at it; otherwise as Char_HeldInJaws, but a hunter that is hurt before it bites lets the character go ... |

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
| `by_side` | Picks a number by whether the zombie holds the character from the front or from behind (act[3] 1) |
| `Char_HeldByZombie` | A zombie has hold of the character |

### [initialize_scene_record_request.c](initialize_scene_record_request.c)

| Function | What it does |
|---|---|
| `initialize_scene_record_request` | Sets a room mark's timers again by its kind: 1 an NPC's mark (NpcMark_InitTimers), 2 an enemy set's mark (EnemySetMark_InitTimers), 0 nothing |

### [interaction_marker_f1.c](interaction_marker_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `InteractionJob_QueueMarker` | The first time it runs, puts the character at one of two fixed spots (gInteractionPositions), facing a set way (gInteractionHeadings), and queues its reaction ... |

### [motion_bind_and_door_walk.c](motion_bind_and_door_walk.c)

| Function | What it does |
|---|---|
| `Char_PlayQuarterTurnAtSpotF2` | Normal action, steps 0xCE and 0xCF: a character walks to a spot, plays one animation, turns a quarter turn into a second one, and goes on to step 0xCD. What ... |
| `Curve_SetOwnerMatrixF2` | Places an object on a set path: six recorded lines of numbers over time (curves) give where it is (left-right, up-down, front-back) and how it is turned, frame ... |
| `Char_WalkOutThroughDoor` | Normal action, steps 0x42 and 0x65: a character walks out through a door |
| `Char_SendOwnUpdate` | (Online) tells the other players' machines what our own character is doing |

### [nearness_lists.c](nearness_lists.c)

| Function | What it does |
|---|---|
| `get_enemy_target` | The point of a monster that sight lines are drawn to: its bone unk551, or where it stands when its model has no bones (File 2 also when it has no model) |
| `Rel_UpdateAll` | Works out who is how far from whom, in which direction, and who cannot see whom |

### [npc_step_motion_eight_idle_f1.c](npc_step_motion_eight_idle_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_StepMotionEightIdle` | A computer-run person waits for a signal, then moves in way 8 until that is done |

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
| `Char_UpdateColourFade` | Moves a character's colour fade on by a frame: fading in (flag 0x4000) or fading out (flag 0x8000), if either runs |
| `Net_ReportHit` | Notes in the play log who helped whom when an enemy is hit |
| `Char_SetStopStatus` | Stops a character's walking speed (unkBD0) and sets its "stopped" status bit (0x10000; File 2 0x2000000); for this machine's own character it also sets ... |
| `Player_StepHeldStill` | Holds our player still while the game holds it (status ST_HOLD): either hidden, or shown lying in the "dying" action (action 4, step 1), with its held items ... |
| `Face_LinkBones` | Joins each bone of a face to its parent bone, from a list (each row: the bone, its parent, and which of three links; the list ends with bone 0xFF) |
| `Char_LinkFace` | Joins the bones of a character's face (Face_LinkBones), from the face list that fits the character: a player character's own (by character, in its normal look ... |
| `hit_cap_pk` | Gets a capsule (a rod with rounded ends: two end points and a radius) ready for touch tests: it adds its direction (end minus start), its middle, and the ... |
| `hit_sphr_sphr` | Answers 1 when two balls touch (centres a and b, radii ra and rb), else 0 |
| `Char_StepMove` | Moves a character for the frame: the step itself (Char_MoveCollSphere, which also bumps into others), the floor it ends on and the room's walls ... |
| `Identity_S16` | Hands back the number it is given |
| `Char_GetTurnStepTo` | Works out the turn a frame that brings a character to a heading over a number of frames (0 when frames is 0) |
| `Char_SetUpPush` | Gets a push ready: the step and the turn a frame that bring the character to the push's end place and heading (pushEnd, pushEndHeading) over pushTime frames |
| `Char_PickEndAction` | Ends a grab: the character is let go |
| `Char_UpdateBleedPoison` | Bleeding and poison for the frame |
| `Player_UpdateVirus` | Raises our own player's virus gauge, the infection that turns a character into a zombie when it is full |
| `Char_TakeHitByKind` | A character takes an enemy's hit of a set kind: health damage, a rise in the virus gauge, and a chance of poison |
| `Char_GetCritFactor` | Decides whether a character's blow with an item is a critical hit: answers 2 (double damage) or 1 |
| `Char_KnockDown` | A character is knocked down by a hit |
| `Char_TickAuxiliary` | Moves on the character's timed items (Char_TickTimedItems), except while this machine's own character has the map open (func_006AC490) and in motion kind 0x15 |
| `Player_UpdateDyingInfection` | A character infected for good (flag 0x1000): its virus gauge stays at 0, and once it is down (status bits 0x18; File 2 0x8) a timer of 6 minutes starts; when ... |
| `Char2_IsInMotion41` | Answers 1 when the character is Jim (character 2) lying down in his special action (motion kind 0x41), else 0 |
| `Char_GuardBlockFrontHit` | Mark's guard (character 1, his special action: motion kind 0x41 or animation 0x1049) blocks a hit from in front: the hit is marked blocked (hit flag 1) and its ... |
| `Char_StartUseItem` | Starts a character using an item: action 1, step 0x2F (taking the item in hand), motion kind 0x17 |
| `Char_StartPickUp` | Starts a character picking up an item: action 1, step 0x16, motion kind 9 |
| `Player_UpdateStatusEffects` | Runs a player character's lasting effects for the frame, in order: bleeding and poison, the virus gauge, timed items, the infection for good, and the ... |
| `Char_StartColorFade` | Starts a character fading out (flag 0x8000): from see-through amount a (0 to 255, as the colour's top byte) over b frames, by an equal step each frame |
| `Char_RemapStep` | Swaps a character's walking step when it walks into or out of water (floor kind 3) |
| `Angle_Ease` | Eases a heading from one angle to another over n frames: slow at the start and the end (a Hermite curve, a smooth S shape), t frames into the move |
| `Char_IsOutOfGame` | Answers 1 when a character is out of the game (not active, or one of the status bits 0x5E0 on; File 2 0x1F0), else 0 |
| `Char_SaveStart` | Remembers where a character stands and faces as an action step begins (startPos, startHeading) |
| `Char_ClearStart` | Clears the remembered start place and heading (as Char_SaveStart keeps them) to 0 |
| `Char_TakeMotionChange` | Takes a pending "change your animation" request (flag 4) from outside a step: it clears the request and the animation, then answers 1 (or 2 with flag 0x80); 0 ... |
| `Char_UpdateFloor` | Finds the floor under a character (from 50 game units above its feet) and keeps its floor height |
| `Char_DetectWater` | Looks for water (floor kind 0x81) under the character, from 1000 game units above it: inWater is 1 and waterY the water's height when there is some, else both 0 |
| `Player_ClearFrameCounterD2C` | Sets a player character's frame counter unkD2C back to 0 (what it counts for is not known yet; Player_CountFrameD2C adds to it) |
| `Char_RunAction` | Runs the function of the character's action (act[0]) from the action table D_006DEC90, once |
| `Player_CountHit` | Adds one to a player character's hit count (unkD30, up to 0xFFFF) |
| `Player_CountFrameD2C` | Adds one a frame to a player character's frame counter unkD2C, unless it is stopped (-1) |
| `Player_CountFrameD28` | As Player_CountFrameD2C, for the second counter unkD28 |
| `Char_Recover` | Heals a character, by what: 1 full health; 2 stops bleeding; 3 stops poison; 4 and 9 all three; 5 stops bleeding and poison; 6 full health and no bleeding; 7 ... |
| `Char_CheckDeath` | A character with no health left, while moving about or using an item (actions 1 and 2), dies: - a computer character falls into the dying action at once; - a ... |
| `Char_ProbeAhead` | Looks dist game units ahead of a character (10 units above its feet) for something in the way: a wall, a door, a thing in the room (mask picks which; 0 for all ... |
| `Char_Get` | Finds a character by its type and number: 0 a player character (gPlayers), 1 a computer character (gNpcPool), 2 the enemy of enemy-set slot n |
| `Player_ReduceMashCount` | Takes this frame's button mashing off a held character's count, for breaking free of a grab: the count is the low 7 bits of unkCDD (it does not go below 0), ... |
| `Char_TouchZones` | Sets off the room's trigger zones of a kind (Zone_Trigger) at a point by the character, by what: 0 where it stands (within 50 game units), 1 just ahead (46 ... |
| `Char_RunStep` | File 1's action 1 (the character's normal moving about): runs the control check of its step (gActionOneStepChecks, by act[1]), which may start a new action ... |
| `Char_StartReaction` | Starts a character's waiting reaction (reactionPending; which one in reaction, from the table D_006DDA80), unless it is busy (status 0x80; File 2 0x20) |
| `Player_SetStickButtons` | Turns the analogue stick into the direction buttons the steps read (ctrl.cur's low bits: CTRL_FORWARD 1, CTRL_BACK 2, CTRL_LEFT 4, CTRL_RIGHT 8, and CTRL_RUN ... |
| `Char_IsActionFree` | Says whether a player's change of step is a small one that needs no whole-state message: 1 when its new step is one of action 1's ways of moving about ... |
| `send_own_actor_message_every_30_ticks` | Online: every 30 frames, while this machine's own player stands or moves about (the moving steps listed, as in Char_IsActionFree, plus standing 0 and step ... |
| `Player_Step` | A player character's whole frame: everything that happens to it once a frame, in order |
| `Player_StepReduced` | A short frame for some computer characters: the floor under it, a joint request, its own run (Char_StepComputerRun: death, a pending hit, its action), and ... |
| `Char_TakePendingHit` | Answers the hit a character took this frame (hitPending), so you see it flinch, fall or die |
| `Char_RunSecondaryAction` | Runs the step of the character's action (act[0]) from the table jtbl_006DECD0: action 0 appears, action 1 runs its step's function, and so on (docs/VALUES.md, ... |
| `Char_ActAppear` | Action 0: the character appears |
| `Char_RunKindStep` | Action 1: runs the function of the character's step (act[1]) from the step table jtbl_006DED10 (226 steps; docs/VALUES.md lists them) |
| `Char_StepTurn` | Turns the character on the spot: step 1 turns one way (heading down), step 2 the other, by Char_GetTurnSpeed each frame, with the turning animation (0x2003, or ... |
| `Char_GetDistance` | How far a point is from the character, in game units |
| `Char_GetFloorDistance` | How far a point is from the character across the floor, its height left out, in game units |
| `Char_GetLinked` | The character this one is linked to (unkC66): a player character by number, or with bit 0x8000 a computer character by its model (Npc_FindInUseByModel); NULL ... |
| `Char_GetNetId` | The number that names a character to the other players' machines: a player character's number, or a computer character's model with bit 0x8000 |
| `Char_IsFloorKind1Ahead` | Answers 1 when the floor 30 game units ahead of the character (behind it when its animation moves it backwards) is of floor kind 1, else 0xFF. out gets the ... |
| `Char_StartWalkMotion` | Picks the walking animation for the floor ahead: on a floor of kind 1 ahead (a slope, as Char_IsFloorKind1Ahead's callers sort it) the slope's own animation ... |
| `Char_StepWalk` | Walks the character forward with the walking animation (0x2003); step 4 also turns one way and step 5 the other, by Char_GetTurnSpeed each frame |
| `Char_StepTurnRound` | The quick turn: the character turns round on the spot (animation 0x200A, then half a turn added and 0x200B), then stands (blend 12 frames) |
| `Char_StepRun` | Runs the character forward with the running animation (0x2005); step 7 also turns one way and step 8 the other, by Char_GetTurnSpeed each frame |
| `Char_StepWalkTrack` | On a slope (a floor of kind 1 ahead), moves the slope's extra animation layer on with the main one, at the same share of its length (twice as far at 30 frames ... |
| `OffsetValF32` | Hands back the number it is given |
| `OffsetValS16` | As OffsetValF32, for a turn added to the heading |
| `Char_StepScriptedOffset` | What a cutscene script asks of a character each frame: - a request (bit 2 of reqFlags) to play its scripted animation: action 1, step 0x23 starts; - scaleMove ... |
| `Char_StepPickUp` | Picks up an item (pickUpItem, from Char_StartPickUp): the character bends for it at its height (or takes it from another character), asks for it (online, the ... |
| `Char_StepTakeInHand` | Takes an item in hand (useItem, from Char_StartUseItem): it plays the take-in-hand animation and puts the item in its hand (or, when it already holds that ... |

Drafts that do not match the game yet: `Face_UpdateEyes`, `Coll_SphereCapsule`, `Char_UpdateHangingBones`, `Char_FaceType`, `Char_FaceForm`, `Char_UpdateFace`, `Char_GetStepTo`, `Char_TiltToGround`, `Char_StepNetPush`, `Char_PlaceHandItem`, `Char_GetTurnSpeed`, `Char_StepDoor`, `Char_SlideToDoorSpot`.

### [player_f1.c](player_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `combine_items` | Combines two held items: a recipe that applies at once is done on the spot, anything else starts the combine action on the actor |
| `Noop_Void` | (empty) |
| `Face_UpdateMotion` | Calls Char_StepFaceMotions |
| `Enemy18_PlayMotionEvents` | The animation events of enemy type 18 (not identified yet): the sounds tied to frames of its main animations |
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
| `func_00554C10` | Does nothing and answers 0 |
| `Player_CheckIdleOrReadyWeapon` | Tells whether the actor may break off its action: when the zone and idle checks start another one, or when a control in mask 0xB3F is held and its policy ... |
| `func_00555E80` | Tells whether the player breaks off its action: when the zone and idle checks or the reload check start another one, or, once its motion passed its mark, when ... |
| `Player_CheckIdle` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00556370` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00556590` | Tells whether the actor may break off its action: when the zone and idle checks start another one, or when a control in mask 0xB3F is held and its policy ... |
| `Player_GetStickHeading` | The heading the held direction buttons give a character: the stick's when none is held (or with status 0x800000), otherwise its own plus the turn D_00717620 ... |
| `Actor_IsTargetGoneOrDisabled` | Tells whether the character's aim target (0xCE4) is gone: no longer there, or an enemy with flag 1 |
| `func_005582B0` | File 2's control check (table D_0071ED30): when right (8) is let go, puts the actor in action 1, step 0xCD, and returns 1 |
| `func_00558300` | File 2's control check (table D_0071ED30): when left (4) is let go, puts the actor in action 1, step 0xCD, and returns 1 |
| `func_0055B2F0` | Sets an enemy up: turns its matrix to its angles, then starts it in action 1 with 1 health and its four timers at 0, or leaves it hidden in action 4 when it ... |
| `func_0055BA30` | File 2's control check of action 1 step 0xBF (table D_0071ED30): empty, it always answers 0 |
| `func_0055BA40` | File 2's control check of action 1 step 0xC0 (table D_0071ED30): empty, it always answers 0 |
| `func_0055BA50` | File 2's control check of action 1 step 0xC1 (table D_0071ED30): empty, it always answers 0 |
| `func_0055BA60` | File 2's control check of action 1 step 0xC2 (table D_0071ED30): empty, it always answers 0 |
| `func_0055BB50` | File 2's control check of action 1 step 0xC4 (table D_0071ED30): empty, it always answers 0 |
| `func_0055BCA0` | File 2's control check of action 1 step 0xC6 (table D_0071ED30): empty, it always answers 0 |
| `func_0055BCB0` | File 2's control check of action 1 step 0xC7 (table D_0071ED30): empty, it always answers 0 |
| `func_0055BED0` | File 2's control check of action 1 step 0xC9 (table D_0071ED30): empty, it always answers 0 |
| `func_0055BEE0` | File 2's control check of action 1 step 0xCA (table D_0071ED30): empty, it always answers 0 |
| `func_0055BEF0` | File 2's control check of action 1 step 0x84 (table D_0071ED30): empty, it always answers 0 |
| `Actor_StartTrackMotionSet1` | Sets an animation track of the actor from its resource and records the chosen motion on that layer |
| `Actor_StartTrackMotionSet2` | Sets an animation track of the actor from its second resource and records the chosen motion on that layer |
| `Actor_PlayMotionOnAllTracks` | Keeps motion id playing on o: advances it when it is already the second motion of a character in state 1, otherwise starts it (with a slower blend for 0x15F) |
| `Char_StartMotionIfNew` | Starts motion id on o unless it is already the current one, which it then just advances |
| `func_005D5510` | Starts motion 2, then runs the actor's next step when the animation ends |
| `func_00601D60` | File 2's control check of action 1 step 0x6B (table D_0071ED30): empty, it always answers 0 |
| `func_00601D70` | File 2's control check of action 1 step 0x6C (table D_0071ED30): empty, it always answers 0 |
| `func_00601E60` | File 2's control check of action 1 step 0x6E (table D_0071ED30): empty, it always answers 0 |
| `func_00601E70` | File 2's control check of action 1 step 0x6F (table D_0071ED30): empty, it always answers 0 |
| `func_00601E80` | File 2's control check of action 1 step 0x70 (table D_0071ED30): empty, it always answers 0 |
| `func_00601E90` | File 2's control check of action 1 step 0xE0 (table D_0071ED30): empty, it always answers 0 |
| `func_00601EA0` | File 2's control check of action 1 steps 0x71, 0x72, 0x73 (table D_0071ED30): empty, it always answers 0 |
| `func_00602590` | File 2's control check of action 1 step 0x7D (table D_0071ED30): empty, it always answers 0 |
| `func_006025A0` | File 2's control check of action 1 step 0x7E (table D_0071ED30): empty, it always answers 0 |
| `func_006025B0` | File 2's control check of action 1 step 0xDE (table D_0071ED30): empty, it always answers 0 |
| `func_00602600` | File 2's control check of action 1 step 0x80 (table D_0071ED30): empty, it always answers 0 |
| `func_00602810` | File 2's control check (table D_0071ED30): when right (8) is let go, puts the actor in action 1, step 0x81, and returns 1 |
| `func_00602860` | File 2's control check (table D_0071ED30): when left (4) is let go, puts the actor in action 1, step 0x81, and returns 1 |
| `func_006028B0` | File 2's control check of action 1 step 0x88 (table D_0071ED30): empty, it always answers 0 |
| `func_006028C0` | File 2's control check (table D_0071ED30): with forward (1) not held, puts the actor in action 1, step 0x8A, and returns 1 |
| `func_00602910` | File 2's control check of action 1 step 0x8A (table D_0071ED30): empty, it always answers 0 |
| `func_00602920` | File 2's control check (table D_0071ED30): with forward (1) not held, puts the actor in action 1, step 0x8A, and returns 1 |
| `func_00602970` | File 2's control check of action 1 step 0x8C (table D_0071ED30): empty, it always answers 0 |
| `func_00602980` | File 2's control check of action 1 step 0x8D (table D_0071ED30): empty, it always answers 0 |
| `func_00602990` | File 2's control check of action 1 steps 0x8E, 0x8F (table D_0071ED30): empty, it always answers 0 |
| `func_00602AC0` | File 2's control check of action 1 steps 0x92, 0x93, 0x94, 0x95 (table D_0071ED30): empty, it always answers 0 |
| `func_00620110` | File 2's control check of action 1 steps 0xC, 0xD, 0xE, 0x17, 0x18, 0x19, 0x1B, 0x1C, 0x1E, 0x1F, 0x20, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2D, 0x2E, ... |
| `Enemy_LookForTarget` | Looks for a target for the enemy, unless byte unk39 of its enemy set is on; returns 0 when there is none |
| `Actor_StartPushTo` | Sets the actor a push to pos that lasts frames frames (at least 1), with no step or turn of its own yet |
| `func_00640860` | Does nothing: the handler File 2's action table D_006DEC90 gives actions 0, 4 and 6 to 0xC, and the empty entries of other step tables (jtbl_006DECD0 and the ... |
| `func_006448A0` | Does nothing |
| `func_00652CA0` | Does nothing |
| `func_00652D20` | Calls Char_StepFaceMotions |
| `func_006A3F90` | File 2's control check of action 1 step 0x12 (table D_0071ED30): empty, it always answers 0 |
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
| `RegisLicker_PlayMotionEvents` | The Regis Licker's animation events: the sounds tied to frames of its main animations |
| `roll_periodic_reduction` | Every 10th frame (every 5th with gOptionsHalfRate set) returns 10 with the character's chance in percent (D_006E6C30), else 0 |
| `choose_actor_gauge_flag` | Sets or clears flag 0x800000 of a computer-controlled partner at random, with the chance (in percent) the character table gives; every other actor always gets ... |
| `set_actor_d90_target_xyz` | Starts a push of the actor to p over n frames (one at least), without a step or a turn yet |
| `Char_FadeColourUp` | Counts down the actor's colour fade and raises its colour value by a step each call; at the end, clears the fade flag |
| `Char_FadeColourDown` | Counts down the actor's colour fade and lowers its colour value by a step each call; at the end, clears the fade flag |
| `start_actor_ce8_highbyte_increase` | Starts a fade-up of the actor's top colour byte from a value over a number of steps |
| `pick_related_actor_in_slots` | Offers each player of another kind to the target test and returns the last result that is not 0 |
| `pick_related_actor` | Like pick_related_actor_in_slots, then goes on through the list of NPCs in use |
| `check_yaw_opposite_heading` | Whether the actor's heading is within limit of the opposite of the direction it pushes against; a zero limit always passes |
| `Player_ForceDead` | Puts our player in its terminal state (health 0, status flags set, held items dropped, action 4, step 7) and sends it to the others; with restore 1 the health, ... |
| `actor_gauge_threshold` | The integer count of virus points a percentage of the character's full gauge is worth, plus 5 |
| `start_action_one_for_request` | Starts the step of action 1 that fits a requested state code (on floor kind 4 always the one for 0x2D) |
| `Char_IsMotionKind21To24` | Tells whether the actor's action code is 0x21 to 0x24 |
| `Char_UseItemOnCharacter` | Starts o using item slot on p: turns towards p over a few frames and applies the effect; an item used up is taken from o |
| `Char_StartRequestWithNearbyActor` | Starts a request with a nearby eligible actor and clears the interaction bytes; returns 0 when it started and 1 when no actor was found |
| `set_actor_xyz_and_clear_delta` | Puts the actor at pos, now and for the last frame, and clears its speed; an AI partner (byte 0xFF0) also gets its goal and action reset |
| `func_0063F5D0` | Goes through a door: walks to its spot, plays motion 0x2053, marks the player as leaving at frame 500, then fades out and changes room |
| `Char_GoThroughDoor` | Goes through a door from where it stands: plays motion 0x205D (step 0x44) or 0x205E for the frames the door type's row gives, then fades out and changes room |
| `Char_StepAction6` | Runs action 6, a scripted motion: clears the movement and the motion layers at step 0, shows the actor at step 1, then plays the script's motion and its ... |
| `func_0064A670` | Empties the tables at 0x70F670, 0x70F770 and 0x70F7B0 and sets the first word of 0x70F670 to the options' word at 0x74 plus 0x6000 |
| `Char_BindFaceMotionSlot` | Claims a free face-animation slot (one of 8 in D_0070F7B0) for owner and binds it: the target it plays on (the entry of D_0070F770 with this owner and kind) ... |
| `GMutant_PlayMotionEvents` | The G mutant's animation events: the sounds (some by variant) and attack switches tied to frames of each animation |
| `Item_ApplyReceivedAck` | A player told us it got an item (byte 2 who, byte 4 on which): marks it, online only |
| `unregister_first_room_actor_matching` | Removes the first room entity with the given kind and id from the registry |
| `copy_entire_room_entity_registry_state` | Copies the room entity registry (0x848 bytes) to the caller's buffer, or back from it when the flag is set |
| `bind_effect_resource_id_model_index` | Binds an effect resource id to the actor and finds its model index in the catalogue |
| `Npc_ClaimAttachmentSlot` | Claims the first free of four attachment slots and returns its index, or 0xFF when all are taken |
| `release_auxiliary_actor_attachment_slot` | Frees one of the four actor attachment slots when the index is valid |
| `func_00652B30` | Copies a list of 32-byte records into the room table and stores their count |
| `route_auxiliary_descriptor_position` | Sends the position and heading of an auxiliary descriptor to the other players |
| `QueenLeech_PlayMotionEvents` | The Queen Leech's animation events: the sounds, floor marks and attack switches tied to frames of each animation |
| `Rat_RunMoveAction` | The rat's action 1, moving about: runs its current step from the table D_0023B020 (0 stand still, Rat_IdleStep; 1 run about, Rat_Wander; both in ... |
| `roll_relocation_timers` | Rolls a percentage against the weighted wait table to set the record's wait time, then sets its resource refresh time |
| `Thanatos_PlayMotionEvents` | Thanatos's animation events (type 43): the sounds and attack switches tied to frames of each animation |

### [player_4.c](player_4.c)

| Function | What it does |
|---|---|
| `Identity_U8` | A u8 read into a local: the call loads it before m->targetRoom (as the original does) |
| `Char_PlayMotion27ThenIdle` | Plays the motion D_006D5820 of action 0x27, then puts the actor in action 1, step 0xCD. Runs from table D_006DED10[0xd6] |
| `Char_PlayMotion2AThenNext` | Plays the motion D_006D5920 of action 0x2A, then puts the actor in action 1, step 0xBA. Runs from table D_006DED10[0xb9] |
| `initialize_action3b_then_play` | Plays the motion D_006DC328 of action 0x3B and holds its last frame |
| `NpcMark_InitTimers` | Sets the timers of an NPC's room mark when its state changes: state 1 with operation 1 waits delaySeconds (30 frames a second); state 2 waits 150 frames (5 ... |
| `EnemySetMark_InitTimers` | Sets the timers of a compact record by its state |
| `Mark_Update` | Runs the update for a scene record by its type |
| `NpcMark_UpdateRoute` | A thing mark's step: 1 places it after its wait, 2 moves it round 7 spots every 150 frames (5 seconds) |
| `EnemySetMark_UpdateRoute` | An enemy mark's step: 1 after its wait, 3 ... Called by Mark_Update |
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
| `apply_auxiliary_actor_descriptor` | Receives an NPC's state message (Npc_SendActionToOthers's kinds) into its gNpcRecords record and the NPC. Called by dispatch_received_gameplay_message, ... |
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
| `Enemy_WakeUp` | Action handler: step 0 starts motion 0x1F and calls func_00654000 and Enemy_WakeHiddenEnemy, step 1 starts motion 1 at frame 100, and step 2 waits until ... |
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
| `Enemy_PlayActionMotionB` | The same steps as Enemy_PlayActionMotion for the enemy kind that uses func_00708360 and func_00708430 |
| `Enemy_FindDoorPlaceB` | The same steps as Enemy_FindDoorPlace for another enemy kind; it also clears the counter at 0xD66 and starts motion 3 unless motion 0x6E already plays |
| `Enemy_LeaveByDoorB` | The same steps as Enemy_LeaveByDoor for the enemy kind that uses func_00708360, func_00707740 and func_00707800 |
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
| `Model` | Written this way so it rebuilds the original exactly; the game plays the same |
| `init_matrix_and_start_requested_motion` | A job: step 0 sets its matrix (0x30) to identity and goes on as step 1, Actor_StartRequestedMotion; step 2 idles |
| `Actor_StartRequestedMotion` | Starts the requested motion on its timeline, updates the pose and rebuilds the model's node matrices (File 2 builds them from a copy of the actor's matrix) |
| `Players_ResetAllProgress` | Resets the progress of every player slot the game is set up for |
| `Npcs_Draw` | Draws each visible auxiliary actor that is within range, with its held object, and marks the others as not drawn |

### [player_20_f2.c](player_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005D7F70` | A monster's entrance: step 1 of its hidden action (table jtbl_0071C470, after hold_actor_hidden_until_scene_ready) |
| `func_0062D980` | The scissortail coming back: step 2 of its hidden action (table jtbl_0071F708, run by Actor_UpdateInvulnerable) |

Drafts that do not match the game yet: `Pick_Step`, `func_0070D990`.

### [player_22_f2.c](player_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_IfPlayerTestF2` | Op 0x156 (File 2): as File 1's, with one more test: 8 passes when the player is in the game and the room that D_003065B2 names is args[3], else it falls into ... |
| `func_00701F10` | Starts the motion on the actor with the given blend, or only advances it if it already plays that motion; same as GMutant_SetMotion with the tables D_0071A0A4 ... |
| `func_00701FE0` | Resets the thing for its next choice: clears its counters at 0xD6B and 0xD6E and its knock-down build-up, leaves it out of hits, runs func_007020D0, then gives ... |
| `func_00708360` | Same as func_00701F10 with the layer table D_007501F0 |
| `func_00708890` | Whether it may head for the next door of its route: only on the machine that owns its room, not while its target choice is 3 or 5 or it wants any player more ... |
| `func_00708950` | Does the enemy notice the target that stands behind it? What the player sees: an enemy with its back to you can still notice you when you come within 500 units |

### [player_25_f1.c](player_25_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `override_hit_reaction` | Replaces the pending hit reaction of some hit classes with a fixed action (a fall, a recoil or a stagger), returning 1 when it did; class 0x28 just clears the ... |
| `ready_held_item_use` | While in action 5, presses the 0x440 buttons for a computer-controlled partner, and when the held item's row allows it sets the 0x80 bit of unkCDD and returns 1 |
| `prepare_contact_alignment` | Prepares an alignment target at the given radius from the contact point, facing the contact normal's direction; with a tolerance it refuses (returning 0) when ... |
| `Player_BecomeZombie` | Takes a player out of play: releases its room ownership and held grid object, then starts its down action (dropping its held items), and announces the state ... |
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
| `func_00557680` | Starts action 2 of a character: step 9 with the gun raised or lowered for our own character or an NPC whose gWeapons entry has flag 2, otherwise step 1 |
| `Char_StopAtTarget` | Stops a player's movement when it is the local one, not frozen, holding button 1 and within 20 of its target |
| `Char_WaitForPartner` | Decides how a wait in step 2 goes on: to step 3 once a character is in action 1, step 0xC4; no change while one is in 0xC5, 0xC8 or 0xC9; otherwise step 0xFF. ... |
| `Char_StepStruggle` | A character that mashes free: joins a character waiting in step 0xC3 (as 0xC4) and returns 1; otherwise step 0 sets the count unkCDD to 0x14, then the presses ... |
| `f2_func_0055C520` | Plays one motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion 0x2050; a motion change on the way ends it ... |
| `func_0055C870` | Plays another motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion 0x2050; a motion change on the way ends it ... |
| `func_0055D440` | Plays one motion of action 0x30 and ticks its animation |
| `func_0055D830` | Plays another motion of action 0x30 and ticks its animation |
| `Enemy_Step` | Runs an enemy's action for the frame: ticks its timer, answers a hit (func_00562600 for answer 1), runs the handler for the action, queues its drawing and ... |
| `Enemy_StepDispatch` | Updates the enemy's interest in the players and runs the handler for its current step |
| `func_0056A380` | Sets up a thing's wait: in action 1 step 0 a random variant (1 to 3) and a long random wait, in step 1 a coin toss |
| `Enemy_SetAction` | Saves the actor's action and step, enters a new action and step and sets its control value to 24 |
| `Enemy_TiltBone` | Steps the count at 0xC57 up to 10 (down 0) or down to 0 (down 1), and turns model bone 3 about Z by it |
| `Enemy_StartMotionOnTrackF2` | Starts motion idx of the thing's kind on layer `layer`: points the layer at its bank with the entry's start frame, from frame `start`, blending in over `blend` ... |
| `set_first_matching_record2e` | Sets unk2E of the first enemy set entry of group `group` with number `sub` to v and tells the other players |
| `Enemy_ResetToIdle` | Saves the enemy's action and sends it to action 1, step 6 when unkBA3 is set, otherwise 1 |
| `func_0058DBF0` | Puts effect 0x89 where the point D_00718728 of model bone 12 is, unless the floor under that point moved on by D_00718738 is above the enemy's level (0x184) |
| `func_005D4E30` | Updates the enemy's interest in the players, looks for a target in some phases, shows it on its first frame, runs the handler for its current phase and hides ... |
| `func_005D8BC0` | Keeps the enemy hidden with no motion and no movement while it waits |
| `Enemy_ChooseApproach` | Picks the enemy's next step by the distance to its target: within 450 units action 1, step 2, or 3 when it was in 2; further away step 9 |
| `Enemy_SetSpawnSpot` | Puts the actor at one of four fixed positions and facings |
| `Spots_Get` | Copies one of twelve fixed positions into the output; returns 1 when the index is valid |
| `func_005DA960` | Returns which of the six entries of D_007530B0 starts with a and b, or -1 |
| `RegisLicker_PlayMotionEvents` | The Regis Licker's animation events (type 20): the sounds tied to frames of each animation |
| `func_0062A270` | Updates the enemy's interest in the players, looks for a target in phases 4 to 8, shows it on its first frame and runs the handler for its current phase |
| `func_00630ED0` | Same test as Zombie_CanApproachSavedSpot for nine modes, only for a visible actor, with the near limit at 10 units |
| `Enemy_PlayMotionSounds2` | The scissortail's animation events (enemy kind 0x24): the sounds of each motion as its listed frames pass |
| `Char_StartDowned` | Knocks a character down (action 1, step 0x60, status 8 in place of 0x60) and tells the others; returns 0 |
| `Char_PeriodicSync` | Once every 30 frames, sends our character's state (message 2) to the others when func_00638BB0 asks for it |
| `Weapon_RollBonus` | Returns the factor on an attack's damage, 1 or 2: offline by the attack's own chance, online by the next bit of the character's pattern unkBBF, which is turned ... |
| `Char_StartCombineItems` | Combines two held items (File 1's combine_items): a recipe that applies at once is done on the spot, anything else starts the combine action on the actor |
| `Char_HoldingItem13` | Tells whether the item in the character's hand is item 0x13 |
| `func_0063E070` | In scene 0x14, case 0 gives a character flag 0x10000000 and 6 minutes of frames (by the frame rate) in unkC62 |
| `Dir_ToBits` | Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x |
| `func_0063E600` | Returns which of the sides in the actor's mask unk2B (bits as in Dir_ToBits) a direction points to |
| `func_0064BDD0` | Holds motion 0x1011, turning the actor one way in step 0x4E and the other in 0x4F; a motion change sends it to step 0x4A. Runs from table jtbl_006DED10[0x4d], ... |
| `func_0064BF20` | Holds motion 0x1015, turning the actor one way in step 0x51 and the other in 0x52; a motion change sends it to step 0x4A. Runs from table jtbl_006DED10[0x50], ... |
| `Char_UpdateHeadAim` | Finishes a head-look request: when the flag at 0xB54 bit 2 is set it clears it and re-runs Char_UpdateHeadLook (mode 0 while 0xB48 is 2, else mode 4 and the ... |
| `func_00653F50` | In rooms 0x15 to 0x17, when the event flag numbered by the room variant is up, hides the actor and puts it in action 1; in room 0xA variant 0x20 it only hides ... |
| `Enemy_StepHidden` | Hides the actor and keeps it flagged; its first phase also clears unk4E4 |
| `Enemy_PickIdleStep` | Puts the actor in action 1 with step 0 on one roll in four and step 1 otherwise |
| `func_00658B50` | Puts the actor in action 1 with step 0 on one roll in four and step 1 otherwise |
| `func_00658BA0` | Sends the enemy to action 1, step 0xD while it is more than 50 units short of x 0x2CE0, otherwise to step 0 once Boss_PickLineAttack returns 0 |
| `func_0065A050` | Throws the actor up at speed v: sets that speed and the gravity (the frame rate's factor), and the timer to the frames until it is h below where it started |
| `func_0065B730` | The G mutant's animation events (enemy kind 0x1D): the sounds and attacks of each motion as its listed frames pass |
| `func_0065BE00` | Animation events of enemy kind 0x12 (which monster is not known yet): the sounds, attacks and effects of each motion as its listed frames pass |
| `func_0065C450` | Animation events of a monster: the sounds, effects and camera shake of motions 0x64, 0x65, 0xAF to 0xB1, 0x107, 0x108 and 0x147 |
| `EventFlagOwner_Set` | Records which player owns a scenario flag and, in a network game, tells the other players |
| `NpcPool_Clear` | Empties the NPC pool and lists its ten entries as free |
| `func_00663960` | Clears bit 0 of byte 7 in the non-player character record with the given unk4 and unk3; returns 1 if there is one |
| `QueenLeech_PlayMotionEvents` | The Queen Leech's animation events (type 19): the sounds, attacks and hit effects tied to frames of each animation |
| `func_006FE5E0` | Clears the actor's "told the others" byte and runs the handler for its current step |
| `func_00701BC0` | Sets flag 1 on the actor and runs the handler for its current step |
| `func_00702650` | Tells whether the check of the way 40 units ahead of the actor succeeds |
| `func_00703A00` | Gives an NPC flag 0x4000 and puts it into state 0 |
| `func_00703ED0` | Clears the actor's "told the others" byte and runs the handler for its current step |
| `func_007043D0` | Clears the actor's "told the others" byte and runs the handler for its current step |
| `func_00708010` | Sets flags 0x201 on the actor and runs the handler for its current step |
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
| `func_00561D50` | A monster's step (table D_00717C20, entry 2; which monster is not known yet): on piece 0 it is shown in full colour, then the step runs from the table ... |
| `func_00561D90` | A monster's step (from jtbl_249724): it plays motion 0xF0 |
| `Enemy_StepHitReact1` | A monster's step (table D_00717C20, entry 7): it plays motion 0x12F once, then goes back to its normal moves, or with no health left to action 4, step 2 |
| `func_00562040` | A monster's step (table D_00717C20, entry 8): as Enemy_StepHitReact1 with motion 0x130 |
| `func_005620F0` | A monster's action 4 (table D_00717C20, entry 4): runs its step from jtbl_00717C48 (func_00562110, func_00562250, func_005622F0) |
| `func_00562110` | A monster's dying step (action 4, step 0, from jtbl_00717C48): piece 0 starts motion 0x131, forgets its targets, plays sound 3 and adds the motion's length in ... |
| `func_00562250` | A monster's step (table D_00717C20, entry 0xB): it plays motion 0x132 once, its knock-down count and its set's dead mark cleared (it gets up), then goes back ... |
| `Enemy_StartIdleOrDeath` | Starts a monster's animation on all layers when it is set up: in action 4 (dead) motion 0x131 at frame 150 (lying still), otherwise motion 0x64 |
| `func_00569B70` | A monster's step: it plays motion 0x96 or 0x97 (by bit 1 of piece 3), with bone 4 of its model squashed to three quarters of its height, then goes back to its ... |
| `func_00569C70` | A monster's action 2 (attacking): runs its step from jtbl_249740 (two steps) |
| `func_00579C50` | A monster's grab: it plays motion 0x15E (sound 0xF) with its hit part turned off |
| `func_00579FA0` | A monster's action that nothing can hit and players and partners do not aim at (flags 0x201): runs its step from D_00717E68, then tilts its bone ... |
| `func_0057A140` | A monster gets up: it plays motion 0x12D once, its knock-down count and its set's dead mark cleared, then goes back to its normal moves |
| `func_0057A730` | Starts a monster's animation on all layers when it is set up: in action 4 (dead) motion 0x12C at frame 110, otherwise motion 0x64 |
| `Enemy_StartMotionLayers` | Starts motion id of a monster's kind on every layer of its animation bank, each layer at its own start frame (from the kind's motion table, 12 bytes an entry; ... |
| `Enemy_StartMotionF2` | As Enemy_StartMotionLayers with the short motion table (8 bytes an entry), but a layer marked to keep its animation (byte 0x1FF of the layer) is left alone ... |
| `func_0058B9D0` | A water monster's action 1 (table D_007186C0, entry 1; which monster is not known yet): it watches the players (Enemy_UpdatePlayerInterest), picks a target in ... |
| `func_0058BA50` | The water monster's step 0 (table D_007186E0): it plays motion 0 once, then rests (Enemy_ResetToIdle) |
| `func_0058BCD0` | The water monster's step 2 (table D_007186E0): it plays motion 0 until its wait (timer1, in frames) runs out, then goes on (func_0058D2D0) |
| `Enemy_StepSubmerge` | The water monster's step 5 (table D_007186E0): it goes under, 108 game units below the water line (waterY), with motion 8, and goes on (func_0058D2D0) when the ... |
| `func_0058C310` | The water monster's step 6 (table D_007186E0): as Enemy_StepSubmerge with motion 7, ending up (posture 0) |
| `func_0058CFA0` | The water monster's action 3, hurt (table D_007186C0, entry 3): nothing can hit it once its health is gone; it marks its set hurt (0x10) and runs its step from ... |
| `func_0058D000` | The water monster's hurt step 0: it plays motion 0xE once, up, then goes on (func_0058D2D0) |
| `func_0058C570` | The water monster's action 2, attacking (table D_007186C0, entry 2): runs its step from D_00718700 (func_0058C590, func_0058C710, func_0058C850, func_0058C9F0, ... |
| `func_0058C590` | The water monster's attack step 0: it plays motion 9 with two sounds and part 0 hidden, then comes up out of the water (158 game units below the water line) ... |
| `func_0058D080` | The water monster's hurt step 1: it plays motion 0xF once, nothing can hit it and no one aims at it (flags 0x301), then goes to action 4 (dead) |
| `func_0058D130` | The water monster's action 4, dead (table D_007186C0, entry 4): runs its step from jtbl_2497A0 (func_0058D150) |
| `func_0058D150` | The water monster's dead step 0: nothing can hit it and no one aims at it |
| `func_0058DA60` | Starts the water monster's animation when it is set up: in action 4 (dead) motion 0x10, otherwise motion 0 |
| `func_005D6720` | A monster's step (table D_0071C400, entry 0xF; which monster is not known yet): it plays motion 0xF to its end, then goes to action 1, step 5 |
| `func_005D67B0` | The same monster's step (table D_0071C400, entry 0x10): it plays motion 0x10 to its end, then goes to action 1, step 5 |
| `func_005D6F60` | The same monster's attack (table D_0071C450, entry 1): motion 0x11 with its hit part turned off; its sound is 0xCD in Wild Things' room 0xC and in Showdown 1 ... |
| `func_005D7060` | The same monster's attack (table D_0071C450, entry 2): motion 0x13 for variants 3 and 5 (sounds 0x31 and 0x32), else motion 0x12 (sounds 0x2F and 0x30); then ... |
| `func_005D7900` | The same monster's attack (table D_0071C450, entry 7): motion 0x14, then it goes on (func_005D8CF0) |
| `func_005D7B00` | The same monster's death: nothing can hit it; it plays motion 0x16 and goes to action 4 when it ends |
| `func_005D9E40` | Starts the same monster's animation when it is set up: in action 4 (dead) motion 0x17, otherwise motion 0 |
| `snap_actor_to_nearest_point` | Puts a monster at whichever of four fixed points (D_0071C3B0, with headings D_249AC8) is nearest to a shown player, within 1000 game units |
| `func_005DA710` | Finds the door a monster takes next: in room 4 with byte 0xBBB clear it is door 5, otherwise the one towards the next room on its set's route ... |
| `func_0062A330` | The scissortail's step 0 (table D_0071F680): it loops the motion in piece 3 for its count of loops (once unless it is motion 0), then picks another step ... |
| `func_0062A430` | The scissortail's step 1 (table D_0071F680): motion 7 once, then another step; a target seen meanwhile is answered |
| `func_0062D0A0` | The scissortail's hurt step 1 (table D_0071F6F0): motion 0x28 once, its set's timer set to 0xFF and its knock-down count and dead mark cleared; then it answers ... |
| `Scissortail_StartMotion8Or9` | Starts the scissortail's motion for answer k: motion 8 for 2 or 6, motion 9 for 7, else motion 0 |
| `func_00631CE0` | Online, for our own player: once flag unkFCA is set and the weapon held has bit 8 in gWeapons, tells the other players' machines (update kind 6) and clears the ... |
| `update_held_item` | Uses the item a character asked to use this frame (unkC8C; top status bit cleared) |
| `Char_Heal` | Heals a character by mode, then tells the other players' machines (update kind 0xE): 1 full health; 2 stops bleeding (status bit 1); 3 cures poison (bit 2); 4 ... |
| `Char_FindStandSpot` | Works out where a character stands to face a wall it touched: dist game units out from the touched point (0x524), on the wall's outward side (probeNormal), ... |
| `Char_IsAheadClear` | Asks f2_func_0068B150 about a point 100 game units past the stand spot (standPos), in the quarter turn the character faces, for the room object record at ... |
| `func_00654A80` | A monster's step (table f2_D_00720130, entry 0; which monster is not known yet): motion 0 looped; after its count of loops (timer1) it picks its next action; a ... |
| `func_00654FD0` | The same monster's step (f2_D_00720130 entry 3, D_00720170 entry 2): motion 0 until its wait (timer1, in frames) runs out, then it goes after its target |
| `func_00656BF0` | The same monster's attack (D_00720170, entry 3): motion 0x1B (sound 0xB) with its hit part turned off, then after its target again |
| `func_00656E00` | The same monster's attack (D_00720170, entry 5): motion 0x1E (sounds 0xCA and 0xCB) with its hit part turned off, then action 1, step 0xD |
| `func_00657120` | The same monster's hurt step (D_00720190, entry 0): motion 0xE to its end, then action 4 (dead) |
| `func_00657410` | The same monster's hurt step (D_00720190, entry 2): motion 0xC once, then after its target again, or with no health left action 3, step 4 |
| `func_006574B0` | The same monster's hurt step (D_00720190, entry 3): as func_00657410 with motion 0xD |
| `f2_func_00657550` | The same monster's hurt step (D_00720190, entry 4): motion 0xE to its end, then action 4 (dead) |
| `func_006575E0` | The same monster's hurt step (D_00720190, entry 6): motion 0x10 once, then after its target again, or with no health left action 4, step 4 |
| `func_006577B0` | The same monster's dead step (D_007201B0, entry 0): it turns to match the motion before (0x71C7, about 0.44 of a turn, after motion 0xE; half a turn after ... |
| `func_006F20D0` | A monster that waits for an event: motion 0 until event flag 0x55 is set (bank 6, bit 0x200000), then motion 1 to its end; then it fades out by 8 a frame (from ... |
| `func_006F3A70` | The crow's step 7 (table D_0074EC50): motion 7, its animation not moving it; from frame 20 on, action 1 step 8 |
| `func_006F4DE0` | A crow's take-off begins: the next piece; level again (no tilt), a wait of 30 frames (half a second), a climb speed of 4 game units a frame, motion 9 |
| `func_006F4E50` | A crow climbs: up by its speed each frame (kept 20 game units under the room's ceiling for variants other than 0), turning towards its target; when the wait ... |
| `func_006F5A60` | The crow's step (table D_0074ECB0, entry 0): motion 0x10 to its end, then motion 7 from frame 20 and action 1 step 8 |
| `func_006F6C00` | A monster appears: it is shown in full colour off the floor, nothing can hit it (flags 0x209), it waits 10 frames for each count in params[8] with motion 7 ... |
| `func_006FE7E0` | A monster waits: off the floor, nothing can hit it; it plays its motion until its wait (timer1) runs out, then goes on (func_00701FE0) |
| `func_007000E0` | A monster's step (table D_0074FF80, entry 2): piece 0xFF tells the others (0x43), turns its hit part on and starts motion 0x1B blended over 10 frames; then it ... |
| `func_00701AC0` | The same monster's hurt step (table D_0074FFD0, all four entries): nothing can hit it; it plays the hurt motion that D_24A590 gives for where it was hit ... |
| `func_00704610` | A monster waits: off the floor, nothing can hit it; at piece 0xFF it counts its wait down, then goes on (func_00708430) |
| `func_00705370` | A monster's step (table D_00750170, entry 5): piece 0xFF tells the others (0x3C) and starts motion 0x1B blended over 10 frames; it plays to the end and goes on ... |
| `Enemy_AttackIsActive` | Answers 1 while a monster's first animation layer is in the striking frames of one of its attacks: motion 0x82 frames 0 to 28, 0xC8 frames 26 to 40, 0xC9 ... |
| `func_00707F10` | The same monster's hurt step (table D_007501B0, all four entries): as func_00701AC0 with D_24A5C8's motions, blended over 10 frames; then it goes on ... |
| `func_00709C00` | A monster's step (table D_007502E0, entry 4): step 0 starts motion 4 (func_00709C60) and moves to step 1, which plays the animation on |
| `func_00709C60` | Starts motion on every layer of a monster, each layer's own motion picked by func_00709D40, blended over 8 frames (at once when nothing played yet), and keeps ... |
| `func_00709D40` | Which animation layer `layer` plays for motion: 0x6A for 0 and others, 0x6B for 1, 0x6C for 3, 0x6D for 4; for 2 one of three at random from the kind's row ... |
| `func_0070BA50` | A monster's step (table D_007507F0, entry 0): it plays its motion; at the end it goes on (func_0070D990) |
| `func_0070C2B0` | A monster's turn round (table D_007507F0, entry 6): motion 0 with motion 0x29 on layers 4 and 5, then it turns half a turn and goes back to action 1 at the ... |

### [player_30_f2.c](player_30_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_StepIdle` | Idle step: piece 0 starts motion 0 and, right after action 0, arms a wait of 60 ticks; a variant 4 enemy goes to step 2 |
| `Enemy_StepFollowRoute` | Walk step: piece 0 starts motion 3 and, when the room has route points, refreshes the route goal (keeping the old one when the previous action was the same ... |
| `func_0058BB30` | Enemy_StepFollowRoute's walk step for another enemy: piece 0 starts motion 1 (unless it is already playing) and sets its route goal; piece 1 hands over to ... |
| `Enemy_StepTurnToFace` | Turn step: piece 0 picks motion 8 or 7 and a turn rate by the side its target is on (the bearing at 0xBF4); piece 1 turns the actor each frame and hands over ... |
| `func_005D6240` | Sets player flag 0x2B while the actor is below 4500 on the Z axis |
| `func_005D6320` | A monster's step: piece 0 sets track flags and starts motion 0xC, piece 1 starts motion 4 when it ends, and piece 2 turns the actor toward the fixed point at ... |
| `func_005D6BB0` | Slides the actor back to a saved place: piece 0 divides the move at 0xCC8 and the turn by 20 frames and starts motion 3; piece 1 applies them each frame and, ... |
| `func_005D6D30` | A monster's action: it runs the function of its step (act[1]) from its step table, and hides the actor and ends it in action 5, step 6 once it is no longer in ... |
| `func_005D79A0` | As func_005D6D30, for the monster that raises flag 0x10 of its set (byte 0x45) and passes the set's number to the step function |
| `func_005D7BF0` | As func_005D6D30, for the monster that also sets flags 0x301 at 0xCB0 and, on its first step, bit 0 of byte 0x115 |
| `func_005D8C20` | Picks the actor's next step by its variant (byte 4): 0 chooses step 9 or 2 at random, 4, 2 and 3 run their own start functions, anything else starts step 1 |
| `func_005D9440` | Calls Actor_SetAction with 2 and 4 while the actor is below 3900 on the Z axis, otherwise with 1 and 0xD. Called by func_005D8C20 |
| `func_005D9490` | Picks the step for Actor_SetAction |
| `Enemy_PickAttackStep` | Picks the next step in action 1: step 7 when the target is more than 0x2000 to either side, a random one of two steps from a table when it is within 600 units, ... |
| `Enemy_RollStepTimer` | Arms the actor's timers for its next step: clears 0xC and 0xE, then in action 1 sets 0xE to a random wait (180 to 299 ticks for steps 1 and 0x11, 60 to 119 for ... |
| `Actor_ChangeMotionSlow` | Starts motion `motion` with a 40 frame blend (16 times gFrameStep for motion 0x10) unless it is already playing, in which case it only advances the animation ... |
| `func_005DA620` | Moves an enemy that is ours to run along its room route: its set's route position is looked up from the room (in room 4 with byte 0xBBB 0) or advanced, then ... |
| `EnemySet_NextRouteRoom` | The room after the set's current one on its route (D_00753180, two bytes a stop), looking from the set's route position (byte 0x40) on and wrapping after five ... |
| `func_0060FFA0` | Shows the actor on its first step and starts motion 0x64 on every track bank; after that it advances the animation tracks |
| `Char_WakeOnButton` | When flag 0x80 of the actor's byte at 0xCEA is set and one of the buttons 0xF3F is held, sets flag 0x20, enters action 1 with motion 0x2050, sends the state ... |
| `func_0062A6D0` | Turn step: piece 0 picks the turn direction and motion 0x11 or 0x10 by the fourth action byte; piece 1 turns the actor each frame, rerolls its step when the ... |
| `func_0062D320` | As func_0062A6D0 with motion 0x27, for the kind that also sets byte 0x32 to 0xFF; it hands over to action 4, step 1 |
| `Scissortail_StepFadeOut` | Fade-out step: piece 0 sets the timers to 60 ticks (over gFrameStep); piece 1 fades the actor's colour and alpha to 0 as the timer runs down, then hands over ... |
| `reroll_actor_step` | Saves the actor's action and step and restarts it in action 1: steps 0 to 3 are followed by a new one of them at random (mostly 2), any other by step 0, with ... |
| `choose_response_action` | Picks the actor's next action from the interaction response code for its target: code 1 gives action 1 step 6 or 7 by chance; code 3 runs ... |
| `Scissortail_PickNextStep` | Picks the actor's next step: while it has health left, restarts action 1 or hands over to Scissortail_ReactToHit by its second action byte; otherwise starts ... |
| `func_00630260` | While its set's byte 0x39 is set and it is not in action 1 step 9 or 0xA, keeps the enemy hidden |
| `func_00630BD0` | Starts the motion for the actor's step: 0x27 in action 4, 0 in action 5, otherwise the one named by its fourth action byte, then activates the track banks |
| `Actor_GetPartPosition` | Copies the position of bone `idx` of the actor's model into `out`, or the actor's own position when it has no model or no bones |
| `ready_held_item_use` | In action 5 with flag 0x800000 set, lets a player use the item in hand (an offline partner counts as holding the buttons 0x440): when the weapon's flags at ... |
| `choose_actor_gauge_flag` | Sets or clears flag 0x800000 of a player |
| `func_0063A6B0` | Runs func_0063A470 against every player other than the actor itself and returns the last non-zero result |
| `func_0063A750` | Runs func_0063A470 against every actor of another kind in the table and every actor of the linked list, and returns the last non-zero result |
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
| `Actor_Hide` | Hides the actor and sets its byte 0x32 to 0xFF. Name: worked out from what it does |
| `func_006F6BE0` | A monster's action: it runs the function of its current step |
| `func_006FB020` | A room job: it shows the message of the job's third argument for 60 frames and ends the job; unless Player_IsBusyOrFlagged allows the local player, the map ... |
| `func_006FB9F0` | A room job: it ends at once for a computer partner; otherwise sets script counter 2 to the difficulty's entry of D_0074EF10 (the first row offline, the second ... |
| `func_006FE170` | A monster's action: it runs the function of its current step |
| `func_006FE870` | Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0 |
| `func_006FF230` | A monster's action: it runs the function of its current step |
| `func_00703560` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_007046A0` | Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0 |
| `func_00707E90` | Runs the interaction update of mode 2 for player p with b - 0x10 |
| `func_00708D80` | Puts the actor in action 0xA, step 0 |
| `func_00709BF0` | Hides the actor |
| `func_0070D200` | Sets bit 4 of byte 0x45 of the actor's enemy set |
| `func_0070DE40` | Saves the actor's action and step, starts the given ones with their timers (func_0070DE90) and sets its message number (0xC54) to 1 |
| `func_0070FA20` | Whether the actor stands in the box x 6250 to 6850, z 6550 to 7150 |
| `func_00710190` | Puts the actor in action 1, step 8 |

### [player_32_f2.c](player_32_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RelocKey` | Reads byte unkBCD of a character (what it holds is not known yet) |
| `func_005625B0` | Starts a new action and step for a monster of table D_00717C20 (player_28_f2.c): the old ones are kept, the waits are set (func_00562600), and the others are ... |
| `func_00562600` | Sets a monster's waits when it starts a new step, so it does not act like clockwork: in action 1 step 0 a random variant (0 to 2) and a wait of 300 to 479 ... |
| `Actor_StartMotionIfNew` | Starts motion on all layers when the character or monster is not already playing it; otherwise plays it on one frame |
| `func_0056A330` | As func_005625B0 for another monster (its waits from func_0056A380; message 0x18) |
| `func_0057A6E0` | As Actor_StartMotionIfNew, a copy used by another monster's steps (func_00579C50, func_0057A140) |
| `func_0058C3C0` | The water monster's step 7 (table D_007186E0): it slides over 20 frames to a set place and heading while it plays motion 1 (or 2 when it runs), a twentieth of ... |
| `func_0058D5F0` | As func_005625B0 for the water monster (its waits from func_0058D640; message 1) |
| `Actor_SetAction` | Starts a new action and step for a monster: the old ones are kept, the waits are set (Enemy_RollStepTimer), and the others are told (message 1) |
| `func_00601BB0` | Reaction 0x29 (File 2's reaction table): the character stands (action 1, step 0) under a script's control (status bit 0x1000, unkBE8 set), and the other ... |
| `Scissortail_RecoilThenRecover` | The scissortail's hurt step 1: it plays its recoil (motion 0x20) and, when that ends, picks the recovery that fits its health |
| `Scissortail_CheckSideWall` | Looks a set distance to one side of the scissortail (a quarter turn left or right of yaw) for a wall; when there is one it turns away (action 1 step 3, or 8 in ... |
| `func_00630E60` | A monster's tilt: in action 1 step 0xB it keeps last frame's position, then builds its tilt (the quaternion at 0xD30, a set of four numbers for a turn) from ... |
| `func_00630FE0` | Puts a monster in action 1, step 0xC (gEnemySlideStarts entry 0x24) |
| `func_00631C50` | After a hit on our own player (Char_TakePendingHit): with a weapon flagged 8 in gWeapons it counts unkFCA up (to 255); otherwise it keeps the item in hand ... |
| `func_00633B30` | Answers 1 when a poisoned character (status bit 2) gives off its poison effect now: not with flag 0x10000 set, and only while it walks, runs, backs away or ... |
| `Char_ResetHeadLook` | Stops a character's head look: its mode, turn, angles, the one it looks at and the wait before the next look are all cleared |
| `Char_IsAiming` | Answers 1 while a character aims: action 2 at step 1 or 0x32, or step 2 with a weapon flagged 8 in gWeapons |
| `func_0063A420` | Clears status bit 0x08000000 of a character (after a hit, Char_TakePendingHit) |
| `func_0063AAE0` | Clears a player's frame count at 0xD2C (after a hit, Char_TakePendingHit) |
| `Actor_FindByNumber` | Finds a person or monster by its number: 0xFF none; 0x80 to 0x87 the players; 0x88 and up the NPCs (Npc_FindInUseByModel); below 0x80 the monster of that enemy ... |
| `Char_LoadWhileHeld` | Reloading while the button is held: at the animation's event frame one load goes in (Char_UseItem); when the animation reaches its end it moves on to piece ... |
| `Char_LoadWhileHeldB` | The same as Char_LoadWhileHeld, a second copy for another weapon's reload |
| `Char_LoadWhileHeldC` | The same as Char_LoadWhileHeld, a third copy |
| `func_006538F0` | A monster's step (table D_00720090, entry 1): it is hidden and byte 0xC9E is set |
| `func_00653E60` | The same as func_006538F0 (table D_00720090, entry 3) |
| `Enemy_ChangeAction` | Starts a new action and step for a monster: the old ones are kept, the waits are set (func_00659200), and the others are told (message 1) |
| `func_0065B640` | Puts a monster in action 1, step 0xE (gEnemySlideStarts entries 0x12 and 0x40) |
| `f2_func_0065B660` | Sets the colours of a model's first material when it is drawn (Actor_DrawByKindF2): for kind 0 with unk4 1 the colours from D_007202E0 and D_007202F0, ... |
| `func_0065F590` | Online: keeps the server's answer to a pick-up (0xB4C) and the request it answers (0xB4D) for player n (counted from 1) |
| `Claim_ClearOwners` | Clears the tables of who owns each claim when a session starts (Game_InitSession) |
| `MotionEvents_00697BA0` | The lion's animation events (enemy kind 0x21, the lion in Wild Things): as each of its animations passes set frames, it plays footsteps, roars and other ... |
| `func_006F3020` | A crow's action: it picks its target, then runs its step |
| `func_006F4D00` | A crow's action: it runs its step only while it has a target |
| `func_006F4D40` | The crow's step 0xE (table D_0074EC50): the take-off, by piece: 0 begin (func_006F4DE0), 1 climb (func_006F4E50), 2 and 3 the next pieces, 4 thrown, 5 knocked ... |
| `func_006F5500` | The crow's step 0xF (table D_0074EC50): the same pieces as func_006F4D40 |
| `func_006F5A10` | A monster's action: it marks its slot and runs its step |
| `func_006F64C0` | A falling monster lands: once its timer is set and it has come down to its resting height (0xD40), its landing runs (func_005B29C0) and the timer is cleared |
| `func_006F6510` | A monster's action while it cannot be hit: flags set (4, and 0x201: players and partners do not aim at it), hit timer held, then its step runs |
| `func_006F6830` | A monster's action: runs its step |
| `func_006F6B80` | A monster's step (table D_0074ECD0, entry 3): it is hidden and kept out of play (off the floor, nothing can hit it, no one aims at it), its set marked hidden ... |
| `Enemy_GoAfterTarget` | Sends a monster that has a target after it (action 1, step 7), unless no wait runs and its interest in that person is under 250, when it goes on idling ... |
| `func_006F74C0` | Puts a monster in action 3 (hurt) at step 7 or 6, by a flag |
| `Vec3_Set` | Stores x, y and z in a three-number point |
| `func_006FC0C0` | A room job's first entry (table D_006D5E70, entry 0): the thing becomes kind 3 (variant 1), and the other gets reaction 5 (a script holds its controls) |
| `func_006FC0F0` | A room job (table D_006D5E70, entry 1), once: for job argument 0x1D or 0x1E it gives the character its stand spot (4550, 0, 7740 facing half a turn, or 4550, ... |
| `Job_WaitForBitsSetFlag` | A room job (table D_0074FDA0, entry 0): it clears the byte at 0x491192, waits until that byte has every bit of args[0], then sets event flag args[1] as ours ... |
| `func_006FD540` | A room job (table D_0074FDA0, entry 2): a camera shot |
| `func_006FD630` | A room job (table D_0074FDA0, entry 3): as func_006FD540, but at the end it sets event flag args[2] as ours and keeps the camera |
| `func_006FE890` | A monster's action (table D_0074FF30, entry 1): runs its step |
| `func_006FF600` | Works out how a monster turns to face a point: frames is its turn speed per frame (0x10000 is a full turn), the nearer way round; timer0 gets how many frames ... |
| `func_00700190` | A monster's action (table D_0074FF30, entry 7): runs its step |
| `func_00701A70` | A monster's action (table D_0074FF30, entry 3): it marks its slot and runs its step |
| `func_00703720` | An NPC's turn in the room's talk (Npc_StepConversationTurn); func_00703560 calls it |
| `func_00703730` | Does nothing; func_00703560 calls it |
| `func_007046C0` | A monster's action (table D_00750110, entry 1): runs its step |
| `func_00705060` | A monster's action (table D_00750110, entry 2): runs its step |
| `func_00705530` | As func_006FF600, a copy for another monster |
| `func_00707740` | A monster leaving by a door (Enemy_LeaveByDoorB): its set moves on along its route, it takes the route's next point, and goes through the link telling the ... |
| `func_00707EC0` | A monster's action (table D_00750110, entry 3): it marks its enemy set, clears its "told the others" byte and runs its step |
| `func_00708D00` | Answers 1 when the action a monster kept (slideAct[0]) is 1, 5 or 6 |

Drafts that do not match the game yet: `Scissortail_ReactToHit`, `interpolate_position_smooth`, `Vec3_BlendSpeedingUp`.

### [player_34_f2.c](player_34_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Code note (match): an identity inline, so that the divisor is read first, as in the original |
| `Char_ResetForRoomChange` | Resets an actor's per-room state when it changes rooms: clears its flags and speed, clears its twelve motion layers, clears the link words at 0xCF0 to 0xCF8 ... |
| `Player_LiftEnterUp` | A player's step: piece 0 enters state 0x1A (byte 0x54B) and falls into step 1, which starts motion 0x205D, blending over 6 frames unless it comes from motion ... |
| `Player_LiftEnterDown` | The same steps as Player_LiftEnterUp with motion 0x205E, asking Zone_CheckLiftFloor with 1 |
| `Player_DoorSlideOut` | A step: piece 0 enters state 0xD, piece 1 starts motion 0x204B and starts adding up the root motion's x, piece 2 adds each frame's move until the sum reaches ... |
| `Player_DoorExit` | The step for entering a door: piece 0 enters state 0xB, requests the room owner when the actor has the byte at 0xABA, remembers the door spot from the actor's ... |
| `Player_LiftArrive` | A step: piece 0 refreshes the actor's class, moves it to its saved position and starts the effect, piece 1 starts motion 0x205D or 0x205E by the action step ... |
| `Player_LiftWait` | A player's step: starts motion 0x205F (blending over 6 frames, or at once from motion 0x205C) and then plays it at the speed at 0xBC0 |
| `Char_PlayScriptedMotion` | A step: pieces 0 and 1 pick the motion by the action's step (0x48 or 0x49, the second possibly swapped for the value at 0xFF2 and with a random wait of 5 to ... |
| `Player_DoorEnter` | Action handler of a player going to a door: piece 0 keeps the spot at 0xABC and the heading at 0xAC8 and starts walking there, and steps go on until the player ... |
| `Player_DoorEnterQuick` | The step for leaving a door: on a motion change it restarts the action 1 step 0x4A; otherwise piece 0 remembers the door spot from the actor's members and ... |
| `Player_DropIntoWater` | The step for a door jump: piece 0 remembers the door spot and steps toward it; later steps start motion 0x1018, wait for it, fall until the actor reaches the ... |
| `Char_PlayConditionMotion` | A step: picks the motion from the table D_00728F40 by the byte at 0xBB3 and the actor's condition (column 3 while flag 8 is set), starts it and waits for the ... |
| `Player_DuckOrCrouchReact` | A step: piece 0 enters state 0x80 and clears the speed vector, piece 1 starts the motion reference D_0071E018; piece 2 jumps to step 3 (motion 0x307B) when the ... |
| `Enemy_InitFollower` | Start of an actor that belongs to an enemy of kind 0x40: builds its matrix, hides it, sets its defaults and takes the first active enemy of that kind as its ... |
| `Actor_ApplyScaledRootMove` | Moves the actor by its speed at 0x4E4, turned by its rotation, with only the height kept and scaled by 0xC58, times the factor at 0xF0 |
| `Enemy_CountActiveKind3F` | Counts the visible enemies of kind 0x3F that are in action 2, for an actor whose variant byte at 5 is 2; 0 for any other |
| `Enemy_SlideToSavedPos10` | The step that slides the actor to a saved place: piece 0 divides the move at 0xCC8 and the turn by 10 frames and starts motion 2; piece 1 applies them each ... |
| `Enemy_UpdateClassA` | State dispatcher: on the first step it shows the enemy at its type's size and sets its collision mask and its value from D_00720940; every frame it runs the ... |
| `Enemy_UpdateClassB` | The same state dispatcher for the state with the handlers at D_00720190; every frame it also raises flag 0x10 of the enemy's set and sets byte 0x32 to 0xFF ... |
| `Enemy_UpdateClassC` | The same state dispatcher for the state with the handlers at D_007201B0; it sets byte 0x32 to 0xFF once the health is gone and only sizes the enemy in steps 0 ... |
| `Enemy_DeathCollapse` | A dead monster's step: piece 0 clears its health and starts motion 0x13, turning it round when it came from motion 0x18; piece 1 starts motion 0x14 (variant 0) ... |
| `Boss_DeathUnderbelly` | A step: piece 0 clears the actor's health, marks its enemy set and, in room 0xA variant 0x20, puts the actor at its fixed spot and raises event flag 0x2E if we ... |
| `Enemy_Revive` | A step: piece 0 shows the actor, restores its full health, sends the action record and, when func_0065A7E0 accepts, starts motion 0xA, otherwise it skips to ... |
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
| `Enemy_SlideToSavedPos20B` | The same steps as Enemy_SlideToSavedPos10 over 20 frames, starting motion 7 through Enemy_SetMotion |
| `Enemy_ThreePartMotion` | The step of a fall: plays motions 0x11, 0x14 and 0x17 in turn and then goes to action 4, step 1 when its set's respawn byte is 1 (it comes back) and step 0 ... |
| `Enemy_UpdateBrain` | Runs the handler for the actor's current step, unless byte 0xD6B is 0 and it can pick a target: then func_00702300 may start the next action when func_006FEF60 ... |
| `Enemy_FindPlayerInSight` | Looks behind the actor: takes the position of the player at D_24B2C4 as its goal (0xC60) and returns the number of the first of the four players that the ... |
| `Enemy_SlideToSavedPos10B` | The same steps as Enemy_SlideToSavedPos10, starting motion 5 through func_00701F10 |
| `Enemy_SlideToSavedPos10C` | The same steps as Enemy_SlideToSavedPos10, starting motion 4 or 3 by byte 0xCE2 unless motion 0x6E or 0x6F already plays |
| `Enemy_SlideToSavedPos20C` | The same steps as Enemy_SlideToSavedPos10 over 20 frames, with the motion routines func_0070E6D0 and func_0070E890 |

### [player_36_f2.c](player_36_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Boss_UpdateTable1` | Runs the handler for the actor's current step; on the first tick it first sets the actor's alpha (0xCE7) to full and its 0x115 flag |
| `hold_actor_hidden_until_scene_ready` | Holds the actor hidden: piece 0 hides it, piece 1 ends the action when the scene flags ask for it, otherwise, once we own its room and the flag of its enemy ... |
| `update_pose_following_effect` | Render work that follows an actor's pose: it starts with a 60 tick pause, then shows only while the source actor is in action 1 step 0xB6 or 0x40 with motion ... |
| `Scissortail_AttackTarget` | While the actor has a target, plays motion 0x12 with a contact descriptor, waits for the animation (timed from a table) and then responds to the target |
| `Boss_UpdateTable2` | Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health left and, on the first tick, showing it ... |
| `play_category_motion_then_follow_up` | Starts a category motion chosen by the action's variant, waits for the animation to end, then switches to the follow-up action |
| `Scissortail_RecoilThenFall` | Plays reaction motion 0x21 and, when the animation ends, switches to action 4 step 0 |
| `Boss_UpdateTable3` | Runs the handler for the actor's current step after marking it when it has no health left and, on the first tick, showing it with full colour |
| `run_reaction_motion_steps` | Reaction action: piece 0 starts the motion (turning the actor a little when it was playing motion 0x23 or 0x24; an actor with no health left goes to step 2), ... |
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
| `Actor_CheckSpecialFloor` | Keeps the actor at or above its floor limit, finds the floor 500 units above its position down to it, and starts func_005B29C0 when it dropped through that ... |
| `func_006F6F10` | Chooses what the actor does about its target, as Crow_ChooseActionF2 does for the crow: keeps going (action 1, step 8) when the target is in a state it ... |
| `Enemy_EnterActionStep` | Saves the actor's action and step, enters a new action and step and sets its control value (0x20 in action 10, 1 otherwise) |
| `Job_SpawnFourEffects` | Starts effect 12 at four positions, giving each the job's first two values, then ends the job |
| `Motion_IsInHitWindow` | Returns 1 while motion 0x82 is between frame 0 and 28 or motion 0xD3 is between frame 150 and 168, otherwise 0 |
| `Npc_PickRouteSpot` | Samples a node's first route point, which it does not use, and updates the actor's record with a random descriptor index 0 to 7 |
| `func_00702220` | Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2C8) and counter (D_24B2D0): picks one of sixteen actions at random ... |
| `Npc_IsInSpecialMotion` | Tells whether the actor's motion at 0x1F2 is 0x6E, 0x6F or 0x70 and differs from the one at 0x212 |
| `Npc_ApplyBoneAngles` | Applies the actor's two stored angle triples (at 0xD2C and 0xD3E) to model nodes (the first to the node at 0xD3D and to node 4, the second to the node at ... |
| `func_007037C0` | Runs the handler for the NPC's current phase (four phases) |
| `Npc_UpdateBrainA` | Runs the handler of the actor's current step; while the byte at 0xD6B is 0 and it finds a target it goes to Thanatos_PickAttackSecondCopy or func_007086A0 ... |
| `Npc_UpdateBrainB` | Follows the actor's target: with no target runs func_00708430; when the target gate admits it hands over to Thanatos_PickAttackSecondCopy; otherwise runs the ... |
| `func_00705AA0` | 1 when the target in D_24B2EC should be dropped: a player or NPC who is out of the game, has bit 0x400 or 8 of 0xBB8 set or is in motion kind 0xA; any other ... |
| `func_007086A0` | Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2F0) and counter (D_24B2F8): picks one of sixteen actions at random ... |
| `Npc_IsInSpecialMotion2` | Same test as Npc_IsInSpecialMotion, for another kind's table |
| `Npc_TickLoopTimer` | Counts the frames in which Player_OwnsActorRoom holds and after 30 of them sets byte 0xC54 to 0x47 and starts again |
| `Npc_ApplyBoneAngles2` | Same as Npc_ApplyBoneAngles, for another kind |
| `Actor_PlayThenHide` | Piece 0 sets the x and z scales to 1.0 and calls func_00709C60, piece 1 runs func_00709E40, any other piece hides the actor |
| `Enemy_FindLinkedKinds` | Looks up the first live actors of kind 0xF and 0x2A in the actor list and links them at 0xD38 and 0xD3C when not linked yet |
| `func_0070F8F0` | Whether, in motion 0 or 1, neither linked actor (kinds 0xF and 0x2A) is in motion 1 or 2 (a missing one counts as not) |
| `Enemy_CheckDeathOrHit` | Switches the actor to action 4 (step 2 when it has no health left, step 0 when func_0070FC40 allows); returns 1 when it switched |
| `func_0070FDC0` | Wakes the first live actor of kind 0x3E whose unk4 is id: one frame less on its timer than this one, its angles cleared and, when byte 0xC56 names a player in ... |

### [player_37_f2.c](player_37_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_StartMotion1` | Starts motion 1, then sends the actor to action 1, step 9 when the animation ends |
| `Enemy_WaitThenFinish` | Starts motion 0 and counts down the actor's wait, then runs its next step |
| `Enemy_StartMotionC` | Starts motion 0xC, then sends the actor to action 1, step 6 when the animation ends |
| `Enemy_GetUpFromKnockdown` | Starts motion 0x15 and clears the actor's counter, then runs its next step when the animation ends |
| `init_actor_frame_counts` | In piece 0 sets the byte at 0xCE5 to 30 and the timer at 0x12 to half a second (15 or 30 frames, by the 30-frames option); always returns 0 |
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
| `Enemy_FloatUp` | Slides the actor up to a height limit while its rotation eases back, then moves to action 5, step 3 |
| `Enemy_LoopMotion15` | Plays motion 0x15 on the actor and restarts it when told to |
| `Enemy_AppearAndSpin` | Keeps the actor hidden until its record is active, then shows it, starts motion 7 and turns it each frame |
| `Enemy_PickNextIdleStep` | Saves the actor's action and picks the next step of action 1: one of the other two in its D_0074ECE0 row (by unkB9F), or 9 when the step was 7 or more |
| `Enemy_NoOpCheck` | Reads the enemy's step when it has a target and is in action 1; nothing uses it |
| `Enemy_InitStepTimer` | The same timer set-up for the other actor kind |
| `Enemy_EnterDamageStep` | Puts the actor in action 3 and picks its step from the given kind and whether it has a flag set |
| `func_007036D0` | Sets the actor's mode to 2 and its first state byte to 1 |
| `Npc_RunTalk` | Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change |
| `func_007039B0` | Sets flag 0x4000 on the actor and clears bit 0 of its control value, then runs the next step when the actor is idle |
| `Enemy_PlayThenFinish` | Starts motion 0 and counts down the actor's wait, then runs its next step |
| `Enemy_SetMotion` | Starts animation "motion" for an enemy from frame "start", unless it already plays that one |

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
| `Char_AlignAction30ToGoal` | Written this way so it rebuilds the original exactly; the game plays the same |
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
| `func_006FCFF0` | A scripted job that raises an event flag once enough time has passed in the scenario |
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
| `actor_action_one_states21_22_motion` | Action 1's steps 0x21 and 0x22 (File 2's step table jtbl_006DED10): the character plays a list of animations one after another (step 0x21 the list D_006DF0A0, ... |
| `func_00703840` | Moves an NPC's talk on to its next phase (unk1168 counts the phases) and clears three of its talk bytes (0xFEC, 0xFEE, 0xFEF; what they hold is not known yet) |
| `Npc_StartConversation` | Phase 0 of an NPC's talk: sets the NPC's flag 0x4000 and puts it in state 0; once the world flag 0x400 (word 1) is set, it goes on to phase 1 and saves where ... |
| `func_007038F0` | Phase 1 of an NPC's talk: makes the NPC safe from every hit, sets its value 0xFF0 to 0x65B (not known yet) and its health to 2, puts it in state 8, then goes ... |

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
| `actor_action_one_step56_door` | Walks the actor to its door spot and plays motion 0x1016, then goes to step 0x4A. It is action 1's step 0x56 (File 1's step table D_006DED10) |
| `actor_action_one_step57_door3` | Walks the actor to its door spot (way 3) and plays motion 0x1017, then returns to idle |
| `actor_action_one_step58_vertical` | Walks to the door spot and plays a drop (motion 0x1018) until the actor reaches the floor, then lands with a footstep, a splash and motion 0x1019 |
| `actor_action_one_step59_motion101a` | Stops the actor and plays motion 0x101A with a short guard time, then goes to step 0x4A. It is action 1's step 0x59 (File 1's step table D_006DED10 and File ... |
| `actor_action_one_step5a_halfturn` | Plays motion 0x101B, turns the actor round, plays 0x101C, then goes to step 0x4A. It is action 1's step 0x5A (File 1's step table D_006DED10 and File 2's ... |
| `Player_ConditionChangeMotion` | Plays the motion that changes the actor's look from its last health condition to its present one (table D_006E77B0), or returns to idle |
| `Net_SendFlagWord` | A flag word change of gRoomState (row, bit, on, col) told to the others (online) |
| `classify_timed_claim_slot_against_local` | Mark i's state for us: 0 ours (online, only when its value is up to date), else 2 when gClaimTimes has it, 1 when not |

Drafts that do not match the game yet: `Net_RecvFlagMsg`.

### [player_following_effects.c](player_following_effects.c)

| Function | What it does |
|---|---|
| `Effect_NewFollowing` | Makes a following effect of number b (Effect_StepFollowing picks its update by the number) that follows target |
| `Effect_SpawnRoom14Followers` | In the scenario "Outbreak", room 0x14, with at least 8 effects free: makes the seven following effects 1 to 7 (stopping when one cannot be made) |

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
| `Npc_NewWithOptionalAttachment` | Makes an extra person of model kind `kind`: takes a free NPC record (from the back of the pool), gives it the kind's health, size and motions from ... |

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
| `Player_ResetProgress` | Resets one player character for a new game: its chance of a critical hit from its character's table (D_00712280), its virus gauge to 0, two values at 0xD28 and ... |
| `initialize_or_restore_actor_slot_models` | Sets up a player character as character `kind` when its model is loaded (model_loading.c): what the player sees is the character standing in the room with its ... |
| `Player_SetHealthClass` | Works out a person's condition, the word the status screen shows: status bit 8 (dying) gives 3; status bit 2 (poisoned) gives DANGER; else the health in ... |

### [player_near_misses_f2.c](player_near_misses_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Session_SendPlayerNotice` | Sends the 5-byte message (id, 8, local player, 0, local player) with command 6 |
| `func_006FFC20` | Returns 0 while the player record in D_24B2C4 is in play and not busy, else 1; for a record whose type is not 0 or 1, 1 when the actor's byte at 0xC4A is 0 |
| `func_006FFCC0` | Returns 1 when the player record in D_24B2C4 is in play and not busy, or the actor's byte at 0xC4A when that record's type is not 0 or 1 |
| `func_00705B40` | Returns 1 when the player record in D_24B2EC is in play and not busy, or the actor's byte at 0xC4A when that record's type is not 0 or 1 |
| `Enemy_StepAction` | Moves the actor toward its target when one is picked, otherwise runs the handler for its current phase |
| `Enemy_StepLunge` | Written this way so it rebuilds the original exactly; the game plays the same |

Drafts that do not match the game yet: `func_00661020`.

### [player_npc_hold_phases_f1.c](player_npc_hold_phases_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_random_motion_c_variant` | A computer-run person finds whoever it is looking for and makes one of four moves towards them, picked at random |
| `Npc_WaitForCharacterWithin300` | A computer-run person waits until someone it is looking for comes within 300 units, moves at them, then waits again |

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
| `Char_ClearPlayerTable` | Empties the table of the eight player characters (gPlayers) when a game starts |
| `NpcPool_Clear` | Empties the pool of ten NPC records (gNpcPool) and puts every record on the free list, so the room can hand them out again |
| `Npc_ClearPersistentTable` | Empties the 64 NPC records that last for the whole game (gNpcRecords) when a game starts |
| `func_00651E10` | Empties one of the ten words of D_003614C0, or all ten when i is 0xFF (what they hold is not known yet) |
| `Room_ClearActorRegistry` | Empties the room marks (D_0070F8B0, 0x848 bytes: the mark of each person or monster in the room, read in player_4.c) when a new game is set up (func_005BA2B0, ... |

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
| `Actor_UpdateActiveBank` | While a message plays (gGame.msgPlaying), moves on each of the 16 actors in the bank at D_00360104 that is in use (each 0x11A0 bytes): its matrix and the ... |
| `Player_StartAction1StepCFAndTell` | Reaction slot 0x1A: starts action 1, step 0xCF and tells the other machines (message kind 3, the door message) |
| `Player_StartAction1StepCEAndTell` | Reaction slot 0x1B: starts action 1, step 0xCE and tells the other machines (message kind 3, the door message) |
| `Player_StartStepCDOnLeftReleased` | The control check of step 0xD0 (moving sideways one way): letting go of CTRL_RIGHT (8) goes back to step 0xCD. Answers 1 when it did |
| `Player_StartStepCDOnRightReleased` | The control check of step 0xD1 (moving sideways the other way): letting go of CTRL_LEFT (4) goes back to step 0xCD. Answers 1 when it did |
| `initialize_numeric_action27_contact` | Step 0xCD: the character holds the stance of the sideways moves (motionKind 0x27; animation entry 0 of D_006D57D0), playing it on a loop |
| `Char_StepSideRoll` | Moves the character sideways from the stance of step 0xCD: step 0xD0 one way, 0xD1 the other (animation entries 3 and 4 of D_006D57D0) |
| `play_d2_d3_recovery_motion` | Steps 0xD2 and 0xD3, after a sideways move stopped (Char_StepSideRoll): plays animation entry 5 or 6 of D_006D57D0, then turns a quarter turn (0x4000) to that ... |
| `Effect_SpawnRoom17Scrollers` | In the scenario "Outbreak", room 0x17, makes eight scrolling effects (scroll_room_work_effect), one per place of D_006D5890, when at least eight effects are ... |
| `scroll_room_work_effect` | One of room 0x17's scrolling effects (Effect_SpawnRoom17Scrollers): it starts at its place of D_006D5890 and moves along z by D_00239DB4 game units a frame; ... |
| `Player_StartAction1StepB9Mash60` | Reaction slot 0x2A: starts action 1, step 0xB9 with a button-mash count (struggle) of 60 |
| `Player_StartAction1StepBEAndTell` | Reaction slot 0x13: starts action 1, step 0xBE (the timed button press) and tells the other machines (message kind 3) |
| `Player_StartAction1StepC2AndTell` | Reaction slot 0x14: starts action 1, step 0xC2 and tells the other machines (message kind 3) |
| `Player_StartAction1StepC3AndTell` | Reaction slot 0x15: starts action 1, step 0xC3 and tells the other machines (message kind 3) |
| `func_00558920` | The empty control check of action 1, step 0xB9 (D_006DDB30): answers 0 |
| `func_00558A40` | The empty control check of action 1, step 0xBC (D_006DDB30): answers 0 |
| `func_00558A50` | The empty control check of action 1, step 0xBD (D_006DDB30): answers 0 |
| `func_00558BE0` | The empty control check of action 1, step 0xBF (D_006DDB30): answers 0 |
| `func_00558BF0` | The empty control check of action 1, step 0xC0 (D_006DDB30): answers 0 |
| `func_00558C00` | The empty control check of action 1, step 0xC1 (D_006DDB30): answers 0 |
| `func_00558C10` | The empty control check of action 1, step 0xC2 (D_006DDB30): answers 0 |
| `func_00558D00` | The empty control check of action 1, step 0xC4 (D_006DDB30): answers 0 |
| `func_00558E50` | The empty control check of action 1, step 0xC6 (D_006DDB30): answers 0 |
| `func_00558E60` | The empty control check of action 1, step 0xC7 (D_006DDB30): answers 0 |
| `func_00559000` | The empty control check of action 1, step 0xC9 (D_006DDB30): answers 0 |
| `func_00559010` | The empty control check of action 1, step 0xCA (D_006DDB30): answers 0 |
| `play_hidden_flag_action30` | Step 0xC0: plays the scripted animation D_006D5960 (motionKind 0x30) with no shadow, nothing able to hit it, then goes on to step 0xC8 |
| `delay_action3d_motion` | Step 0xC4: waits D_0023A7F8 frames, plays the animation D_006D5980 (motionKind 0x3D) with no shadow and nothing able to hit it, then ends the interaction job ... |
| `play_ba0_flagged_action30` | Step 0xC6: plays the animation D_006D5988 (motionKind 0x30, blend 20 frames) with no shadow and nothing able to hit it, then ends the interaction job for this ... |
| `Enemy_StartMotionOnAllTracks` | Starts animation `motion` of the actor's own set (motions[2]) on every layer, from frame `start`, blending over `blend` frames |
| `Model_SetBoneAngles` | Sets one bone of the model (by number) to three angles (0x10000 a full turn): how a head, a neck or a body part is turned by code instead of by the animation ... |
| `tick_track_frame` | Moves one animation layer on by `speed` frames (twice as far at 30 frames a second) and poses the model at the frame it reaches |
| `Char_StartMotionOnTrack` | Starts animation `motion` of the character's own set (motions[2]) on layer `layer`, from frame `start`. The Regis Licker's tongue attack uses it ... |
| `Char_LookUpMotionVariant` | Looks up an animation's variant in the character's own set (motions[2]); pick_random_available_motion calls it |
| `Items_UpdateAll` | Moves on every item object in the room (the list from gLastItemObj), once a frame, and rebuilds the room's grid collision when one of them asked for it ... |
| `actor_action_one_ce2_f80_transition` | The control check of action 1 steps 0x13, 0x14, 0x47 and 0x62 (D_006DDB30): once the animation has passed its mark 0x80 (motionPassed), any held button but ... |
| `Char_DropHeldAndSetFlag400` | Sets status bit 0x400 (File 2 0x10) and drops what the character holds |
| `set_status_bit_or_start_poison` | Gives the character bleeding (mode 1, status bit 1) or poison (mode 2, status bit 2): poison ticks every 60 frames (poisonTick) and lasts a random 2400 to 8999 ... |
| `Char_SetFormAndCostume` | Sets the character (which person) and its form, with costume 0 and a shadow |
| `get_actor_d90_unsigned_halfword` | The frames left of the character's online move (pushTime); Char_ReceiveUpdate reads it |
| `Char_GetHitterIndex` | Who hit the character: the owner's number (hitterOwnerIndex) when the hitter had an owner (a shot's shooter), else the hitter's own number |
| `clear_actor_ba0_bit_80000` | Clears status bit 0x80000 (STATUS_PAIRED: one of a pair); Char_TakePendingHit calls it, so a hit ends a pair |
| `Npc_FindInUseByModel` | The computer character in use whose model number (npcModel) is `id`, or NULL. Online messages name computer characters this way (Char_SendUpdate, ... |
| `clear_nonnull_class_zero_actor_d28_word` | For a player character, clears its count at 0xD28 (unkD28); Char_TakePendingHit calls it when a hit lands |
| `Char_ClassifyByteBCD` | In motionKind 0x80, the mode at byte 0xBCD (unkBCA[3]) turned into 1 to 3 (0 is 1, 1 is 2, 2 is 3); otherwise 0 |
| `Virus_PointsForLevel` | The virus points at which the character's gauge reaches band 0 to 3 (0, 50, 80 and 90 percent of its gauge) |
| `Char_ClearTransientCommand` | Clears status bit 0x200000 |
| `actor_dispatch_noop` | Does nothing: the empty entry of the action tables (D_006DEC90 rows 0, 4, 6 to 12; jtbl_006DECD0 rows 8 to 13) |
| `actor_action_one_step0c_secondary_noop` | Does nothing: action 1 steps 0xC to 0xE in File 1's step table |
| `actor_action_one_step19_secondary_noop` | Does nothing: action 1 step 0x19 in File 1's step table |
| `actor_action_one_step1f_secondary_noop` | Does nothing: action 1 step 0x1F in File 1's step table |
| `Char_StepDoorMotion` | Gets the character to a spot by a door or room part, then plays that door's animation (D_006E78F0 by doorAction) |
| `Char_HideAtAction1Step30` | Step 0x30: the character stays where it is, not drawn and not able to be hit (motionKind 0x18) |
| `actor_action_one_step32_noop` | Does nothing: action 1 step 0x32 in File 1's step table |
| `actor_action_two_step11` | Action 2, step 0x11: levels the gun (aim pitch 0), plays the animation D_0023AC60 (motionKind 0x80), then stands |
| `Char_StepScriptedMotionAtStep23` | Plays the cutscene's scripted animation (Char_StepScriptedMotion) while the character is in step 0x23 |
| `Char_MotionSpeedFactor` | The scripted animation's speed: 1, or a half while unkB40 is set |
| `Char_BlendTimeFactor` | The scripted animation's blend time factor: 1, or 2 while unkB40 is set |
| `clear_room_queue_counts` | Empties the two queues of room-mark messages (D_0070F8B0: the queued messages and the owner changes) that Claim_SendChanges sends |
| `Char_EnterDownOrDead` | A player whose health has run out goes down: status bits 8, 0x10 and 0x20 are cleared and 0x80 goes on, deathWait (frames before it falls for good) is set to ... |

Drafts that do not match the game yet: `choose_step_3_or_4_by_chance_or_frames`.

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

### [push_walk_steps.c](push_walk_steps.c)

| Function | What it does |
|---|---|
| `Char_ChoosePushStep` | Picks the walking step that fits how fast another machine's character is being moved to its place (pushStep, game units a frame) and turned (pushTurn, a frame; ... |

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
| `Char_ReceiveUpdate` | Takes over a message another machine sent about its player, number `from` (1 to 4), or a computer character it runs |

### [recovery_prompt_f1.c](recovery_prompt_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RollRoomPairFlags` | Rolls a new game's random flags, so each play differs: player flags args[1] and args[2] are each set at random (one chance in two), then one of flags 0x40 to ... |
| `Room_StartPairCurveOnce` | The first time room pair (room, other) is used in the current room: raises the pair's event flag (0x60 plus its number in D_006D5240), starts its model's curve ... |
| `Job_AskThenRecoverPlayer` | The script asks this machine's player a question (args[1]); one answer (step 2) cures the poison (Char_Recover 3) and shows text args[2] for 60 frames (one ... |

### [reload_steps.c](reload_steps.c)

| Function | What it does |
|---|---|
| `Char_StepCombineItems` | Loads one item with another, both picked on the item screen (loadItem, loadWith; action 1, step 0x40) |
| `Char_StepReload` | Loads the weapon in hand (action 1, steps 0x38, 0x3E and 0x3F) from what the character carries: a whole magazine if it has one, else round by round, with the ... |

### [scripted_actor_motion.c](scripted_actor_motion.c)

| Function | What it does |
|---|---|
| `Char_StepScriptedMotion` | Plays a cutscene's scripted animation: starts it in the first frame, then moves it on each frame; a second-layer animation the script asked for (pendingTrack) ... |

### [send_char_update.c](send_char_update.c)

| Function | What it does |
|---|---|
| `Char_SendUpdate` | Tells the other machines something about a character this machine runs: this machine's own player, or a computer character marked as run here (status bit ... |

### [shoulder_partner.c](shoulder_partner.c)

| Function | What it does |
|---|---|
| `Char_ShoulderPartner` | Takes a partner on the shoulder: waits for the partner, steps beside it while both turn, plays the animations that put the partner's arm over the character's ... |

### [step_to_door_spot.c](step_to_door_spot.c)

| Function | What it does |
|---|---|
| `turn_left` | How far a character still has to turn to reach moveHeading (0x10000 is a full turn) |
| `Char_StepToDoorSpot` | Brings a character to the spot (moveStart) and heading (moveHeading) from which it works a door, a little each call |

### [surface_change_and_knock_down_f2.c](surface_change_and_knock_down_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_SwapWadingWalkF2` | Swaps a character's walking step when it walks from dry floor into deep water, or out of it |
| `Char_KnockDownF2` | Knocks a character down (File 2): it ends up lying on the ground and, with health left, gets up through the hurt action |

### [turn_timer.c](turn_timer.c)

Made by `tools/signs.py`.
