# Targeting

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **targeting**

**This folder:** Angles, distances and choosing who to attack.

## How it works

- **In the game:** whom an enemy notices, whom it goes for, and how fast it turns to face them.
- **How:** each enemy keeps "interest" numbers for the characters and goes for the one that wins; it then turns toward them at its turn rate (`targeting.c`, `targeting_interest_and_waits.c`). File 2 can also pick a partner or another enemy as the target.
- **Data:** how far an enemy sees and the angle it sees in come from its `.emd` record (from caprado's notes, not checked against our code). `timer_choices.c` holds the tables of waits an enemy picks from at random.
- **Read more:** the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [distance_score.c](distance_score.c)

### [enemy_decay_interest_f1.c](enemy_decay_interest_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_DecayInterest` | Lets an enemy's interest in one player or partner fade |

### [enemy_pack_interest_f2.c](enemy_pack_interest_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `get_sent_interest` | The part of an interest that is sent |
| `Enemy_PackTopInterests` | Picks the four targets the enemy wants most, players and computer characters, writes them to `out` as (interest, kind, number) in one number each, and forgets ... |

### [enemy_score_all_f1.c](enemy_score_all_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_ScoreAll` | Gives the enemy a score for every player and other character it could go for, from how far each is and whether it can see them, and keeps the scores for its ... |

### [enemy_score_all_f2.c](enemy_score_all_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ScoreAll` | Weighs players, NPCs and other enemies as targets, as its kind asks for, from where part `part` of it is; while its mind is made up it wants one player only |
| `Enemy_DecayInterest` | Lets an enemy's interest in one player, partner or enemy fade |

### [enemy_score_players_f2.c](enemy_score_players_f2.c)

**File 2 only.**

### [enemy_show_hit_effect_f1.c](enemy_show_hit_effect_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_ShowHitEffect` | Shows the effect of a hit on an enemy: blood, sparks and the like, turned to face back the way the blow came, kept level |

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
| `Enemy_ShowHitEffect` | Shows the effect of a hit on an enemy, where the hit landed |

### [hit_effects.c](hit_effects.c)

### [hit_points_f1.c](hit_points_f1.c)

**File 1 only.**

### [player_choice_f1.c](player_choice_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_PickBestPlayer` | Picks the player an enemy goes for |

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
| `start_motion_on_unmarked_tracks` | Starts an animation on every layer of an enemy that is not marked to keep what it is playing |

### [step_actor_heading_to_point_f2.c](step_actor_heading_to_point_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `step_actor_heading_to_point` | Works out how far an enemy should turn this frame to head for a point |

### [target_priorities_f1.c](target_priorities_f1.c)

**File 1 only.**

### [target_priorities_f2.c](target_priorities_f2.c)

**File 2 only.**

### [targeting.c](targeting.c)

| Function | What it does |
|---|---|
| `S16_ClampAbs` | Keeps a number between -lim and lim: returns v, or the nearer limit when v is outside |
| `Enemy_Notices` | Tells whether an enemy notices a player or partner |
| `Actor_RotateVector` | Turns a direction the way an actor faces |
| `Enemy_PickTarget` | Picks whom an enemy goes for |
| `Enemy_ScoreTargetInView` | Raises or lowers an enemy's interest in one possible target |
| `Enemy_ForgetTargets` | Makes an enemy forget everyone: every interest number goes to 0 |
| `F32_AsDouble` | Gives a number back as a double |
| `Enemy_RaiseInterest` | Makes an enemy want a player or partner more: the nearer the target, the bigger the step |
| `Enemy_IsInView` | Tells whether a point is inside an actor's view |
| `Enemy_TurnTowardPos` | Works out how far an enemy should turn this frame to face a place |
| `Enemy_NoticesIfRunHere` | The same as Enemy_Notices, but answers 0 on a machine that does not run this enemy (another player's does) |
| `Enemy_BearingFromTarget` | Returns the direction from a player to an enemy: the direction to the player, turned half a turn |
| `Enemy_GetRandomLongWait` | Returns a random long wait, 1 to 7 seconds: one of eight from the table D_006F78C0 (in 60ths of a second), divided by gFrameStep (at least 1) |
| `Enemy_TableRowHasBits` | Tells whether mark number i is on in a set of eight on-off marks |
| `Vec_StepForward10` | Makes a step of 10 game units in a direction on the flat (ang: 0x10000 a full turn) |

### [targeting_f1.c](targeting_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_GetAngleToPoint` | Returns the angle, seen from above, between the way an actor faces and the direction of a point |
| `Enemy_PickNpcTarget` | Looks for a partner (NPC) for an enemy to go for |

### [targeting_f2.c](targeting_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_GetAngleToPoint` | Returns the angle, seen from above, between the way an actor faces and the direction of a point |
| `Enemy_GetTurnStep` | Works out one frame's turn from one angle toward another |
| `Enemy_NoticesIfRunHere` | Tells whether an enemy notices someone, but only on the machine that runs the enemy: on any other player's machine it answers 0 |
| `Enemy_PickNpcTarget` | Looks for a partner (NPC) for an enemy to go for |
| `Enemy_PickEnemyTarget` | Takes another enemy as the target, when this enemy's interest in it (unkC28) is over the limit |
| `Enemy_CanTargetPlayerF2` | Tells whether an enemy may go for a player |
| `Enemy_ListActive` | Lists the enemies in use |
| `Enemy_IsPointInHeadingRange` | Tells whether the direction from an actor to a point lies within a slice "range" wide, centred on heading 0 of the room |
| `Enemy_GetViewSide` | Tells where a point lies in an actor's view |

### [targeting_angles.c](targeting_angles.c)

| Function | What it does |
|---|---|
| `Enemy_AddToHittableList` | Puts an enemy on this frame's list of things that can be hit (register_hit_entry: list 2, the hittable things; kind 7, an enemy), unless this frame's movement ... |
| `Enemy_PickRandomWait` | Returns a random short wait from one row of the wait table D_006F7700 (in 60ths of a second), divided by gFrameStep (at least 1) |
| `Angle_TurnStepToward` | Works out one frame's turn from one angle toward another |
| `Vec_RotateByAngles` | Turns a direction by three angles (0x10000 a full turn each) |
| `Enemy_BearingToPlayer` | Returns where a player is, seen from an enemy: the direction to the player, counted from a quarter turn before the way the enemy faces |
| `return_geometric_target_bearing_relative` | The same answer as Enemy_BearingToPlayer, but measured afresh from the two places instead of read from the table |
| `return_cached_target_bearing_relative` | Returns where a player is, seen from an enemy, counted from an eighth of a turn before the way the enemy faces |
| `Effect_StartContactEffect0` | Starts the plain hit effect (kind 1) at a place, turned by three angles |
| `Enemy_NoHitEffect` | Shows nothing: the entry for hit kind 0 in the table of hit effects |
| `Enemy_CanTargetPlayer` | Tells whether an enemy may pick a player as its target |
| `Enemy_GetTurnRate` | Works out how fast an enemy may turn toward something, from how far away it is: the nearer, the faster |

### [targeting_interest_and_waits.c](targeting_interest_and_waits.c)

| Function | What it does |
|---|---|
| `Enemy_UpdatePlayerInterest` | Brings an enemy's interest in each player up to date |
| `Enemy_RollWaitByDifficulty` | Returns a random wait, such as how long an enemy lies down after a hit, in frames (at least 1) |
| `Enemy_RollWaitFrames` | Returns a random short count from one row of the table D_006F7840 (1 to 4 in its rows), divided by gFrameStep (at least 1) |
| `Enemy_RandomWaitFrames` | Returns a random short count from the table D_006F78D0 (2 to 6), divided by gFrameStep (at least 1) |
| `start_motion_on_unmarked_tracks` | Starts an animation on every layer of an enemy (a layer is one animation playing on the model; several may play at once) that is not marked to keep what it is ... |

### [targeting_notices_f2.c](targeting_notices_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_Notices` | Tells whether an enemy notices a player, a partner or another enemy |

### [timer_choices.c](timer_choices.c)

Made by `tools/signs.py`.
