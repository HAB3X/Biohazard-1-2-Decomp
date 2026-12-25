# Commands

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **commands**

**This folder:** Starting, refusing and cancelling a character's actions.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_step_starts.c](action_step_starts.c)

| Function | What it does |
|---|---|
| `reset_screen_load_flags_and_reload` | Marks the item messages, map and files screen as not loaded (and clears gGame.unkBD), then loads the item message files again (load_item_message_files) |

### [commands.c](commands.c)

| Function | What it does |
|---|---|
| `Npc_UpdateTalkAndLife` | One frame of a living NPC (one of the room's other people, state 2): while it lives it takes its turn in the room's talk (Npc_StepConversationTurn), its way of ... |
| `Npc_WaitForLifeToSettle` | State 3 of an NPC (hurt): first, online, the player whose machine runs the NPC tells the others; then it waits |
| `Npc_StartAction1AtSelectedStep` | Reactions 0xD and 0xE (table D_006DDA80): start action 1 at step 0x71 (reaction 0xD) or 0x72 (0xE), and tell the other players' machines |
| `set_actor_secondary8c_or8d` | Reaction 0x12 (table D_006DDA80; a door queues it, Door_EndInteraction): from steps 0x88 to 0x8B it starts step 0x8C, from any other step 0x8D. Name: worked ... |
| `initialize_actor_zero_health_flags` | Reaction 0x25 (table D_006DDA80): the character's health runs out |
| `restore_actor_saved_transform` | Reaction 0x26 (table D_006DDA80), also used by scripts: puts the character back where it was saved (0xABC) and on its saved heading, upright, with its tilt ... |
| `set_actor_action_one_secondary_0` | Reaction 0x27 (table D_006DDA80; a door queues it): the character stands (action 1, step 0) and the other players' machines are told |
| `set_actor_action_one_snapshot` | Reaction 0x29 (table D_006DDA80): the character stands (action 1, step 0) under a script's control: status bit 0x200000 and unkBD0 (the script holds its ... |
| `func_005F5520` | The control check of step 0x6B: empty, it always answers 0 |
| `func_005F5530` | The control check of step 0x6C: empty, it always answers 0 |
| `Player_SetButtonModeOrStartStep6E` | The control check of step 0x6D. Each frame it sets startingMotion to 5 and plays a footstep when any button was pressed, else to 1; pressing confirm (0x20) ... |
| `func_005F55C0` | The control check of step 0x6E: empty, it always answers 0 |
| `func_005F55D0` | The control check of step 0x6F: empty, it always answers 0 |
| `func_005F55E0` | The control check of step 0x70: empty, it always answers 0 |
| `func_005F55F0` | The control check of step 0xE0: empty, it always answers 0 |
| `func_005F5600` | The control check of steps 0x71 to 0x73: empty, it always answers 0 |
| `Player_CheckIdleActions` | The control check of step 0x74 (standing in step set 2) |
| `preempt_actor_control_chain` | The control check of steps 0x75 and 0x76 (turning on the spot in step set 2) |
| `Player_CheckUpReleasedStep74` | The control check of step 0x77 (walking in step set 2) |
| `preempt_actor_control_chain_or_select` | The control check of steps 0x78 and 0x79 (turning while walking in step set 2) |
| `Player_CheckDownReleasedStep74` | The control check of step 0x7A (backing away in step set 2) |
| `Player_CheckDownStep74Or7A` | The control check of steps 0x7B and 0x7C (turning while backing away in step set 2) |
| `func_005F5CF0` | The control check of step 0x7D: empty, it always answers 0 |
| `func_005F5D00` | The control check of step 0x7E: empty, it always answers 0 |
| `func_005F5D10` | The control check of step 0xDE: empty, it always answers 0 |
| `seed_actor_cdd_and_edge_timer` | The control check of step 0x7F: at sub-step 1 equal to 0 it sets the mash count (struggle) to 10 and timer3 to 30 frames (half a second; 15 at 30 a second) |
| `func_005F5D60` | The control check of step 0x80: empty, it always answers 0 |
| `func_005F5FE0` | The control check of step 0x88: empty, it always answers 0 |
| `func_005F6040` | The control check of step 0x8A: empty, it always answers 0 |
| `func_005F60A0` | The control check of step 0x8C: empty, it always answers 0 |
| `func_005F60B0` | The control check of step 0x8D: empty, it always answers 0 |
| `func_005F60C0` | The control check of steps 0x8E and 0x8F: empty, it always answers 0 |
| `func_005F61B0` | The control check of steps 0x92 to 0x95: empty, it always answers 0 |
| `Char_StepCddEdgeAction` | The control check of step 0x81 (what the step is is not known yet; its pieces are a mash count and leaning to a side) |

### [commands_f1.c](commands_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Npc_WalkRouteToNextRoom`.

### [commands_f2.c](commands_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_ClassifyTarget` | Whether player p can be what the NPC looks for: 2 no (not there, not shown, or status bits 0x1E0 set), 1 the NPC is held in a pair (status bit 0x8000000), 0 yes |
| `Npc_FindWantedTarget` | Finds whom the NPC looks for, by its findKind, and keeps it in `found`: the player, character, NPC model or enemy with the number findWho (0 to 3), the nearest ... |
| `Npc_GetLifeStatus` | Says whether an NPC lives: 2 dead (status bit 0x40), 1 hurt (status bit 0x400, in action 3 or later; it also clears unkFCC), else 0 |
| `Npc_StepRestoreSavedPose` | State 5 of an NPC: put it back at its saved place and walk it onto the floor there |
| `Player_CancelForReaction` | Drops what a character was doing so a reaction can start: no command is pending, status bit 0x1000 is cleared, and when a script held its controls (unkBD0) the ... |

### [commands_npc_conversation.c](commands_npc_conversation.c)

| Function | What it does |
|---|---|
| `queue_actor_message_with_zero_payload` | Queues room message 1 for the NPC's record slot, with four zero bytes, from our player (Room_QueueActorMessage) |
| `Npc_StepConversationTurn` | An NPC's turn in the room's talk, one frame at a time: you hear it speak its line when its turn comes |
| `Npc_GetLifeStatus` | Says whether an NPC lives: 2 dead (status bit 0x20), 1 hurt (status bit 0x200, in action 3 or later), else 0 |
| `Npc_SetAction` | Puts an NPC in state s and its scripted action back at its first step |
| `Npc_ClassifyTarget` | Whether player p can be what the NPC looks for: 2 no (not there, not shown, or status bits 0x1E0 set), 1 the NPC is held in a pair (status bit 0x80000; it then ... |
| `Npc_FindWantedTarget` | Finds who or what an NPC looks for and keeps it in found |
| `Npc_QueueTransitionMessage` | Asks for an NPC's action message (Npc_SendActionToOthers, of kind) to be sent to the other players' machines at the end of this frame ... |
| `actor_command_post_update_original_noop` | Does nothing |
| `Npc_PlayQueuedTransitionMessage` | Sends an NPC's queued action message to the other players' machines (Npc_SendActionToOthers), once |
| `queue_pair_actor_message` | Queues room message 1 for record id, with the bytes 1, 1, b, c, from our player |
| `Npc_StepRestoreSavedPose` | State 5 of an NPC: put it back at its saved place and walk it onto the floor there |

### [commands_start_action_steps.c](commands_start_action_steps.c)

| Function | What it does |
|---|---|
| `Npc_StartAction1Step6C` | Reaction 0x11: starts action 1, step 0x6C. Name: worked out from what it does |
| `Npc_StartAction1Step70` | Reaction 0xF: starts action 1, step 0x70 |
| `Npc_StartAction1Step80` | Reaction 0x20: starts action 1, step 0x80 |
| `Npc_QueueCommandSelector` | Gives an NPC command sel (bytes 0x114C and 0x114D: a command is waiting, and which) |
| `Npc_MarkCommandPending` | Reaction 5: a script takes the character's controls (unkBD0) and a command is pending (gWorldState) |
| `Npc_SetTransientCommand` | Reaction 0x24: sets status bit 0x200000 (a script's command) |
| `Npc_SetTransientCommandAndMark` | Reaction 0x28: sets status bit 0x200000 (a script's command) and a script takes the character's controls (unkBD0) |
| `Npc_StartAction1Step1DAndTell` | Reaction 2: starts action 1, step 0x1D, and tells the other players' machines |
| `Npc_StartAction1Step1AAndTell` | Reaction 3: starts action 1, step 0x1A, and tells the other players' machines |
| `Npc_StartAction1Step6BAndTell` | Reaction 4: starts action 1, step 0x6B, and tells the other players' machines |
| `Npc_StartAction1Step61AndTell` | Reaction 0x1D: starts action 1, step 0x61, and tells the other players' machines |
| `Npc_StartAction1Step0AndTell` | Reaction 1: the character stands (action 1, step 0) with a script holding its controls (unkBD0), and the other players' machines are told |
| `Npc_StartAction1Step2ESub0` | Reaction 6: starts action 1, step 0x2E with sub-step 2 at 0, a script holding the controls (unkBD0) |
| `Npc_StartAction1Step2ESub1` | Reaction 7: starts action 1, step 0x2E with sub-step 2 at 1, a script holding the controls (unkBD0) |
| `Npc_StartAction1Step2ESub2` | Reaction 8: starts action 1, step 0x2E with sub-step 2 at 2, a script holding the controls (unkBD0) |
| `Npc_StartAction1Step2ESub3` | Reaction 9: starts action 1, step 0x2E with sub-step 2 at 3, a script holding the controls (unkBD0) |
| `Npc_StartAction1Step2ESub4` | Reaction 0xA: starts action 1, step 0x2E with sub-step 2 at 4, a script holding the controls (unkBD0) |
| `Npc_CancelAndStartAction1Step6F` | Reaction 0x10: drops what the character was doing (Player_CancelForReaction) and starts action 1, step 0x6F. Name: worked out from what it does |
| `Npc_StartAction1StepE0From6D` | Reaction 0x1C: a character in step 0x6D with motion kind 0x2B starts step 0xE0; anyone else is left alone |
| `Npc_StartAction1Step39AndTell` | Reaction 0x1E: starts action 1, step 0x39, and tells the other players' machines |
| `Npc_StartAction1Step7FAndTell` | Reaction 0x1F: starts action 1, step 0x7F, and tells the other players' machines |
| `Npc_StartAction1StepB6AndTell` | Starts action 1, step 0xB6, and tells the other players' machines (update kind 1) |
| `Npc_StartAction1StepB8AndTell` | Starts action 1, step 0xB8, and tells the other players' machines (update kind 1) |
| `Npc_StartStep81OnRightReleased` | The control check of step 0x82 (Char_StepCddEdgeAction starts it while right is held): letting go of right (8) starts step 0x81 again |
| `Npc_StartStep81OnLeftReleased` | The control check of step 0x83 (Char_StepCddEdgeAction starts it while left is held): letting go of left (4) starts step 0x81 again |
| `Npc_StartStep8AWithoutUp` | The control check of step 0x89: with forward let go, starts step 0x8A. Returns 1 when it did |
| `Npc_StartStep8AWithoutUpViaAdapter` | The control check of step 0x8B: with forward let go, starts step 0x8A (the same test as step 0x89's) |

### [pair_steering.c](pair_steering.c)

| Function | What it does |
|---|---|
| `Char_SteerPair` | Steers a character who is carrying someone on its shoulder |

### [player_cancel_for_reaction.c](player_cancel_for_reaction.c)

| Function | What it does |
|---|---|
| `Player_CancelForReaction` | Drops what a character was doing so a reaction can start: no command is pending, status bit 0x200000 (a script's command) is cleared, and when a script held ... |

### [route_control_request_f1.c](route_control_request_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `route_control_request` | The control check of steps 0x90 and 0x91 (what the steps are is not known yet) |

### [route_related_actor_release_f1.c](route_related_actor_release_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_CheckReleaseFromLink` | The control check of steps 0xA3 to 0xAD, while a character in danger is held up on a partner's shoulder (it entered through step 0xAC: Char_HandleJointRequest) |

Made by `tools/signs.py`.
