# Targeting

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **targeting**

**This folder:** Angles, distances and choosing who to attack.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [distance_score.c](distance_score.c)

### [enemy_score_all_f2.c](enemy_score_all_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ScoreAll` | Weighs players, NPCs and other enemies as targets, as its kind asks for, from where part `part` of it is; while its mind is made up it wants one player only |

### [enemy_score_players_f2.c](enemy_score_players_f2.c)

**File 2 only.**

### [enemy_target_checks_f2.c](enemy_target_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_CanSeeWithin` | Whether an enemy sees a player, NPC or enemy that is within the distance and may be attacked |
| `Enemy_ScoreNpcTargets` | Works out how much the enemy wants each NPC: by view for one in its room, less and less for one that left |
| `Enemy_LookForRival` | Takes an alpha hunter or an enemy of type 41 that it sees, or that is near enough, as its target |
| `Enemy18_ClaimTargetSide` | Claims the front or the back of a player for its attack, unless another of its type is there already |
| `Enemy_PickFarthestSeenPlayer` | The player farthest away with nothing in between, 0xFF when there is none |

### [hit_effect_f2.c](hit_effect_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ShowHitEffect` | Shows the effect of a hit on an enemy: builds a matrix facing back along the hit direction (flat), picks the effect from the hit kind, changed for some enemy ... |

### [hit_effects.c](hit_effects.c)

### [hit_points_f1.c](hit_points_f1.c)

**File 1 only.**

### [player_choice_f1.c](player_choice_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_PickBestPlayer` | Picks a player target in t->unkBB6 order, or locks onto a close unflagged player when unkC32 is 0 |

### [player_choice_f2.c](player_choice_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_PickBestPlayer` | Picks a player as the target, by the order the enemy wants them in; at once when one is near who does not have status flag 0x800 |
| `Enemy_LoadTargetPriorities` | Loads the order in which the enemy wants the players, from the row of its set; from row 0 when we play alone |
| `Enemy_TurnTowardPosF2` | How far an enemy is to turn this frame towards a place: at once when it is out of view or a wall is in the way, else every `frames` frames |

### [random_waits.c](random_waits.c)

### [start_motion_on_unmarked_tracks_f2.c](start_motion_on_unmarked_tracks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_motion_on_unmarked_tracks` | Sets up every animation layer that has no mark yet from the enemy type's motion record |

### [step_actor_heading_to_point_f2.c](step_actor_heading_to_point_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `step_actor_heading_to_point` | Counts the actor's timer down; when it runs out measures the distance to the point, takes the heading to it and returns the given heading turned toward that by ... |

### [target_priorities_f1.c](target_priorities_f1.c)

**File 1 only.**

### [target_priorities_f2.c](target_priorities_f2.c)

**File 2 only.**

### [targeting.c](targeting.c)

| Function | What it does |
|---|---|
| `S16_ClampAbs` | v limited to -lim..lim |
| `Enemy_Notices` | Whether t notices player or NPC p: within far, inside t's view of width range and not hidden (unless it is within 300 and has status 0x20000000) |
| `Actor_RotateVector` | Turns v by t's angles into out |
| `Enemy_PickTarget` | Picks t's target among those it knows well enough (interest above range): a player (targetChoice 0), a player before an NPC (1) or an NPC before a player (2); ... |
| `Enemy_ScoreTargetInView` | Updates t's interest in target from proximity, sight cone and close range, or decays it when unseen |
| `Enemy_ForgetTargets` | Makes t forget everyone it knows about (unkBF8, and unkC30) |
| `Enemy_IsInView` | Whether the point to is inside t's view, range wide (0x10000: all round) |
| `Enemy_TurnTowardPos` | How far t turns towards pos now: every `frames` calls, or at once when pos is out of its view (unkC83) or byte 0x16C is set, a step that is smaller the further ... |
| `notice_if_run_by_this_machine` | Whether t notices p, when t is ours to run; 0 otherwise |
| `Enemy_BearingFromTarget` | The direction from player target to t: the relation table's, turned round |
| `Enemy_GetRandomLongWait` | One of D_006F78C0's waits at random, in game frames (at least 1) |
| `Enemy_TableRowHasBits` | Whether entry i of D_0023AC78 has any of mask's bits |
| `Vec_StepForward10` | Writes a step of 10 units in direction ang to out's x and z; y stays as it was |

### [targeting_f1.c](targeting_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_GetAngleToPoint` | The angle, seen from above, from the enemy's heading to the direction of (x, z): positive one way round, negative the other |
| `Enemy_PickNpcTarget` | Looks through the ten NPCs for the nearest one that t knows well enough (its interest in the NPC above range) and keeps it as the best target; a nearer one ... |

Drafts that do not match the game yet: `Enemy_DecayInterest`.

### [targeting_f2.c](targeting_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_GetAngleToPoint` | The angle, seen from above, from the enemy's heading to the direction of (x, z): positive one way round, negative the other |
| `Enemy_GetTurnStep` | How far to turn from one angle towards another this time: step, or a single unit once less than step is left; 0 when they are equal |
| `notice_if_run_by_this_machine` | Whether t notices p, when t is ours to run; 0 otherwise |
| `Enemy_PickNpcTarget` | Looks through the ten NPCs for the nearest one that a knows well enough (0xC14 above limit) and keeps it as the best target (its number in gBestTargetIndex, ... |
| `Enemy_PickEnemyTarget` | Takes another enemy as the best target when a knows it well enough (0xC28 above limit): kind 2 and the enemy of set 0xC43 |
| `Enemy_CanTargetPlayerF2` | Whether enemy a can pick player slot: 1 when they are in the same room and the player is in the game, without status 8 or flag 0x10000, not in motion 10 or (as ... |
| `Enemy_ListActive` | Lists the enemies in use: the numbers of the first ten at D_00766730, and 0xFF in the rest of its 40 bytes |
| `Enemy_IsPointInHeadingRange` | Whether the direction from a to the point, plus half of range, is within range: a view range wide round heading 0 (a's own heading is left out) |
| `Enemy_GetViewSide` | Where the direction from `from` to `to` lies in a's view, range wide: 0xFFFF for an all-round view (0x10000), 0x8002 or 0x8001 in view on one side of its ... |

Drafts that do not match the game yet: `Enemy_DecayInterest`.

### [targeting_angles.c](targeting_angles.c)

| Function | What it does |
|---|---|
| `enqueue_work_pointer_with_tags2_7` | Queues the enemy for this frame's later work (request 2, 7), unless bit 2 of 0x54A says not |
| `Enemy_PickRandomWait` | One of the eight waits in row of D_006F7700 at random, in game frames (at least 1) |
| `Vec_RotateByAngles` | Turns the vector v by three angles into out |
| `return_geometric_target_bearing_relative` | The direction from o to t, measured now, counted from a quarter turn before o's heading: under 0x8000 is in front of it |
| `return_cached_target_bearing_relative` | The direction of player t from o, by the relation table, counted from an eighth of a turn before o's heading: under 0x4000 is within 45 degrees of it |
| `Effect_StartContactEffect0` | Starts contact effect 0 at pos, turned by three angles |
| `Enemy_NoHitEffect` | No effect for hit kind zero |
| `Enemy_CanTargetPlayer` | Whether enemy a can pick player idx: 1 when they are in the same room and the player is in the game, without status 8 and not in motion 10 or (as character 2) ... |
| `Enemy_GetTurnRate` | How far to turn at once towards something at distance base: half of angle, less factor times a fifth of the distance (kept between 10 and 1000), at least 1 |

Drafts that do not match the game yet: `Angle_TurnStepToward`.

### [targeting_interest_and_waits.c](targeting_interest_and_waits.c)

| Function | What it does |
|---|---|
| `Enemy_UpdatePlayerInterest` | Runs Enemy_ScoreAll, which works out how well t knows each player (unkBF8) |
| `Enemy_RollWaitFrames` | One of kind's eight frame counts (D_006F7840) at random, in game frames (at least 1) |
| `Enemy_RandomWaitFrames` | One of D_006F78D0's frame counts at random, in game frames (at least 1) |
| `start_motion_on_unmarked_tracks` | Starts motion from frame start on every layer of t that isn't held (byte 0x1B of the layer), blending by blend |

Drafts that do not match the game yet: `Enemy_RollWaitByDifficulty`.

### [targeting_notices_f2.c](targeting_notices_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_Notices` | Tells whether thing t notices character o: o must be within farLimit and in t's view, and then either a close, flagged player or one the cached target check or ... |

### [timer_choices.c](timer_choices.c)

Made by `tools/signs.py`.
