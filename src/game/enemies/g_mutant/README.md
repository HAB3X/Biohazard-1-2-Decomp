# G mutant

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **g mutant**

**This folder:** The G mutant (enemy type 29): its moves, and how long it waits before the next one.

## How it works

- **In the game:** the G mutant walks, strikes, staggers from heavy hits, and lets loose smaller creatures (enemy type 30) that wait in the room.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. When it picks its next move it waits one of eight times picked at random, from 10 down to 3 seconds. Its flesh swells and shrinks joint by joint (`g_mutant_swell_joints.c`).
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_timers.c](action_timers.c)

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GMutant_DeathSequence` | Action 4: the G mutant dies |

### [g_mutant.c](g_mutant.c)

| Function | What it does |
|---|---|
| `GMutant_IsOneWaiting` | Tells whether a type 30 enemy waits in the room, hidden (action 5) |
| `GMutant_MoveWaitingOne` | Lets loose the first waiting type 30 enemy: it gets hidden step 1 (the step of its hiding action it waits in, plus one), a place, a heading and a timer before ... |
| `GMutant_IdleIfNotRoomOwner` | When this machine does not run the G mutant's room, it just stands (action 1, step 0); the machine that runs the room picks its moves and sends them |
| `GMutant_Move` | Action 1, moving: its attack does not hurt |
| `GMutant_StandStep` | Action 1, step 0: the G mutant stands (animation 0) to its end, then takes the next move of its pattern |
| `GMutant_WalkStep` | Action 1, step 3: as GMutant_StandStep, but it walks (animation 1), played at the animation speed all enemies share (one value the game keeps; what sets it is ... |
| `GMutant_WalkStepFlagSpeed` | Action 1, step 4: as GMutant_WalkStep, but the animation plays at speed 1 while the shared enemy animation speed is 1 or more, and stands still while it is ... |
| `GMutant_GetStaggerBlendFrames` | How many frames a change of animation may blend over, from where the G mutant is in its animation now: 10 at the open moments of its two long animations 0x6E ... |
| `GMutant_Attack` | Action 2, attacking: runs the step it is in, from its list of attack steps |
| `GMutant_PlayMotion7Step` | Plays animation 7, a strike (its body can hurt you while it plays), at the shared enemy animation speed, then takes the next move of its pattern (in action 1) ... |
| `GMutant_PlayMotion6Step` | Plays animation 6 at the shared enemy animation speed, then chooses its next action |
| `GMutant_Dead` | Action 4, dead: nothing can hit it, its body does not hurt, players' aim and partners skip it; it runs the step it is in, and about once a second it tells the ... |
| `GMutant_NextStaggerMotion` | While a hit is waiting to be shown and it plays one of its two reaction animations, show the hit and start the next of eight reaction animations for the side ... |
| `GMutant_StepPatternCursor` | Moves the G mutant's pattern on a move |
| `GMutant_LookBehind` | Looks behind the G mutant for a player: it turns its heading half round for the test, looks at the four players in turn (a view 0x5550 wide, about 120 degrees, ... |
| `GMutant_GetKeepChanceFromHealth` | The chance, in percent, that a pattern keeps move 5 or 6, from the G mutant's share of health left: its health (as a percentage) is counted down through a ... |
| `GMutant_IsInStaggerMotion` | Tells whether the G mutant plays one of its two reaction animations (two animation numbers kept in the game's data; which reactions they are is not known yet) |

### [g_mutant_f1.c](g_mutant_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Hands back the number it is given |
| `GMutant_MoveStep5` | Action 1, step 5: the G mutant strikes while it walks |
| `GMutant_AttackStrike` | Action 2, step 1: the G mutant strikes at its target (animation 8, its body able to hurt), then takes the next move of its pattern or chooses its next action |
| `GMutant_Hurt` | Action 3, hurt: its body does not hurt, its enemy set is marked as hurt for this frame (a mark kept beside the set's dead mark, cleared every frame before the ... |
| `GMutant_FollowStep2` | Action 5, step 2: as GMutant_MoveStep5, while it follows its target: it chases along its route until it may change animation, then strikes (animation 8) |
| `Enemy_MoveByMotion` | Moves an enemy by the distance its animation moves it this frame, turned the way it faces and stretched by its size (unless its "unscaled" move mark, mark 8, ... |
| `GMutant_SendAction` | Online, sends the message the G mutant noted this frame (the message number its steps set, such as 65 for a strike) to the other players' machines |
| `GMutant_GlideTestReturnsZero` | The test that would let the G mutant glide to a place another machine sent |
| `GMutant_StartGlide` | Starts action 6, the glide to the place another machine sent |

### [g_mutant_f2.c](g_mutant_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Hands back the number it is given |
| `GMutant_MoveStep5` | Action 1, step 5: the G mutant strikes while it walks |
| `GMutant_AttackStrike` | Action 2, step 1: the G mutant strikes at its target (animation 8, its body able to hurt), then takes the next move of its pattern or chooses its next action |
| `GMutant_Hurt` | Action 3, hurt: its body does not hurt, its enemy set is marked as hurt for this frame (a mark kept beside the set's dead mark, cleared every frame before the ... |
| `GMutant_Stagger` | Action 3, step 4: the G mutant is held back by hits |
| `GMutant_FollowTarget` | Action 5, following: where it walks to, then the step it is in |
| `GMutant_FollowStep2` | Action 5, step 2: as GMutant_MoveStep5, while it follows its target: it chases along its route until it may change animation, then strikes (animation 8) |
| `Enemy_MoveByMotion` | Moves an enemy by the distance its animation moves it this frame, turned the way it faces and stretched by its size (unless its "unscaled" move mark, mark 8, ... |
| `GMutant_SendAction` | Online, sends the message the G mutant noted this frame (the message number its steps set, such as 65 for a strike) to the other players' machines |
| `GMutant_CanGlideToSentPose` | Tells whether the G mutant should glide to the place another machine sent: yes when the place is less than 500 game units away (it also notes whether the place ... |
| `GMutant_GlideTestReturnsZero` | The test that would let the G mutant glide to a place another machine sent |
| `GMutant_StartGlide` | Starts action 6, the glide to the place another machine sent |

### [g_mutant_choose_next.c](g_mutant_choose_next.c)

| Function | What it does |
|---|---|
| `GMutant_ChooseNext` | The G mutant chooses its next action |
| `GMutant_SyncSecondTrack` | Keeps the G mutant's second animation layer on the same animation as the first |
| `GMutant_CanAct` | Tells whether this machine may move the G mutant now: nothing waits to be sent to the other players' machines, and, online, this machine runs the room it is in |

### [g_mutant_hit_effect_f2.c](g_mutant_hit_effect_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GMutant_RunHitEffect` | Runs the effect of the hit the G mutant took (blood, sparks and the like, from the list of hit effects; 0x1D is its enemy type, 29), then sets back to 0 a ... |

### [g_mutant_hurt_and_glide_f1.c](g_mutant_hurt_and_glide_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Hands back the number it is given |
| `GMutant_Flinch` | Action 3, step 0: the G mutant flinches from a hit with one of eight animations, taken in turn from the list for the side it was hit on, then chooses its next ... |
| `GMutant_HurtHard` | Action 3, step 1: a harder hit |
| `GMutant_StartFollowPattern` | Starts action 5, following its target, at the next move of its follow pattern (four patterns of moves in a table) |
| `GMutant_GlideToSentPose` | Action 6: the G mutant glides for 20 frames (two thirds of a second) to the place and heading another player's machine sent (animation 3 when it is far, else ... |

### [g_mutant_hurt_and_glide_f2.c](g_mutant_hurt_and_glide_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Hands back the number it is given |
| `GMutant_Flinch` | Action 3, step 0: the G mutant flinches from a hit with one of eight animations, taken in turn from the list for the side it was hit on, then chooses its next ... |
| `GMutant_HurtHard` | Action 3, step 1: a harder hit |
| `GMutant_DieBySide` | Action 4, every step but 1: the G mutant dies |
| `GMutant_Die` | Action 4, step 1: the G mutant dies |
| `GMutant_StartFollowPattern` | Starts action 5, following its target, at the next move of its follow pattern (four patterns of moves in a table) |
| `GMutant_GlideToSentPose` | Action 6: the G mutant glides for 20 frames (two thirds of a second) to the place and heading another player's machine sent (animation 3 when it is far, else ... |

### [g_mutant_pattern_choice.c](g_mutant_pattern_choice.c)

| Function | What it does |
|---|---|
| `GMutant_SetMotion` | Start one of the G mutant's animations: each of its animation layers is first set to the animation set its variation uses (a table gives one animation set for ... |
| `GMutant_SwayHitParts` | Sways up to two of the G mutant's parts after a hit: each leans away from where the hit came from, by as much as its row of D_006E0580 allows, and comes ... |
| `GMutant_RunHitEffect` | Runs the effect of the hit the G mutant took (from the list of hit effects; 0x1D is its enemy type, 29), calls effect_family_noop (which does nothing), and ... |
| `GMutant_StartNextPatternStep` | The G mutant takes the next move of its pattern (a table of four patterns; each row lists moves such as stand and walk) |
| `GMutant_IsInDeathRouteStep` | Tells whether the G mutant is in step 2 at piece 2 or 3, or in step 4 at piece 0 or 1, whatever its action |

### [g_mutant_set_motion_f2.c](g_mutant_set_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GMutant_SetMotion` | Start one of the G mutant's animations |

### [g_mutant_stagger_and_follow_f1.c](g_mutant_stagger_and_follow_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GMutant_Stagger` | Action 3, step 4: the G mutant is held back by hits |
| `GMutant_Die` | Action 4, step 1: the G mutant dies |
| `GMutant_FollowTarget` | Action 5, following: where it walks to, then the step it is in |
| `GMutant_CanGlideToSentPose` | Tells whether the G mutant should glide to the place another machine sent: yes when the place is less than 500 game units away (it also notes whether the place ... |

### [g_mutant_swell_joints.c](g_mutant_swell_joints.c)

| Function | What it does |
|---|---|
| `GMutant_SwellJoint` | Moves one joint's swelling on by a frame and stretches its bone to match |

### [g_mutant_update_f1.c](g_mutant_update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GMutant_Update` | Runs the G-Mutant for a frame: how far its target is, a hit, its action, the parts a hit pushed, the swelling of its joints, the G-Larva it brings in from time ... |

### [g_mutant_update_f2.c](g_mutant_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `part_of` | A bone of a model |
| `GMutant_SwayHitParts` | Lets the two parts that were hit give way to the blow and come back |
| `GMutant_Update` | Runs it for a frame: its target, a hit, its action, its joints, the small ones it throws, its sounds, and what it tells the others |

### [hit_shapes.c](hit_shapes.c)

### [joint_scale.c](joint_scale.c)

### [knockbacks.c](knockbacks.c)

### [motion_data.c](motion_data.c)

### [motion_data_f1.c](motion_data_f1.c)

**File 1 only.**

### [motion_data_f2.c](motion_data_f2.c)

**File 2 only.**

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `GMutant_Init` | Action 0: set up the G mutant as it is placed in the room |
| `GMutant_HeavyHitSequence` | Action 3, steps 2 and 6: a heavy hit |
| `GMutant_WalkAlongRoute` | Action 1, steps 1 and 2: the G mutant moves (animation 2 in step 1, animation 3 in step 2) from route point to route point towards its goal, turning towards ... |
| `GMutant_ChaseAlongRoute` | Action 5, steps 0 and 1: the G mutant follows its target from route point to route point |
| `GMutant_StaggerSequence` | Action 3, step 3: the G mutant staggers |
| `GMutant_TakeHit` | The G mutant takes a hit |
| `GMutant_RunPendingCues` | Runs the G mutant's waiting hit cues |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
