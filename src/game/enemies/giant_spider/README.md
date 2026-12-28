# Giant spider

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **giant spider**

**This folder:** The giant spider (enemy type 7): it walks on floors, walls and ceilings, attacks, spits, leaps and drops down.

## How it works

- **In the game:** the giant spider walks on floors, walls and ceilings, spits, leaps and drops down on its target.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Its posture is 0 on the floor, 1 on a wall, 2 on the ceiling; `surface.c` keeps it on the surface it clings to.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [docs/enemies/giant_spider.md](../../../../docs/enemies/giant_spider.md), [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [giant_spider.c](giant_spider.c)

| Function | What it does |
|---|---|
| `GiantSpider_IdleStep` | Action 1, step 0: the spider sits still in its idle motion (motion 0) |
| `GiantSpider_TurnInPlaceStep` | Action 1, step 2: the spider turns on the spot to the side picked at random (act[3], see GiantSpider_RollTurnSide), 0xCC a 60th of a second (about 1.1 ... |
| `GiantSpider_DropToFloor` | Action 1, step 6: the spider lets go of the ceiling or wall and drops to the floor, then chooses what to do next, or dies (action 4, step 5) when it has no ... |
| `restore_surface_action` | Gets the spider back to the step it was in before a turn onto another surface: restores the saved step (from act[3]) at its piece 1, with the walking or ... |
| `GiantSpider_TurnOntoSurface` | Action 1, step 7: the spider climbs round onto another surface, then goes back to what it was doing, now on the new surface |
| `GiantSpider_SlideBackStep` | Action 1, step 8: online, the spider glides to the position and heading another player's machine sent for it, over 20 frames (0x14: two thirds of a second at ... |
| `GiantSpider_Attack` | Action 2, attacking: runs the attack step the spider is in, from jtbl_006FD110 (its list of attack steps): 0 spit (GiantSpider_SpitStep), 1 leap at the target ... |
| `GiantSpider_SpitStep` | Action 2, step 0: while it has a target, the spider plays its spit motion (9) and at animation frame 16 spits a shot at the target; when the motion ends it ... |
| `GiantSpider_LeapAtTargetStep` | Action 2, step 1: the spider leaps at its target |
| `GiantSpider_SpitSlowStep` | Action 2, step 2: the spider's slower spit, from the ceiling: its other spit motion (0xB), the shot at animation frame 30 from the offset D_006FD168 (0, 20, ... |
| `prepare_drop` | Starts the fall of a drop from a surface: no floor holds it, it now counts as on the floor (posture 0) and it turns away from the surface it left ... |
| `tick_drop` | One frame of a drop's fall: it falls faster each frame until the time GiantSpider_SetFallTimer worked out runs out, then it is on its floor and plays the ... |
| `finish_drop` | The end of a drop: when the landing motion ends it goes to action 4, step 1 (get up) alive, else step 2 (die) |
| `GiantSpider_JumpOffSurfaceStep` | Action 3, step 1: the spider is knocked off its wall or ceiling: it jumps off in an arc (motion 25), hangs for a moment, falls (motion 26) and lands (motion ... |
| `GiantSpider_Drop` | Action 3, step 2: the spider drops off its wall or ceiling: it lets go (motion 22), falls from a start of 10 game units a frame downward, faster each frame ... |
| `GiantSpider_StartRandomIdle` | Starts action 1 at a random step: 0 idle, 1 walk about or 2 turn on the spot (only 0 or 1 straight after turning), with its timers, and sends its state online ... |
| `GiantSpider_ChooseAction` | The giant spider picks its next move from the distance and angle of its target and the surface it clings to |
| `GiantSpider_RollTurnSide` | In action 1, step 2, picks at random which way it turns (act[3]: 0 one way, 1 the other; which is left is not known yet) |
| `GiantSpider_SetStepTimers` | Clears the spider's timers, sets the wait of the step it starts and rolls its turn side (GiantSpider_RollTurnSide) |
| `turn_onto_surface` | Puts the spider on the surface it met and starts action 1, step 7 (piece 2 from the floor, else 3) |
| `GiantSpider_TurnOntoWall` | The giant spider looks 130 game units ahead along its path and, when a surface it can climb lies there within a 16th of a turn (0x1000) of its heading, turns ... |
| `start_surface_turn` | Remembers what the spider was doing (its step and motion) and starts action 1, step 7 (turning onto another surface) at the given piece |
| `GiantSpider_FollowSurfaceEdge` | Keeps a clinging spider on its surface as it crawls: it follows the surface round a corner, or, with nothing to hold on to, goes back to where it was |
| `GiantSpider_SteerOffSurface` | The giant spider looks 262 game units ahead along its path and turns away from trouble, by at most 0x800 a frame (about 11 degrees): on a wall, from the floor ... |
| `GiantSpider_GetYawToPoint` | Returns the heading from the spider to a point (0x10000 a full turn) |
| `Spider_TakeHit` | Works out what a hit does to the giant spider: who hit it, from which half (hitWhere 0 in front, 1 behind), the hit effect for its type (7) and its hurt sound ... |

### [giant_spider_f1.c](giant_spider_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantSpider_Move` | Action 1, moving about: updates how interested the spider is in each player (sight range, view, the near range in unkBD0 where it senses players outside its ... |
| `GiantSpider_WalkAboutStep` | Action 1, step 1: the spider walks about, steering clear of edges, until its wait is over (then it picks a new step) or, rested after its last attack, it sees ... |
| `GiantSpider_Hurt` | Action 3, being hurt: marks its enemy set as hurt this frame and runs the hurt step it is in, from jtbl_006FD120 (0 Flinch, 1 JumpOffSurfaceStep, 2 Drop) |
| `GiantSpider_Flinch` | Action 3, step 0: flinches from a hit (its flinch motion, 0xD) |
| `GiantSpider_Down` | Action 4, being down: lets go of what it held on to (posture 0, on the floor, on the first piece) and runs the step it is in, from jtbl_006FD130 (0 fall over, ... |
| `GiantSpider_FallDownStep` | Action 4, step 0: goes down with its fall-over motion (0xF), then lies there (step 1) or is dead (step 2) |
| `GiantSpider_GetUpStep` | Action 4, step 1: the spider gets up (motion 0x11), with its health full again if it had none, then picks its next action |
| `GiantSpider_DieStep` | Action 4, step 2: the spider dies: health 0, nothing can hit it and nobody aims at it |
| `GiantSpider_GetUpOtherSideStep` | Action 4, step 4: the spider, on its back, turns over and gets up (motion 0x10), with its health full again if it had none, then picks its next action |
| `GiantSpider_DieOtherSideStep` | Action 4, step 5: the spider dies on its back: health 0, nothing can hit it and nobody aims at it |
| `GiantSpider_SnapToWall` | Keeps the spider on its wall: looks 100 game units into the wall (against the wall's facing, its normal) and, when a climbable surface is there (surface kind ... |
| `GiantSpider_IsBlockedByUnclimbableWall` | In scenario 0x29 (Decisions, Decisions) only: tells whether a spider on the ceiling, not heading for a route goal (hasGoal 0), meets a surface it cannot climb ... |
| `GiantSpider_SetRestingMotion` | Starts the motion a spider should show when it is set up as you enter the room: lying dead (0x15) in action 4, step 2; lying on its back (0x14) in the rest of ... |
| `GiantSpider_SetFallTimer` | Starts a jump or fall: keeps its start speed v (game units a frame, minus is down) and its pull down, gravity: gFrameStep, so 2 game units a frame faster each ... |
| `Identity_F32` | Returns v unchanged |
| `GiantSpider_MoveByMotion` | Moves the giant spider by the movement its animation gives this frame (root motion), turned to its heading and tilted to the wall or ceiling it holds on to ... |
| `GiantSpider_ApplyMovement` | Settles the spider's move for this frame: builds its drawing matrix (a grid of numbers that turns and places it) from its heading and, off the floor, the tilt ... |

### [giant_spider_f2.c](giant_spider_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantSpider_Move` | Action 1, moving about: updates how interested the spider is in each player (sight range, view, the near range in unkBD0 where it senses players outside its ... |
| `GiantSpider_StandStep` | Action 1, step 3: the spider stands still (motion 0) until its wait (1 to 2 seconds, from GiantSpider_SetStepTimers) is over, then picks its next action |
| `GiantSpider_TurnToTargetStep` | Action 1, step 5: the spider turns on the spot toward its target, with the turning motion for that side (7 or 8), at most 0xCC a 60th of a second (about 1.1 ... |
| `GiantSpider_Hurt` | Action 3, being hurt: marks its enemy set as hurt this frame and runs the hurt step it is in, from jtbl_0073E090 (0 Flinch, 1 JumpOffSurfaceStep, 2 Drop) |
| `GiantSpider_Down` | Action 4, being down: lets go of what it held on to (posture 0, on the floor) and runs the step it is in, from jtbl_0073E0A0 (0 fall over, 1 get up, 2 die, 3 ... |
| `GiantSpider_FallDownStep` | Action 4, step 0: goes down with its fall-over motion (0xF), then lies there (step 1) or is dead (step 2) |
| `GiantSpider_GetUpStep` | Action 4, step 1: the spider gets up (motion 0x11), then picks its next action |
| `GiantSpider_GetUpOtherSideStep` | Action 4, step 4: the spider, on its back, turns over and gets up (motion 0x10), then picks its next action |
| `GiantSpider_StartRandomIdle` | Starts action 1 at a random step: 0 idle, 1 walk about or 2 turn on the spot (only 0 or 1 straight after turning), with its timers, and sends its state online |
| `GiantSpider_RollTurnSide` | In action 1, step 2, picks at random which way it turns (act[3]: 0 one way, 1 the other; which is left is not known yet) |
| `GiantSpider_ApplyMovement` | Settles the spider's move for this frame: builds its drawing matrix (a grid of numbers that turns and places it) from its heading and, off the floor, the tilt ... |
| `GiantSpider_SnapToWall` | Keeps the spider on its wall: looks 100 game units into the wall (against the wall's facing) and, when a climbable surface is there (surface kind bits 1 and ... |
| `GiantSpider_PlayMotion` | Starts one of the spider's motions (animations) |
| `GiantSpider_SetFallTimer` | Starts a jump or fall: keeps its start speed v (game units a frame, minus is down) and its pull down, gravity: gFrameStep, so 2 game units a frame faster each ... |
| `GiantSpider_ApplyTiltAndMove` | Lines the spider's body up with the surface it holds on to (its tilt) and moves it by this frame's moves (GiantSpider_ApplyMovement) |
| `GiantSpider_SetRestingMotion` | Starts the motion a spider should show when it is set up as you enter the room: lying dead (0x15) in action 4, step 2; lying on its back (0x14) in the rest of ... |

### [giant_spider_actions.c](giant_spider_actions.c)

| Function | What it does |
|---|---|
| `GiantSpider_PlayMotion` | Starts one of the spider's motions (animations) |
| `GiantSpider_StartAction` | Starts the given action at the given step and sets that step's timers; online it sends where it is, what it does and the surface it holds (tellOthers 7) |
| `GiantSpider_StartDownAfterHit` | Starts what follows a hit that takes the spider down |
| `GiantSpider_PlayWalkOrStandMotion` | Starts its walking motion when the step k is 1 or 4 (walking about or chasing), its standing motion for any other step |
| `GiantSpider_StartHitReaction` | Starts what follows a hit the spider lives through |

### [giant_spider_bite.c](giant_spider_bite.c)

| Function | What it does |
|---|---|
| `GiantSpider_StaggerStep` | Action 4, step 3: the spider staggers (its stagger motion, 0xE), then goes down on its back when it ends: step 4 (get up from its back) alive, step 5 (die on ... |
| `GiantSpider_BiteStep` | Action 2, step 3: while it has a target, the spider bites: it plays its bite motion (0xC) with its bite sound (0x80); its attack can hurt meanwhile |

### [giant_spider_chase_f1.c](giant_spider_chase_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantSpider_StandStep` | Action 1, step 3: the spider stands still until its wait (1 to 2 seconds, from GiantSpider_SetStepTimers) is over, then picks its next action |
| `GiantSpider_ChaseStep` | Action 1, step 4: the spider chases its target with its walking motion, turning toward it at most 0x16C a frame (about 2 degrees; 0x10000 is a full turn), ... |
| `GiantSpider_TurnToTargetStep` | Action 1, step 5: the spider turns on the spot toward its target, with the turning motion for that side (7 or 8), at most 0xCC a 60th of a second (about 1.1 ... |

### [giant_spider_init_f1.c](giant_spider_init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantSpider_Init` | Action 0 of the giant spider: sets it up as it appears |

### [giant_spider_start_f2.c](giant_spider_start_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantSpider_StartF2` | Sets up a giant spider: its shapes, the wall it is on, and its first step, or its death when its set was dead |

### [giant_spider_update_f1.c](giant_spider_update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantSpider_Update` | Runs the giant spider for one frame |

### [giant_spider_update_f2.c](giant_spider_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantSpider_UpdateF2` | Runs it for a frame: its target, a hit, its action, how it moves and changes to another surface, and what it tells the others |

### [giant_spider_walk_and_die_f2.c](giant_spider_walk_and_die_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v unchanged; it does nothing in the game |
| `GiantSpider_WalkAboutStep` | Action 1, step 1: the spider walks about until its wait is over (then it picks a new step) or, rested after its last attack, it sees someone with an interest ... |
| `GiantSpider_ChaseStep` | Action 1, step 4: the spider chases its target until its wait is over or it is within its stop range (stopRange, the distance set when it chose to chase); then ... |
| `GiantSpider_Flinch` | Action 3, step 0: flinches from a hit (its flinch motion, 0xD) |
| `GiantSpider_DieStep` | Action 4, step 2: the spider dies: health 0, nothing can hit it and nobody aims at it (enemy flags 0x301: players' aim 1, partners 0x200, and 0x100, not known ... |
| `GiantSpider_DieOtherSideStep` | Action 4, step 5: the spider dies on its back: health 0, nothing can hit it and nobody aims at it (enemy flags 0x301, as in step 2) |
| `GiantSpider_ApplyMotionMovement` | Moves the giant spider by the movement its animation gives this frame (root motion), turned to its heading and tilted to the wall or ceiling it holds on to, ... |

### [hit_shapes.c](hit_shapes.c)

### [saved_pose.c](saved_pose.c)

| Function | What it does |
|---|---|
| `GiantSpider_CheckSavedPose` | Answers whether the spider may glide to the pose another player's machine sent (1 yes, 0 no) |

### [spider_tilt_to_floor.c](spider_tilt_to_floor.c)

| Function | What it does |
|---|---|
| `Spider_TiltToFloor` | Tilts the spider to the slope of the floor under it, while it stands on the floor and is held by it (or attacks) |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [surface.c](surface.c)

| Function | What it does |
|---|---|
| `prepare_drop` | Would start a drop from a wall or ceiling: no floor holds the spider, it counts as on the floor (posture 0) and it turns away from the surface it left |
| `tick_drop` | Would run one frame of a drop's fall: it falls faster each frame until its fall timer runs out, then it is on its floor and the landing animation ... |
| `finish_drop` | Would end a drop: when the landing animation ends, a living spider gets up (action 4, step 1); a dead one dies (step 2) |
| `restore_surface_action` | Would put the spider back into the step it was in before it climbed onto another surface, at that step's piece 1, with the animation for the new surface |
| `surface_rotation` | Would work out how the spider is turned this frame: first by its heading, then tilted to lie flat on the surface it clings to |
| `move_axis` | Gives position plus \*delta: one coordinate moved by one step |
| `apply_root_motion` | Would move the spider by what its animation moves it this frame (root motion: unk4E4, the animation's own move), turned by m to lie along its surface, scaled ... |
| `apply_surface_deltas` | Would add this frame's two moves to the spider's place (the one along its surface, turned by m, and the one in the room), clear both, and put the new place ... |
| `turn_onto_surface` | Would put the spider on the surface it met and start action 1, step 7: it turns to face along it (half round when it hangs from a ceiling and the surface runs ... |
| `start_surface_turn` | Would remember what the spider was doing and start the climb onto another surface (action 1, step 7) at the given piece (the input is called step, but it is ... |
| `Spider_TraceNearestWall` | Looks along four level lines round the spider (from the points in D_006FD1C0 to those in D_006FD190) for the nearest wall it can climb (a surface kind with ... |

### [surface_vectors.c](surface_vectors.c)

Made by `tools/signs.py`.
