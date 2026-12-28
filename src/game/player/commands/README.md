# Commands

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **commands**

**This folder:** Starting, refusing and cancelling a character's actions.

## How it works

- **In the game:** a character starting an action, being refused one, or having it cancelled, and helping a hurt friend along.
- **How:** reactions come from a table that `Char_StartReaction` runs by number; the room's other people (NPCs) take turns in the room's talk. `pair_steering.c` is what the carrying character does when the player moves the stick and presses buttons.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_step_starts.c](action_step_starts.c)

| Function | What it does |
|---|---|
| `reset_screen_load_flags_and_reload` | Marks the item messages, map and files screen as not loaded (and clears gGame.unkBD, a byte of the game's state not named yet), then loads the item message ... |

### [commands.c](commands.c)

| Function | What it does |
|---|---|
| `Npc_UpdateTalkAndLife` | One frame of a living NPC (one of the room's other people) in its "alive" state (state 2 of the NPC's states: 2 alive, 3 hurt, 4 dead): while it lives it takes ... |
| `Npc_WaitForLifeToSettle` | State 3 of an NPC (hurt): first, online, the player whose machine runs the NPC tells the others; then it waits |
| `Npc_StartAction1AtSelectedStep` | Reactions 0xD and 0xE (the reaction table D_006DDA80): start action 1 at step 0x71 (reaction 0xD) or 0x72 (0xE), where the character walks to a door and the ... |
| `set_actor_secondary8c_or8d` | Reaction 0x12 (the reaction table D_006DDA80; a door queues it, Door_EndInteraction, when the character's work at it ends): from steps 0x88 to 0x8B (working at ... |
| `initialize_actor_zero_health_flags` | Reaction 0x25 (the reaction table D_006DDA80): the character's health runs out |
| `restore_actor_saved_transform` | Reaction 0x26 (the reaction table D_006DDA80), also used by scripts: puts the character back where it was saved (the position kept at byte 0xABC of the ... |
| `set_actor_action_one_secondary_0` | Reaction 0x27 (the reaction table D_006DDA80; a door queues it): the character stands (action 1, step 0) and the other players' machines are told |
| `set_actor_action_one_snapshot` | Reaction 0x29 (the reaction table D_006DDA80): the character stands (action 1, step 0) under a script's control: the "script's command" status mark (bit ... |
| `func_005F5520` | The control check of step 0x6B of the normal action (the character lines up at a door and plays a door animation): it is empty and always answers 0, so nothing ... |
| `func_005F5530` | The control check of step 0x6C of the normal action (a door animation plays with the door moving along, then the character turns half round): it is empty and ... |
| `Player_SetButtonModeOrStartStep6E` | The control check of step 0x6D (the character holds a door animation, with the door moving along) |
| `func_005F55C0` | The control check of step 0x6E of the normal action (a door animation plays with the door moving along, the character turns half round and stands): it is empty ... |
| `func_005F55D0` | The control check of step 0x6F of the normal action (a door animation plays, then the character stands): it is empty and always answers 0, so nothing the ... |
| `func_005F55E0` | The control check of step 0x70 of the normal action (the character is put at the door's spot and holds an animation there): it is empty and always answers 0, ... |
| `func_005F55F0` | The control check of step 0xE0 of the normal action (a wait of 30 frames (1 second), then a door animation, a sound, and the character stands): it is empty and ... |
| `func_005F5600` | The control check of steps 0x71 to 0x73 of the normal action (the character walks to a door and the door starts to move): it is empty and always answers 0, so ... |
| `Player_CheckIdleActions` | The control check of step 0x74 (standing in step set 2) |
| `preempt_actor_control_chain` | The control check of steps 0x75 and 0x76 (turning on the spot in step set 2) |
| `Player_CheckUpReleasedStep74` | The control check of step 0x77 (walking in step set 2) |
| `preempt_actor_control_chain_or_select` | The control check of steps 0x78 and 0x79 (turning while walking in step set 2) |
| `Player_CheckDownReleasedStep74` | The control check of step 0x7A (backing away in step set 2) |
| `Player_CheckDownStep74Or7A` | The control check of steps 0x7B and 0x7C (turning while backing away in step set 2) |
| `func_005F5CF0` | The control check of step 0x7D of the normal action (an animation plays, then the character goes to step 0x74 (standing in step set 2)): it is empty and always ... |
| `func_005F5D00` | The control check of step 0x7E of the normal action (an animation plays, then the character stands): it is empty and always answers 0, so nothing the player ... |
| `func_005F5D10` | The control check of step 0xDE of the normal action (an animation plays, the character turns half round and goes to step 0x74 (standing in step set 2)): it is ... |
| `seed_actor_cdd_and_edge_timer` | The control check of step 0x7F (the character goes to a ledge's spot and steps onto it; then step 0x81, holding on to the ledge) |
| `func_005F5D60` | The control check of step 0x80 of the normal action (two animations play with no shadow, then the character stands): it is empty and always answers 0, so ... |
| `func_005F5FE0` | The control check of step 0x88 of the normal action (the character walks to a door's spot and gets into place there): it is empty and always answers 0, so ... |
| `func_005F6040` | The control check of step 0x8A of the normal action (the character leaves the zone it was using, plays an animation and stands): it is empty and always answers ... |
| `func_005F60A0` | The control check of step 0x8C of the normal action (the character plays the last animation of its door work and stands): it is empty and always answers 0, so ... |
| `func_005F60B0` | The control check of step 0x8D of the normal action (the character plays one animation and stands): it is empty and always answers 0, so nothing the player ... |
| `func_005F60C0` | The control check of steps 0x8E and 0x8F of the normal action (the character walks to a door's spot and lines up there): it is empty and always answers 0, so ... |
| `func_005F61B0` | The control check of steps 0x92 to 0x95 of the normal action (the character plays the animation that ends its work at a door or zone, then stands): it is empty ... |
| `Char_StepCddEdgeAction` | The control check of step 0x81: the character holds on at a ledge (steps 0x7F to 0x83: it steps on, holds on, and edges sideways; File 2 calls step 0x82 ... |

### [commands_f1.c](commands_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_WalkRouteToNextRoom` | Walks an NPC to the end of its route and on through the link to the next room; you see a survivor walk off and leave |

### [commands_f2.c](commands_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_ClassifyTarget` | Whether player p can be what the NPC looks for: answers 2 for "no" (not there, not shown, or hurt, dying or dead: any of status bits 0x20 to 0x100), 1 for "not ... |
| `Npc_FindWantedTarget` | Finds whom the NPC looks for, by its findKind, and keeps it in `found`: the player, character, NPC model or enemy with the number findWho (0 to 3), the nearest ... |
| `Npc_GetLifeStatus` | Says whether an NPC lives: 2 dead (status bit 0x40, File 2's dead mark), 1 hurt (status bit 0x400, File 2's "being hurt" mark, while in the hurt action, action ... |
| `Npc_StepRestoreSavedPose` | State 5 of an NPC (put back at its saved place; the NPC's states: 2 alive, 3 hurt, 4 dead, 5 this): it is set at its saved place and walked onto the floor there |
| `Player_CancelForReaction` | Drops what a character was doing so a reaction can start: no command is pending, the "script's command" status mark (File 2's bit 0x1000) comes off, and when a ... |

### [commands_npc_conversation.c](commands_npc_conversation.c)

| Function | What it does |
|---|---|
| `queue_actor_message_with_zero_payload` | Queues room message 1 (the message for a person of the room) for the NPC's place in the record list, with an empty message body (four bytes of 0), from our ... |
| `Npc_StepConversationTurn` | An NPC's turn in the room's talk, one frame at a time: you hear it speak its line when its turn comes |
| `Npc_GetLifeStatus` | Says whether an NPC lives: 2 dead (status bit 0x20, the dead mark), 1 hurt (status bit 0x200, the "being hurt" mark, while in the hurt action, action 3, or ... |
| `Npc_SetAction` | Puts an NPC in state s (2 alive, 3 hurt, 4 dead, 5 being put back) and its scripted action back at its first step |
| `Npc_ClassifyTarget` | Whether player p can be what the NPC looks for: answers 2 for "no" (not there, not shown, or hurt, dying or dead: any of status bits 0x20 to 0x100), 1 for "its ... |
| `Npc_FindWantedTarget` | Finds who or what an NPC looks for and keeps it in found |
| `Npc_QueueTransitionMessage` | Asks for an NPC's action message (Npc_SendActionToOthers, of kind) to be sent to the other players' machines at the end of this frame ... |
| `actor_command_post_update_original_noop` | Does nothing |
| `Npc_PlayQueuedTransitionMessage` | Sends an NPC's queued action message to the other players' machines (Npc_SendActionToOthers), once |
| `queue_pair_actor_message` | Queues room message 1 (the message for a person of the room) for record id, with a four-byte body: 1, 1, then the new room (b) and 4 (c), from our player; the ... |
| `Npc_StepRestoreSavedPose` | State 5 of an NPC: put it back at its saved place and walk it onto the floor there |

### [commands_start_action_steps.c](commands_start_action_steps.c)

| Function | What it does |
|---|---|
| `Npc_StartAction1Step6C` | Reaction 0x11: puts the character into step 0x6C of the normal action (action 1): a door animation plays with the door moving along, then the character turns ... |
| `Npc_StartAction1Step70` | Reaction 0xF: puts the character into step 0x70 of the normal action: it is put at the door's spot at once and holds an animation there |
| `Npc_StartAction1Step80` | Reaction 0x20: puts the character into step 0x80 of the normal action: two animations play with no shadow (the ledge's end), then it stands |
| `Npc_QueueCommandSelector` | Gives a person command sel: the person's two command bytes at 0x114C and 0x114D get "a command is waiting" (1) and which command (sel); the person's own ... |
| `Npc_MarkCommandPending` | Reaction 5: a script takes the character's controls (unkBD0, the "script holds its controls" mark) and a command is noted as pending in the world state ... |
| `Npc_SetTransientCommand` | Reaction 0x24: puts on the "script's command" status mark (bit 0x200000), which Player_CancelForReaction takes off again; while it is on the character is under ... |
| `Npc_SetTransientCommandAndMark` | Reaction 0x28: puts on the "script's command" status mark (bit 0x200000) and a script takes the character's controls (unkBD0) |
| `Npc_StartAction1Step1DAndTell` | Reaction 2: puts the character into step 0x1D of the normal action (it walks to a door's spot, plays the door-pushing animations and turns round) and tells the ... |
| `Npc_StartAction1Step1AAndTell` | Reaction 3: puts the character into step 0x1A of the normal action (it walks beside something, bends to it and waits for the "pick this up?" answer) and tells ... |
| `Npc_StartAction1Step6BAndTell` | Reaction 4: puts the character into step 0x6B of the normal action (it lines up at a door and plays a door animation) and tells the other players' machines |
| `Npc_StartAction1Step61AndTell` | Reaction 0x1D: puts the character into step 0x61 of the normal action (it walks to a set spot and heading, waits there, then walks on a set distance and ... |
| `Npc_StartAction1Step0AndTell` | Reaction 1: the character stands (normal action, step 0) with a script holding its controls (unkBD0), and the other players' machines are told |
| `Npc_StartAction1Step2ESub0` | Reaction 6: puts the character into step 0x2E of the normal action, a scripted animation (no C for that step yet), with its sub-step 2 set to 0, which picks ... |
| `Npc_StartAction1Step2ESub1` | Reaction 7: puts the character into step 0x2E of the normal action, a scripted animation (no C for that step yet), with its sub-step 2 set to 1, which picks ... |
| `Npc_StartAction1Step2ESub2` | Reaction 8: puts the character into step 0x2E of the normal action, a scripted animation (no C for that step yet), with its sub-step 2 set to 2, which picks ... |
| `Npc_StartAction1Step2ESub3` | Reaction 9: puts the character into step 0x2E of the normal action, a scripted animation (no C for that step yet), with its sub-step 2 set to 3, which picks ... |
| `Npc_StartAction1Step2ESub4` | Reaction 0xA: puts the character into step 0x2E of the normal action, a scripted animation (no C for that step yet), with its sub-step 2 set to 4, which picks ... |
| `Npc_CancelAndStartAction1Step6F` | Reaction 0x10: drops what the character was doing (Player_CancelForReaction) and puts it into step 0x6F of the normal action: a door animation plays, then it ... |
| `Npc_StartAction1StepE0From6D` | Reaction 0x1C: a character in step 0x6D (holding a door animation with the door moving along; motion kind 0x2B) goes on to step 0xE0 (a 1-second wait, then the ... |
| `Npc_StartAction1Step39AndTell` | Reaction 0x1E: puts the character into step 0x39 of the normal action (it is put on its stand point and heading and holds a door animation) and tells the other ... |
| `Npc_StartAction1Step7FAndTell` | Reaction 0x1F: puts the character into step 0x7F of the normal action (it goes to a ledge's spot and steps onto it) and tells the other players' machines |
| `Npc_StartAction1StepB6AndTell` | Puts the character into step 0xB6 of the normal action (two animations one after the other, then it stands) and tells the other players' machines (update kind ... |
| `Npc_StartAction1StepB8AndTell` | Puts the character into step 0xB8 of the normal action (an item animation with a sound, then it stands) and tells the other players' machines (update kind 1) |
| `Npc_StartStep81OnRightReleased` | The control check of step 0x82, edging right along a ledge (Char_StepCddEdgeAction starts it while right is held): letting go of right (button 8) puts the ... |
| `Npc_StartStep81OnLeftReleased` | The control check of step 0x83, edging left along a ledge (Char_StepCddEdgeAction starts it while left is held): letting go of left (button 4) puts the ... |
| `Npc_StartStep8AWithoutUp` | The control check of step 0x89 (the character has finished at a door and holds its waiting animation): with forward let go, it starts step 0x8A (it leaves the ... |
| `Npc_StartStep8AWithoutUpViaAdapter` | The control check of step 0x8B (holding the third waiting animation at a door): with forward let go, it starts step 0x8A, the same test as step 0x89's |

### [pair_steering.c](pair_steering.c)

| Function | What it does |
|---|---|
| `Char_SteerPair` | Steers a character who is carrying someone on its shoulder |

### [player_cancel_for_reaction.c](player_cancel_for_reaction.c)

| Function | What it does |
|---|---|
| `Player_CancelForReaction` | Drops what a character was doing so a reaction can start: no command is pending, the "script's command" status mark (bit 0x200000) comes off, and when a script ... |

### [route_control_request_f1.c](route_control_request_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `route_control_request` | The control check of steps 0x90 and 0x91 of the normal action, where a character holds still after using something at a zone (Char_EndInteractionAndHold plays ... |

### [route_related_actor_release_f1.c](route_related_actor_release_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_CheckReleaseFromLink` | The control check of steps 0xA3 to 0xAD, while a character in danger is held up on a partner's shoulder (it entered through step 0xAC: Char_HandleJointRequest) |

Made by `tools/signs.py`.
