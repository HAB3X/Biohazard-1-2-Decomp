# Commands

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **commands**

**This folder:** Starting, refusing and cancelling a character's actions.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_step_starts.c](action_step_starts.c)

| Function | What it does |
|---|---|
| `reset_screen_load_flags_and_reload` | Clears the loaded flags of the screen data (item messages, map, files screen) and one more flag, then loads the item message files again ... |

### [commands.c](commands.c)

| Function | What it does |
|---|---|
| `Npc_UpdateTalkAndLife` | Runs an NPC's conversation turn while it lives; when it is dying or dead, notes that (state 3 or 4) and tells the others |
| `Npc_WaitForLifeToSettle` | Waits for an NPC's life to settle: alive, it is shown again and goes to state 2 with its way dropped; dead, it goes to state 4 |
| `Npc_StartAction1AtSelectedStep` | Starts action 1 at step sel, or at 0x71 or 0x72 for pending interaction 0xD or 0xE, and tells the others |
| `set_actor_secondary8c_or8d` | Puts the actor in action 1 with substate 0x8C when it was in one of 0x88 to 0x8B and substate 0x8D otherwise, and saves its start state |
| `initialize_actor_zero_health_flags` | Sets up an actor whose health is gone: clears its flags and counters, puts it in action 1 and starts motion 0x2050 |
| `restore_actor_saved_transform` | Puts the actor back at its saved position and facing, clears its tilt and its motion vector |
| `set_actor_action_one_secondary_0` | Puts the actor in action 1, substate 0, saves its start state and publishes the change |
| `set_actor_action_one_snapshot` | Puts the actor in action 1, substate 0, sets two flags and sends its state to the other players |
| `func_005F5520` | Returns 0 |
| `func_005F5530` | Returns 0 |
| `Player_SetButtonModeOrStartStep6E` | Byte 0xD10 is 5, with a footstep, in a frame where a button is pressed, else 1; button 0x20 starts action 1, step 0x6E. Returns 1 when it did |
| `func_005F55C0` | Returns 0 |
| `func_005F55D0` | Returns 0 |
| `func_005F55E0` | Returns 0 |
| `func_005F55F0` | Returns 0 |
| `func_005F5600` | Returns 0 |
| `Player_CheckIdleActions` | Nothing for our player while D_0048BF7E names it |
| `preempt_actor_control_chain` | Obstacles, the action button, zones, walking, pressing left or right; letting go of both starts step 0x74 |
| `Player_CheckUpReleasedStep74` | A player's checks (obstacle, the action button, zones, turning); then, with up let go, a turning step or action 1, step 0x74 |
| `preempt_actor_control_chain_or_select` | Obstacles, the action button, zones; letting go of up starts a turning step or step 0x74; turning; with up held step 0x77 goes on at sub-step 1 |
| `Player_CheckDownReleasedStep74` | A player's checks (obstacle, zones, turning); then, with down let go, action 1, step 0x74 |
| `Player_CheckDownStep74Or7A` | A player's checks (obstacle, zones); then, with down let go, action 1, step 0x74; after the check for turning, with down held, step 0x7A at sub-step 1 |
| `func_005F5CF0` | Returns 0 |
| `func_005F5D00` | Returns 0 |
| `func_005F5D10` | Returns 0 |
| `seed_actor_cdd_and_edge_timer` | On the first step sets the actor's metric to 10 and its timer to 30 frames (15 while gOptionsHalfRate is set); 0 |
| `func_005F5D60` | Returns 0 |
| `func_005F5FE0` | Returns 0 |
| `func_005F6040` | Returns 0 |
| `func_005F60A0` | Returns 0 |
| `func_005F60B0` | Returns 0 |
| `func_005F60C0` | Returns 0 |
| `func_005F61B0` | Returns 0 |
| `Char_StepCddEdgeAction` | Ticks the 0xCDD struggle counter for motion set 0x304 and routes edge buttons 8 or 4 to action 0x82 or 0x83 |

### [commands_f1.c](commands_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Npc_WalkRouteToNextRoom`.

### [commands_f2.c](commands_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_ClassifyTarget` | Whether a target is fit for the NPC: 2 when it is gone, hidden or has a flag of 0x1E0, 1 when the NPC is frozen, else 0 |
| `Npc_GetLifeStatus` | Returns 2 when the NPC is dead (flag 0x40), 1 when it is knocked down in a late action, and 0 otherwise |
| `Npc_StepRestoreSavedPose` | Restore sequence of an actor that goes back to its saved pose: puts it at the saved position and yaw, waits five frames, then waits until the floor under it is ... |
| `Player_CancelForReaction` | Clears the actor's transient command flag and resets its pad state so that no button reads as pressed |

### [commands_npc_conversation.c](commands_npc_conversation.c)

| Function | What it does |
|---|---|
| `queue_actor_message_with_zero_payload` | Queues a room message to the local player's slot carrying an all-zero payload |
| `Npc_StepConversationTurn` | Steps NPC n's conversation turn b: waits for a speaker as its model (Talk_FindTalker) and the length of its line (0xDBC), asks to talk (0xDA8), holds while ... |
| `Npc_GetLifeStatus` | An NPC's life: 2 dead (0xBA0 & 0x20), 1 dying once its action is 3 or later, else 0 |
| `Npc_SetAction` | The NPC's state becomes s (0xFCF), its steps from the start |
| `Npc_ClassifyTarget` | Whether player p will do: 2 not (gone, hidden or down: 0xBA0 & 0x1E0), 1 the NPC is held (0xBA0 & 0x80000), 0 yes |
| `Npc_FindWantedTarget` | Finds what the NPC looks for (0xFCD's way, 0xFF6) into 0x1024: 0 the player numbered, 1 the character, 2 the NPC of that model, 3 the thing of that kind, 4/5 ... |
| `Npc_QueueTransitionMessage` | Queues a Npc_SendActionToOthers request (0x1138, 0x1139) |
| `actor_command_post_update_original_noop` | Empty (a debug hook) |
| `Npc_PlayQueuedTransitionMessage` | Plays the NPC's queued Npc_SendActionToOthers request (0x1139), once |
| `queue_pair_actor_message` | Queues message 1 for id with the bytes 1, 1, b, c for our player |
| `Npc_StepRestoreSavedPose` | Restores an NPC to its saved stand position and heading, waits five frames, and walks it back onto the floor |

### [commands_start_action_steps.c](commands_start_action_steps.c)

| Function | What it does |
|---|---|
| `Npc_StartAction1Step6C` | Starts action 1, step 0x6C |
| `Npc_StartAction1Step70` | Starts action 1, step 0x70 |
| `Npc_StartAction1Step80` | Starts action 1, step 0x80 |
| `Npc_QueueCommandSelector` | Gives an NPC the command sel (0x114C, 0x114D) |
| `Npc_MarkCommandPending` | Marks the character (0xBD0) and sets D_0048AEA8 |
| `Npc_SetTransientCommand` | Sets status 0x200000 |
| `Npc_SetTransientCommandAndMark` | Sets status 0x200000 and marks the character (0xBD0) |
| `Npc_StartAction1Step1DAndTell` | Starts action 1, step 0x1D and tells the others (message 3) |
| `Npc_StartAction1Step1AAndTell` | Starts action 1, step 0x1A and tells the others (message 3) |
| `Npc_StartAction1Step6BAndTell` | Starts action 1, step 0x6B and tells the others (message 3) |
| `Npc_StartAction1Step61AndTell` | Starts action 1, step 0x61 and tells the others (message 3) |
| `Npc_StartAction1Step0AndTell` | Starts action 1, step 0, marks the character (0xBD0) and tells the others (message 1) |
| `Npc_StartAction1Step2ESub0` | Starts action 1, step 0x2E, sub-step 0, and marks the character (0xBD0) |
| `Npc_StartAction1Step2ESub1` | Starts action 1, step 0x2E, sub-step 1, and marks the character (0xBD0) |
| `Npc_StartAction1Step2ESub2` | Starts action 1, step 0x2E, sub-step 2, and marks the character (0xBD0) |
| `Npc_StartAction1Step2ESub3` | Starts action 1, step 0x2E, sub-step 3, and marks the character (0xBD0) |
| `Npc_StartAction1Step2ESub4` | Starts action 1, step 0x2E, sub-step 4, and marks the character (0xBD0) |
| `Npc_CancelAndStartAction1Step6F` | Cancels what the character was doing and starts action 1, step 0x6F |
| `Npc_StartAction1StepE0From6D` | From step 0x6D with byte 0x54F at 0x2B, starts action 1, step 0xE0 |
| `Npc_StartAction1Step39AndTell` | Starts action 1, step 0x39 and tells the others (message 3) |
| `Npc_StartAction1Step7FAndTell` | Starts action 1, step 0x7F and tells the others (message 3) |
| `Npc_StartAction1StepB6AndTell` | Starts action 1, step 0xB6 and tells the others (message 1) |
| `Npc_StartAction1StepB8AndTell` | Starts action 1, step 0xB8 and tells the others (message 1) |
| `Npc_StartStep81OnLeftReleased` | Letting go of left starts action 1, step 0x81; returns 1 when it did |
| `Npc_StartStep81OnRightReleased` | Letting go of right starts action 1, step 0x81; returns 1 when it did |
| `Npc_StartStep8AWithoutUp` | Without up held, starts action 1, step 0x8A; returns 1 when it did |
| `Npc_StartStep8AWithoutUpViaAdapter` | Without up held, starts action 1, step 0x8A; returns 1 when it did |

### [pair_steering.c](pair_steering.c)

| Function | What it does |
|---|---|
| `Char_SteerPair` | Written this way so it rebuilds the original exactly; the game plays the same |

### [player_cancel_for_reaction.c](player_cancel_for_reaction.c)

| Function | What it does |
|---|---|
| `Player_CancelForReaction` | Clears the transient command (0x200000) and lets the buttons go before a reaction |

### [route_control_request_f1.c](route_control_request_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `route_control_request` | Runs a zone action and tells the other players, starts standing on control bit 0x10, or on bit 0x20 takes the remembered item and sets off the zones at the ... |

### [route_related_actor_release_f1.c](route_related_actor_release_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_CheckReleaseFromLink` | Written this way so it rebuilds the original exactly; the game plays the same |

Made by `tools/signs.py`.
