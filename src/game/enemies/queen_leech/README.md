# Queen leech

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **queen leech**

**This folder:** The Queen Leech (enemy type 19), a boss: its moves, the tables it picks them from, and the bursts of its death.

## How it works

- **In the game:** a boss that stays in one place in the water, rears up to watch the players, strikes with its mouth, spits, and calls rusted rods down.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. It picks its next move from tables, staggers from a hard hit and glides back to its saved place; its death sets off bursts at set places.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data.c](action_data.c)

### [actions.c](actions.c)

### [queen_leech.c](queen_leech.c)

| Function | What it does |
|---|---|
| `QueenLeech_Update` | Runs the Queen Leech for one frame |
| `QueenLeech_Init` | Action 0: sets the Queen Leech up |
| `QueenLeech_RunMovingAction` | Action 1: waiting and watching |
| `QueenLeech_WaitIdleStep` | Waiting, steps 0 and 1: the Queen Leech idles for a random time |
| `QueenLeech_AlertStep` | Waiting, step 2: the Queen Leech rears up |
| `QueenLeech_WatchTargetStep` | Waiting, step 3: the Queen Leech watches its target |
| `QueenLeech_WatchPlayersStep` | Waiting, steps 4 and 6: reared up, the Queen Leech watches all the players |
| `QueenLeech_EnterAttackStep` | Waiting, step 5: the Queen Leech gets ready to strike |
| `QueenLeech_RunAttackAction` | Action 2: attacking |
| `QueenLeech_AttackWithWindupStep` | Attack, step 0: a strike with a wind-up |
| `QueenLeech_AttackStep` | Attack, steps 1 and 3: a strike with no wind-up |
| `QueenLeech_SpitStep` | Attack, step 2: the spit |
| `QueenLeech_RunHurtAction` | Action 3: hurt |
| `QueenLeech_PlayDeath` | Action 4: the Queen Leech dies |
| `QueenLeech_ChooseStep` | Chooses the Queen Leech's next step |
| `QueenLeech_TryAttack` | Tries to start an attack on a player |
| `QueenLeech_PickAttackByDistance` | Picks the attack that suits how far the target is |
| `QueenLeech_AnswerHit` | Answers a hit on the Queen Leech |
| `QueenLeech_YieldToRoomOwner` | On a machine that does not run the Queen Leech (another player's machine runs the room it is in, and so the Queen Leech): puts it in its resting step with a ... |
| `QueenLeech_ShrugOffHitInPoses` | Makes a hit count as the weakest kind (strength 0) while the Queen Leech is in one of four animations: 0x66 (rearing up) or 0xC8, 0xC9 and 0xD3 (what they show ... |
| `QueenLeech_HasSavedPlace` | Returns 1 when the Queen Leech has a saved place to glide back to, 0 when not: when the action to take up after the glide (slideAct[0], sent by another ... |

### [queen_leech_choose.c](queen_leech_choose.c)

| Function | What it does |
|---|---|
| `QueenLeech_StartMotion` | Starts one of the Queen Leech's animations, from the frame given |
| `QueenLeech_ChooseNext` | Ends a step: picks the nearest player as the target and chooses the next step |
| `QueenLeech_PickRandomAction` | Picks an attack at random for a player who came near |
| `QueenLeech_InitJointSwings` | Starts the swaying of the Queen Leech's 16 side joints |
| `QueenLeech_StepJointSwing` | Moves one side joint on by one frame of its sway |

### [queen_leech_flinch.c](queen_leech_flinch.c)

| Function | What it does |
|---|---|
| `QueenLeech_Flinch` | Hurt, every step but 2: the Queen Leech flinches |

### [queen_leech_helpers_f1.c](queen_leech_helpers_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `QueenLeech_WatchPlayersInvulnerable` | Waiting, step 6: nothing can hit the Queen Leech while it rears up and watches (QueenLeech_WatchPlayersStep) |
| `QueenLeech_FindNearestPlayer` | Finds the player nearest to an enemy |
| `QueenLeech_FindPlayerWithin` | Finds a player nearer than a given distance |
| `QueenLeech_SendActionOnline` | (Online) tells the other players' machines what the Queen Leech is doing, when an action asked for that |
| `QueenLeech_StartGlide` | Puts the Queen Leech in action 5, the glide back to its saved place (QUEEN_LEECH_ACT_GLIDE_TO_SAVED_SPOT_STEP is that action's number), from its first piece |

### [queen_leech_helpers_f2.c](queen_leech_helpers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `QueenLeech_WatchPlayersInvulnerable` | Waiting, step 6: nothing can hit the Queen Leech while it rears up and watches (QueenLeech_WatchPlayersStep) |
| `QueenLeech_StartMotion` | Plays one of the Queen Leech's animations: starts it, or moves it on by one frame if it is the one playing |
| `QueenLeech_FindNearestPlayer` | Finds the player nearest to an enemy |
| `QueenLeech_SendActionOnline` | (Online) tells the other players' machines what the Queen Leech is doing, when an action asked for that |
| `QueenLeech_StartGlide` | Puts the Queen Leech in action 5, the glide back to its saved place (QUEEN_LEECH_ACT_GLIDE_TO_SAVED_SPOT_STEP is that action's number), from its first piece |

### [queen_leech_players_and_glide_f2.c](queen_leech_players_and_glide_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `QueenLeech_FindPlayerWithin` | Finds a player nearer than a given distance |
| `QueenLeech_CanGlideToSavedPlace` | Works out the way back to the Queen Leech's saved place |

### [queen_leech_saved_place_f1.c](queen_leech_saved_place_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `QueenLeech_CanGlideToSavedPlace` | Works out the way back to the Queen Leech's saved place |

### [queen_leech_stagger_and_glide.c](queen_leech_stagger_and_glide.c)

| Function | What it does |
|---|---|
| `QueenLeech_StaggerStep` | Hurt, step 2: the Queen Leech staggers |
| `QueenLeech_GlideToSavedSpotStep` | Action 5: the Queen Leech glides back to its saved place |

### [step_tables.c](step_tables.c)

Made by `tools/signs.py`.
