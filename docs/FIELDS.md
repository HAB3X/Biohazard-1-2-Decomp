# Fields: what each record holds

The game keeps everything about one thing together in a **record**: one record per character, one per enemy, one per
item slot and so on. Each fact in a record is a **field**, kept at a fixed **offset**: how many bytes from the start
of the record it sits, written in hex (`0x10` is 16). [GLOSSARY.md](GLOSSARY.md) explains these words, and
[VALUES.md](VALUES.md) says what the numbers in many fields stand for.

This page lists the main records, field by field. For each field it gives:

- its name in the code
- its offset in each game (File 2 moved some fields, so the two columns can differ; nil: the game has no such field)
- its size in bytes (1 is a small number from 0 to 255, 2 a bigger one, 4 a big number, a decimal or a pointer)
- what it holds, in the words of the comment beside it in the header (the file that describes the record)
- the main functions that write it: the three that change it most often, and how many others do.

Where the facts come from:

- Names, sizes and comments come from the headers named in each section. The offsets are worked out from the field
  sizes, the way the compiler lays out a record. They agree with every offset the headers' comments give, and the
  record sizes agree with the headers' size checks (`SIZE_CHECK`).
- The writers come from a search of `src/` for lines that set the field (`=`, `+=`, `++` and the like) through a
  variable of that record's type. A function that fills the record with a copy of another, or through a pointer of
  another type, is not counted. Some enemy code still treats its enemy as a character record (the older type name
  `DrawObjFull`), so a few enemy functions show up under the character's fields.
- A field whose name starts with `unk` (unknown) has not been named yet: nobody has proven what it holds. Runs of
  unnamed fields that no comment describes and no code writes are folded into one row.

The page was made from the code on 25 December 2026. When a header changes, the page can lag behind it: the header
wins.


## The character record (`Character`)

One record per character someone plays: the players' characters and the computer partners. There are eight, four players and four spare, in `gPlayers`. Code that predates the name still calls the record `DrawObjFull`. The first part (up to 0xB1B) is what every actor has: characters, NPCs (the survivors the scenario places) and enemies all start the same way (`include/actor_fields.h`). The next part, up to 0xDA1, is what characters and NPCs share (`include/person_fields.h`). The rest is the character's own (`include/character.h`), ending with the computer partner's thinking.

Size: 0x10E0 bytes (4320) in File 1, 0x1100 bytes (4352) in File 2.

| Field | File 1 offset | File 2 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|---|
| `active` | 0x0 | 0x0 | 1 | in use | `place_viewer_characters`, `configure_scene_actor`, `initialize_or_restore_actor_slot_models` and 3 more |
| `visible` | 0x1 | 0x1 | 1 | 1 while it is drawn, 0 while it is hidden | `Players_Update`, `RustedRods_FallAndStrike`, `Effect_UpdateScatteredFragment` and 133 more |
| `type` | 0x2 | 0x2 | 1 | 0 player character, 1 NPC, 2 enemy, 6 and 7 effects, 9 the thing of an item | `initialize_or_restore_actor_slot_models` |
| `kind` | 0x3 | 0x3 | 1 | a player's number, an NPC's model type, an enemy's type (gThingKinds) | `Scenario_LoadAllResources`, `configure_scene_actor`, `Msg_FindFreeCharacter` and 3 more |
| `unk_4` | 0x4 | 0x4 | 1 | Not named yet. (enemies) from its set's unk46; per type it picks a table of handlers | none found |
| `unk5` | 0x5 | 0x5 | 1 | Not named yet. (enemies) from its set's unk47; as unk4 | none found |
| `index` | 0x6 | 0x6 | 1 | its place in its pool | `initialize_or_restore_actor_slot_models` |
| (1 field not named yet) | 0x7 | 0x7 | 1 | not known yet | n/a |
| `act` | 0x8 | 0x8 | 4 | action, its step and two sub-steps | `Char_HeldByZombie`, `Char_StartOwnSpecialStep`, `Char_StepReload` and 765 more |
| `timer0` | 0xC | 0xC | 2 | counters for the current action: each action decides what it counts | `Char_StepAimAtTarget`, `Licker_LookAroundStep`, `Material_AnimateFrames` and 112 more |
| `timer1` | 0xE | 0xE | 2 | another counter for the current action | `Char_HeldByZombie`, `Char_StepPickUp`, `Scissortail_WakeUp` and 130 more |
| `timer2` | 0x10 | 0x10 | 2 | another counter for the current action | `Char_HeldByZombie`, `Char_StepPairedGrab6`, `Char_StepPairedGrab23` and 41 more |
| `timer3` | 0x12 | 0x12 | 2 | another counter for the current action | `Char_StepToDoorSpot`, `Char_SlideToDoorSpot`, `Char_SlideIntoSpotThenEndAction` and 25 more |
| `update` | 0x14 | 0x14 | 4 | the function that runs it each frame (per kind) | `initialize_or_restore_actor_slot_models` |
| `draw` | 0x18 | 0x18 | 4 | the function that draws it each frame | `initialize_or_restore_actor_slot_models` |
| `next` | 0x1C | 0x1C | 4 | next in its pool's list | none found |
| `prev` | 0x20 | 0x20 | 4 | the one before it in its pool's list | `Npc_Alloc` |
| `target` | 0x24 | 0x24 | 4 | who it goes for or aims at | `Enemy_FollowPendingTargetF2`, `Enemy_SetTargetByIdF2`, `Enemy_ApplyFollowMsg88` and 2 more |
| `unk_28` | 0x28 | 0x28 | 4 | Not named yet. (the thing of an item) who carries it | none found |
| (1 field not named yet) | 0x2C to 0x2F | 0x2C to 0x2F | 4 | not known yet | n/a |
| `unk30` | 0x30 | 0x30 | 1 | Not named yet. a character sets its character number here | `initialize_or_restore_actor_slot_models`, `Viewer_SetUpCharacter`, `Avatar_LoadAll` |
| `modelSlot` | 0x31 | 0x31 | 1 | (enemies) its model's slot (D_0042A2C0) | none found |
| `noHitTimer` | 0x32 | 0x32 | 1 | frames before it can be hit again; 0xFF: it cannot be hit | `Char_StepTilt`, `Char_StepTiltTurn`, `Char_StepStruck` and 230 more |
| `variant` | 0x33 | 0x33 | 1 | (enemies) its variant | `Enemy_InitFollower` |
| `model` | 0x34 | 0x34 | 4 | its loaded model (a Slot1468; characters still read it as ObjModel) | `initialize_or_restore_actor_slot_models`, `Avatar_LoadAll`, `place_viewer_characters` |
| `pos` | 0x38 | 0x38 | 12 | where it is in the room: three numbers, left-right, up-down and front-back | `push_actor_pair_apart`, `Char_StepToDoorSpot`, `hang_from_jaws` and 136 more |
| `prevPos` | 0x44 | 0x44 | 12 | pos when the frame began (characters: before the last move) | `Enemy30_LieDown`, `Effect_UpdateScatteredFragment`, `Licker_SnapToSurface` and 8 more |
| `mtx` | 0x50 | 0x50 | 64 | world matrix: rotation from rot; row 3 (0x80) is its position | `Enemy_Revive` |
| `rot` | 0x90 | 0x90 | 6 | angles, 0x10000 a turn; rot[1] is the heading | `Char_ShoulderPartner`, `Char_HeldByZombie`, `Char_StepShoved` and 168 more |
| (1 field not named yet) | 0x96 to 0x97 | 0x96 to 0x97 | 2 | not known yet | n/a |
| `spin` | 0x98 | 0x98 | 6 | turn per frame | `Crow_BeginPullOut`, `Actor_BeginSlide` |
| (1 field not named yet) | 0x9E to 0x9F | 0x9E to 0x9F | 2 | not known yet | n/a |
| `prevRot` | 0xA0 | 0xA0 | 8 | rot and unk96 when the frame began | `Player_Step`, `Char_ReceiveUpdate`, `Enemy30_UpdateF2` and 2 more |
| `forward` | 0xA8 | 0xA8 | 12 | characters: unit vector ahead of it; enemies that jump keep their fall here ([1] the launch speed) | `initialize_or_restore_actor_slot_models` |
| `scale` | 0xB4 | 0xB4 | 12 | how big it is drawn, one number per direction | `Effect_InitFollowerRender`, `initialize_custom_actor`, `Avatar_LoadAll` and 12 more |
| `vel` | 0xC0 | 0xC0 | 12 | speed per frame | `Char_StepStruck`, `Char_StepBlownAway`, `Char_StepStruckF2` and 9 more |
| `accel` | 0xCC | 0xCC | 12 | what vel gains a frame (some enemies keep a speed here) | `Char_StepStruck`, `Char_StepBlownAway`, `Char_StepSinkToDeath` and 6 more |
| `pushLocal` | 0xD8 | 0xD8 | 12 | a move for this frame in its own directions, then cleared | `Char_StepStruck`, `Char_StepBlownAway`, `Char_UpdateMatrix` and 12 more |
| `pushWorld` | 0xE4 | 0xE4 | 12 | the same in the room's directions | `Char_UpdateMatrix`, `Actor_MoveByPushes`, `initialize_or_restore_actor_slot_models` and 3 more |
| `moveScale` | 0xF0 | 0xF0 | 4 | times its motion's own movement | `initialize_sliding_wait_phase`, `begin_positive_x_return_after_pause`, `Slider_StartOut` and 4 more |
| `partShown` | 0xF4 | 0xF4 | 32 | per model part: drawn | `Char_SetPartVisibility`, `Task_CopyTargetAnchor`, `initialize_or_restore_actor_slot_models` and 1 more |
| (1 field not named yet) | 0x114 | 0x114 | 1 | not known yet | n/a |
| `contactFlags` | 0x115 | 0x115 | 1 | 1: leave it out of hits and collision | `RustedRods_FallAndStrike`, `Shot_FreeWhenHit`, `Weapon_StepShowAndHit` and 48 more |
| `touched` | 0x116 | 0x116 | 1 | something touched it this frame (two pairs below) | `Char_PlayBlowAndFollowUp`, `Player_Action2Steps0FAnd10F2` |
| `touch1Type` | 0x117 | 0x117 | 1 | the first one's type and number, 0xFF none | none found |
| `touch1Index` | 0x118 | 0x118 | 1 | not described in the code yet | none found |
| `touch2Type` | 0x119 | 0x119 | 1 | not described in the code yet | none found |
| `touch2Index` | 0x11A | 0x11A | 1 | not described in the code yet | none found |
| `unk11B` | 0x11B | 0x11B | 1 | Not named yet. cleared each frame with touched | none found |
| `partner` | 0x11C | 0x11C | 4 | who it holds, or who did the last thing to it | `Char_StepDoorHit`, `Char_ReceiveUpdate`, `Enemy_OnHit` |
| `hitPos` | 0x120 | 0x120 | 12 | where the hit effect appears in File 2 | none found |
| `hitDir` | 0x12C | 0x12C | 12 | the direction of the hit | `Char_StepDoorHit`, `Player_DieAsIfHitFromFront`, `Char_ReceiveUpdate` |
| `damage` | 0x138 | 0x138 | 4 | this frame's damage | `Char_StepDoorHit`, `Char_GuardBlockFrontHit`, `func_0063E180` |
| `hitStop` | 0x13C | 0x13C | 1 | frames both stand still after the hit (the name is a guess) | none found |
| `hurtStep` | 0x13D | 0x13D | 1 | which step of the hurt action (action 3) the hit starts: Char_TakePendingHit copies it to act[1]. 0x80 and up: a strong hit, which starts action 5 instead | `Char_StepDoorHit`, `Char_ReceiveUpdate` |
| `hitMotion` | 0x13E | 0x13E | 1 | which reaction (the name is a guess) | `Char_StepDoorHit`, `Player_DieAsIfHitFromFront`, `Char_ReceiveUpdate` and 5 more |
| `hitPending` | 0x13F | 0x13F | 1 | it has a hit to answer | `Char_ResetForRoomChange` |
| `hitStrength` | 0x140 | 0x140 | 1 | 0 to 2: row of the reaction motions | `Char_StepDoorHit`, `Player_DieAsIfHitFromFront`, `Char_StepBlownAway` and 3 more |
| `hitKind` | 0x141 | 0x141 | 1 | row of gHitEffects | `Char_ReceiveUpdate`, `Enemy_ApplyHurtStartMsg29`, `Enemy_ApplyHitBytesMsg63` and 4 more |
| `hitWeapon` | 0x142 | 0x142 | 1 | the kind of weapon that hit it | `Char_ReceiveUpdate` |
| `hitFlags` | 0x143 | 0x143 | 1 | 8: no damage; 1, 0x40 other | `Char_GuardBlockFrontHit`, `Char_ReceiveUpdate` |
| (1 field not named yet) | 0x144 to 0x147 | 0x144 to 0x147 | 4 | not known yet | n/a |
| `hitterType` | 0x148 | 0x148 | 1 | who hit it, as type and number (0xFF none) | `Char_StepDoorHit`, `Player_DieAsIfHitFromFront`, `Char_ReceiveUpdate` and 6 more |
| `hitterIndex` | 0x149 | 0x149 | 1 | not described in the code yet | `Char_StepDoorHit`, `Player_DieAsIfHitFromFront`, `Char_ReceiveUpdate` and 6 more |
| `hitterOwnerType` | 0x14A | 0x14A | 1 | and on whose behalf | `Char_StepDoorHit`, `Player_DieAsIfHitFromFront`, `Char_ReceiveUpdate` and 6 more |
| `hitterOwnerIndex` | 0x14B | 0x14B | 1 | not described in the code yet | `Char_StepDoorHit`, `Player_DieAsIfHitFromFront`, `Char_ReceiveUpdate` and 6 more |
| `unk14C` | 0x14C | 0x14C | 1 | Not named yet. | `Char_ReceiveUpdate` |
| (1 field not named yet) | 0x14D | 0x14D | 1 | not known yet | n/a |
| `staggerDamage` | 0x14E | 0x14E | 2 | (the name is a guess) | `func_0063E180` |
| (2 fields not named yet) | 0x150 to 0x153 | 0x150 to 0x153 | 4 | not known yet | n/a |
| `wallNormal` | 0x154 | 0x154 | 12 | the wall it touched | `Char_MoveCollSphere` |
| `wallPoint` | 0x160 | 0x160 | 12 | and where | `Char_MoveCollSphere` |
| `wallFlags` | 0x16C | 0x16C | 1 | 1: touched a wall this frame | none found |
| (1 field not named yet) | 0x16D to 0x16F | 0x16D to 0x16F | 3 | not known yet | n/a |
| `floorY` | 0x170 | 0x170 | 4 | the floor's height (characters: where a fall began) | `Char_StepMove`, `Char_UpdateFloor`, `Players_Update` and 1 more |
| `floorKind` | 0x174 | 0x174 | 1 | water, 0xFF none | `Char_UpdateFloor`, `AlphaHunter_LieDownPosture2F2`, `AlphaHunter_LieDownPosture1F2` |
| `floorSubKind` | 0x175 | 0x175 | 1 | not described in the code yet | none found |
| `floorId` | 0x176 | 0x176 | 2 | not described in the code yet | `Char_StepMove`, `Char_SettleAfterMove` |
| `floorNormal` | 0x178 | 0x178 | 12 | not described in the code yet | none found |
| `waterY` | 0x184 | 0x184 | 4 | the water's height | `Char_DetectWater` |
| `inWater` | 0x188 | 0x188 | 1 | not described in the code yet | `Char_DetectWater`, `Contact_SweepTrackedPoint`, `Char_UpdateFloor` |
| (1 field not named yet) | 0x189 to 0x18F | 0x189 to 0x18F | 7 | not known yet | n/a |
| `collMask` | 0x190 | 0x190 | 4 | what it collides with (grid flags) | `Players_Update`, `Char_StepMove`, `reset_player_frame_and_step` and 2 more |
| `collMask2` | 0x194 | 0x194 | 4 | not described in the code yet | `reset_player_frame_and_step` |
| `drawn` | 0x198 | 0x198 | 1 | it was drawn this frame | `draw_character_and_held_item`, `Npcs_Draw`, `Enemy_DrawAll` and 1 more |
| `weight` | 0x199 | 0x199 | 1 | who pushes whom when two actors meet (the name is a guess) | `initialize_or_restore_actor_slot_models`, `Enemy_EatNearestItem`, `Enemy_RunAction` and 4 more |
| (1 field not named yet) | 0x19A to 0x19B | 0x19A to 0x19B | 2 | not known yet | n/a |
| `shadowX` | 0x19C | 0x19C | 4 | where its shadow falls | `set_shadow_from_shadow_def`, `set_shadow_from_hit_shape` |
| `shadowZ` | 0x1A0 | 0x1A0 | 4 | not described in the code yet | `set_shadow_from_shadow_def`, `set_shadow_from_hit_shape` |
| `shadowLength` | 0x1A4 | 0x1A4 | 2 | (two-point shadows) | `set_shadow_from_shadow_def`, `set_shadow_from_hit_shape` |
| `shadowHeading` | 0x1A6 | 0x1A6 | 2 | not described in the code yet | `set_shadow_from_shadow_def`, `set_shadow_from_hit_shape` |
| `shadowDef` | 0x1A8 | 0x1A8 | 4 | the shadow's definition (its points or size) | `Enemy_EatNearestItem`, `Enemy_RunAction`, `Dog_RunHurtActionF2` and 10 more |
| `sphere` | 0x1AC | 0x1AC | 16 | collision sphere: offset and radius | `Enemy41_ChooseNext`, `Thanatos_ChooseNext` |
| `prevSphere` | 0x1BC | 0x1BC | 16 | sphere last frame | `Enemy41_ChooseNext`, `Thanatos_ChooseNext` |
| `sphereTurned` | 0x1CC | 0x1CC | 12 | sphere's offset through the matrix | `Char_MoveCollSphere` |
| `hitShape` | 0x1D8 | 0x1D8 | 4 | where it can be hit (spheres, ended by radius -1) | `Enemy_ApplyDeathMsg54`, `Enemy_StartHiddenWithOneHealth`, `Enemy41_ChooseNext` and 2 more |
| `unk1DC` | 0x1DC | 0x1DC | 4 | Not named yet. -> unkAEC | `initialize_or_restore_actor_slot_models` |
| `unk1E0` | 0x1E0 | 0x1E0 | 2 | Not named yet. | `push_actor_pair_apart`, `resolve_body_overlap` |
| `room` | 0x1E2 | 0x1E2 | 2 | the room it is in (Options.unk1C is the one we see) | `Player_LeaveRoomTemporarily`, `Players_RestoreRooms`, `Char_ReceiveUpdate` and 10 more |
| `motionTracks` | 0x1E4 | 0x1E4 | 384 | its motions, blended; [0] is the main one | `Char_StepReload`, `Char_StepCombineItems`, `Char_OrMotionTrackEvents` and 2 more |
| `motionTracks2` | 0x364 | 0x364 | 384 | the second copy, for the motion being blended in | `Char_StepToDoorSpot` |
| `rootMove` | 0x4E4 | 0x4E4 | 12 | its motion's own move this frame | `Char_ShoulderPartner`, `Char_HeldByLeechman`, `Char_HeldInJaws` and 133 more |
| (3 fields not named yet) | 0x4F0 to 0x513 | 0x4F0 to 0x513 | 36 | not known yet | n/a |
| `old514K` | 0x514 | 0x514 | 8 | not described in the code yet | `initialize_or_restore_actor_slot_models`, `Char_StepScriptedMotion`, `place_viewer_characters` |
| `anims` | 0x51C | 0x51C | 4 | not described in the code yet | none found |
| `motion` | 0x520 | 0x520 | 2 | the motion it plays | `Char_StartMotion`, `Char_ClimbToDoorLevelThenPlayAction`, `Char_StartMotionRef` and 9 more |
| (1 field not named yet) | 0x522 to 0x523 | n/a | 2 | not known yet | n/a |
| `layerCount` | 0x524 | 0x522 | 1 | how many of layers it uses | `initialize_or_restore_actor_slot_models`, `load_motion_file` |
| (1 field not named yet) | 0x525 to 0x527 | 0x523 | 1 / 3 | not known yet | n/a |
| `probeHit` | 0x528 | 0x524 | 12 | (players) where the probe ahead hit | none found |
| `probeNormal` | 0x534 | 0x530 | 12 | (players) the normal there | none found |
| `probeHitSomething` | 0x540 | 0x53C | 1 | (players) | `Char_ProbeAhead` |
| (1 field not named yet) | 0x541 to 0x543 | 0x53D to 0x53F | 3 | not known yet | n/a |
| `hp` | 0x544 | 0x540 | 2 | health | `Char_ChangeHealth`, `Char_Recover`, `Char_TakePendingHit` and 89 more |
| `maxHp` | 0x546 | 0x542 | 2 | its health when full | `initialize_or_restore_actor_slot_models`, `initialize_custom_actor` |
| `actionFlags` | 0x548 | 0x544 | 2 | set during an action, and each action clears bit 0 as it starts. 1: tilting to the ground (Char_TiltToGround runs tilt on by tiltStep); 2 (File 2): the hold style 0xC weapon is up | `Char_StepTilt`, `Char_StepTiltTurn`, `Player_Action2Steps0FAnd10` and 138 more |
| `moveFlags` | 0x54A | 0x546 | 2 | for this frame: 1 no wall collision, 2 keep the floor, 4 cannot be hit, 8 its motion's move unscaled, 0x20 carried by carryMove | `Players_Update`, `Char_StepFallAndKnockDown`, `play_descriptors39c_39e_clear_mask2` and 317 more |
| (1 field not named yet) | 0x54C | 0x548 | 1 | not known yet | n/a |
| `form` | 0x54D | 0x549 | 1 | enemies: variant in ThingKind.defs; characters: which of its models | `configure_scene_actor`, `Char_SetFormAndCostume`, `script_op_set_all_actor_byte54d` and 2 more |
| (1 field not named yet) | 0x54E | 0x54A | 1 | not known yet | n/a |
| `motionKind` | 0x54F | 0x54B | 1 | (characters) what its action is, for others to see | `Partner_SetOffScreenMotionKind`, `Char_StepDoorMotion`, `Char_WalkOutThroughDoor` and 300 more |
| (2 fields not named yet) | 0x550 to 0x551 | 0x54C to 0x54D | 2 | not known yet | n/a |
| `lookBone` | 0x552 | 0x54E | 1 | the bone others look at | `initialize_or_restore_actor_slot_models` |
| `castsShadow` | 0x553 | 0x54F | 1 | not described in the code yet | `Char_StepMove`, `Players_Update`, `Char_WalkToSpotPlayLongMotionNoShadow` and 52 more |
| `unk_554` | 0x554 | 0x550 | 1 | Not named yet. | `Enemy_InitFollower` |
| (1 field not named yet) | 0x555 to 0x55F | 0x551 to 0x55F | 11 / 15 | not known yet | n/a |
| `ik` | 0x560 | 0x560 | 1344 | (characters) legs (0, 1), arms, ... | none found |
| `leftFootY` | 0xAA0 | 0xAA0 | 4 | the floor under the left foot | `Char_PoseSkeletonWithFootIk` |
| `rightFootY` | 0xAA4 | 0xAA4 | 4 | not described in the code yet | `Char_PoseSkeletonWithFootIk` |
| `gravity` | 0xAA8 | 0xAA8 | 4 | not described in the code yet | `initialize_or_restore_actor_slot_models`, `place_viewer_characters`, `Viewer_SetUpCharacter` |
| (1 field not named yet) | 0xAAC to 0xAAF | 0xAAC to 0xAAF | 4 | not known yet | n/a |
| `unkAB0` | 0xAB0 | 0xAB0 | 4 | Not named yet. | `initialize_or_restore_actor_slot_models` |
| (1 field not named yet) | 0xAB4 to 0xAB7 | 0xAB4 to 0xAB7 | 4 | not known yet | n/a |
| `doorPending` | 0xAB8 | 0xAB8 | 1 | (characters) a door or the like wants it to go through | `Zone_OnDoorTouched`, `Zone_StepDoor`, `Zone_StepShutterHit` and 12 more |
| `doorAction` | 0xAB9 | 0xAB9 | 1 | which action | `Zone_StepDoor`, `Zone_OnDoorTouched`, `Zone_StepShutterHit` and 6 more |
| `atDoor` | 0xABA | 0xABA | 1 | not described in the code yet | `Zone_StepDoor`, `Zone_OnDoorTouched`, `DoorZone_TouchPrompt` |
| `doorModel` | 0xABB | 0xABB | 1 | not described in the code yet | `Zone_StartInteractionForCharacter`, `Zone_OnDoorTouched`, `Zone_StepDoor` and 3 more |
| `standPos` | 0xABC | 0xABC | 12 | where to stand for it | `Job_InitFourTargetPoses`, `Char_WalkToSpotThenPlayLongMotion`, `Char_WalkToSpotPlayLongMotionNoShadow` and 18 more |
| `standHeading` | 0xAC8 | 0xAC8 | 4 | not described in the code yet | `Zone_StartInteractionForCharacter`, `Job_InitFourTargetPoses`, `Char_TurnToGridExitSide` and 20 more |
| `walkOn` | 0xACC | 0xACC | 4 | how far to walk on from there | `Zone_StepDoor`, `Zone_OnDoorTouched`, `Job_InitFourTargetPoses` and 4 more |
| `doorId` | 0xAD0 | 0xAD0 | 1 | not described in the code yet | `Zone_OnDoorTouched`, `Zone_StepDoor`, `DoorZone_TouchPrompt` |
| `doorSide` | 0xAD1 | 0xAD1 | 1 | door or pose side id | `Zone_OnDoorTouched`, `Zone_StepDoor`, `DoorZone_TouchPrompt` |
| (1 field not named yet) | 0xAD2 to 0xAD3 | 0xAD2 to 0xAD3 | 2 | not known yet | n/a |
| `reactionPending` | 0xAD4 | 0xAD4 | 1 | not described in the code yet | `Char_TakePendingHit`, `Actor_QueueReaction`, `Job_AskThenFlagAndSound` and 10 more |
| `reaction` | 0xAD5 | 0xAD5 | 1 | which (D_006DDA80) | `Actor_QueueReaction`, `script_op_set_partner_action`, `Scr_MakeCharacterReact` and 1 more |
| (1 field not named yet) | 0xAD6 to 0xAE9 | 0xAD6 to 0xAE9 | 20 | not known yet | n/a |
| `unkAEA` | 0xAEA | 0xAEA | 2 | Not named yet. | `Job_WalkPlayerOutOfRoom`, `Job_StartWalkOnReaction` |
| (1 field not named yet) | 0xAEC to 0xB1B | 0xAEC to 0xB1B | 48 | not known yet | n/a |
| `grabHeld` | 0xB1C | 0xB34 | 1 | 1 while an enemy holds it | `Char_HeldAtBone`, `Char_HeldByDog`, `Char_HeldInJaws` and 2 more |
| (1 field not named yet) | n/a | 0xB1C | 1 | not known yet | n/a |
| `grabPartner` | 0xB1D | 0xB35 | 1 | the enemy's row of gEnemySets | `Char_HeldAtBone`, `Char_HeldByDog`, `Char_HeldInJaws` and 7 more |
| (1 field not named yet) | n/a | 0xB1D to 0xB33 | 23 | not known yet | n/a |
| `grabSignal` | 0xB1E | 0xB36 | 1 | what the enemy last said: a GRAB_ value | `Char_HeldByDog`, `Char_HeldByLeechman`, `Char_HeldByZombie` and 18 more |
| `unkB1F` | 0xB1F | 0xB37 | 1 | Not named yet. | `Enemy_ApplyHitBytesMsg63`, `Enemy_ApplyHitBytesMsg69`, `Enemy_ApplyDeadStartMsg70` and 3 more |
| `grabKind` | 0xB20 | 0xB38 | 1 | which hold it is | `Char_HeldAtBone`, `Char_HeldByDog`, `Char_HeldInJaws` and 2 more |
| (1 field not named yet) | 0xB21 | 0xB39 | 1 | not known yet | n/a |
| `grabTimer` | 0xB22 | 0xB3A | 2 | frames of a part of the hold | `Char_HeldAtBone`, `Char_HeldByDog`, `Char_HeldInJaws` and 7 more |
| `unkB24` | 0xB24 | 0xB3C | 4 | Not named yet. | `Char_HeldAtBone`, `Char_HeldByDog`, `Char_HeldInJaws` and 7 more |
| (1 field not named yet) | 0xB28 to 0xB33 | n/a | 12 | not known yet | n/a |
| `serverAnswer` | 0xB34 | 0xB4C | 1 | (online) to its request: 1 yes, 2 no | `Char_StepPickUp`, `wait_for_item_action_confirmation`, `clear_answer_and_send_item_message` and 6 more |
| `serverAnswerTo` | 0xB35 | 0xB4D | 1 | (online) which request | `Item_SetRequestReply`, `func_0065F590` |
| (1 field not named yet) | 0xB36 to 0xB3F | 0xB4E to 0xB57 | 10 | not known yet | n/a |
| `unkB40` | 0xB40 | 0xB58 | 1 | Not named yet. scripted motions run at half speed while it is set | none found |
| (2 fields not named yet) | n/a | 0xB40 to 0xB5F | 19 / 7 | not known yet | n/a |
| `lookAtKind` | 0xB48 | 0xB60 | 4 | what look mode 4 looks at: 0 the point, 1 lookAtChar | none found |
| `lookAtChar` | 0xB4C | 0xB64 | 4 | (its bone 2, at bone 0's height + 0xB50) | none found |
| (1 field not named yet) | 0xB50 to 0xB53 | 0xB68 to 0xB6B | 4 | not known yet | n/a |
| `lookAtPos` | 0xB54 | 0xB6C | 12 | not described in the code yet | none found |
| `lookFrames` | 0xB60 | 0xB78 | 4 | look mode 4's frames | `Char_UpdateHeadAim` |
| (6 fields not named yet) | 0xB64 to 0xB8F | 0xB7C to 0xBA7 | 44 | not known yet | n/a |
| `tilt` | 0xB90 | 0xBA8 | 4 | how far tilted to the ground (0 to 1) | `Char_TiltToGround`, `Char_StepTilt`, `Char_StepTiltTurn` and 12 more |
| `tiltStep` | 0xB94 | 0xBAC | 4 | per frame | `Char_StepTilt`, `Char_StepTiltTurn`, `Char_FallDownLieAndGetUp` and 8 more |
| `character` | 0xB98 | 0xBB0 | 1 | which character it is (0 to 7 the players') | `Players_SetUpFromBootInfo`, `configure_scene_actor`, `initialize_or_restore_actor_slot_models` and 4 more |
| `motionGroup` | 0xB99 | 0xBB1 | 1 | which of the two shared motion sets | `initialize_or_restore_actor_slot_models` |
| `unkB9A` | 0xB9A | nil | 1 | Not named yet. | `initialize_or_restore_actor_slot_models` |
| `condition` | 0xB9B | 0xBB2 | 1 | 0 fine, 1 caution, 2 danger, 3 zero | `Player_SetHealthClass`, `hold_visual1e_secondary_descriptor`, `Char_StartMotion` and 8 more |
| `prevCondition` | 0xB9C | 0xBB3 | 1 | not described in the code yet | `Char_StartMotion`, `start_motion_with_second_motion`, `initialize_actor_zero_health_flags` and 3 more |
| `unkB9D` | 0xB9D | 0xBB5 | 3 | Not named yet. | `Char_HeldAtBone`, `Char_HeldByDog`, `Char_HeldInJaws` and 9 more |
| `status` | 0xBA0 | 0xBB8 | 4 | 1 poisoned, 2 bleeding, 8 and 0x10 dying, 0x20 dead, 0x120 down, 0x800 cannot be hurt | `Players_Update`, `Player_UpdateVirus`, `Char_Recover` and 167 more |
| `flags` | 0xBA4 | 0xBBC | 4 | infected for good | `Player_RoomStartOther`, `Players_Update`, `Player_UpdateVirus` and 120 more |
| `motionSpeed` | 0xBA8 | 0xBC0 | 4 | frames its motion moves on a frame | `Char_StepFire`, `actor_action_one_states_09_0a_0b`, `Char_StartWalkMotion` and 92 more |
| `virus` | 0xBAC | 0xBC4 | 4 | the virus gauge | `adjust_virus_gauge_with_gates`, `Player_UpdateVirus`, `Char_ReceiveUpdate` and 5 more |
| `critChance` | 0xBB0 | 0xBD4 | 4 | added to a weapon's chance of a critical hit | `Player_RollCritChance`, `Player_ResetProgress` and 1 more |
| `npcModel` | 0xBB4 | 0xBC8 | 2 | (NPCs) their model + 1, 0 a player's character | `Players_SetUpFromBootInfo`, `configure_scene_actor`, `restore_saved_players` and 1 more |
| `virusHold1` | 0xBB6 | 0xBCA | 2 | (players) frames three medicines hold the virus back | `Player_UpdateVirus`, `Player_ResetProgress`, `SuspendedGame_Restore` |
| `virusHold2` | 0xBB8 | 0xBCC | 2 | not described in the code yet | `Player_UpdateVirus`, `Player_ResetProgress`, `SuspendedGame_Restore` |
| `virusHold3` | 0xBBA | 0xBCE | 2 | not described in the code yet | `Player_UpdateVirus`, `SuspendedGame_Restore` |
| `costume` | 0xBBC | 0xBD0 | 1 | not described in the code yet | `Players_SetUpFromBootInfo`, `Char_SetFormAndCostume`, `restore_saved_players` and 1 more |
| `pushFrames` | 0xBBD | 0xBD1 | 1 | not described in the code yet | `route_grid_slot_request_by_answer`, `Char_CheckZonesAndIdle`, `Char_CheckStandActions` and 1 more |
| `virusRate` | 0xBBE | 0xBD2 | 1 | (NPCs) low 3 bits: row of D_006E6BF0 | none found |
| (1 field not named yet) | 0xBBF | n/a | 1 | not known yet | n/a |
| `walkScale` | 0xBC0 | 0xBD8 | 4 | times the walking speed | `initialize_or_restore_actor_slot_models` |
| `damageScale` | 0xBC4 | 0xBDC | 4 | times the damage it does | `initialize_or_restore_actor_slot_models` |
| `aimPitch` | 0xBC8 | 0xBE0 | 2 | (players) the gun's elevation: -0x2000 (down) to 0x2000 (up) | `Player_UpdateGunElevation`, `Char_StepAimAtTarget`, `Char_LeanToAim` and 20 more |
| `unkBCA` | 0xBCA | 0xBE2 | 4 | Not named yet. [3]: 1 from when a shot's height is picked | `pick_aim_height`, `pick_exact_height`, `Char_StepAim` and 5 more |
| `stickHeading` | 0xBCE | 0xBE6 | 2 | (players) the stick's direction in the room | `Player_SetStickButtons`, `Char_StepToDoorSpot`, `Avatar_StickToButtons` |
| `unkBD0` | 0xBD0 | 0xBE8 | 1 | Not named yet. set when scripted reaction 0x2E starts | `Char_DoZoneAction`, `Player_CancelForReaction`, `Actor_RunActionFive` and 19 more |
| `lookMode` | 0xBD1 | 0xBE9 | 1 | the head's look (Char_UpdateHeadLook) | `Char_UpdateHeadLook`, `Char_UpdateHeadAim`, `Char_ReadHeadTurn` and 1 more |
| `lookTime` | 0xBD2 | 0xBEA | 2 | frames left of its turn | `Char_UpdateHeadLook`, `Char_TurnHead`, `Char_UpdateHeadAim` and 2 more |
| `f2_unkBD3` | nil | 0xBD3 | 1 | Not named yet. | `Char_ReceiveUpdate`, `Char_SendUpdate` |
| `lookStep` | 0xBD4 | 0xBEC | 4 | the turn per frame (x, y) | `Char_TurnHead`, `Char_ReadHeadTurn`, `Char_ResetHeadLook` |
| `headAngle` | 0xBD8 | 0xBF0 | 4 | the head's angles (x, y) | `Char_UpdateHeadLook`, `Char_TurnHead`, `Char_ReadHeadTurn` and 2 more |
| `headAngleSet` | 0xBDC | 0xBF4 | 4 | the same, as last set | `Players_Update`, `Char_TurnHead`, `reset_player_frame_and_step` and 2 more |
| `lookAt` | 0xBE0 | 0xBF8 | 4 | who it looks at | `Char_UpdateHeadLook`, `Char_ReadHeadTurn`, `Char_ResetHeadLook` |
| `unkBE4` | 0xBE4 | 0xBFC | 12 / 4 | Not named yet. | `Dog_PickIdleStepF2`, `Enemy30_PickRandomStep`, `Zombie_ChooseReachStep` and 14 more |
| `headMtx` | 0xBF0 | 0xC00 | 64 | the head bone's matrix | `Enemy_FollowPendingTargetF2`, `Enemy_ApplyTargetMsg24` |
| `lookWait` | 0xC30 | 0xC40 | 2 | frames before it looks for someone else | `Char_UpdateHeadLook`, `Char_ReadHeadTurn`, `Char_ResetHeadLook` |
| `unk_C32` | 0xC32 | 0xC42 | 2 | Not named yet. | `Char_StepStruck`, `Char_StepBlownAway`, `Enemy_FollowPendingTargetF2` and 3 more |
| `moveStart` | 0xC34 | 0xC44 | 12 | (going through a door) where it started | `Char_HeldByLeechman`, `Char_ShoulderPartner`, `Char_ClimbToDoorLevelThenPlayAction` and 36 more |
| `moveSum` | 0xC40 | 0xC50 | 12 | its motion's moves since | `Char_WalkOutThroughDoor`, `Char_WalkToSpotThenPlayThreeMotions`, `Char_StepDoor` and 23 more |
| `moveHeading` | 0xC4C | 0xC5C | 2 | the heading it started on | `Char_ShoulderPartner`, `Char_ClimbToDoorLevelThenPlayAction`, `Char_WalkToSpotThenPlayThreeMotions` and 37 more |
| `unkC4E` | 0xC4E | 0xC5E | 2 | Not named yet. | `Char_StepToDoorSpot`, `Char_StepAimAtTarget`, `Char_ShoulderPartner` and 14 more |
| `breathTimer` | 0xC50 | 0xC60 | 2 | not described in the code yet | `Char_Breathe`, `Char_StepScriptedOffset`, `Caterpillar_FindPlayerToCatch` and 6 more |
| `breathKey` | 0xC52 | 0xC62 | 1 | not described in the code yet | `Char_Breathe` |
| `hasTarget` | 0xC53 | 0xC63 | 1 | (partners) | `Players_Update`, `resolve_body_overlap`, `Actors_UpdatePushing` and 1 more |
| `targetId` | 0xC54 | 0xC64 | 4 | (partners) the watched character | `resolve_body_overlap` |
| `bleedHurtWait` | 0xC58 | 0xC68 | 2 | (bleeding) frames to its next hurt | `Char_UpdateBleedPoison`, `Char_SetStatusOrStartBleeding` |
| `bleedTimeLeft` | 0xC5A | 0xC6A | 2 | (bleeding) frames left | `Char_UpdateBleedPoison`, `Char_SetStatusOrStartBleeding`, `SuspendedGame_Restore` |
| (1 field not named yet) | 0xC5C to 0xC5D | 0xC6C to 0xC6D | 2 | not known yet | n/a |
| `deathWait` | 0xC5E | 0xC6E | 2 | frames before a dying player falls | `Char_CheckDeath` |
| `poisonHurtWait` | 0xC60 | 0xC70 | 2 | (poison) frames to its next hurt | `Char_UpdateBleedPoison` |
| `turnTime` | 0xC62 | 0xC72 | 2 | (infected for good) frames before it turns | `Player_UpdateDyingInfection`, `SuspendedGame_Restore`, `func_0063E070` |
| `unkC64` | 0xC64 | 0xC74 | 1 | Not named yet. a joint action asked for (2 pending) | `Char_StartJointAction`, `Char_HandleJointRequest`, `Char_ClearJointRequest` and 7 more |
| `unkC65` | 0xC65 | 0xC75 | 1 | Not named yet. which (1 to 4) | `Char_StartJointAction`, `Char_HandleJointRequest`, `Char_ClearJointRequest` and 1 more |
| `unkC66` | 0xC66 | 0xC76 | 2 | Not named yet. | `Char_StartJointAction`, `Char_HandleJointRequest`, `Char_ClearJointRequest` and 3 more |
| `unk_C68` | 0xC68 | 0xC78 | 1 | Not named yet. | `Char_StartJointAction` |
| (7 fields not named yet) | 0xC69 to 0xC73 | 0xC79 to 0xC83 | 11 | not known yet | n/a |
| `actionAsked` | 0xC74 | 0xC84 | 1 | the action button asks for something | `Char_CheckActionButton`, `Char_StartRequestWithNearbyActor`, `Zone_MarkTouchingCharacter` and 1 more |
| `actionAskedKind` | 0xC75 | 0xC85 | 1 | what (1 a thing to open, 2 ...) | `Zone_MarkTouchingCharacter`, `Char_TurnToGridExitSide` |
| `actionAskedArg` | 0xC76 | 0xC86 | 1 | not described in the code yet | `Char_ClimbOntoPushBox`, `Zone_MarkTouchingCharacter` |
| (1 field not named yet) | 0xC77 | 0xC87 | 1 | not known yet | n/a |
| `pickUpAsked` | 0xC78 | 0xC88 | 1 | a pick-up is waiting (1; 3) | `Char_CheckActionButton`, `Char_ReceiveUpdate`, `Char_SendUpdate` and 2 more |
| `pickUpHeight` | 0xC79 | 0xC89 | 1 | how it picks up (the height, 2 from someone) | `Char_ReceiveUpdate`, `Char_SendUpdate`, `Char_StartPickUp` and 2 more |
| `pickUpItem` | 0xC7A | 0xC8A | 1 | the item it picks up | `Char_ReceiveUpdate`, `Char_SendUpdate`, `Char_StartPickUp` and 2 more |
| (1 field not named yet) | 0xC7B | 0xC8B | 1 | not known yet | n/a |
| `handItem` | 0xC7C | 0xC8C | 1 | the item in hand (0xFF none) | `Char_ReceiveUpdate`, `change_single_actor_current_item`, `repeat_item_operation_bounded` and 18 more |
| `otherHandItem` | 0xC7D | 0xC8D | 1 | the item in the other hand | `Char_LetGoOfItem` |
| (1 field not named yet) | 0xC7E | 0xC8E | 1 | not known yet | n/a |
| `useItem` | 0xC7F | 0xC8F | 1 | the item it uses or takes in hand | `Char_ReceiveUpdate`, `Item_UseAtSpotWithServer`, `ItemScreen_UseOnCharacter` and 12 more |
| `unk_C80` | 0xC80 | 0xC90 | 1 | Not named yet. | `Item_TakeConfirmed`, `Char_ReceiveUpdate` |
| (1 field not named yet) | 0xC81 | 0xC91 | 1 | not known yet | n/a |
| `usedSlot` | 0xC82 | 0xC92 | 1 | the item used on someone this frame | `Players_Update`, `ItemScreen_UseOnCharacter`, `Partner_ChooseGoal` and 4 more |
| `loadPlace` | 0xC83 | 0xC93 | 1 | where in items the thing to load the weapon with is | `Char_StepReload` |
| `items` | 0xC84 | 0xC94 | 4 | what it carries (item slots) | `ItemMenu_RunBox`, `Char_TidyItems`, `ItemMenu_RunScreen` and 5 more |
| `extraItems` | 0xC88 | 0xC98 | 32 | more (items 400 to 420) | `Char_AddExtraItem`, `ItemMenu_RunBox`, `Char_TidyItems` and 6 more |
| `weaponKind` | 0xCA8 | 0xCB8 | 2 | the weapon in hand, 0 none | `Char_ReceiveUpdate`, `Char_LetGoOfItem`, `change_single_actor_current_item` and 20 more |
| `loadItem` | 0xCAA | 0xCBA | 1 | (loading one item with another) the item | `Char_ReceiveUpdate`, `combine_items`, `Char_StartCombineItems` |
| `loadWith` | 0xCAB | 0xCBB | 1 | and what goes in | `Char_ReceiveUpdate`, `combine_items`, `Char_StartCombineItems` |
| `loadWay` | 0xCAC | 0xCBC | 1 | the way it is loaded: its parts start at 10 times this | `Char_StepCombineItems` |
| `loadShown` | 0xCAD | 0xCBD | 1 | (File 2) which gun's last motion plays (1, 2) | `Char_StepCombineItems`, `Char_StepReload`, `Players_Update` and 1 more |
| `pushObject` | 0xCB0 | 0xCC0 | 1 | not described in the code yet | `Players_Update`, `Char_ReceiveUpdate`, `Player_BecomeZombie` and 4 more |
| (1 field not named yet) | 0xCB1 | 0xCC1 | 1 | not known yet | n/a |
| `sphereTime` | 0xCB2 | 0xCC2 | 1 | frames sphere takes to reach sphereGoal | `Char_ApplyMotionRef` |
| (1 field not named yet) | 0xCB3 to 0xCB7 | 0xCC3 to 0xCC7 | 5 | not known yet | n/a |
| `sphereGoal` | 0xCB8 | 0xCC8 | 4 | not described in the code yet | `Caterpillar_GlideToSentPose`, `Licker_GlideToSavedPointStep`, `Enemy30_GlideToSentPoseF2` and 9 more |
| (2 fields not named yet) | 0xCBC to 0xCC3 | 0xCCC to 0xCD3 | 8 | not known yet | n/a |
| `unkCC4` | 0xCC4 | 0xCD4 | 2 | Not named yet. | `Caterpillar_GlideToSentPose`, `Licker_GlideToSavedPointStep`, `Enemy30_GlideToSentPoseF2` and 9 more |
| (1 field not named yet) | 0xCC6 to 0xCC7 | 0xCD6 to 0xCD7 | 2 | not known yet | n/a |
| `sphereStep` | 0xCC8 | 0xCD8 | 12 | per frame | `Caterpillar_GlideToSentPose`, `Licker_GlideToSavedPointStep`, `Enemy30_GlideToSentPoseF2` and 14 more |
| `aimPitchAdd` | 0xCD4 | nil | 2 | (players) added to aimPitch | `Char_FindAimTarget`, `Char_ReceiveUpdate` |
| `aimHeading` | 0xCD6 | nil | 2 | (players) the heading to the aim's target | `Char_FindAimTarget` |
| `unkCD8` | 0xCD8 | nil | 2 | Not named yet. | `Char_FindAimTarget` |
| (1 field not named yet) | 0xCDA to 0xCDB | n/a | 2 | not known yet | n/a |
| `unkCDC` | 0xCDC | 0xCE4 | 1 | Not named yet. when an aim starts or ends | `Char_FindAimTarget`, `Char_PickAimTarget`, `Enemy_ReappearAction` and 24 more |
| `struggle` | 0xCDD | 0xCE5 | 1 | (held) button presses still needed to get free | `Struggle_StepGrab1And2`, `Char_StartMashCount`, `ready_held_item_use` and 57 more |
| `wallPush` | 0xCDE | 0xCE6 | 2 | frames pushed against a wall | `Char_CheckObstacle`, `AlphaHunter_ResetStep`, `Enemy_ReappearAction` and 18 more |
| `motionSource` | 0xCE0 | 0xCE8 | 1 | whose motion set it plays (0xFF another character's) | `actor_action_one_states48_49_direct`, `Char_NoteMotionSource`, `Char_PlayScriptedMotion` |
| `motionSourceArg` | 0xCE1 | 0xCE9 | 1 | which set (or that character) | `actor_action_one_states48_49_direct`, `Char_NoteMotionSource`, `Char_PlayScriptedMotion` |
| `motionPassed` | 0xCE2 | 0xCEA | 1 | past frame motionMark; 0x20, 0x40 ... | `Char_RemapStep`, `advance_four_tracks_then_blend`, `Actor_AdvanceMotionTracks` and 29 more |
| `motionMark` | 0xCE3 | 0xCEB | 1 | a frame of the motion | `Char_ApplyMotionRef` |
| (2 fields not named yet) | 0xCE4 to 0xCE7 | 0xCEC to 0xCEF | 4 | not known yet | n/a |
| `fadeColor` | 0xCE8 | 0xCF0 | 4 | colour it is drawn in (top byte: opacity) | `Char_FadeColourUp`, `Char_FadeColourDown`, `Char_StartColorFade` and 7 more |
| `fadeStep` | 0xCEC | 0xCF4 | 4 | not described in the code yet | `Char_StartColorFade`, `Char_FadeColourUp`, `Char_FadeColourDown` and 7 more |
| `fadeTime` | 0xCF0 | 0xCF8 | 4 | frames left | `Char_StartColorFade`, `Char_FadeColourUp`, `Char_FadeColourDown` and 7 more |
| `lastMove` | 0xCF4 | 0xCFC | 12 | how far it went this frame | `Char_StepMove`, `Char_SettleAfterMove`, `Enemy_ApplyHurtStartMsg29` |
| (1 field not named yet) | 0xD00 to 0xD03 | n/a | 4 | not known yet | n/a |
| `motions2` | 0xD04 | 0xD08 | 12 | (as motions) | `initialize_or_restore_actor_slot_models` |
| `startingMotion` | 0xD10 | 0xD14 | 1 | 1 while a special animation is being started | `Player_SetButtonModeOrStartStep6E`, `Char_StepWalk`, `Char_StepRun` and 230 more |
| (2 fields not named yet) | 0xD11 to 0xD13 | 0xD15 to 0xD17 | 3 | not known yet | n/a |
| `unkD14` | 0xD14 | 0xD18 | 2 | Not named yet. | `Enemy_StepLunge` |
| (1 field not named yet) | 0xD16 to 0xD17 | 0xD1A to 0xD1B | 2 | not known yet | n/a |
| `unkD18` | 0xD18 | 0xD1C | 2 | Not named yet. | `Enemy_RunFallAction` |
| (1 field not named yet) | 0xD1A to 0xD27 | 0xD1E to 0xD2B | 14 | not known yet | n/a |
| `unkD28` | 0xD28 | 0xD2C | 4 | Not named yet. a frame counter (-1: stopped) | `Player_CountFrameD28`, `Player_ResetProgress`, `clear_nonnull_class_zero_actor_d28_word` and 4 more |
| `unkD2C` | 0xD2C | 0xD30 | 4 | Not named yet. another | `Player_ClearFrameCounterD2C`, `Player_CountFrameD2C`, `Player_ResetProgress` and 1 more |
| (1 field not named yet) | 0xD30 to 0xD31 | 0xD34 to 0xD35 | 2 | not known yet | n/a |
| `fired` | 0xD32 | 0xD36 | 1 | it has fired since the room started | `Player_RoomStart`, `Char_ReceiveUpdate`, `Char_StepStyleShot` and 6 more |
| `unk_D33` | 0xD33 | 0xD37 | 1 | Not named yet. | `Effect_RunStepOrEndIfTargetGone` |
| (3 fields not named yet) | 0xD34 to 0xD73 | 0xD38 to 0xD77 | 64 | not known yet | n/a |
| `pushEnd` | 0xD74 | 0xD78 | 12 | where a push ends | `set_actor_d90_target_xyz`, `Caterpillar_SetGoalToNearestNode`, `Char_SetPushTo` and 1 more |
| `pushStep` | 0xD80 | 0xD84 | 12 | the push per frame | `Char_StepNetPush`, `initialize_or_restore_actor_slot_models`, `set_actor_d90_target_xyz` and 3 more |
| `pushEndHeading` | 0xD8C | 0xD90 | 2 | not described in the code yet | `Char_ReceiveUpdate` |
| `pushTurn` | 0xD8E | 0xD92 | 2 | the turn per frame | `Char_StepNetPush`, `initialize_or_restore_actor_slot_models`, `set_actor_d90_target_xyz` and 6 more |
| `pushTime` | 0xD90 | 0xD94 | 2 | the push's frames left | `Char_StepNetPush`, `Char_ReceiveUpdate`, `initialize_or_restore_actor_slot_models` and 4 more |
| `itemEvents` | 0xD92 | 0xD96 | 2 | what it did with items this frame (1 took, 2 swapped, 4 combined, 0x40 used ...) | `Players_Update`, `Player_LeaveRoomTemporarily`, `Char_ReceiveUpdate` and 30 more |
| `startPos` | 0xD94 | 0xD98 | 12 | where its action started | `Char_SaveStart` |
| `startHeading` | 0xDA0 | 0xDA4 | 2 | not described in the code yet | `Char_SaveStart`, `Char_ClearStart` |
| `itemA` | 0xDA2 | 0xDA6 | 1 | the item of itemEvents | `acquire_or_replace_single_inventory_item`, `Item_RemoveFromRoomForActor`, `remove_bank_item` and 12 more |
| `itemB` | 0xDA3 | 0xDA7 | 1 | the other one, or its holder | `acquire_or_replace_single_inventory_item`, `remove_bank_item`, `Item_SwapRoomItemAndLog` and 7 more |
| `itemHolder` | 0xDA4 | 0xDA8 | 1 | not described in the code yet | `Item_CombineRoomAndHeld`, `Char_UseItem`, `acquire_or_replace_single_inventory_item` and 2 more |
| `unkDA5` | 0xDA5 | 0xDA9 | 1 | Not named yet. | `Char_ReceiveUpdate` |
| `lastRequest` | 0xDA6 | 0xDAA | 1 | (online) the last request's number | `clear_answer_and_send_item_message` |
| `requestId` | 0xDA7 | 0xDAB | 1 | (online) the current request | `clear_answer_and_send_item_message` |
| `talk` | 0xDA8 | 0xDAC | 1 | (players) wants to ad-lib | `Talk_Update`, `Talk_UpdateChar`, `Talk_CheckInput` and 2 more |
| `talkCmd` | 0xDA9 | 0xDAD | 1 | which (D_0023AFA8 / D_0023AFB0) | `Talk_Update`, `Talk_CheckInput`, `Talk_UpdateChar` and 1 more |
| `unkDAA` | 0xDAA | 0xDAE | 2 | Not named yet. 1 while picked talk waits for its time | `Talk_UpdateChar`, `Talk_SayPicked`, `Talk_AfterLine` |
| `others` | 0xDAC | 0xDB0 | 4 / 8 | (players) the other players' characters (0xFF: none) | `Talk_UpdateChar` |
| `talkWait` | 0xDB0 | 0xDC0 | 4 | frames before it may talk again | `Talk_UpdateChar`, `Talk_SayPicked`, `Talk_AfterLine` |
| `talkEntry` | 0xDB4 | 0xDC4 | 4 | the talk entry it says | `Char_ReceiveUpdate`, `Talk_PickReply`, `Talk_ChooseSpeech` and 1 more |
| `unkDB8` | 0xDB8 | 0xDC8 | 4 | Not named yet. | `Char_ReceiveUpdate`, `Char_SendUpdate` |
| `othersModel` | nil | 0xDB8 | 8 | and the NPC model + 1 each has (0: none) | none found |
| `talkTime` | 0xDBC | 0xDCC | 2 | frames left of the speech | `Talk_UpdateChar`, `Talk_StartSpeech` |
| `unkDBE` | 0xDBE | 0xDCE | 2 | Not named yet. | `Talk_PickReply`, `Talk_ChooseSpeech`, `Talk_UpdateChar` |
| `talkPicked` | 0xDC0 | 0xDD0 | 1 | not described in the code yet | `Talk_UpdateChar`, `Char_ReceiveUpdate`, `Talk_PickReply` and 4 more |
| `unkDC1` | 0xDC1 | 0xDD1 | 1 | Not named yet. | `Char_ReceiveUpdate`, `Talk_UpdateChar`, `Talk_SayPicked` |
| `listener` | 0xDC2 | 0xDD2 | 2 | who it talks to: a character, or an NPC's model + 1 (-1) | `Talk_FindListener`, `Char_ReceiveUpdate` |
| (1 field not named yet) | 0xDC4 | 0xDD4 | 1 | not known yet | n/a |
| `keepListener` | 0xDC5 | 0xDD5 | 1 | while within 300 | `Talk_FindListener`, `Talk_UpdateChar` |
| (1 field not named yet) | 0xDC6 | 0xDD6 | 1 | not known yet | n/a |
| `listenerPlayer` | 0xDC7 | 0xDD7 | 1 | the player number it talks to, else -1 (an NPC) | `Talk_FindListener`, `Char_ReceiveUpdate` |
| `hasTalked` | 0xDC8 | 0xDD8 | 4 | not described in the code yet | `Talk_UpdateChar` |
| `talkGap` | 0xDCC | 0xDDC | 4 | frames between its last two talks | `Talk_UpdateChar` |
| `sinceTalk` | 0xDD0 | 0xDE0 | 4 | frames since it last talked | `Talk_UpdateChar` |
| `unkDD4` | 0xDD4 | 0xDE4 | 4 | Not named yet. | `Char_ReceiveUpdate` |
| (1 field not named yet) | 0xDD8 to 0xE57 | 0xDE8 to 0xE67 | 128 | not known yet | n/a |
| `eyes` | 0xE58 | 0xE68 | 288 | the eyes' drift (3 used of each 9) | none found |
| `ctrl` | 0xF78 | 0xF88 | 48 | (players) the controls | `apply_actor_steering_flags`, `Player_SetStickButtons`, `Partner_StepFireWeapon` and 13 more |
| `cutStick` | 0xFA8 | 0xFB8 | 2 | (players) the stick's angle when the camera cut | `Player_SetStickButtons`, `play_resource_release_descriptors2d7_26e`, `delay_resource_release` and 2 more |
| `keepDirection` | 0xFAA | 0xFBA | 1 | (players) keep walking the old way since the cut | `Player_SetStickButtons`, `Actor_RunActionFive`, `play_resource_release_descriptors2d7_26e` and 4 more |
| `unkFAB` | 0xFAB | 0xFBB | 1 | Not named yet. | `Players_Update`, `reset_player_frame_and_step` |
| `unkFAC` | 0xFAC | 0xFBC | 4 | Not named yet. (players, online) | none found |
| `unk_FB0` | 0xFB0 | 0xFCA | 4 / 6 | Not named yet. | `func_00631CE0`, `func_00631C50` |
| `held` | 0xFB4 | 0xFD0 | 1 | what it holds for others, 0xFF nothing | none found |
| (1 field not named yet) | 0xFB5 to 0xFB6 | 0xFD1 to 0xFD2 | 2 | not known yet | n/a |
| `way` | 0xFB7 | 0xFD3 | 1 | how it moves (Npc_StepWay) | `Npc81_Init`, `func_006A08C0`, `func_00712E00` and 6 more |
| `wayStep` | 0xFB8 | 0xFD4 | 1 | not described in the code yet | `Npc_WayRunTo`, `Npc_WayBackAwayTo`, `Npc_WayTurnToFacing` and 16 more |
| `unkFB9` | 0xFB9 | 0xFD5 | 19 | Not named yet. | `Char_StepComputerRun` |
| (1 field not named yet) | n/a | 0xFC0 to 0xFC7 | 8 | not known yet | n/a |
| `aimWait` | nil | 0xFC8 | 2 | frames the aim step waits, set as the weapon comes up | `Char_StepAim` |
| `unkFCC` | 0xFCC | 0xFE8 | 1 | Not named yet. | `Npc_WayRunTo`, `Npc_WayBackAwayTo`, `Npc_WayTurnToFacing` and 16 more |
| `unkFCD` | 0xFCD | 0xFE9 | 7 | Not named yet. | `func_007131C0`, `func_007133F0` |
| `unkFD4` | 0xFD4 | 0xFF0 | 2 | Not named yet. | `Npc81_RunScript`, `func_006F8C80`, `func_006F8D40` and 1 more |
| `unkFD6` | 0xFD6 | 0xFF2 | 6 | Not named yet. | `Npc81_RunScript`, `func_006F8C80`, `func_006F8D40` and 1 more |
| `walkGoal` | 0xFDC | 0xFFC | 12 | (way 1) where it walks to | none found |
| (1 field not named yet) | 0xFE8 to 0xFEF | n/a | 8 | not known yet | n/a |
| `isNpc` | 0xFF0 | 0xBB4 | 1 | (players) a computer-controlled partner | `Players_SetUpFromBootInfo`, `restore_saved_players` |
| `unkFF1` | 0xFF1 | 0x100D | 1 | Not named yet. | `Scr_SetPartnerStopped`, `Partner_ResetBrain`, `SuspendedGame_Restore` and 1 more |
| `unkFF2` | 0xFF2 | 0x100E | 2 | Not named yet. | `Partner_PickHeading`, `func_00823FF0`, `Partner_StepFrame` and 15 more |
| `goal` | 0xFF4 | 0x1010 | 2 | (partners) what it is about | `Partner_SetGoal` |
| `prevGoal` | 0xFF6 | 0x1012 | 2 | not described in the code yet | `Partner_SetGoal` |
| `aiStep` | 0xFF8 | 0x1014 | 2 | (partners) the moving step it runs | `Partner_SetAction`, `Npc37_WaitToArrive` |
| `f2_unkFF8` | nil | 0xFF8 | 4 | Not named yet. File 2 reads the way point at 0xFFC | `func_007131C0`, `func_007133F0` |
| `prevAiStep` | 0xFFA | 0x1016 | 2 | not described in the code yet | `Partner_SetAction` |
| `thinkStep` | 0xFFC | 0x1018 | 4 | (partners) the thinking step's state | `Partner_RunFightThink`, `run_policy_cat5_bucket2`, `run_policy_cat1_random` and 72 more |
| `thinkTimer` | 0x1000 | 0x101C | 8 | not described in the code yet | `run_single_actor_timed_local_wander_goal`, `Partner_StepWhileDown`, `Partner_TakeOfferedItem` and 9 more |
| `moveSubStep` | 0x1008 | 0x1024 | 4 | (partners) the moving step's state | `Partner_RunMoveReason`, `Partner_StepWalkUpAndFire`, `Partner_StepAimAndUse` and 34 more |
| (1 field not named yet) | n/a | 0x1008 to 0x100C | 5 | not known yet | n/a |
| `waitPlace` | 0x100C | 0x1028 | 1 | (partners) the place they wait at | `func_00822520`, `advance_off_room_waypoint_timer`, `Partner_TakeWayToRoom` and 4 more |
| `goalPlace` | 0x100D | 0x1029 | 1 | the place it heads for | `set_single_actor_navigation_destination`, `script_op_warp_partner_to_room` |
| `nextPlace` | 0x100E | 0x102A | 1 | the place it goes to next | `set_single_actor_navigation_destination`, `advance_single_actor_navigation` |
| `prevNextPlace` | 0x100F | 0x102B | 1 | not described in the code yet | `set_single_actor_navigation_destination`, `advance_single_actor_navigation` |
| `goalPos` | 0x1010 | 0x102C | 12 | where it heads | `set_single_actor_navigation_destination` |
| `nextPos` | 0x101C | 0x1038 | 12 | nextPlace's point | `set_single_actor_navigation_destination`, `advance_single_actor_navigation`, `refresh_single_actor_route_and_action` |
| `prevNextPos` | 0x1028 | 0x1044 | 12 | not described in the code yet | `set_single_actor_navigation_destination`, `advance_single_actor_navigation`, `refresh_single_actor_route_and_action` |
| `unk1034` | 0x1034 | 0x1050 | 4 | Not named yet. | `script_op_1a5_set_eight_active_single`, `Partner_ResetBrain`, `SuspendedGame_Restore` and 2 more |
| `wantHeading` | 0x1038 | 0x1054 | 2 | not described in the code yet | `Partner_PickHeading`, `run_waypoint_actions_1_2_8_9`, `run_single_waypoint_actions_six_seven` and 7 more |
| `wayBusy` | 0x103A | 0x1056 | 1 | (partners) 1 while a way's move runs (set as it starts, cleared as it ends); dispatch_single_waypoint_action keeps the way until it is 0 | `run_waypoint_region_actions_3_4`, `run_waypoint_actions_1_2_8_9`, `run_single_waypoint_actions_six_seven` and 4 more |
| `moveReason` | 0x103B | 0x1057 | 1 | (partners) which table Partner_RunMoveReason takes moveEntry from: 2 dispatch_reason2_behavior, 3 dispatch_reason3_behavior, 1 and 4-6 the control primitives | `select_flag_policy_task`, `Partner_RunFightThink`, `select_policy_task_random` and 19 more |
| `unk103C` | 0x103C | 0x1058 | 2 | Not named yet. | `Partner_RunFightThink` |
| `unk103E` | 0x103E | 0x105A | 1 | Not named yet. an index into D_0083952C | `Partner_RunFightThink` |
| `moveEntry` | 0x103F | 0x105B | 1 | (partners) the entry of that table, set by start_single_actor_action_three_behavior | `Partner_RunFightThink`, `start_single_actor_action_three_behavior` |
| `stepLimit` | 0x1040 | 0x105C | 2 | a step's frame limit | `Partner_ShouldEndFightStep`, `run_policy_cat1_random`, `run_policy_fallback_bucket3` and 20 more |
| `countdown` | 0x1042 | 0x105E | 2 | (partners) counts down to 0: how many more times a sub-step repeats its table entry 2, or frames a thinking step waits | `run_nested_desc_random_tasks`, `run_nested_desc_random_tasks_alt`, `task_step_action4_random_units` and 12 more |
| `stepFrames` | 0x1044 | 0x1060 | 2 | a step's frame count | `run_nested_random_cond12_16`, `Partner_RunFightThink`, `run_nested_cond13_0feee004` and 16 more |
| `unk1046` | 0x1046 | 0x1062 | 2 | Not named yet. | `task_step_action7_random_repeat`, `run_partner_go_to_place_step` |
| `aiFlags` | 0x1048 | 0x1064 | 4 | not described in the code yet | `Partner_RunFightThink`, `snapshot_single_actor_policy_item_status`, `mark_policy_target_changed` and 6 more |
| (2 fields not named yet) | 0x104C to 0x1053 | 0x1068 to 0x106F | 8 | not known yet | n/a |
| `moveWay` | 0x1054 | 0x1070 | 2 | how it moves (1, 2, 8, 9: climbing...); the zone in the high byte | `dispatch_single_waypoint_action`, `advance_off_room_waypoint_timer`, `Partner_TakeWayToRoom` and 2 more |
| `unk1056` | 0x1056 | 0x1072 | 2 | Not named yet. | `set_single_actor_navigation_destination`, `refresh_single_actor_route_and_action` |
| `goalRoom` | 0x1058 | 0x1074 | 2 | the room it heads for | `set_single_actor_navigation_destination`, `script_op_warp_partner_to_room` |
| `navResult` | 0x105A | 0x1076 | 1 | not described in the code yet | `set_single_actor_navigation_destination`, `Partner_StepWalk`, `Partner_StepFollowFirstPlayer` and 13 more |
| `unk105B` | 0x105B | 0x1077 | 1 | Not named yet. | `Partner_EnterOrLeaveRoom`, `Partner_ResetBrain`, `Partner_Restart` |
| `unk105C` | 0x105C | 0x1078 | 4 | Not named yet. | `advance_off_room_waypoint_timer` |
| `unk1060` | 0x1060 | 0x107C | 4 | Not named yet. frames left | `func_00822520`, `Partner_EnterOrLeaveRoom` |
| `unk1064` | 0x1064 | 0x1080 | 1 | Not named yet. | `Partner_ResetBrain`, `Partner_EnterOrLeaveRoom`, `advance_single_actor_navigation` and 3 more |
| `searchPlace` | 0x1065 | 0x1081 | 1 | the place it was at when it last looked for a way | `select_actor_room_route` |
| `startPlace` | 0x1066 | 0x1082 | 1 | waitPlace when it set out | `run_waypoint_region_actions_3_4` |
| `mode` | 0x1067 | 0x1083 | 1 | its D_00838860 entry | `Partner_SetProfile`, `SuspendedGame_Restore`, `func_007E97D0` |
| `watched` | 0x1068 | 0x1084 | 4 | the character it watches | `Partner_RunFightThink`, `task_step_reference_target_action6` |
| `dangerNear` | 0x106C | 0x1088 | 1 | how near the nearest dangerous enemy is (0 to 2, 3 none) | `func_00822520` |
| `prevDangerNear` | 0x106D | 0x1089 | 1 | not described in the code yet | `func_00822520` |
| `dangerEnemy` | 0x106E | 0x108A | 1 | that enemy (gEnemyPool index, -1 none) | `func_00822520` |
| `prevMotionKind` | 0x106F | 0x108B | 1 | motionKind last frame | `Players_UpdateDanger` |
| `holdTimer` | 0x1070 | 0x108C | 2 | not described in the code yet | `func_00822520`, `run_reference_offset_follow_goal`, `run_single_actor_timed_local_wander_goal` and 25 more |
| `remarkWait` | 0x1072 | 0x108E | 2 | frames to the next idle remark | `func_00822520`, `Partner_ResetBrain`, `Partner_Restart` |
| `unk1074` | 0x1074 | 0x1090 | 1 | Not named yet. | `Partner_SetGoal` |
| `unk1075` | 0x1075 | 0x1091 | 1 | Not named yet. | `Speech_Update` |
| `unk1076` | 0x1076 | 0x1092 | 1 | Not named yet. unk1075 last frame | `Players_UpdateDanger` |
| `inDanger` | 0x1077 | 0x1093 | 1 | (by gDangerRules) | `Players_UpdateDanger`, `Partner_Restart` |
| `healthLevel` | 0x1078 | 0x1098 | 1 | not described in the code yet | `Players_UpdateDanger` |
| `prevHealthLevel` | 0x1079 | 0x1099 | 1 | not described in the code yet | `Players_UpdateDanger` |
| `virusLevel` | 0x107A | 0x109A | 1 | not described in the code yet | `Players_UpdateDanger` |
| `prevVirusLevel` | 0x107B | 0x109B | 1 | not described in the code yet | `Players_UpdateDanger` |
| `unk107C` | 0x107C | 0x109C | 2 | Not named yet. | `func_00822520`, `Partner_ResetBrain`, `Partner_RollObeyAdLib` and 1 more |
| `enemiesSeen` | 0x107E | 0x109E | 1 | enemies in view | `func_00822520` |
| `prevEnemiesSeen` | 0x107F | 0x109F | 1 | not described in the code yet | `func_00822520` |
| `unk1080` | 0x1080 | 0x10A0 | 1 | Not named yet. | `func_00822520`, `Partner_TakeOfferedItem` |
| `unk1081` | 0x1081 | 0x10A1 | 1 | Not named yet. 1, 2 when the other partner leads | `func_00822520` |
| `unk1082` | 0x1082 | 0x10A2 | 1 | Not named yet. unk1075 changed | `Players_UpdateDanger` |
| `unk1083` | 0x1083 | 0x10A3 | 1 | Not named yet. | `func_00822520`, `Partner_ChooseGoal`, `Partner_ResetBrain` and 1 more |
| `unk1084` | 0x1084 | 0x10A4 | 2 | Not named yet. frames weightsNow holds | `func_00822520` |
| `unk1086` | 0x1086 | 0x10A6 | 2 | Not named yet. | `func_00822520` |
| `unk1088` | 0x1088 | 0x10A8 | 2 | Not named yet. | `func_00822520` |
| `unk108A` | 0x108A | 0x10AA | 2 | Not named yet. | `Partner_ChooseGoal`, `func_00822520`, `run_owned_item_reference_goal` and 1 more |
| (1 field not named yet) | 0x108C to 0x108F | n/a | 4 | not known yet | n/a |
| `wantItem` | 0x1090 | 0x10AD | 1 / 4 | (partners) an item it wants to give or use | `Partner_ServiceInventoryEvents`, `Partner_ChooseGoal`, `select_nearby_unclaimed_room_record` |
| `itemPlace` | 0x1094 | 0x10AE | 1 | where the item is | `Partner_ServiceInventoryEvents` |
| `f2_unk1094` | nil | 0x1094 | 4 | Not named yet. | `Players_UpdateDanger` |
| `itemFound` | 0x1095 | 0x10AF | 1 | not described in the code yet | `Partner_ServiceInventoryEvents`, `select_nearby_unclaimed_room_record`, `Partner_TakeOfferedItem` |
| `inventoryEvents` | 0x1096 | 0x10B0 | 2 | not described in the code yet | `Partner_ServiceInventoryEvents`, `Partner_StepWalk`, `Partner_ChooseGoal` and 9 more |
| `unk1098` | 0x1098 | 0x10BC | 1 | Not named yet. | `Partner_StepFrame`, `func_00822520`, `Partner_ResetBrain` and 2 more |
| `unk1099` | 0x1099 | 0x10BD | 1 | Not named yet. | `Partner_QueueAdLib`, `func_00822520`, `Partner_ResetBrain` |
| `unk109A` | 0x109A | 0x10BE | 2 | Not named yet. | `Partner_QueueAdLib`, `func_00822520`, `Partner_ResetBrain` |
| `unk109C` | 0x109C | 0x10C0 | 4 | Not named yet. | `func_00822520`, `Partner_ResetBrain`, `script_op_1a7_clear_single_actor` and 1 more |
| `unk10A0` | 0x10A0 | 0x10C4 | 4 | Not named yet. | `SuspendedGame_Restore`, `script_op_1a7_clear_single_actor`, `Partner_Restart` and 1 more |
| `stuckTime` | 0x10A4 | 0x10CC | 4 | frames stuck | `func_00822520` |
| `unk10A8` | 0x10A8 | 0x10D0 | 1 | Not named yet. | `script_op_1a8_set_eight_active_single`, `func_006D97F0`, `SuspendedGame_Restore` |
| `pushedBack` | 0x10A9 | 0x10D1 | 1 | Not named yet. | `push_players_behind_wall`, `Players_Update`, `Viewer_ResetCharacter` |
| `unk10AA` | 0x10AA | 0x10D2 | 2 | Not named yet. | `set_single_actor_navigation_destination` |
| `modeInfo` | 0x10AC | 0x10D8 | 4 | &D_00838860[mode] | `Partner_SetProfile` |
| `f2_unk10AC` | nil | 0x10AC | 1 | Not named yet. | `Partner_ChooseGoal` |
| `weightsMode` | 0x10B0 | 0x10DC | 8 | how much each goal counts: from modeInfo, | none found |
| `f2_unk_10B2` | nil | 0x10B2 | 2 | Not named yet. | `Partner_Restart`, `run_partner_bring_item_step` |
| `unk10B4` | nil | 0x10B4 | 2 | Not named yet. set: busy | `Partner_ChooseGoal` |
| `f2_unk10B6` | nil | 0x10B6 | 1 | Not named yet. (partners) the item of request 0x20 | none found |
| (1 field not named yet) | n/a | 0x10B7 | 1 | not known yet | n/a |
| `weightsNow` | 0x10B8 | 0x10E4 | 8 | for the moment | none found |
| `f2_unk10B8` | nil | 0x10B8 | 2 | Not named yet. (partners) frames, set when request 0x20 starts goal 8 | `Partner_ServiceInventoryEvents` |
| `unk10BA` | nil | 0x10BA | 2 | Not named yet. : no healing | none found |
| `weightsItem` | 0x10C0 | 0x10EC | 8 | and a third set; (the name is a guess) | `func_00822520` |
| `weights` | 0x10C8 | 0x10F4 | 8 | their sum | `func_00822520` |
| `f2_unk_10C8` | nil | 0x10C8 | 4 | Not named yet. | `func_006D9760`, `SuspendedGame_Restore` |
| (2 fields not named yet) | 0x10D0 to 0x10D5 | n/a | 4 / 6 | not known yet | n/a |
| `f2_unk10D4` | nil | 0x10D4 | 2 | Not named yet. (partners) frames in which it does not roll to help | none found |
| (2 fields not named yet) | n/a | n/a | 10 / 2 | not known yet | n/a |

## The enemy record (`Enemy`)

One record per enemy in play, taken from the enemy pool when the room loads. Older code calls it `Thing`. It starts with the same actor fields as the character record (`include/actor_fields.h`), then the enemy's own fields (`include/enemy.h`). The writers listed are the functions that set the field on an enemy.

Size: 0xD90 bytes (3472) in File 1, 0xDB0 bytes (3504) in File 2.

| Field | File 1 offset | File 2 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|---|
| `active` | 0x0 | 0x0 | 1 | in use | `Placement_CreateRoomEnemies`, `Enemy_CreateForMessage` |
| `visible` | 0x1 | 0x1 | 1 | 1 while it is drawn, 0 while it is hidden | `Licker_HiddenSignalStep`, `Crow_WaitReleaseTakeOff`, `SeveredArms_Init` and 211 more |
| `type` | 0x2 | 0x2 | 1 | 0 player character, 1 NPC, 2 enemy, 6 and 7 effects, 9 the thing of an item | `Placement_CreateRoomEnemies`, `Enemy_CreateForMessage` |
| `kind` | 0x3 | 0x3 | 1 | a player's number, an NPC's model type, an enemy's type (gThingKinds) | `Placement_CreateRoomEnemies`, `Npc_Free`, `Enemy_CreateForMessage` and 2 more |
| `unk_4` | 0x4 | 0x4 | 1 | Not named yet. (enemies) from its set's unk46; per type it picks a table of handlers | `Enemy_SetUpFromSet`, `Zombie_Init`, `Enemy58_Init` and 3 more |
| `unk5` | 0x5 | 0x5 | 1 | Not named yet. (enemies) from its set's unk47; as unk4 | `Enemy_SetUpFromSet`, `Job_ResetAndAskOtherToWait`, `func_006FC0C0` |
| `index` | 0x6 | 0x6 | 1 | its place in its pool | `Enemy_Alloc`, `Job_ResetAndAskOtherToWait`, `func_006FC0C0` |
| (1 field not named yet) | 0x7 | 0x7 | 1 | not known yet | n/a |
| `act` | 0x8 | 0x8 | 4 | action, its step and two sub-steps | `Enemy_ApplyMessage`, `GiantSpider_ChooseAction`, `GammaHunter_ChooseAction` and 1066 more |
| `timer0` | 0xC | 0xC | 2 | counters for the current action: each action decides what it counts | `GiantBee_SetStepTimers`, `AlphaHunter_SetStepTimers`, `Scissortail_GrabTarget` and 133 more |
| `timer1` | 0xE | 0xE | 2 | another counter for the current action | `TentacleTip_SetStepTimers`, `GiantBee_SetStepTimers`, `Licker_SetStepTimers` and 422 more |
| `timer2` | 0x10 | 0x10 | 2 | another counter for the current action | `Caterpillar_DieAndShrink`, `GiantBee_SwoopAndBob`, `AlphaHunter_StaggerFromHit` and 72 more |
| `timer3` | 0x12 | 0x12 | 2 | another counter for the current action | `Enemy_TurnTowardPos`, `QueenLeech_PlayDeath`, `Dog_LieDownAndTwitch` and 29 more |
| `update` | 0x14 | 0x14 | 4 | the function that runs it each frame (per kind) | `Placement_CreateRoomEnemies`, `Enemy_CreateForMessage` |
| `draw` | 0x18 | 0x18 | 4 | the function that draws it each frame | `Placement_CreateRoomEnemies`, `Enemy_CreateForMessage` |
| `next` | 0x1C | 0x1C | 4 | next in its pool's list | `Enemy_Alloc`, `Npc_Alloc` |
| `prev` | 0x20 | 0x20 | 4 | the one before it in its pool's list | `Enemy_Alloc` |
| `target` | 0x24 | 0x24 | 4 | who it goes for or aims at | `Enemy_PickTarget`, `Enemy_SwitchTargetToAttacker`, `Enemy_SetUpFromSet` and 21 more |
| `unk_28` | 0x28 | 0x28 | 4 | Not named yet. (the thing of an item) who carries it | none found |
| (1 field not named yet) | 0x2C to 0x2F | 0x2C to 0x2F | 4 | not known yet | n/a |
| `unk30` | 0x30 | 0x30 | 1 | Not named yet. a character sets its character number here | none found |
| `modelSlot` | 0x31 | 0x31 | 1 | (enemies) its model's slot (D_0042A2C0) | `Placement_CreateRoomEnemies`, `Enemy_CreateForMessage` |
| `noHitTimer` | 0x32 | 0x32 | 1 | frames before it can be hit again; 0xFF: it cannot be hit | `Zombie_HoldAtPlace`, `Caterpillar_DieAndShrink`, `Thanatos_TakeHit` and 268 more |
| `variant` | 0x33 | 0x33 | 1 | (enemies) its variant | `Placement_CreateRoomEnemies` |
| `model` | 0x34 | 0x34 | 4 | its loaded model (a Slot1468; characters still read it as ObjModel) | `Placement_CreateRoomEnemies`, `Enemy_CreateForMessage` |
| `pos` | 0x38 | 0x38 | 12 | where it is in the room: three numbers, left-right, up-down and front-back | `Enemy_ApplyMessage`, `Thanatos_PlaceAtRoomEntry`, `Scissortail_FollowSurfaceEdge` and 216 more |
| `prevPos` | 0x44 | 0x44 | 12 | pos when the frame began (characters: before the last move) | `AlphaHunter_Update`, `GammaHunter_Update`, `Dog_Update` and 25 more |
| `mtx` | 0x50 | 0x50 | 64 | world matrix: rotation from rot; row 3 (0x80) is its position | `build_matrix_from_rotation_and_position`, `GiantBee_ApplyTiltAndMove`, `GiantBee_ChangeSurfaceStep` and 10 more |
| `rot` | 0x90 | 0x90 | 6 | angles, 0x10000 a turn; rot[1] is the heading | `Enemy_ApplyMessage`, `GammaHunter_AlignToFloor`, `Crow_RoamFlyStep` and 242 more |
| `unk96` | 0x96 | 0x96 | 2 | Not named yet. | `Thanatos_SlideToSpot` |
| `spin` | 0x98 | 0x98 | 6 | turn per frame | `AlphaHunter_ChaseTarget`, `GiantBee_WanderInAir`, `Rat_Wander` and 12 more |
| (1 field not named yet) | 0x9E to 0x9F | 0x9E to 0x9F | 2 | not known yet | n/a |
| `prevRot` | 0xA0 | 0xA0 | 8 | rot and unk96 when the frame began | `AlphaHunter_Update`, `GammaHunter_Update`, `Dog_Update` and 19 more |
| `forward` | 0xA8 | 0xA8 | 12 | characters: unit vector ahead of it; enemies that jump keep their fall here ([1] the launch speed) | `Scissortail_LaunchOffWall`, `Scissortail_StepBackAndFall`, `GiantSpider_JumpOffSurfaceStep` and 8 more |
| `scale` | 0xB4 | 0xB4 | 12 | how big it is drawn, one number per direction | `Enemy_SetUpFromSet`, `Enemy_CreateForMessage`, `TentacleTip_Init` and 17 more |
| `vel` | 0xC0 | 0xC0 | 12 | speed per frame | `GammaHunter_ApplyRootMotion`, `apply_root_motion`, `GiantSpider_MoveByMotion` and 5 more |
| `accel` | 0xCC | 0xCC | 12 | what vel gains a frame (some enemies keep a speed here) | `GiantBee_SwoopAndBob`, `GiantBee_StingDive`, `Caterpillar_FlinchBack` and 33 more |
| `pushLocal` | 0xD8 | 0xD8 | 12 | a move for this frame in its own directions, then cleared | `GiantBee_CommitMovement`, `Scissortail_BuildMatrixAndMove`, `GiantSpider_ApplyMovement` and 1 more |
| `pushWorld` | 0xE4 | 0xE4 | 12 | the same in the room's directions | `GiantBee_CommitMovement`, `Scissortail_BuildMatrixAndMove`, `GiantSpider_ApplyMovement` and 1 more |
| `moveScale` | 0xF0 | 0xF0 | 4 | times its motion's own movement | `Moth_DieInAir`, `Moth_FlyAndPerch`, `AlphaHunter_Init` and 18 more |
| `partShown` | 0xF4 | 0xF4 | 32 | per model part: drawn | `Crow_ShowModelParts`, `AlphaHunter_Init`, `Placement_CreateRoomEnemies` and 88 more |
| (1 field not named yet) | 0x114 | 0x114 | 1 | not known yet | n/a |
| `contactFlags` | 0x115 | 0x115 | 1 | 1: leave it out of hits and collision | `Enemy_ApplyMessage`, `TentacleTip_LeapAtTarget`, `GMutant_TakeHit` and 46 more |
| `touched` | 0x116 | 0x116 | 1 | something touched it this frame (two pairs below) | `Actor_ClearContactsAndQueueShape` |
| `touch1Type` | 0x117 | 0x117 | 1 | the first one's type and number, 0xFF none | none found |
| `touch1Index` | 0x118 | 0x118 | 1 | not described in the code yet | none found |
| `touch2Type` | 0x119 | 0x119 | 1 | not described in the code yet | none found |
| `touch2Index` | 0x11A | 0x11A | 1 | not described in the code yet | none found |
| `unk11B` | 0x11B | 0x11B | 1 | Not named yet. cleared each frame with touched | none found |
| `partner` | 0x11C | 0x11C | 4 | who it holds, or who did the last thing to it | `Enemy_ApplyMessage`, `Caterpillar_TakeHit`, `Enemy_RunHitReaction` and 21 more |
| `hitPos` | 0x120 | 0x120 | 12 | where the hit effect appears in File 2 | `Enemy_ApplyMessage` |
| `hitDir` | 0x12C | 0x12C | 12 | the direction of the hit | `Enemy_ApplyMessage` |
| `damage` | 0x138 | 0x138 | 4 | this frame's damage | `GMutant_TakeHit`, `Thanatos_TakeHitB`, `Enemy_ApplyMessage` and 1 more |
| `hitStop` | 0x13C | 0x13C | 1 | frames both stand still after the hit (the name is a guess) | `Enemy_ApplyMessage`, `Actor_ClearContactsAndQueueShape` |
| `hurtStep` | 0x13D | 0x13D | 1 | which step of the hurt action (action 3) the hit starts: Char_TakePendingHit copies it to act[1]. 0x80 and up: a strong hit, which starts action 5 instead | `Enemy_ApplyMessage` |
| `hitMotion` | 0x13E | 0x13E | 1 | which reaction (the name is a guess) | `Enemy_ApplyMessage` |
| `hitPending` | 0x13F | 0x13F | 1 | it has a hit to answer | `QueenLeech_AnswerHit`, `Enemy_ApplyMessage`, `Actor_ClearContactsAndQueueShape` |
| `hitStrength` | 0x140 | 0x140 | 1 | 0 to 2: row of the reaction motions | `Enemy_ApplyMessage`, `GammaHunter_TakeHit`, `Leechman_TakeHit` and 1 more |
| `hitKind` | 0x141 | 0x141 | 1 | row of gHitEffects | `Enemy_ApplyMessage` |
| `hitWeapon` | 0x142 | 0x142 | 1 | the kind of weapon that hit it | `Enemy_ApplyMessage` |
| `hitFlags` | 0x143 | 0x143 | 1 | 8: no damage; 1, 0x40 other | `Enemy_ApplyMessage` |
| `unk144` | 0x144 | 0x144 | 4 | Not named yet. | `Enemy_ApplyMessage` |
| `hitterType` | 0x148 | 0x148 | 1 | who hit it, as type and number (0xFF none) | `Enemy_ApplyMessage` |
| `hitterIndex` | 0x149 | 0x149 | 1 | not described in the code yet | `Enemy_ApplyMessage` |
| `hitterOwnerType` | 0x14A | 0x14A | 1 | and on whose behalf | `Enemy_ApplyMessage` |
| `hitterOwnerIndex` | 0x14B | 0x14B | 1 | not described in the code yet | `Enemy_ApplyMessage` |
| `unk14C` | 0x14C | 0x14C | 1 | Not named yet. | `Enemy_ApplyMessage` |
| `unk14D` | 0x14D | 0x14D | 1 | Not named yet. | `Enemy_ApplyMessage` |
| `staggerDamage` | 0x14E | 0x14E | 2 | (the name is a guess) | `Enemy_ApplyMessage`, `Actor_ClearContactsAndQueueShape` |
| (2 fields not named yet) | 0x150 to 0x153 | 0x150 to 0x153 | 4 | not known yet | n/a |
| `wallNormal` | 0x154 | 0x154 | 12 | the wall it touched | none found |
| `wallPoint` | 0x160 | 0x160 | 12 | and where | none found |
| `wallFlags` | 0x16C | 0x16C | 1 | 1: touched a wall this frame | none found |
| (1 field not named yet) | 0x16D to 0x16F | 0x16D to 0x16F | 3 | not known yet | n/a |
| `floorY` | 0x170 | 0x170 | 4 | the floor's height (characters: where a fall began) | `GammaHunter_UpdateWaterFloor`, `Enemy_UpdateFloorAndSlope`, `Enemy_MoveAllOntoFloor` and 5 more |
| `floorKind` | 0x174 | 0x174 | 1 | water, 0xFF none | `Enemy_UpdateFloorAndSlope` |
| `floorSubKind` | 0x175 | 0x175 | 1 | not described in the code yet | none found |
| `floorId` | 0x176 | 0x176 | 2 | not described in the code yet | none found |
| `floorNormal` | 0x178 | 0x178 | 12 | not described in the code yet | none found |
| `waterY` | 0x184 | 0x184 | 4 | the water's height | `GammaHunter_UpdateWaterFloor` |
| `inWater` | 0x188 | 0x188 | 1 | not described in the code yet | `GammaHunter_UpdateWaterFloor`, `TentacleTip_CheckPoolFloor` |
| (1 field not named yet) | 0x189 to 0x18F | 0x189 to 0x18F | 7 | not known yet | n/a |
| `collMask` | 0x190 | 0x190 | 4 | what it collides with (grid flags) | `AlphaHunter_Init`, `GammaHunter_Init`, `GMutant_ChooseNext` and 16 more |
| `collMask2` | 0x194 | 0x194 | 4 | not described in the code yet | `TentacleTip_LeapAtTarget`, `GammaHunter_LeapStep`, `AlphaHunter_Init` and 18 more |
| `drawn` | 0x198 | 0x198 | 1 | it was drawn this frame | none found |
| `weight` | 0x199 | 0x199 | 1 | who pushes whom when two actors meet (the name is a guess) | `AlphaHunter_AppearAfterDelay`, `Enemy_SetUpFromSet`, `Actor_RunCollapse` and 3 more |
| (1 field not named yet) | 0x19A to 0x19B | 0x19A to 0x19B | 2 | not known yet | n/a |
| `shadowX` | 0x19C | 0x19C | 4 | where its shadow falls | none found |
| `shadowZ` | 0x1A0 | 0x1A0 | 4 | not described in the code yet | none found |
| `shadowLength` | 0x1A4 | 0x1A4 | 2 | (two-point shadows) | none found |
| `shadowHeading` | 0x1A6 | 0x1A6 | 2 | not described in the code yet | none found |
| `shadowDef` | 0x1A8 | 0x1A8 | 4 | the shadow's definition (its points or size) | `Zombie_Init`, `Typewriter_Update`, `AlphaHunter_Init` and 29 more |
| `sphere` | 0x1AC | 0x1AC | 16 | collision sphere: offset and radius | `Zombie_Init`, `AlphaHunter_HopFromHit`, `AlphaHunter_BackHop` and 36 more |
| `prevSphere` | 0x1BC | 0x1BC | 16 | sphere last frame | `Zombie_Init`, `AlphaHunter_HopFromHit`, `AlphaHunter_BackHop` and 32 more |
| `sphereTurned` | 0x1CC | 0x1CC | 12 | sphere's offset through the matrix | none found |
| `hitShape` | 0x1D8 | 0x1D8 | 4 | where it can be hit (spheres, ended by radius -1) | `Zombie_Init`, `Caterpillar_TakeHit`, `AlphaHunter_Init` and 37 more |
| `unk1DC` | 0x1DC | 0x1DC | 4 | Not named yet. -> unkAEC | `Enemy_SetUpFromSet` |
| (1 field not named yet) | 0x1E0 to 0x1E1 | 0x1E0 to 0x1E1 | 2 | not known yet | n/a |
| `room` | 0x1E2 | 0x1E2 | 2 | the room it is in (Options.unk1C is the one we see) | `Placement_CreateRoomEnemies`, `Enemy_ApplyMessage` |
| `motionTracks` | 0x1E4 | 0x1E4 | 384 | its motions, blended; [0] is the main one | `start_motion_on_unmarked_tracks`, `QueenLeech_Init`, `Enemy_StartMotion` and 6 more |
| `motionTracks2` | 0x364 | 0x364 | 384 | the second copy, for the motion being blended in | none found |
| `rootMove` | 0x4E4 | 0x4E4 | 12 | its motion's own move this frame | `Thanatos_SlideToSpot`, `Actor_CountDownMoveDistance`, `QueenLeech_Update` and 8 more |
| (3 fields not named yet) | 0x4F0 to 0x513 | 0x4F0 to 0x513 | 36 | not known yet | n/a |
| `old514K` | 0x514 | 0x514 | 8 | not described in the code yet | `Placement_CreateRoomEnemies` |
| `anims` | 0x51C | 0x51C | 4 | not described in the code yet | `Placement_CreateRoomEnemies` |
| `motion` | 0x520 | 0x520 | 2 | the motion it plays | `AlphaHunter_Init`, `GammaHunter_Init`, `Actor_KeepMotion` and 21 more |
| (1 field not named yet) | 0x522 to 0x523 | n/a | 2 | not known yet | n/a |
| `layerCount` | 0x524 | 0x522 | 1 | how many of layers it uses | `Placement_CreateRoomEnemies` |
| (1 field not named yet) | 0x525 to 0x527 | 0x523 | 1 / 3 | not known yet | n/a |
| `probeHit` | 0x528 | 0x524 | 12 | (players) where the probe ahead hit | none found |
| `probeNormal` | 0x534 | 0x530 | 12 | (players) the normal there | none found |
| `probeHitSomething` | 0x540 | 0x53C | 1 | (players) | none found |
| (1 field not named yet) | 0x541 to 0x543 | 0x53D to 0x53F | 3 | not known yet | n/a |
| `hp` | 0x544 | 0x540 | 2 | health | `Enemy_ApplyMessage`, `Zombie_WaitWhileHolding`, `Enemy_ApplyHitDamage` and 102 more |
| `maxHp` | 0x546 | 0x542 | 2 | its health when full | `GMutant_Init`, `Enemy_SetUpFromSet`, `QueenLeech_Init` and 3 more |
| `actionFlags` | 0x548 | 0x544 | 2 | set during an action, and each action clears bit 0 as it starts. 1: tilting to the ground (Char_TiltToGround runs tilt on by tiltStep); 2 (File 2): the hold style 0xC weapon is up | none found |
| `moveFlags` | 0x54A | 0x546 | 2 | for this frame: 1 no wall collision, 2 keep the floor, 4 cannot be hit, 8 its motion's move unscaled, 0x20 carried by carryMove | `QueenLeech_PlayDeath`, `GammaHunter_StepSwallowPull`, `Thanatos_LeapIntoRoom` and 347 more |
| (1 field not named yet) | 0x54C | 0x548 | 1 | not known yet | n/a |
| `form` | 0x54D | 0x549 | 1 | enemies: variant in ThingKind.defs; characters: which of its models | `Enemy_SetUpFromSet`, `Enemy_CreateForMessage` |
| `unk54E` | 0x54E | 0x54A | 1 | Not named yet. | `Placement_CreateRoomEnemies` |
| `motionKind` | 0x54F | 0x54B | 1 | (characters) what its action is, for others to see | none found |
| (1 field not named yet) | 0x550 | 0x54C | 1 | not known yet | n/a |
| `unk551` | 0x551 | 0x54D | 1 | Not named yet. | `Zombie_Init`, `AlphaHunter_Init`, `GammaHunter_Init` and 14 more |
| `lookBone` | 0x552 | 0x54E | 1 | the bone others look at | `Zombie_Init`, `AlphaHunter_Init`, `GammaHunter_Init` and 14 more |
| `castsShadow` | 0x553 | 0x54F | 1 | not described in the code yet | `GammaHunter_UpdateWaterFloor`, `Zombie_ComeInDoorStart`, `Zombie_ComeInLinkedDoorStart` and 27 more |
| `unk_554` | 0x554 | 0x550 | 1 | Not named yet. | `Placement_CreateRoomEnemies` |
| (1 field not named yet) | 0x555 to 0x55F | 0x551 to 0x55F | 11 / 15 | not known yet | n/a |
| `ik` | 0x560 | 0x560 | 1344 | (characters) legs (0, 1), arms, ... | none found |
| `leftFootY` | 0xAA0 | 0xAA0 | 4 | the floor under the left foot | none found |
| `rightFootY` | 0xAA4 | 0xAA4 | 4 | not described in the code yet | none found |
| `gravity` | 0xAA8 | 0xAA8 | 4 | not described in the code yet | `Zombie_Init`, `Leechman_Init`, `Enemy_SetUpFromSet` |
| (3 fields not named yet) | 0xAAC to 0xAB7 | 0xAAC to 0xAB7 | 12 | not known yet | n/a |
| `doorPending` | 0xAB8 | 0xAB8 | 1 | (characters) a door or the like wants it to go through | `Zombie_WaitForRelease`, `AlphaHunter_ComeThroughDoor`, `Thanatos_StepDoorBreakthrough` and 3 more |
| `doorAction` | 0xAB9 | 0xAB9 | 1 | which action | `Zombie_WaitForRelease`, `AlphaHunter_ComeThroughDoor`, `Leechman_UseSpecialDoorStep` and 4 more |
| `atDoor` | 0xABA | 0xABA | 1 | not described in the code yet | none found |
| `doorModel` | 0xABB | 0xABB | 1 | not described in the code yet | none found |
| `standPos` | 0xABC | 0xABC | 12 | where to stand for it | `func_006FC0F0`, `Scr_SendPlayer`, `Scr_SendPlayerAndReact` |
| `standHeading` | 0xAC8 | 0xAC8 | 4 | not described in the code yet | `func_006FC0F0`, `Scr_SendPlayer`, `Scr_SendPlayerAndReact` |
| `walkOn` | 0xACC | 0xACC | 4 | how far to walk on from there | `func_006FC0F0` |
| `doorId` | 0xAD0 | 0xAD0 | 1 | not described in the code yet | `Enemy_ApplyMessage` |
| `doorSide` | 0xAD1 | 0xAD1 | 1 | door or pose side id | none found |
| (1 field not named yet) | 0xAD2 to 0xAD3 | 0xAD2 to 0xAD3 | 2 | not known yet | n/a |
| `reactionPending` | 0xAD4 | 0xAD4 | 1 | not described in the code yet | `Scr_SendPlayerAndReact` |
| `reaction` | 0xAD5 | 0xAD5 | 1 | which (D_006DDA80) | `Scr_SendPlayerAndReact` |
| (3 fields not named yet) | 0xAD6 to 0xB1B | 0xAD6 to 0xB1B | 70 | not known yet | n/a |
| `grabHeld` | 0xB1C | 0xB34 | 1 | 1 while it holds a character | `Char_HeldByLeechman`, `Char_HeldByZombie`, `Char_BittenByPattern` and 2 more |
| (1 field not named yet) | n/a | 0xB1C to 0xB1D | 2 | not known yet | n/a |
| `foundIndex` | 0xB1D | 0xB35 | 1 | a target it was offered this frame: number | `Char_HeldByLeechman`, `Char_HeldByZombie`, `Char_BittenByPattern` and 2 more |
| `grabAnswer` | 0xB1E | 0xB36 | 1 | (holding a player) how the player's struggle goes | `Char_HeldByZombie`, `GammaHunter_TakeHit`, `SeveredArms_TakeHit` and 43 more |
| (1 field not named yet) | n/a | 0xB1E | 1 | not known yet | n/a |
| `hitWhere` | 0xB1F | 0xB37 | 1 | 8: where the hit landed (the name is a guess) | `Enemy_ApplyMessage`, `GMutant_TakeHit`, `Moth_TakeHit` and 10 more |
| (1 field not named yet) | n/a | 0xB1F | 1 | not known yet | n/a |
| `grabKind` | 0xB20 | 0xB38 | 1 | (holding a player) which hold it is | `Char_HeldByLeechman`, `Char_HeldByZombie`, `Char_BittenByPattern` and 1 more |
| (2 fields not named yet) | n/a | 0xB20 to 0xB3B | 23 / 3 | not known yet | n/a |
| `found` | 0xB24 | 0xB3C | 4 | the target it was offered | `Crow_TargetContactActor`, `Char_HeldByLeechman`, `Char_HeldByZombie` and 4 more |
| `carryMove` | 0xB28 | 0xB40 | 12 | moved by this while moveFlags has 0x20 | `Char_HeldByZombie`, `Char_HeldByLeechman`, `Char_BittenByPattern` and 1 more |
| (7 fields not named yet) | 0xB34 to 0xB97 | 0xB4C to 0xBAF | 100 | not known yet | n/a |
| `set` | 0xB98 | 0xBB0 | 1 | its row of gEnemySets | `Enemy_SetUpFromSet` |
| `unkB99` | 0xB99 | 0xBB1 | 1 | Not named yet. second key of its .epp respawn point (params[9] the first) | none found |
| `always` | 0xB9A | 0xBB2 | 1 | placed whatever the room's owner; from its set | `Enemy_SetUpFromSet` |
| `unkB9B` | 0xB9B | 0xBB3 | 1 | Not named yet. | `Zombie_Init` |
| `scripted` | 0xB9C | 0xBB4 | 1 | 1: it picks no target and tells nobody online | `Enemy_SetUpFromSet` |
| `routeGroup` | 0xB9D | 0xBB5 | 1 | which routes it walks | none found |
| `unkB9E` | 0xB9E | 0xBB6 | 1 | Not named yet. | `Enemy_SetUpFromSet`, `Enemy_StartSetTimer`, `Enemy_StartSetTimerAtStep` and 1 more |
| `unkB9F` | 0xB9F | 0xBB7 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `nextStep` | 0xBA0 | 0xBB8 | 1 | the step its wait leads to | `GammaHunter_StartMoving`, `Licker_PickIdleStep`, `Scissortail_StartIdle` and 23 more |
| `speedRow` | 0xBA1 | 0xBB9 | 1 | row of its speeds (gEnemySpeeds) | `Enemy_SetUpFromSet` |
| (1 field not named yet) | 0xBA2 | 0xBBA | 1 | not known yet | n/a |
| `posture` | 0xBA3 | 0xBBB | 1 | how it is lined up: 0 on the floor; 1, 2, 3 on walls and ceilings, climbing ... | `AlphaHunter_StartStrongHurt`, `Zombie_EnterHitReaction`, `Enemy_ApplyMessage` and 94 more |
| `targetChoice` | 0xBA4 | 0xBBC | 1 | 0 players only, 1 players first, 2 NPCs first | `Enemy_LoadTargetPriorities`, `Enemy_SetUpFromSet` |
| `noFloor` | 0xBA5 | 0xBBD | 1 | do not put it on the floor | `AlphaHunter_RiseAndDropIn`, `GammaHunter_UpdateWaterFloor`, `GammaHunter_LeapStep` and 215 more |
| `unkBA6` | 0xBA6 | 0xBBE | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkBA7` | 0xBA7 | 0xBBF | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkBA8` | 0xBA8 | 0xBC0 | 1 | Not named yet. | `Zombie_Init` |
| `group` | 0xBA9 | 0xBC1 | 1 | its group, from its set's flag byte: scripts pick enemies by it; nothing raises it as a flag | `Enemy_SetUpFromSet`, `Scr_SetFlagWhenEnemiesInZone` |
| `unkBAA` | 0xBAA | 0xBC2 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| (1 field not named yet) | 0xBAB | 0xBC3 | 1 | not known yet | n/a |
| `params` | 0xBAC | 0xBC4 | 10 | from its set (unk2F): each type uses them its own way | `Enemy_HideAndZeroHealth`, `script_op_arm_type35_records`, `Enemy58_InitRespawning` and 11 more |
| `unkBB6` | 0xBB6 | 0xBCE | 4 | Not named yet. | `Enemy_LoadTargetPriorities`, `RegisLicker_TryCloseSnare` |
| `def` | 0xBBA | 0xBD2 | 2 | its gThingKinds[kind].defs entry | `Enemy_SetUpFromSet`, `Enemy_CreateForMessage` |
| `chaseRange` | 0xBBC | 0xBD4 | 4 | the distance at which it stops chasing | `GiantSpider_ChooseAction`, `Scissortail_ChooseTargetAction`, `Scissortail_ChooseTargetActionF2` |
| (3 fields not named yet) | 0xBC0 to 0xBCB | 0xBD8 to 0xBE3 | 12 | not known yet | n/a |
| `sightRange` | 0xBCC | 0xBE4 | 4 | from its set's unk4A (gEnemySightRanges) | `Enemy_SetUpFromSet`, `Leechman_Init` |
| `unkBD0` | 0xBD0 | 0xBE8 | 4 | Not named yet. a second range (its set's unk4B), passed beside it | `Enemy_SetUpFromSet`, `Leechman_Init` |
| `targetDist` | 0xBD4 | 0xBEC | 4 | not described in the code yet | `Enemy_PickTarget`, `Enemy_UpdateTargetRelation`, `GMutant_FollowTarget` and 11 more |
| `targetAngle` | 0xBD8 | 0xBF4 | 2 | its target's direction from its heading | `Enemy_PickTarget`, `Enemy_UpdateTargetRelation`, `GammaHunter_Update` and 6 more |
| `turnSpeed` | 0xBDA | 0xBF6 | 2 | not described in the code yet | `GammaHunter_Init`, `Enemy_SetUpFromSet`, `Leechman_Init` and 1 more |
| `turnSpeed2` | 0xBDC | 0xBF8 | 2 | while running away or on a route | `GammaHunter_Init`, `Enemy_SetUpFromSet`, `Leechman_Init` and 1 more |
| (1 field not named yet) | 0xBDE to 0xBE7 | 0xBFA to 0xBFB | 10 / 2 | not known yet | n/a |
| `prevAct` | 0xBE8 | 0xBFC | 4 | act before this action | `start_surface_turn`, `GiantBee_ChangeSurfaceStep`, `restore_surface_action` and 96 more |
| (1 field not named yet) | 0xBEC to 0xBF7 | n/a | 12 | not known yet | n/a |
| `f2_unkBF0` | nil | 0xBF0 | 4 | Not named yet. Enemy_SetUpFromSet starts it at 1.0 | `Enemy_SetUpFromSet` |
| `interest` | 0xBF8 | 0xC00 | 40 | per player ([0]) and NPC ([1]): how much it wants them | `Enemy_ApplyMessage`, `Enemy_UnpackInterestRows`, `Enemy_ScoreTargetInView` and 10 more |
| `unkC20` | 0xC20 | 0xC3D | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkC21` | 0xC21 | 0xC3E | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkC22` | 0xC22 | 0xC3F | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkC23` | 0xC23 | 0xC40 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkC24` | 0xC24 | 0xC41 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `targetIsNpc` | 0xC25 | 0xC42 | 1 | not described in the code yet | `Enemy_SwitchTargetToAttacker`, `Enemy_SetTargetById`, `Enemy_FollowPendingTarget` and 6 more |
| `targetIndex` | 0xC26 | 0xC43 | 1 | not described in the code yet | `Enemy_ApplyMessage`, `QueenLeech_ChooseNext`, `Enemy_SwitchTargetToAttacker` and 19 more |
| `unkC27` | 0xC27 | 0xC44 | 1 | Not named yet. | `Enemy_SetUpFromSet`, `Enemy30_Init` |
| `unkC28` | 0xC28 | 0xC45 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `f2_unkC28` | nil | 0xC28 | 21 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkC29` | 0xC29 | 0xC46 | 1 | Not named yet. | `AlphaHunter_Update`, `GammaHunter_Update`, `Dog_Update` and 10 more |
| `unkC2A` | 0xC2A | 0xC47 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkC2B` | 0xC2B | 0xC48 | 1 | Not named yet. | `Enemy_HideAndSetResetCode`, `EnemySet_ApplyToEnemy`, `AlphaHunter_RiseAndDropIn` and 44 more |
| `toldOthers` | 0xC2C | 0xC4A | 1 | (online) | `Enemy_SendScenarioMessageOnce`, `AlphaHunter_InitF2`, `AlphaHunter_RunMoveActionF2` and 4 more |
| (1 field not named yet) | 0xC2D | 0xC4B | 1 | not known yet | n/a |
| `knockDown` | 0xC2E | 0xC4C | 2 | builds up with hits; 1000 knocks it down | `Enemy_AddKnockDown`, `GMutant_TakeHit`, `Enemy_ApplyMessage` and 50 more |
| `targetHoldFrames` | 0xC30 | 0xC4E | 2 | frames it keeps the target it has before it may pick another (Enemy_ForgetTargets clears it; Enemy_HoldTargetForRandomFrames rolls it) | `Enemy_SwitchTargetToAttacker`, `Enemy_FollowPendingTarget`, `Enemy_TakeNoticedTarget` and 3 more |
| (2 fields not named yet) | 0xC32 to 0xC35 | n/a | 4 | not known yet | n/a |
| `tellOthers` | 0xC36 | 0xC54 | 1 | event code to send (online; -1 none) | `Scissortail_FollowSurfaceEdge`, `GiantBee_FollowSurfaceEdge`, `GiantBee_ChangeSurfaceStep` and 190 more |
| `unkC37` | 0xC37 | 0xC55 | 1 | Not named yet. | `Enemy_SpawnFloorEffectAtFrame`, `GammaHunter_LeapStep`, `Leechman_SwipeTarget` and 43 more |
| `pickup` | 0xC38 | 0xC56 | 1 | the pickup it is heading for | `GammaHunter_UpdateWaterFloor`, `QueenLeech_PlayDeath`, `Dog_Update` and 11 more |
| `hasGoal` | 0xC39 | 0xC57 | 1 | goalPos is set | `Enemy_UpdateChaseGoal`, `Enemy_TickEverySecond`, `SeveredArms_ReachUntilTouch` and 7 more |
| (1 field not named yet) | 0xC3A to 0xC3B | n/a | 2 | not known yet | n/a |
| `prevTargetDist` | 0xC3C | 0xC58 | 4 | targetDist last frame | `Enemy_UpdateTargetRelation`, `Enemy_MeasureTargetDistance` |
| `unkC40` | 0xC40 | 0xC5C | 4 | Not named yet. the start frame of the next motion 0x1A | `RegisLicker_AimTongueSlash`, `GammaHunter_LeapStep`, `GiantSpider_DropToFloor` and 31 more |
| `goalPos` | 0xC44 | 0xC60 | 12 | where its route leads next (Nav_GetNodePos) | `Enemy_UpdateChaseGoal`, `TentacleTip_SeekItem`, `Thanatos_Chase` and 13 more |
| `unkC49` | nil | 0xC49 | 1 | Not named yet. Enemy_SendScenarioMessageOnce has told the others | none found |
| (1 field not named yet) | 0xC50 to 0xC51 | 0xC6C to 0xC6D | 2 | not known yet | n/a |
| `wayLeft` | nil | 0xC50 | 4 | the distance left, where File 1 counts down unkC40 | none found |
| (8 fields not named yet) | 0xC52 to 0xC67 | 0xC6E to 0xC83 | 22 | not known yet | n/a |
| `unkC68` | 0xC68 | 0xC84 | 4 | Not named yet. | `Thanatos_StrikeStep`, `Thanatos_StrikeStepF2`, `Scr_MotionStepSpawningFloorEffects` |
| (1 field not named yet) | 0xC6C to 0xC6F | 0xC88 to 0xC8B | 4 | not known yet | n/a |
| `postureQuat` | 0xC70 | 0xC8C | 16 | a quaternion: how posture turns it | `Zombie_Init`, `AlphaHunter_HopFromHit`, `AlphaHunter_BackHop` and 35 more |
| `unkC80` | 0xC80 | 0xC9C | 1 | Not named yet. | `AlphaHunter_Init`, `GammaHunter_Init`, `GMutant_Init` and 17 more |
| `unkC81` | 0xC81 | 0xC9D | 1 | Not named yet. | `Thanatos_StrikeStep`, `Thanatos_StrikeStepF2`, `Scr_MotionStepSpawningFloorEffects` |
| `skipRootMotion` | 0xC82 | 0xC9E | 1 | 1: no root-motion move this frame (the update clears it; steps that place it themselves, such as glides and hidden waits, set it) | `Scissortail_StepSurfaceTurn`, `GiantBee_ChangeSurfaceStep`, `GiantSpider_TurnOntoSurface` and 100 more |
| `targetHidden` | 0xC83 | 0xC9F | 1 | its target is out of view | `Enemy_TurnTowardPos` |
| `unkC84` | 0xC84 | 0xCA0 | 1 | Not named yet. | `Enemy_SetUpFromSet`, `func_006D0150` |
| `unkC85` | 0xC85 | 0xCA1 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `waitRow` | 0xC86 | 0xCA2 | 1 | row of its random waits (D_006F7840) | `Enemy_SetUpFromSet` |
| `unkC87` | 0xC87 | 0xCA3 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkC88` | 0xC88 | 0xCA4 | 1 | Not named yet. | `Enemy_SetUpFromSet` |
| `unkC89` | 0xC89 | 0xCA5 | 1 | Not named yet. | `Enemy_SetUpFromSet`, `Moth_Init` |
| `unkC8A` | 0xC8A | 0xCA6 | 1 | Not named yet. | `Enemy_SetUpFromSet`, `Moth_Init` |
| `unkC8B` | 0xC8B | 0xCA7 | 1 | Not named yet. | `Enemy_UpdateAll` |
| `sightAngle` | 0xC8C | 0xCA8 | 4 | half the angle it sees (its set's unk4C, gEnemySightAngles) | `Enemy_SetUpFromSet`, `Leechman_Init` |
| `unkC90` | 0xC90 | 0xCAC | 4 | Not named yet. a second angle (its set's unk4D) | `Enemy_SetUpFromSet`, `Leechman_Init` |
| `enemyFlags` | 0xC94 | 0xCB0 | 4 | 1 players' aim skips it, 0x800 it has a target, 0x400 it makes no sound, 0x200 partners ignore it, 0x40 measures distance directly, 0x20 it has turned on someone who hit it (Enemy_SwitchTargetToAttacker) | `Zombie_Update`, `Zombie_SetFlagThenGetUp`, `GammaHunter_Update` and 275 more |
| `unkC98` | 0xC98 | 0xCB4 | 1 | Not named yet. | `Enemy_UpdateAll`, `Enemy_FindActiveOfSet` |
| (1 field not named yet) | 0xC99 | 0xCB5 | 1 | not known yet | n/a |
| `node` | 0xC9A | 0xCB6 | 1 | the route node it is at | `Enemy_UpdateRouteGoal`, `Crow_RoamFlyStep`, `Thanatos_WalkToDoorStep` and 19 more |
| `nextNode` | 0xC9B | 0xCB7 | 1 | and goes to (0xFF none) | `Enemy_UpdateRouteGoal`, `Enemy_UpdateChaseGoal`, `Crow_RoamFlyStep` and 29 more |
| `touchingPushObject` | 0xC9C | 0xCB8 | 1 | not described in the code yet | `Enemy_UpdateChaseGoal`, `Count_PushContact` |
| `lookTimer` | 0xC9D | 0xCB9 | 1 | frames to the next look at its target | `Enemy_UpdateChaseGoal`, `Zombie_ChaseStart` |
| (1 field not named yet) | 0xC9E to 0xC9F | n/a | 2 | not known yet | n/a |
| `unk_CA0` | 0xCA0 | 0xCBA | 1 | Not named yet. | `AlphaHunter_Init`, `AlphaHunter_InitF2`, `Enemy_CreateForMessage` and 1 more |
| `unk_CA1` | 0xCA1 | 0xCBB | 1 | Not named yet. an opacity that some types fade | `AlphaHunter_Init`, `AlphaHunter_InitF2`, `Enemy_CreateForMessage` and 1 more |
| (2 fields not named yet) | 0xCA2 to 0xCA3 | n/a | 2 | not known yet | n/a |
| `slideEnd` | 0xCA4 | 0xCBC | 12 | pos to restore when the slide ends | `Enemy_ApplyMessage` |
| `slideStep` | 0xCB0 | 0xCC8 | 12 | per frame | `Crow_GlideToSentPose`, `Dog_GlideToSentPose`, `GammaHunter_GlideToSavedSpot` and 13 more |
| `slideTime` | 0xCBC | 0xCD4 | 2 | frames left | `Crow_GlideToSentPose`, `Dog_GlideToSentPose`, `GammaHunter_GlideToSavedSpot` and 13 more |
| `slideHeading` | 0xCBE | 0xCD6 | 2 | the heading to restore | `Enemy_ApplyMessage` |
| `slideTurn` | 0xCC0 | 0xCD8 | 2 | per frame | `Crow_GlideToSentPose`, `Dog_GlideToSentPose`, `GammaHunter_GlideToSavedSpot` and 16 more |
| `slideAct` | 0xCC2 | 0xCDA | 4 | act to restore | `Enemy_ApplyMessage` |
| `slideTimer0` | 0xCC6 | 0xCDE | 2 | not described in the code yet | `Enemy_ApplyMessage` |
| `slideTimer1` | 0xCC8 | 0xCE0 | 2 | not described in the code yet | `Enemy_ApplyMessage` |
| `slideRun` | 0xCCA | 0xCE2 | 1 | 1 when the slide is long (over 200 units): it runs, not walks | `QueenLeech_CanGlideToSavedPlace` |
| `slideBlock` | 0xCCB | 0xCE3 | 1 | nonzero blocks a slide for the giant spider and scissortail | `Enemy_ApplyMessage` |
| `color` | 0xCCC | 0xCE4 | 4 | r, g, b, opacity | `Placement_CreateRoomEnemies`, `AlphaHunter_FadeOutAndRelocate`, `GiantBee_FadeAwayStep` and 46 more |
| (3 fields not named yet) | 0xCD0 to 0xCD7 | 0xCE8 to 0xCEF | 8 | not known yet | n/a |
| `crowdFirst` | 0xCD8 | 0xCF0 | 1 | not described in the code yet | `LowZombie_UpdateCrowd` |
| `crowdCount` | 0xCD9 | 0xCF1 | 1 | not described in the code yet | `LowZombie_UpdateCrowd` |
| (1 field not named yet) | 0xCDA | 0xCF2 | 1 | not known yet | n/a |
| `unkCDB` | 0xCDB | 0xCF3 | 1 | Not named yet. | `Enemy_ApplyMessage` |
| (3 fields not named yet) | 0xCDC to 0xCE3 | 0xCF4 to 0xCFB | 8 | not known yet | n/a |
| `unkCE4` | 0xCE4 | 0xCFC | 2 | Not named yet. | `Neptune_SwimAndSpotTarget`, `Neptune_SwimRoute`, `Enemy_ApplyMessage` |
| `unkCE6` | 0xCE6 | 0xCFE | 1 | Not named yet. | `Caterpillar_ChooseAction`, `Caterpillar_ChooseNearAction`, `Caterpillar_Init` and 2 more |
| `unk_CE7` | 0xCE7 | 0xCFF | 1 | Not named yet. | `Enemy_ApplyMessage` |
| `unkCE8` | 0xCE8 | 0xD00 | 2 | Not named yet. | `Enemy_ApplyMessage` |
| (6 fields not named yet) | 0xCEA to 0xCF4 | 0xD02 to 0xD0C | 11 | not known yet | n/a |
| `randomAttack` | 0xCF5 | 0xD0D | 1 | (Queen Leech) 1 while a randomly picked attack is under way | `QueenLeech_ChooseNext`, `QueenLeech_PickRandomAction` |
| (1 field not named yet) | 0xCF6 to 0xCF7 | 0xD0E to 0xD0F | 2 | not known yet | n/a |
| `pushA` | 0xCF8 | 0xD10 | 18 | not described in the code yet | `Zombie_AlignPoseToSlope`, `Zombie_DecayPushes`, `Zombie_Init` and 1 more |
| `pushB` | 0xD0A | 0xD22 | 18 | not described in the code yet | `Zombie_AlignPoseToSlope`, `Zombie_DecayPushes`, `Zombie_Init` and 3 more |
| `unk_D1C` | 0xD1C | 0xD34 | 4 | Not named yet. | `Enemy_ApplyMessage`, `GMutant_NextStaggerMotion`, `Scissortail_Update` |
| (1 field not named yet) | 0xD20 to 0xD22 | 0xD38 to 0xD3A | 3 | not known yet | n/a |
| `unkD23` | 0xD23 | 0xD3B | 1 | Not named yet. | `Enemy_ApplyMessage` |
| `unkD24` | 0xD24 | 0xD3C | 1 | Not named yet. | `Enemy_ApplyMessage` |
| (1 field not named yet) | 0xD25 to 0xD26 | 0xD3D to 0xD3E | 2 | not known yet | n/a |
| `unkD27` | 0xD27 | 0xD3F | 1 | Not named yet. | `Crow_AppearFlyingStep` |
| (1 field not named yet) | 0xD28 to 0xD2B | 0xD40 to 0xD43 | 4 | not known yet | n/a |
| `unkD2C` | 0xD2C | 0xD44 | 1 | Not named yet. | `GMutant_NextStaggerMotion`, `SeveredArms_Init`, `Zombie_Init` and 1 more |
| (2 fields not named yet) | 0xD2D to 0xD2F | 0xD45 to 0xD47 | 3 | not known yet | n/a |
| `unkD30` | 0xD30 | 0xD48 | 2 | Not named yet. | `func_006D0150` |
| (1 field not named yet) | 0xD32 | 0xD4A | 1 | not known yet | n/a |
| `unkD33` | 0xD33 | 0xD4B | 1 | Not named yet. | `Leechman_SpawnLeechEffects` |
| (6 fields not named yet) | 0xD34 to 0xD3F | 0xD4C to 0xD57 | 12 | not known yet | n/a |
| `unkD40` | 0xD40 | 0xD58 | 1 | Not named yet. | `SeveredArms_Init`, `Zombie_Init` |
| `unkD41` | 0xD41 | 0xD59 | 4 | Not named yet. | `func_006D0150` |
| `unkD45` | 0xD45 | 0xD5D | 1 | Not named yet. | `Zombie_Init`, `func_006D0150` |
| (1 field not named yet) | 0xD46 to 0xD47 | 0xD5E to 0xD5F | 2 | not known yet | n/a |
| `unkD48` | 0xD48 | 0xD60 | 2 | Not named yet. | `Enemy_RecoverFromHit`, `func_006D0150` |
| `unk_D4A` | 0xD4A | 0xD62 | 2 | Not named yet. | `Thanatos_Update`, `func_006D0150` |
| (1 field not named yet) | 0xD4C to 0xD4D | 0xD64 to 0xD65 | 2 | not known yet | n/a |
| `staggerHp` | 0xD4E | 0xD66 | 2 | hp at which it staggers next | `Enemy_RecoverFromHit`, `func_006D0150` |
| `unk_D50` | 0xD50 | 0xD68 | 2 | Not named yet. | `func_006D0150` |
| (2 fields not named yet) | 0xD52 to 0xD54 | 0xD6A to 0xD6C | 3 | not known yet | n/a |
| `unkD55` | 0xD55 | 0xD6D | 1 | Not named yet. | `Zombie_Init` |
| `unk_D56` | 0xD56 | 0xD6E | 2 | Not named yet. | `func_006D0150`, `Enemy_ApplyMessage` |
| `unkD58` | 0xD58 | 0xD70 | 1 | Not named yet. | `Zombie_AppearSequence`, `Zombie_AppearTimedOrSkip`, `Zombie_StartScript` and 3 more |
| (1 field not named yet) | 0xD59 to 0xD5A | 0xD71 to 0xD72 | 2 | not known yet | n/a |
| `unkD5B` | 0xD5B | 0xD73 | 1 | Not named yet. | `Zombie_MoveKind2` |
| (5 fields not named yet) | 0xD5C to 0xD64 | 0xD74 to 0xD7B | 8 / 9 | not known yet | n/a |
| `unkD65` | 0xD65 | 0xD81 | 1 | Not named yet. | `Thanatos_ChooseNext`, `Thanatos_PickSpottedAction`, `Thanatos_PickAttack` and 2 more |
| `unkD66` | 0xD66 | 0xD82 | 2 | Not named yet. | `func_006D0150` |
| `unkD68` | 0xD68 | 0xD84 | 1 | Not named yet. | `Thanatos_ChooseNext`, `Thanatos_WalkToDoorStep` |
| (4 fields not named yet) | 0xD69 to 0xD6C | n/a | 4 | not known yet | n/a |
| `unkD6D` | 0xD6D | nil | 3 | Not named yet. | `Scr_MotionStepSpawningFloorEffects`, `Enemy_ApplyMessage` |
| (2 fields not named yet) | 0xD70 to 0xD77 | n/a | 8 | not known yet | n/a |
| `unkD78` | 0xD78 | 0xD94 | 1 | Not named yet. | `Zombie_RunScriptCommand` |
| (1 field not named yet) | 0xD79 | 0xD85 to 0xD86 | 1 / 2 | not known yet | n/a |
| `unkD7A` | 0xD7A | nil | 1 | Not named yet. | `Zombie_ChooseDoorStep` |
| `scriptStep` | 0xD7B | 0xD93 | 1 | (zombies) how many script commands it has run | `Zombie_RunScriptCommand`, `Zombie_StartScript`, `Zombie_RespawnAtRoomPoint` and 1 more |
| (2 fields not named yet) | n/a | n/a | 1 | not known yet | n/a |
| `standsInWater` | 0xD7D | 0xD95 | 1 | the floor under it is kind 0x81, water (zombie.c) | `Zombie_Update` |
| (7 fields not named yet) | n/a | 0xD7D to 0xD91 | 18 / 41 | not known yet | n/a |
| `f2_unkD92` | nil | 0xD92 | 1 | Not named yet. | `func_00683DB0`, `Zombie_StartDoorScriptB` |

## The enemy-set record (`EnemySet`)

One record per place an enemy can appear, for the whole scenario (`gEnemySets`, 256 of them, `include/enemy.h`). It remembers the enemy while it is away: its health, where it was, whether it is dead and how it comes back. When the room loads, the game makes an enemy record from each set in the room, and when the room is left it copies the enemy back (`Enemy_SaveRoomToSets`). [FORMATS.md](FORMATS.md) shows the room file it is filled from.

Size: 0x60 bytes (96) in both games.

| Field | File 1 offset | File 2 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|---|
| `index` | 0x0 | 0x0 | 1 | its row | none found |
| `obj` | 0x1 | 0x1 | 1 | its enemy now (0xFF: none) | `Placement_CreateRoomEnemies` |
| `type` | 0x2 | 0x2 | 1 | the enemy type | none found |
| `variant` | 0x3 | 0x3 | 1 | which of the type's variants (ThingKind.defs) | `Scr_RemapAbsentChars` |
| `flag` | 0x4 | 0x4 | 1 | its group: scripts pick enemies by it (copied to Enemy.group) | `EnemySet_SetReleased` |
| (1 field not named yet) | 0x5 | 0x5 | 1 | not known yet | n/a |
| `unk6` | 0x6 | 0x6 | 1 | Not named yet. | `Placement_CreateRoomEnemies` |
| `target` | 0x7 | 0x7 | 1 | who it goes for: & 0xF the number, 0x80 an NPC | `Enemy_ApplyMessage`, `Enemy_WriteMessage`, `Enemy_SaveRoomToSets` |
| `rot` | 0x8 | 0x8 | 8 | which way it is turned: three angles | `Enemy_ApplyMessage`, `Enemy_SaveRoomToSets`, `script_op_update_record_transform` and 10 more |
| `pos` | 0x10 | 0x10 | 12 | where it is in the room: three numbers, left-right, up-down and front-back | `Enemy_ApplyMessage`, `Enemy_CopyPoseAndAdvanceStep`, `Enemy_SaveRoomToSets` and 25 more |
| `hp` | 0x1C | 0x1C | 2 | -1 dead | `Enemy_ApplyMessage`, `Enemy_WriteMessage`, `GMutant_TakeHit` and 30 more |
| `maxHp` | 0x1E | 0x1E | 2 | its health when full | none found |
| `posture` | 0x20 | 0x20 | 1 | goes with the enemy record's `posture` field | `Enemy_ApplyMessage`, `Enemy_WriteMessage`, `Enemy_SaveRoomToSets` and 6 more |
| `unk21` | 0x21 | 0x21 | 1 | Not named yet. | `Enemy_ApplyMessage`, `Enemy_SaveRoomToSets`, `restore_saved_world` and 3 more |
| `room` | 0x22 | 0x22 | 1 | the room it is in | `Enemy_ApplyMessage`, `EnemySet_MoveThroughLinkAndTell`, `EnemySet_MoveToRoomAndTell` and 5 more |
| `unk23a` | 0x23 | 0x23 | 1 | Not named yet. | `AlphaHunter_ResetStep`, `EnemySet_MoveToRoomAndTell`, `EnemySet_MoveToRoomOnline` and 6 more |
| `place` | 0x24 | 0x24 | 1 | which of the room's places it comes in at | `Enemy_ApplyMessage`, `EnemySet_MoveThroughLinkAndTell` |
| (1 field not named yet) | 0x25 | 0x25 | 1 | not known yet | n/a |
| `always` | 0x26 | 0x26 | 1 | placed whatever the scenario | none found |
| (2 fields not named yet) | 0x27 to 0x29 | 0x27 to 0x29 | 3 | not known yet | n/a |
| `hiddenStep` | 0x2A | 0x2A | 1 | (hidden enemies) the step of action 5 + 1; 0 not hidden. Told to the other players | `Enemy_ApplyMessage`, `Licker_FadeOutStep`, `Licker_HiddenSignalStep` and 63 more |
| `scripted` | 0x2B | 0x2B | 1 | goes with the enemy record's `scripted` field | none found |
| (1 field not named yet) | 0x2C | 0x2C | 1 | not known yet | n/a |
| `groupNumber` | 0x2D | 0x2D | 1 | its number among the rows that share flag | none found |
| `released` | 0x2E | 0x2E | 1 | a waiting enemy may start | `Thanatos_LeapIntoRoom`, `set_first_matching_record2e_and_emit`, `restore_saved_world` and 2 more |
| `params` | 0x2F | 0x2F | 10 | goes with the enemy record's `params` field | `script_op_arm_type35_records`, `Scr_ArmType33Enemies`, `script_op_set_armed_type33_toggle` and 1 more |
| `scriptStep` | 0x39 | 0x39 | 1 | (zombies) how many script commands it has run; it runs them again to pick up where it left off (Enemy.scriptStep) | `Enemy_ApplyMessage`, `Enemy_WriteMessage`, `Zombie_RunScriptCommand` and 18 more |
| `routeGroup` | 0x3A | 0x3A | 1 | goes with the enemy record's `routeGroup` field | none found |
| `unk3B` | 0x3B | 0x3B | 1 | Not named yet. |  |
| `roomWait` | 0x3C | 0x3C | 2 | Seconds it waits in a room before its route moves it on | `EnemySet_MoveThroughLinkAndTell`, `EnemySet_SetPoseResetAndTell`, `write_record_pose` and 7 more |
| `walkTimeRow` | 0x3E | 0x3E | 2 | Which of eight times it takes to walk in or waits (startDelay % 8) | `EnemySet_MoveThroughLinkAndTell`, `EnemySet_SetPoseResetAndTell`, `write_record_pose` and 7 more |
| `routeNode` | 0x40 | 0x40 | 1 | the route node it was at (0xFF: off its route) | `Enemy_ApplyMessage`, `EnemySet_AdvanceRouteCursor`, `restore_saved_world` |
| `startDelay` | 0x41 | 0x41 | 1 | seconds it waits once released | `RegisLicker_Init` |
| `unk42` | 0x42 | 0x42 | 1 | Not named yet. D_006FB4E0 row | none found |
| `nextPlace` | 0x43 | 0x43 | 1 | The place it comes in at the next time (goes into place) | `Enemy_ApplyMessage`, `AlphaHunter_FadeOutAndRelocate`, `GiantBee_Respawn` and 1 more |
| `respawn` | 0x44 | 0x44 | 1 | after it dies: 1 it fades out and later comes back at one of the room's respawn points; 2 (two of File 2's respawn steps) it never comes back; 0 the body stays where it fell and gets up again when its set's timer allows | none found |
| `dead` | 0x45 | 0x45 | 1 | 1 dead, so not placed again (& 0x10 while its timer runs) | `Enemy_ApplyMessage`, `Zombie_ReactToHit`, `GammaHunter_TakeHit` and 124 more |
| `unk46` | 0x46 | 0x46 | 1 | Not named yet. goes with the enemy record's `unk4` field | none found |
| `unk47` | 0x47 | 0x47 | 1 | Not named yet. goes with the enemy record's `unk5` field | none found |
| (2 fields not named yet) | 0x48 to 0x49 | 0x48 to 0x49 | 2 | not known yet | n/a |
| `sightRangeRow` | 0x4A | 0x4A | 1 | rows of gEnemySightRanges (distances) | none found |
| `unk4B` | 0x4B | 0x4B | 1 | Not named yet. (the same) Enemy.unkBD0 | none found |
| `sightAngleRow` | 0x4C | 0x4C | 1 | row of gEnemySightAngles (angles) | none found |
| `unk4D` | 0x4D | 0x4D | 1 | Not named yet. row of gEnemySecondaryAngles (angles): Enemy.unkC90 | none found |
| (2 fields not named yet) | 0x4E to 0x4F | 0x4E to 0x4F | 2 | not known yet | n/a |
| `waitRow` | 0x50 | 0x50 | 1 | goes with the enemy record's `waitRow` field | none found |
| (2 fields not named yet) | 0x51 to 0x52 | 0x51 to 0x52 | 2 | not known yet | n/a |
| `speedRow` | 0x53 | 0x53 | 1 | goes with the enemy record's `speedRow` field | none found |
| `turnRow` | 0x54 | 0x54 | 1 | row of gEnemyTurnSpeeds and gEnemyRouteTurnSpeeds | none found |
| (2 fields not named yet) | 0x55 to 0x56 | 0x55 to 0x56 | 2 | not known yet | n/a |
| `scale` | 0x57 | 0x57 | 3 | % (0: the type's) | none found |
| `targetChoice` | 0x5A | 0x5A | 1 | goes with the enemy record's `targetChoice` field | none found |
| (1 field not named yet) | 0x5B to 0x5F | 0x5B to 0x5F | 5 | not known yet | n/a |

## The item slot (`ItemSlot`)

One record per item the scenario keeps track of (`gRoomItems`, 256 of them, `include/item.h`): the item lying in a room or carried by a character. `itemId` is the item's number ([VALUES.md](VALUES.md), Items).

Size: 0x3C bytes (60) in both games.

| Field | File 1 offset | File 2 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|---|
| `active` | 0x0 | 0x0 | 1 | 1 while the slot is in use | `ItemSlot_New`, `ItemSlot_Free` |
| `room` | 0x1 | 0x1 | 1 | the room it is in | `convert_item_3201_to_3200`, `Item_SwapHeldWithRoomItem`, `ItemSlot_New` and 2 more |
| `index` | 0x2 | 0x2 | 1 | its slot | `ItemSlot_SwapContents`, `ItemSlot_New` |
| `inRoom` | 0x3 | 0x3 | 1 | not described in the code yet | `ItemSlot_PickUp`, `Item_SwapHeldWithRoomItem`, `ItemSlot_New` and 2 more |
| `place` | 0x4 | 0x4 | 2 | not described in the code yet | `Item_PutDownPlaced`, `convert_item_3201_to_3200`, `Item_SwapHeldWithRoomItem` and 1 more |
| `itemId` | 0x6 | 0x6 | 2 | the item id | `ItemSlot_SetItem`, `ItemSlot_New`, `Item_LoadPlacesOnline` and 3 more |
| `pos` | 0x8 | 0x8 | 12 | where it is in the room: three numbers, left-right, up-down and front-back | `start_item_action_nine`, `convert_item_3201_to_3200`, `Item_SwapHeldWithRoomItem` and 3 more |
| `unk14` | 0x14 | 0x14 | 2 | Not named yet. | `convert_item_3201_to_3200`, `Item_SwapHeldWithRoomItem`, `Item_LoadSpots` and 1 more |
| `unk16` | 0x16 | 0x16 | 2 | Not named yet. | `convert_item_3201_to_3200`, `Item_SwapHeldWithRoomItem`, `Item_LoadSpots` and 1 more |
| `flags` | 0x18 | 0x18 | 4 | not described in the code yet | `Char_ReceiveUpdate`, `Item_SwapHeldWithRoomItem`, `ItemSlot_PickUp` and 27 more |
| `obj` | 0x1C | 0x1C | 4 | its thing in the room (flag 0x20000) | `ItemActor_RemakeRoom`, `ItemSlot_MakeActor`, `ItemSlot_RemoveActor` and 7 more |
| `proxy` | 0x20 | 0x20 | 4 | not described in the code yet | `ItemSlot_RemoveActor`, `ItemSlot_PickUp`, `ItemSlot_Remove` and 2 more |
| `count` | 0x24 | 0x24 | 2 | count | `Combine_MergeStacks`, `ItemSlot_MergePair`, `fill_first_quantity` and 42 more |
| `unk26` | 0x26 | 0x26 | 2 | Not named yet. | `Item_PutDownPlaced`, `RoomItem_BurnOut`, `func_00587DC0` and 2 more |
| `owner` | 0x28 | 0x28 | 2 | (character + 1); the code loads it with lhu | `Char_ReceiveUpdate`, `ItemSlot_SwapContents`, `Item_SwapHeldWithRoomItem` and 8 more |
| `reservedBy` | 0x2A | 0x2A | 1 | reserved by (player + 1), being picked up | `ItemSlot_Release`, `Item_AppendOwnedToBank`, `ItemSlot_ClearAllReservations` and 3 more |
| `type` | 0x2B | 0x2B | 1 | gItemInfo's entry (0xFF: none) | `ItemSlot_SetItem`, `ItemSlot_New`, `Item_LoadSpots` |
| `unk2C` | 0x2C | 0x2C | 1 | Not named yet. | `Item_SwapHeldWithRoomItem`, `ItemSlot_PickUp`, `start_item_action_nine` and 2 more |
| `unk2D` | 0x2D | 0x2D | 1 | Not named yet. | `Item_SwapHeldWithRoomItem`, `Item_LoadSpots` |
| `unk2E` | 0x2E | 0x2E | 2 | Not named yet. | `Item_LoadSpots` |
| `unk30` | 0x30 | 0x30 | 12 | Not named yet. | `Item_LoadSpots` |

## The item kind record (`ItemInfo`)

One record per kind of item (`gItemInfo`, `include/item.h`): how many stack, what it combines with, what it becomes when used. Our search found no code that writes them, so the last column is empty.

Size: 0x18 bytes (24) in both games.

| Field | File 1 offset | File 2 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|---|
| `flags` | 0x0 | 0x0 | 4 | not described in the code yet | none found |
| `combo` | 0x4 | 0x4 | 2 | its first combination (gItemCombos, s16s) | none found |
| `combos` | 0x6 | 0x6 | 2 | how many | none found |
| `max` | 0x8 | 0x8 | 2 | a full stack | none found |
| `becomes` | 0xA | 0xA | 2 | the item it turns into when used (flag 0x80000) | none found |
| `unkC` | 0xC | 0xC | 1 | Not named yet. (D_006EF3A0's column) | none found |
| `unkD` | 0xD | 0xD | 1 | Not named yet. (D_007175A0's entry) | none found |
| `weapon` | 0xE | 0xE | 1 | the weapon sound bank (-1: none) | none found |
| (1 field not named yet) | 0xF | 0xF | 1 | not known yet | n/a |
| `loadKind` | 0x10 | 0x10 | 1 | 2, 6: a weapon that takes ammunition | none found |
| (1 field not named yet) | 0x11 | 0x11 | 1 | not known yet | n/a |
| `id` | 0x12 | 0x12 | 2 | not described in the code yet | none found |
| `unk14` | 0x14 | 0x14 | 1 | Not named yet. its kind (D_006D5C30: the thing's update) | none found |
| (1 field not named yet) | 0x15 to 0x17 | 0x15 to 0x17 | 3 | not known yet | n/a |

## The room record (`Room`)

The room being played (`D_00470090` in the game program, `include/room.h`): its model parts in groups, each part with its own position. It is the room's look on screen; the room's floor, doors and enemies are kept elsewhere.

Size: 0x2E80 bytes (11904) in both games.

| Field | File 1 offset | File 2 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|---|
| `active` | 0x0 | 0x0 | 1 | 1 while the slot is in use | none found |
| `visible` | 0x1 | 0x1 | 1 | 1 while it is drawn, 0 while it is hidden | none found |
| `unk2` | 0x2 | 0x2 | 1 | Not named yet. | `Room_ClearWork` |
| `nGroups` | 0x3 | 0x3 | 1 | not described in the code yet | none found |
| `groupCount` | 0x4 | 0x4 | 28 | not described in the code yet | none found |
| (1 field not named yet) | 0x20 to 0x67 | 0x20 to 0x67 | 72 | not known yet | n/a |
| `texId` | 0x68 | 0x68 | 2048 | texture slots (into gMaterials, 0x4C each) | none found |
| `parts` | 0x868 | 0x868 | 4 | not described in the code yet | none found |
| (1 field not named yet) | 0x86C to 0x871 | 0x86C to 0x871 | 6 | not known yet | n/a |
| `nParts` | 0x872 | 0x872 | 2 | not described in the code yet | none found |
| (1 field not named yet) | 0x874 to 0x87F | 0x874 to 0x87F | 12 | not known yet | n/a |
| `offset` | 0x880 | 0x880 | 16 | the room's position | `set_room_offset_from_camera` |
| (1 field not named yet) | 0x890 to 0x89F | 0x890 to 0x89F | 16 | not known yet | n/a |
| `partFlags` | 0x8A0 | 0x8A0 | 128 | 1 shown, 0x80 hidden | `RoomCam_ChooseAndUpdate` |
| (1 field not named yet) | 0x920 to 0xB1F | 0x920 to 0xB1F | 512 | not known yet | n/a |
| `partMtx` | 0xB20 | 0xB20 | 8192 | not described in the code yet | `task_swing_door_slot`, `task_slide_door_slot_along_z` |
| `groupFirst` | 0x2B20 | 0x2B20 | 24 | each group's first part | none found |
| `groupArg` | 0x2B38 | 0x2B38 | 24 | not described in the code yet | none found |
| `groupPos` | 0x2B50 | 0x2B50 | 288 | not described in the code yet | none found |
| `mtxOverride` | 0x2C70 | 0x2C70 | 16 | bits: part uses its own matrix pointer | none found |
| `partMtxPtr` | 0x2C80 | 0x2C80 | 512 | not described in the code yet | none found |

## The scene lighting record (`Scene`)

The lights and fog of the room being played (`gSceneLights`, `include/scene.h`). `Lights_Init` in the game program fills it and `Lights_SetMode` hands it to the drawing code in one of three modes.

Size: 0x334 bytes (820) in both games.

| Field | File 1 offset | File 2 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|---|
| `a` | 0x0 | 0x0 | 312 | mode 0 | none found |
| `b` | 0x138 | 0x138 | 312 | mode 2 | none found |
| `fogNear` | 0x270 | 0x270 | 4 | not described in the code yet | `Effect_UpdateFogFlash`, `Lights_Init`, `RoomLight_SetCurrent` and 1 more |
| `fogFar` | 0x274 | 0x274 | 4 | not described in the code yet | `Effect_UpdateFogFlash`, `Lights_Init`, `RoomLight_SetCurrent` and 1 more |
| `ambient` | 0x278 | 0x278 | 4 | mode 0, plus offset[] | `Lights_Init`, `RoomLight_SetCurrent`, `Viewer_SetUpLights` |
| `angA` | 0x27C | 0x27C | 48 | not described in the code yet | none found |
| `angB` | 0x2AC | 0x2AC | 48 | not described in the code yet | `RoomLight_SetCurrent` |
| `fogColor` | 0x2DC | 0x2DC | 3 | not described in the code yet | `Lights_Init`, `RoomLight_Load`, `Viewer_SetUpLights` |
| (1 field not named yet) | 0x2DF | 0x2DF | 1 | not known yet | n/a |
| `enable` | 0x2E0 | 0x2E0 | 12 | a[0..2], b[0..2] | `Lights_Init`, `Viewer_SetUpLights` |
| `color1` | 0x2EC | 0x2EC | 4 | mode 1 | `Lights_Init`, `RoomLight_SetCurrent`, `Viewer_SetUpLights` |
| `offset1` | 0x2F0 | 0x2F0 | 8 | not described in the code yet | none found |
| `color2` | 0x2F8 | 0x2F8 | 4 | mode 2 | `Lights_Init`, `RoomLight_SetCurrent`, `Viewer_SetUpLights` |
| `offset2` | 0x2FC | 0x2FC | 8 | not described in the code yet | none found |
| (2 fields not named yet) | 0x304 to 0x31B | 0x304 to 0x31B | 24 | not known yet | n/a |
| `mode` | 0x31C | 0x31C | 1 | the mode handed to the renderer, -1 none | `Lights_Init`, `Lights_SetMode`, `publish_selected_auxiliary_light_payload` and 3 more |
| `unk31D` | 0x31D | 0x31D | 1 | Not named yet. | `Lights_Init`, `RoomLight_SetCurrent`, `Effect_UpdateFogFlash` and 1 more |
| `unk31E` | 0x31E | 0x31E | 1 | Not named yet. | `Lights_Init`, `Viewer_SetUpLights` |
| `flags` | 0x31F | 0x31F | 1 | not described in the code yet | `Lights_Init`, `RoomLight_SetCurrent`, `Viewer_SetUpLights` |
| `unk320` | 0x320 | 0x320 | 4 | Not named yet. | `Lights_Init`, `Viewer_SetUpLights` |
| `unk324` | 0x324 | 0x324 | 4 | Not named yet. | `Lights_Init`, `Viewer_SetUpLights` |
| `unk328` | 0x328 | 0x328 | 4 | Not named yet. | `Lights_Init`, `Viewer_SetUpLights` |
| `unk32C` | 0x32C | 0x32C | 2 | Not named yet. | `Lights_Init`, `RoomLight_SetCurrent`, `Viewer_SetUpLights` |
| `shadows` | 0x32E | 0x32E | 2 | 2 bits per kind (own player, other players, NPCs, enemies): 0 the model's shadow (when it has character data), 2 a blob | `RoomLight_SetCurrent` |
| `offset0` | 0x330 | 0x330 | 4 | added to ambient[] | `Effect_UpdateFogFlash` |

## The system save (`SystemSave`)

What the memory card keeps across games (`gSystemSave`, `include/syssave.h`): unlocked extras, records, items found. The two games lay it out differently, so this section has a File 1 table and a File 2 table. Only the parts our code reads are described; the rest is listed as not named yet.

### File 1 layout (`SystemSaveF1`)

File 1 keeps one block of unlocks and names, then two file blocks of records.

Size: 0x4234 bytes (16948) in File 1.

| Field | File 1 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|
| `value` | 0x0 | 4 | the points records are bought with; each game adds its score | `Results_AddToSystemSave`, `animate_collection_points_deduction` |
| `costumeBits` | 0x4 | 8 | per character, a bit per extra costume unlocked (bits 0 and 1) | none found |
| `extraCharacters` | 0xC | 16 | a bit per extra character unlocked (128 bits) | `apply_purchased_collection_unlocks` |
| `unlockBytes` | 0x1C | 8 | unlock bytes. A new game sets [0] to 1, [7] /= 3 and [4] to how many names it filled (init_new_game_state). The COLLECTION's extras set bits 1 and 4 of [3] and bits 4 and 8 of [7]. The title screen reads bit 0 of [3] (the game start sub-menu's second choice), bit 2 of [3] (the partner question) and bits 4 and 8 of [7] (HARD and VERY HARD); gSaveUnlockFlags is [3] by its own name. | `apply_purchased_collection_unlocks`, `init_new_game_state` |
| `unk24` | 0x24 | 120 | Not named yet. per D_00306645, a bit per description (decode_description_name); 3 is not proven | none found |
| `names` | 0x9C | 1152 | a new game prints gScenarioNamesJapanese[n] into names[D_00239F58[n]] (init_new_game_state); 24 bytes each (its stride); 48 is the room up to eventBits, not proven | none found |
| `eventBits` | 0x51C | 40 | per scenario, a bit per event done (Stats_GetEventsFoundPercent); 0x10 unproven | `Results_AddToSystemSave` |
| (1 field not named yet) | 0x544 to 0x69B | 344 | not known yet | n/a |
| `eventCount` | 0x69C | 5 | per scenario, how many events it has | `Results_AddToSystemSave` |
| (1 field not named yet) | 0x6A1 to 0x6CB | 43 | not known yet | n/a |
| `file` | 0x6CC | 14792 | not described in the code yet | `Results_AddToSystemSave` |
| `unk4094` | 0x4094 | 32 | Not named yet. a bit per document found (add_found_documents_to_save) | `init_new_game_state`, `add_found_documents_to_save` |
| (1 field not named yet) | 0x40B4 to 0x40F3 | 64 | not known yet | n/a |
| `seen` | 0x40F4 | 96 | per character, a bit per record | `set_collection_entry_purchased_bit` |
| `runs` | 0x4154 | 96 | per character | none found |
| `unk41B4` | 0x41B4 | 4 | Not named yet. the record page's money | `Results_AddToSystemSave` |
| (1 field not named yet) | 0x41B8 to 0x4233 | 124 | not known yet | n/a |

### File 2 layout

File 2 keeps the collection bits and two player blocks of records, each with records per stage and difficulty. The header declares only the parts File 2 code of ours uses, so the size below is how far those reach, not the size of the whole save.

Size: 0x1470 bytes (5232) in File 2.

| Field | File 2 offset | Size (bytes) | What it holds | Main functions that write it |
|---|---|---|---|---|
| `unk0` | 0x0 | 4 | Not named yet. each game's score added | `Results_AddToSystemSave` |
| `unk4` | 0x4 | 4 | Not named yet. the same | `Results_AddToSystemSave` |
| (1 field not named yet) | 0x8 to 0xF | 8 | not known yet | n/a |
| `unk10` | 0x10 | 24 | Not named yet. a bit per D_0035A080 entry; 6 is the room up to facts, not proven | `unlock_collection_entry` |
| `facts` | 0x28 | 40 | a bit per fact collected; 10 is the room up to eventBits, not proven | `Results_AddToSystemSave` |
| `eventBits` | 0x50 | 128 | per scenario, a bit per event done (Stats_GetEventsFoundPercent); 0x10 unproven | `Results_AddToSystemSave` |
| `itemCount` | 0xD0 | 16 | per scenario, how many items it has | `Results_AddToSystemSave` |
| `player` | 0xE0 | 4808 | not described in the code yet | `Results_AddToSystemSave` |
| `fresh` | 0x13A8 | 100 | by kind, a bit per collection entry got and not yet shown | `Results_AddToSystemSave` |
| `got` | 0x140C | 100 | by kind, a bit per collection entry got (unlock_collection_entry) | `Results_AddToSystemSave` |
