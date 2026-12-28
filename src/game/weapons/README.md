# Weapons

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **weapons**

**This folder:** Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away.

## How it works

- **In the game:** a character aiming, firing, firing again and putting the weapon away, and how much damage it does.
- **Data:** each weapon has a 68-byte row in `gWeapons`: flags, how it is held, its reach and shot settings (`weapon_tables.c`). The enemies' hit points are tables by type and difficulty, and attack damage and infection are tables by difficulty (`damage_tables_f1.c`, `_f2.c`).
- **How:** with the weapon up, the character's upper body is in action 2 (`aiming_and_firing.c`). The offline partners' use of ammunition is in `game/partner_ai/picking_up_items.c`.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aim_pose_and_combo_f2.c](aim_pose_and_combo_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepDirectionalPose` | Advances the aim's motions and blends them by how far up or down it is; while the weapon comes up the pose is blended in |

### [aiming_and_firing.c](aiming_and_firing.c)

| Function | What it does |
|---|---|
| `lower_weapon` | Lowers the weapon: back to the free upper body and its idle motion, blended over `blend` frames |
| `pick_aim_height` | Picks the motion row for the aim's height: up, level or down |
| `pick_exact_height` | The aim's height for guns, which only fire level at exactly level |
| `take_motion_event` | Takes the motion's event byte: 0 none, 2 or more when no other event came with it, 1 otherwise |
| `put_away_if_ours` | Puts the hand item away if the character is our own |
| `start_step` | Starts a step of an action, from its first part |
| `Char_StepAim` | Takes aim: readies the weapon in hand, holds the pose for the aim's height and plays the idle fidgets, which a change of height or elevation cuts short |
| `Char_StepFire` | Fires: the volley's motion, then holds it for flagged weapons (one more volley per D_0023ACC8 frames) or goes back to aiming |
| `Char_StepStyleShot` | Fires by hold style: steps 3 and 0xE. The motion's event byte sends some styles on to a second part, where the aim's height picks its motion; style 0 can go ... |
| `Char_StepStyleShotF2` | Fires by hold style: steps 3 and 0xE. As in File 1, but a swing without a gun (style 0) that touches something stops with a motion of its own, the fists go ... |
| `turn_to_target` | One frame of the turn toward the target; back to aiming once the last one is done |
| `Char_StepAimAtTarget` | Turns toward the target over 10 frames (5 at 30 frames a second), with the motion for that side |
| `Char_StepUseItem` | Uses the held item: plays its hold style's motion, uses the item at frame 32 (36 with the character's own motion set) for hold styles 0, 1, 4 and 5, then stands |
| `Char_StepAimTurnNeg` | Turns on the spot with the weapon up, heading falling: holds the hold style's turning motion, which styles 0, 1 and 6 start at its loop frame and play without ... |
| `Char_StepAimTurnPos` | As Char_StepAimTurnNeg, heading rising |
| `Char_RunWeaponAction` | Action 2, the weapon: sets the flag of someone who holds a weapon and runs the step |
| `Char_StepRaiseWeapon` | Action 2, step 0: takes the weapon up while it turns to who it was told to aim at (or, for a partner told to shoot at a place, to that place), with the sound ... |
| `Char_StepShotEnd` | The shot's recovery: holds the weapon up until its motion ends, then lowers it |
| `Char_StepAimMotion` | Plays the motion for the aim's height (weapons flagged 2 play their pair of motions) and returns to aiming |
| `Char_StepAimBlend` | As Char_StepAimMotion with its own motions, ending as soon as bit 3 of the motion's event byte drops |
| `Char_StepShotFollowUp` | A shot with a follow-up: fires at the aim's height, puts the hand item away if it was our own, then plays the recovery (the first weapon adds one more motion ... |
| `Char_StepBurstFire` | Fires a weapon that keeps going while loaded: up to three volleys, then back to aiming |
| `Char_StepMultiShot` | Up to three shots in a row, each counted; the motion's event byte (0x116) cuts it over to the last part |

### [aiming_curve_tables_f1.c](aiming_curve_tables_f1.c)

**File 1 only.**

### [aiming_curve_tables_f2.c](aiming_curve_tables_f2.c)

**File 2 only.**

### [damage_tables_f1.c](damage_tables_f1.c)

**File 1 only.**

### [damage_tables_f2.c](damage_tables_f2.c)

**File 2 only.**

### [hit_leave_mark_behind_f2.c](hit_leave_mark_behind_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_LeaveTracedMark` | Leaves a mark on the wall behind the one who was hit, a little to one side at random; with no wall within 300 units along `dir`, on the floor within 300 units ... |

### [repeat_shot_f2.c](repeat_shot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_LowerWeapon` | Has the character stand again with its weapon down |
| `Char_PickAimHeight` | Picks the row of motions for the aim's height: up, level or down |
| `Char_GetLastFrame` | The frame at which the motion before the last one may end |
| `Char_StepSixShotsF2` | Action 2: fires again and again, up to six times, with a motion between two shots, and stops when the weapon meets something or the last one is out |
| `Char_StepWaitForTouchF2` | Action 1: holds a pose until something touches the character; then it goes to action 2, step 0x24, or, when that is too early, plays one more motion and stands ... |

### [shot_fly_straight.c](shot_fly_straight.c)

| Function | What it does |
|---|---|
| `Shot_FlyStraightThenReplace` | Lets a shot of kind 15 fly straight on, 50 game units a frame along its facing, for up to 60 frames (2 seconds) |

### [shot_offsets.c](shot_offsets.c)

### [strike_throw_and_aim_steps_f2.c](strike_throw_and_aim_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `pick_aim_height` | Whether it aims up (0), ahead (1) or down (2) |
| `count_own_shot` | Counts a blow of our own character |
| `Char_StepRowOfBlows` | Strikes up to three times, each blow from its own frame on, high, ahead or low as it aims; a blow that hits a wall ends the row |
| `Char_StepSingleShot` | Fires or throws once, then puts the weapon in place again; with empty hands it stands |
| `Char_StepAimWhileWalking` | Walks with the weapon drawn: action 1, step 0x32 |

### [weapon_motion_tables_f1.c](weapon_motion_tables_f1.c)

**File 1 only.**

### [weapon_tables.c](weapon_tables.c)

### [weapon_update_held_flame_f1.c](weapon_update_held_flame_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Weapon_UpdateHeldFlame` | Moves an effect that belongs to an item with that item, each frame: its place and turn from the item's matrix, whether it shows, its size and how see-through ... |

### [weapon_update_held_flame_f2.c](weapon_update_held_flame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Weapon_UpdateHeldFlame` | Keeps the flame on the weapon in the hand: at its tip, larger when it is used, and out when the weapon is put away |

Made by `tools/signs.py`.
