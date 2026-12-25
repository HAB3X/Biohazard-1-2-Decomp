# Keeping players in step

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [game session](..) > **keeping players in step**

**This folder:** Telling the other players of an online game what happens here, and acting on what they tell.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [enemy_action_message_f2.c](enemy_action_message_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteStepHealthMsg72` | Enemy_WriteStepHealthMsg72: writes network message 72, which tells the other consoles what an enemy is doing |
| `Enemy_ApplyStepHealthMsg72` | Enemy_ApplyStepHealthMsg72: takes network message 72 from the console that runs an enemy and makes our copy of the enemy do the same: the same action and step, ... |

### [enemy_message_apply_f1.c](enemy_message_apply_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_ApplyMessage` | Takes in another console's message about an enemy, so this console's copy does the same |

### [enemy_message_send_f1.c](enemy_message_send_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_PublishNetMessage` | Enemy_PublishNetMessage: tells the other players' consoles what an enemy has just done |

### [enemy_message_write_f1.c](enemy_message_write_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteMessage` | Writes message kind (0x00 to 0x59) about enemy o into the outgoing message, after its kind, length and set number, and keeps in the enemy's set what the ... |

### [enemy_messages.c](enemy_messages.c)

| Function | What it does |
|---|---|
| `Enemy_FindActiveOfSet` | Finds the enemy of an enemy set (one enemy's entry in the scenario's list of enemies) that a message is about |
| `func_0060DE80` | Does nothing |
| `Enemy_UnusedFrameHookOne` | Does nothing |
| `Enemy_UnusedFrameHookTwo` | Does nothing |
| `append_low_order_integer_bits` | Writes the low n bits (1 to 32) of number v into a message, starting at bit `bit` (0 to 7) of byte p |
| `read_low_order_integer_bits` | Reads n bits (1 to 32) from a message into \*out, starting at bit `bit` (0 to 7) of byte p: the other half of append_low_order_integer_bits |
| `Enemy_IsRunByThisMachine` | Answers 1 when this console runs the enemy: always in a game played alone; online, only when this console's player owns the enemy's room |
| `encode_float_xyz` | Writes a position's three coordinates into a message as 18-bit whole numbers (game units, from -131,072 to 131,071; the parts after the point are dropped), ... |
| `decode_int_xyz` | Reads three 18-bit signed whole numbers from a message into out: the other half of encode_float_xyz |
| `test_actor_c94_bit8_clear` | Answers 1 when flag 0x8 of the enemy's flags is clear, else 0; what the flag is for is not known yet |

### [enemy_messages_f2.c](enemy_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_IsPointWithinRange` | Answers 1 when point a is within range of point b across the floor (x and z; height is not counted), else 0 |
| `Enemy_ApplyKillCreditMsg4` | Message 4, apply: counts a kill for the player the message names (for the results screen) |
| `Enemy_WritePlaceScoreMsg14` | Message 14, write: puts the enemy's position and heading in its set and the message, with its interest values, timer, step and four state bytes |
| `Enemy_WritePlaceScoreStepMsg19` | Message 19, write: puts the enemy's position and heading in its set and the message, with its interest values, step and target |
| `Enemy_WriteTargetMsg24` | Message 24, write: puts the enemy's action numbers, interest values and timers in the message, then its target (with bit 7 set for an NPC) in the message and ... |
| `Enemy_ApplyTargetMsg24` | Message 24, apply: finds the set's enemy in this room, gives it the message's action numbers, interest values and timers and makes it go for the target the ... |
| `Enemy_WriteInterestMsg25` | Message 25, write: puts the enemy's action numbers and two timers in the message, then packs two rows of its interest table after them |
| `Enemy_ApplyInterestMsg25` | Message 25, apply: finds the set's enemy in this room, gives it the message's action numbers and timers and unpacks two rows of its interest table |
| `Enemy_WriteGoalMsg30` | Message 30, write: puts the enemy's goal position and hidden step in its set and the message |
| `Enemy_WriteHealthActionMsg33` | Message 33, write: puts the enemy's heading and health in its set, and with its action numbers, two timers and one set byte in the message |
| `Enemy_ApplyHealthActionMsg33` | Message 33, apply: puts the message's heading and health in the set, then gives them, the action numbers and two timers to the set's enemy |
| `Enemy_ApplyActionPlaceMsg34` | Message 34, apply: gives the set's enemy the message's action numbers, heading and position; for a set of type 1 it also keeps the position as its place to go ... |
| `Enemy_ApplyPlaceExtraMsg35` | Message 35, apply: as Enemy_ApplyPlaceValueMsg58, for a message that also carries one more byte, which the set keeps |
| `Enemy_WriteActionTargetMsg47` | Message 47, write: puts the enemy's two action numbers, two timers and heading in the message, then its packed position and target (with bit 7 set for an NPC), ... |
| `Enemy_ApplyPlaceRoomMsg51` | Message 51, apply: reads a position from the message into the set, then puts the set's enemy at that position in the room the message names and starts it from ... |
| `Enemy_ApplyPlaceValueMsg58` | Message 58, apply: as Enemy_ApplyPlaceRoomMsg51, for a message that carries one more value, which the set keeps |
| `Enemy_WriteRouteMsg59` | Message 59, write: puts the enemy's position, heading, goal, timer, action numbers and route node in its set and the message |
| `Enemy_WritePlaceActionMsg60` | Message 60, write: puts the enemy's position and heading in its set and the message, with its two action numbers and the interest table; enemy type 43 adds one ... |
| `Enemy_ApplyPlaceActionMsg60` | Message 60, apply: puts the message's position and heading in the set, then starts the set's enemy from the two action numbers and restores its interest table; ... |
| `Enemy_WriteHurtMsg62` | Message 62, write: puts the enemy's position, heading, health, step and hit bytes in its set and the message |
| `Enemy_ApplyHurtMsg62` | Message 62, apply (the enemy is hurt): gives the set's enemy the message's position, heading, health and hit bytes (who hit it) and puts it in action 3 |
| `Enemy_WriteHitBytesMsg63` | Message 63, write: puts the enemy's position, heading and health in its set, and its health and hit bytes in the message |
| `Enemy_WriteRouteStepMsg65` | Message 65, write: puts the enemy's position and heading in its set and the message, with its timer, two action numbers and route node; enemy type 43 adds one ... |
| `Enemy_ApplyRouteStepMsg65` | Message 65, apply: gives the set's enemy the message's position, heading, timer and route node (a point on the paths enemies walk), takes the node's position ... |
| `Enemy_WritePlaceHealthActionMsg67` | Message 67, write: puts the enemy's position, heading and health in its set and the message, with its four action numbers |
| `Enemy_WriteHitBytesSameAsMsg63` | Does what Enemy_WriteHitBytesMsg63 does, for another enemy type |
| `Enemy_WriteDeadStartBytes` | Puts the enemy's position and heading in its set, sets the health of both to -1 and writes the enemy's step and hit bytes in the message; ... |
| `Enemy_ApplyTargetActionMsg87` | Message 87, apply: gives the set's enemy the message's position, heading and action numbers, makes the player the message names its target and restores its ... |
| `Enemy_WriteFollowMsg88` | Message 88, write: puts one set byte and the enemy's target number in the message, then clears the set's follow flag |
| `Enemy_ApplyDeadStartMsg89` | Message 89, apply (the enemy dies): unless the set's enemy is dying already (action 4), starts action 4 with the message's step and hit bytes |
| `Enemy_WriteGoalStepMsg90` | Message 90, write: as Enemy_WriteGoalMsg30, and also puts the enemy's step in the message |
| `Enemy_SetTargetByIdF2` | Makes the enemy go for target slot (bit 7 set: an NPC, else a player) |

### [init_sixteen_model_work_records.c](init_sixteen_model_work_records.c)

| Function | What it does |
|---|---|
| `init_sixteen_model_work_records` | init_sixteen_model_work_records: makes room for the 16 extra actors of a cutscene |

### [item_remove_message_f2.c](item_remove_message_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemJob_TakeItemAndSetFlag` | ItemJob_TakeItemAndSetFlag: a small job (one of the game's short tasks, run once and then cleared) that takes an item away from a player and switches on one of ... |

### [online.c](online.c)

| Function | What it does |
|---|---|
| `Licker_CheckSavedPose` | Answers 1 when a licker can slide to the pose another console sent: it has one saved (in action 1, one of the listed steps) and the place is more than 10 and ... |
| `Licker_EnterStep15` | Puts the licker in step 0x15 of action 1 (its slide to the saved pose), without saving where it starts |
| `Char_StartJointAction` | Starts an action between two characters, from the action button (Char_CheckActionButton): character o goes into step 0xA1 of action 1 (sub-step 2 when p is a ... |

Drafts that do not match the game yet: `Char_PickPlayerToHelp`.

### [online_f2.c](online_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_CheckSavedPose` | Licker_CheckSavedPose: online, decides whether a Licker (the wall-crawling enemy) on this console should glide to where another console says it is |
| `Reaction2B_EnterStepB9` | Reaction2B_EnterStepB9: starts one of a character's movements, number 0xB9 (185) of action 1, and tells the other consoles |
| `Scr_EndIfF2` | Scr_EndIfF2: a level script's "end if" command (command number 229, 0xE5) |

Made by `tools/signs.py`.
