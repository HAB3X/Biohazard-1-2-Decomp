# Tentacle tip

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **tentacle tip**

**This folder:** The severed tentacle tip (enemy type 55): it drops in, crawls, clings to a player and falls dead.

## How it works

- **In the game:** the cut-off end of a tentacle that crawls on its own: it drops into the room, leaps, clings to a player and bites, and is thrown off dead.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. File 1's tip can also crawl to an item on the floor and ride the water in one scenario's rooms.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_SeekItem` | Action 1, step 7: the tentacle tip crawls (animation 2) to the nearest item on the floor, turning towards it as it goes |
| `TentacleTip_CheckPoolFloor` | Keeps the tentacle tip on the water in The Hive, rooms 29 and 33 (0x1D and 0x21, the rooms with pools) |
| `TentacleTip_FallDead` | Action 4, step 4: the tentacle tip, killed while it waited for an item (action 5, step 4), is thrown |
| `TentacleTip_ClimbOutAndDrop` | Action 5, step 1: the tentacle tip climbs out of hiding (animation 0xE), drops to the floor (animation 0xF), lands (animation 0x10), then is back in play and ... |
| `TentacleTip_DropFromCeiling` | Action 5, step 3: the tentacle tip drops in from the ceiling (animation 6) |
| `TentacleTip_LeapToItem` | Action 5, step 5: the tentacle tip turns to face an item (animation 5), leaps at it (animation 6) and falls if it is still in the air, then crawls to it ... |
| `TentacleTip_FollowAttachNode` | Keeps the tentacle tip stuck on the player it clings to |

### [attach_nodes.c](attach_nodes.c)

### [follow_attach_node_f2.c](follow_attach_node_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_FollowAttachNode` | Keeps the tip at the place where it holds on to its target, and turns it the way the body bends there |

### [init_f1.c](init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_F32Val` | Hands back the number it is given |
| `TentacleTip_Init` | Action 0: set up a tentacle tip as it is placed in the room |
| `TentacleTip_ApplyRootMotion` | Move the tentacle tip by what its animation moves it this frame (rootMove) |

### [motion_events_f2.c](motion_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_PlayMotionEvents` | Plays the sounds and effects of the motion that runs, at their frames |

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `TentacleTip_LeapAtTarget` | Action 2, step 0: the tentacle tip leaps at its target |
| `TentacleTip_ClingAndBite` | Action 2, step 1: the tentacle tip clings to a player and bites |
| `TentacleTip_RecoilAndDie` | Action 4, step 2: the tentacle tip, killed, is thrown |
| `TentacleTip_PickNearestPlayer` | Make the nearest player in its room its target: one who is in play, drawn, and in danger (the 2 mark of the player's status is on; what else that mark covers ... |
| `TentacleTip_DropAndEnterRoom` | Action 5, steps 7 and 9: the tentacle tip drops into the room (animation 0xF) from 14.8 game units above the floor, lands (animation 0x10) and starts to idle |
| `TentacleTip_PickAttachNode` | Choose the point on its target's body that the tentacle tip will cling to: the nearest free one of the ten in gTentacleAttachNodes |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [tentacle_tip.c](tentacle_tip.c)

| Function | What it does |
|---|---|
| `TentacleTip_RunMoveAction` | Action 1, moving: what the tentacle tip does each frame while it crawls about |
| `TentacleTip_WaitStep` | Action 1, step 3: the tentacle tip stays still (animation 0) until its wait runs out, then chooses what to do about its target |
| `TentacleTip_RunAttackAction` | Action 2, attacking: show the tentacle tip at full size when a step starts, then run the current attack step: the leap (step 0) or clinging and biting (step 1) |
| `TentacleTip_RunDyingAction` | Action 4, dying: as action 2, but nothing can hit it any more |
| `TentacleTip_RunHiddenAction` | Action 5, hidden or coming back: as action 4, but it does not make itself visible (the step decides that) |
| `TentacleTip_WaitHiddenForTarget` | Action 5, step 6: the tentacle tip stays hidden until its target comes within 200 game units, then comes out (step 7) and tells the other players' machines |
| `TentacleTip_Hide` | Action 5, last step (step 10 in File 1, step 2 in File 2): the tentacle tip is out of play |
| `TentacleTip_PickStepVariant` | Choose act[3], the spare number of the step that is starting |
| `TentacleTip_SetStepTimers` | Set how long the step that is starting lasts (timer1, in frames), then choose its variant |

### [tentacle_tip_f1.c](tentacle_tip_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_WaitForItem` | Action 5, step 4: the tentacle tip sits in plain view (animation 0) until its enemy set is let loose |
| `TentacleTip_HeadForItem` | Action 1, step 8: the tentacle tip has reached the item in act[3] (step 7 ends within 20 game units of it) |
| `TentacleTip_Update` | The tentacle tip's whole frame |
| `TentacleTip_Respawn` | Action 5, step 8: the tentacle tip comes back |
| `TentacleTip_FadeOut` | Action 4, step 3: the tentacle tip fades to black and flattens over one second, then hides and waits to come back (action 5, step 8) |
| `TentacleTip_HandleHit` | The tentacle tip takes a hit |

### [tentacle_tip_check_saved_pose_f2.c](tentacle_tip_check_saved_pose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_CheckSavedPose` | Can the tentacle tip slide to the place another player's machine sent for it? What the player sees: online, a tentacle that has drifted from where the other ... |

### [tentacle_tip_choose_action.c](tentacle_tip_choose_action.c)

| Function | What it does |
|---|---|
| `Variant_KeepOrPickMotion` | Start an animation for the tentacle tip |
| `TentacleTip_ChooseAction` | Choose what the tentacle tip does about its target, then start that step |
| `TentacleTip_StartActionSavingOld` | Start action `act` at step `step`: remember the old pair (prevAct), set the new step's wait and tell the other players' machines |
| `Enemy_StartRandomAction1Step` | The enemy idles: it starts action 1 at a random step, 0 to 2, and tells the others |
| `TentacleTip_StartJumpOrFall` | Start a jump or a fall |
| `TentacleTip_PickTarget` | Look for a target: first one whose interest is 250 (0xFA) or more, then the nearest player in danger |
| `TentacleTip_StartBaseMotion` | Start the tentacle tip's resting animation: the dead pose (animation 0xB from frame 50, a pose part way in) while it is dying, else the standing one (animation ... |

### [tentacle_tip_glide_and_die_f2.c](tentacle_tip_glide_and_die_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_GlideToSentPose` | Action 1, step 7 (File 2): the tentacle tip glides for 20 frames (two thirds of a second) to the place and heading another player's machine sent, so it does ... |
| `TentacleTip_DieMotionA` | Action 4, step 0 (File 2): the tentacle tip dies from a strong hit |
| `TentacleTip_DieMotionB` | Action 4, step 1 (File 2): the tentacle tip dies from a weaker hit |

### [tentacle_tip_hide_and_glide_f1.c](tentacle_tip_hide_and_glide_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_HideInScenario1C` | Hides the tentacle tip when, in The Hive (scenario 28), room 33 (0x21), the room's camera number 6 is the one in use (rooms are shown from fixed cameras; this ... |
| `TentacleTip_GlideToSentPose` | Move, step 9: the tentacle tip glides to the place and heading another player's machine sent |

### [tentacle_tip_motions.c](tentacle_tip_motions.c)

| Function | What it does |
|---|---|
| `TentacleTip_IdleLoops` | Action 1, step 0: the tentacle tip idles (animation 0) for a number of loops, then idles another way at random |
| `TentacleTip_IdleTimed` | Action 1, step 1: the tentacle tip idles another way (animation 1) until its wait runs out, then idles at random |
| `TentacleTip_DieA` | Action 4, step 0: the tentacle tip dies from a strong hit |
| `TentacleTip_DieB` | Action 4, step 1: the tentacle tip dies from a weaker hit |
| `TentacleTip_HideUntilOurs` | Action 5, step 0: the tentacle tip stays hidden until its set is let loose, on the machine that runs the room's enemies (the first player to enter the room) |
| `TentacleTip_HideThenDrop` | Action 5, step 2: as TentacleTip_HideUntilOurs, but it then drops from the ceiling (step 3) |
| `TentacleTip_LookForItem` | While the tentacle tip is moving and not already after an item (steps under 7), it goes for the nearest item on the floor if there is one (action 1, step 7) |

### [tentacle_tip_respawn_f2.c](tentacle_tip_respawn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_RespawnF2` | A killed tentacle tip waits out of sight, then comes back at its respawn point |

### [tentacle_tip_turn_wait.c](tentacle_tip_turn_wait.c)

| Function | What it does |
|---|---|
| `TentacleTip_TurnInPlace` | Move, step 2: the tentacle tip turns on the spot |

### [tentacle_tip_turns.c](tentacle_tip_turns.c)

| Function | What it does |
|---|---|
| `TentacleTip_WalkToTarget` | Move, step 4: the tentacle tip walks toward its target |
| `TentacleTip_WalkToTargetB` | Move, step 5: the tentacle tip walks toward its target the faster way (animation 2, at the second speed of its speed row) |
| `TentacleTip_TurnToTarget` | Move, step 6: the tentacle tip turns on the spot to face its target |

### [tentacle_tip_wait_step_f2.c](tentacle_tip_wait_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_WaitStep` | Move, step 3: the tentacle tip stands (animation 0) until its wait (timer1, in frames at 30 a second) runs out, then chooses its next action |

Made by `tools/signs.py`.
