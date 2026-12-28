// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > movement > action_checks.c */
/* How a player character decides what to do next, part 1: the single checks, and the check lists for standing and for
   steps 1 to 8 (turning, walking, running).

   A character's action is four bytes in act[]: the action (act[0]: 1 moving about, 2 aiming ...), its step (act[1])
   and two sub-steps (act[2], act[3]; sub-step 0xFF ends the step and the character stands). Each frame, beside action
   1's current step, the game runs that step's control check from the table gActionOneStepChecks (D_006DDB30 in File 1,
   D_0071ED30 in File 2). A control check is a list of single checks. Each single check tests the controls: either it
   starts another action (Char_StartAction) and answers 1, or it answers 0 and the next one runs. A check guarded by
   `o->type == ACTOR_TYPE_PLAYER` is for player characters (the players and the computer's partners); the condition
   change also runs for other people.

   Which function runs beside each step (the rest are in step_check_chains.c):
     0 and 0x46   standing                    Char_CheckStandActions
     1, 2         turning on the spot         Char_ChooseActionTurningOnSpot
     3            walking                     Char_ChooseActionWalking
     4, 5         turning while walking       Char_ChooseActionTurningWalking
     6            running                     Char_ChooseActionRunning
     7, 8         turning while running       Char_ChooseActionTurningRunning
     0x15         the quick turn              Char_ChooseActionQuickTurning

   The steps the checks start come from gWalkStepSets (walk_step_sets.h), one list of steps for each kind of ground;
   "entry 3 of step set `set`" is the walking step of the list for the ground the character is on. The lists: set 0
   (steps 0 to 0xE) on ordinary floors,
   set 1 (steps 0x4A to 0x55) on floors of kind 3 (water, as a good guess: the Gamma Hunter lets go into step 0x4A on
   it), set 2 (steps 0x74 to 0x7C) for the way of moving after a climb. Controls: CTRL_ names in ctrl_bits.h (forward
   1, back 2, left 4, right 8, run 0x10, confirm 0x20, aim 0x40 and 0x400, use item 0x800). Distances are in game
   units. Frames: the game runs at 30 a second, with gOptions.halfRate set; counts written halfRate ? A : B use A (B is
   the same time in sixtieths of a second, for File 2's COLLECTION at 60).
   Other words: a "piece" is a step's progress number (act[2]); a check that "stops" the character marks its step's
   piece as 0xFF, finished, and the character stands. "Answers 0": the check started nothing, so the next one runs.
   Status bits (in the character's status): 8 dying; 0x80 (File 2: 0x20) one bit whose use is not known yet; 0x2000
   the player steers with the stick.

   How the games differ: File 2's own copies of the checks that differ are in action_checks_f2.c.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "walk_step_sets.h"
#include "player_movement.h"
#include "enums/condition.h"
#include "enums/character.h"
#include "enums/actor_type.h"
#include "action_checks_decls.h"
#ifdef VERSION_F2
#include "action_checks_f2_names.h"
#endif

/* The standing step's checks: each starts its action (1 when it did). */

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts walking when forward is held: the walking step (entry 3) of the step list for the ground it is on (`set`; see
   the file top). You see the character start to walk. Runs inside the control checks of standing and turning. Returns
   1 when it started. Name: worked out from what it does.

   How the games differ: File 2's copy is in action_checks_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckWalk(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[3]);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts running when forward and run are held: the running step (entry 6) of the step list for the ground it is on
   (`set`). You see the character break into a run. Not while dying (status bit 8, the zero condition). Runs inside the
   control checks of standing, turning and walking. Returns 1 when it started. Name: worked out from what it does.

   How the games differ: File 2's copy also stops for status bit 0x20 (mask 0x28).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckRun(DrawObjFull *o, u8 set) {
    u32 c;

    if (o->status & 8) {
        return 0;
    }
    c = o->ctrl.cur;
    if ((c & CTRL_RUN) && (c & CTRL_FORWARD)) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[6]);
        return 1;
    }
    return 0;
}

/* An empty check: it never starts anything, so the next check runs. In the control checks it sits between the quick
   turn and the run. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckNothingBeforeRun(DrawObjFull *o, s32 a) {
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts backing away when back is held: entry 9 of the step list for the ground it is on (`set`). You see the
   character step backwards. While status bit 0x80 is set (what it is for is not known yet) it starts entry 5 instead,
   a turn on the spot. Runs inside the control checks of standing, turning and walking. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in action_checks_f2.c (its status bit is 0x20).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckBackAway(DrawObjFull *o, u8 set) {
    if (o->status & 0x80) {
        if (o->ctrl.cur & CTRL_BACK) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[5]);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[9]);
        return 1;
    }
    return 0;
}

/* Starts aiming (action 2) when an aim button is held: CTRL_AIM (0x400) aims at the nearest target
   (Char_PickAimTarget), CTRL_AIM_FREE (0x40) at nothing. You see the character raise its weapon. Not while dying or
   with one of two more status bits set (0x98: 8 dying, 0x10 and 0x80 not known yet), and only with nothing in hand or
   a weapon the weapons table marks as one you can aim. Runs inside the control checks of standing and moving.
   Returns 1 when it started. Name: worked out from what it does.

   How the games differ: File 2 tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckAim(DrawObjFull *o) {
    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if ((u16)o->weaponKind != 0 && !(gWeapons[(u16)o->weaponKind].flags & 1)) {
        return 0;
    }
    if (o->ctrl.cur & CTRL_AIM) {
        o->unk24 = Char_PickAimTarget(o);
        Char_StartAction(o, 2, 0);
        return 1;
    }
    if (o->ctrl.cur & CTRL_AIM_FREE) {
        o->unkCDC = 0xFF;
        o->unk24 = 0;
        Char_StartAction(o, 2, 0);
        return 1;
    }
    return 0;
}

/* Starts the quick turn (step 0x15: the character spins round to face the other way) when run is pressed while back is
   held. Not while dying or with one of two more status bits set (0x98, as in Char_CheckAim), not with no health left
   (condition 3), and only with nothing in hand or a weapon the weapons table marks as allowing the quick turn. Runs
   inside the control checks of standing, walking and backing away. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2 tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckQuickTurn(DrawObjFull *o) {
    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->condition == 3) {
        return 0;
    }
    if ((u16)o->weaponKind != 0 && !(gWeapons[(u16)o->weaponKind].flags & 4)) {
        return 0;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && (o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x15);
        return 1;
    }
    return 0;
}

/* Starts step 0x38, the reload, when use item (CTRL_USE_ITEM, 0x800) is pressed while the weapon in hand is below its
   capacity and the inventory holds more ammunition for it (Char_CanLoadWeapon). Step 0x38 runs Char_StepReload, which
   loads the weapon from what the character carries: you see the character reload. Not while status bits 0x98 are set
   (as in Char_CheckAim). Runs in the standing check. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2 tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckReload(DrawObjFull *o) {
    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->handItem != 0 && Char_CanLoadWeapon(o,
            o->handItem) && (o->ctrl.pressed & CTRL_USE_ITEM)) {
        Char_StartAction(o, 1, 0x38);
        return 1;
    }
    return 0;
}

/* Starts step 0xB7 when confirm (0x20) is pressed while status bit 0x80 is set. What the bit and the step are is not
   known yet, so what the player sees is not known either. It is the first check of most moving steps. Returns 1 when
   it started.
   Name: worked out from what it does.

   How the games differ: File 2's status bit is 0x20.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckConfirmWhileBusy(DrawObjFull *o) {
    if (!(o->status & VER(0x80, 0x20))) {
        return 0;
    }
    if (!(o->ctrl.pressed & CTRL_CONFIRM)) {
        return 0;
    }
    Char_StartAction(o, 1, 0xB7);
    return 1;
}

/* Starts step 0x11 when the left stick is flicked up and step 0x3C when it is flicked down, unless the character's
   character is already doing that step's move (what others see it doing, motionKind, is 0x1E for step 0x11 and 0x42
   for step 0x3C). Step 0x11 holds one animation over the standing one and step 0x3C plays one animation, then stands;
   which moves these are is not known yet. The flick's direction is the stick's angle in quarters of a turn (0x10000 is
   a full turn). Not while status bits 0x98 are set or while button 0x80 (one of the shoulder buttons; which one is not
   checked) is held. Runs in the standing check. Returns 1 when it started. Name: worked out from what it does.

   How the games differ: File 2 tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckStickFlick(DrawObjFull *o) {
    s32 q;

    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->ctrl.cur & 0x80) {
        return 0;
    }
    if (!(o->ctrl.pressed & 0xF00000)) {
        return 0;
    }
    q = ((o->ctrl.langle + 0x2000) & 0xC000) >> 14;
    if (q == 0 && o->motionKind != 0x1E) {
        Char_StartAction(o, 1, 0x11);
        return 1;
    }
    if (q == 2 && o->motionKind != 0x42) {
        Char_StartAction(o, 1, 0x3C);
        return 1;
    }
    return 0;
}

/* An empty check: it never starts anything, so the next check runs. In the control checks it sits right after the
   condition change. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckNothingAfterCondition(DrawObjFull *o) {
    return 0;
}

/* The action button's check: when confirm (0x20) is pressed, runs Char_CheckActionButton (doors, zones, pick-ups,
   helping a partner). For our own player it does nothing in a frame when button 0x8000 (one of the controller's
   buttons; which one is not checked) is pressed too, unless the map is up (a value in game memory names the player
   whose map is open). People who are not players skip the button test. Runs inside the control checks of standing and
   moving. Returns 1 when the action button started something.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 check_action_button_for_local_player(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && !(o->ctrl.pressed & CTRL_CONFIRM)) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && (o->ctrl.pressed & 0x8000) && D_0048BF7E[0] == 0) {
        return 0;
    }
    return Char_CheckActionButton(o) != 0;
}

/* An empty check: it never starts anything, so the next check runs. In the standing check it sits after the stick
   flick.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckNothingAfterStickFlick(DrawObjFull *o) {
    return 0;
}

/* An empty check: it never starts anything, so the next check runs. It is the first of two empty places right after
   Char_CheckZonesAndIdle. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckNothingAfterZonesA(DrawObjFull *o) {
    return 0;
}

/* An empty check: it never starts anything, so the next check runs. It is the second of two empty places right after
   Char_CheckZonesAndIdle. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckNothingAfterZonesB(DrawObjFull *o) {
    return 0;
}

/* Starts Mark's own special action when you play Mark and hold run and an aim button (0x40 or 0x400) together: action
   2, step 0x15, started at piece 10 (the eight characters' own specials are action 2's steps 0x14 to 0x1B, one for
   each character; Mark's is 0x15). You see Mark start his special move. Not while status bits 0x98 are set. Runs in
   the standing check. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2's step is 0x1F (its specials are steps 0x1E to 0x25) and it tests status bits 0x28.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckMarkRunAim(DrawObjFull *o) {
    u32 c;

    if (o->status & VER(0x98, 0x28)) {
        return 0;
    }
    if (o->character == CHARACTER_MARK && o->kind == gGamePlayerNo[0] && ((c = o->ctrl.cur) & CTRL_RUN) &&
        (c & CTRL_AIM_ANY)) {
        Char_StartActionSub(o, 2, VER(0x15, 0x1F), 10);
        return 1;
    }
    return 0;
}

/* Looks at what is in front of the character and, when you press confirm (0x20) there, starts the move for it.

   What the player sees: at a low obstacle the character climbs it; pushing forward against a wall for a second can
   start that wall's zone action.
   When the game runs it: inside the control checks of standing, turning, walking and running.
   In: o, the character. Out: 1 when an action started, else 0.
   Steps:
     1. Not while dying (status bit 8) or on a floor of kind 1.
     2. Look ahead (Char_ProbeAhead): 55 game units, 75 in danger, behind it while backing away (motion kind 2).
     3. By what is there (the look answers with the marks of the wall or ledge it met), with confirm pressed and the
        character lined up with it (prepare_contact_alignment, within an eighth of a turn and 50 units): marks 4 and
        0x10 start steps 0x13 and 0x47 (walk to the spot and play one long move there, such as climbing up); marks 8
        and 0x20 start steps 0x14 and 0x3B (the same with no shadow; not while status bit 0x4000 is set and
        Grid_ExitHalfHeight says no); marks 0x40 and 0x800 start step 0x56 (walk to the spot and play one move, then
        step 0x4A), 0x80 and 0x200 step 0x57 (the same with another move), 0x100 step 0x58 (a drop down into water).
        Each also tells the other players (update kind 6).
     4. Look 96 units ahead for a wall (mark 2). Our own player pushing forward against it, facing it to within an
        eighth of a turn, counts frames in wallPush; after one second of pushing (30 frames at 30 a second) it touches
        the zones there and runs the zone action (Char_DoZoneAction).
   Name: worked out from what it does.

   How the games differ: File 2 runs its original machine code for this function; this C does not rebuild it yet.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckObstacle(DrawObjFull *o) {
    f32 v[3];
    f32 d;
    f32 a;
    s32 k;
    u16 w;

    /* step 1: not while dying, nor on a floor of kind 1 */
    if (o->status & 8) {
        return 0;
    }
    if (o->floorKind == 1) {
        return 0;
    }
    /* step 2: look 55 units ahead (75 in danger; behind it while backing away) */
    if (o->condition == CONDITION_DANGER) {
        d = 75.0f;
    } else {
        d = 55.0f;
    }
#ifdef VERSION_F2
    k = (u16)Char_ProbeAhead(o, -1, 0, o->motionKind == 2 ? -d : d);
#else
    k = Char_ProbeAhead(o, -1, 0, o->motionKind == 2 ? -d : d);
#endif
#ifdef VERSION_F2
    if (o->motionKind == 0x16) {
        return 0;
    }
#endif
    /* step 3: confirm at an obstacle starts its move */
    switch (VER((u16)k, k)) {
    case 4:
    case 0x10:
        if ((o->ctrl.pressed & CTRL_CONFIRM) &&
            VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
#ifdef VERSION_F2
            if (Grid_FindOccupantUnder(&o->pushObject, o->pos)) {
                clear_answer_and_send_item_message(o, 6, o->pushObject);
            }
#endif
            if (k == 4) {
                Char_StartAction(o, 1, 0x13);
            } else {
                Char_StartAction(o, 1, 0x47);
            }
            Char_SendUpdate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
    case 8:
    case 0x20:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
#ifndef VERSION_F2
            if ((o->status & 0x4000)
                    && !(s8)Grid_ExitHalfHeight(&o->actor)) {
                break;
            }
#endif
            if (VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
#ifdef VERSION_F2
                if (Char_IsAheadClear(o)) {
                    if (!is_session_submode_1_or_2() && !(s8)(s32)Grid_GetHalfValue(o->pushObject, o)) {
                        break;
                    }
                    clear_answer_and_send_item_message(o, 5, o->pushObject);
                }
#endif
                if (k == 8) {
                    Char_StartAction(o, 1, 0x14);
                } else {
                    Char_StartAction(o, 1, 0x3B);
                }
                Char_SendUpdate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
                return 1;
            }
        }
        break;
    case 0x40:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x56);
            Char_SendUpdate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
    case 0x100:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x58);
            Char_SendUpdate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
    case 0x80:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x57);
            Char_SendUpdate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
#ifndef VERSION_F2
    case 0x800:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x56);
            Char_SendUpdate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
    case 0x200:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(u8)VER(prepare_contact_alignment, Char_FindStandSpot)(VER(o, (ActorD *)o), 0x2000, 50.0f)) {
                return 0;
            }
            Char_StartAction(o, 1, 0x57);
            Char_SendUpdate(o, VER(6, 3)); /* (online) tell the other players' machines (update kind 6) */
            return 1;
        }
        break;
#endif
    }
    /* step 4: pushing against a wall 96 units ahead for a second runs its zone action */
    w = Char_ProbeAhead(o, -1, 0, o->motionKind == 2 ? -96.0f : 96.0f);
    if (w != 2) {
        o->wallPush = 0;
    }
    if (w != 0) {
        switch (w) {
        case 2:
            if (is_locally_controlled_actor(o) == 1 && !(o->status & VER(0x90, 0x28))) {
                if (o->ctrl.cur & CTRL_FORWARD) {
                    v[0] = -1.0f * o->probeNormal[0];
                    v[1] = -1.0f * o->probeNormal[1];
                    v[2] = -1.0f * o->probeNormal[2];
                    /* facing the wall to within an eighth of a turn */
                    a = flvecInnerProduct((f32 *)&o->forward[0], v);
                    if (a < Angle_Cos16(0x2000)) {
                        o->wallPush = 0;
                    } else {
                        o->wallPush++;
                        if (o->wallPush >= (gOptions.halfRate ? 30 : 60)) {
                            Char_TouchZones(o, 1, 5);
                            o->wallPush = 0;
                            if (Char_DoZoneAction(o, 0)) {
                                Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
                                return 1;
                            }
                        }
                    }
                } else {
                    o->wallPush = 0;
                }
            }
            break;
        }
    }
    return 0;
}

/* Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that the
   game's table of zone actions gives for that action and for b. While status bit 0x80 is set only some actions are
   allowed (0x2F, 0x30, 0x20, 0x1F, 7, 0x29, 0x1A, 2 and 1). For a door (actions 1 and 2) with b 0 it then starts step
   0x17 at the door, else step 0x18 (walk to the door's spot and play the door's own animation).
   What the player sees: the character opens the door, climbs, picks up or does whatever the zone is for.
   When the game runs it: from the action button, the zone check and the wall push, and from the partners' and the
   people's way-finding.
   In: o, the character; b, which column of the table (0 for a player at the controls). Out: 1 when it acted. With b 0
   and a player not in action 1, it stops instead and tells the other players' machines it has left its room
   (announce_own_player_left_room); offline a computer partner is taken through the door with it.
   Name: worked out from what it does.

   How the games differ: File 2 also lets a character in action 2 step 0x32 through, and its status bit is 0x20.

   Games: Both games.
   Versions: Japanese. */
s32 Char_DoZoneAction(DrawObjFull *o, u8 b) {
    s32 k;

    if (!o->doorPending) {
        return 0;
    }
    o->doorPending = 0;
    k = o->doorAction;
    if (!k) {
        return 0;
    }
    if (o->status & VER(0x80, 0x20)) {
        switch (k) {
        case 1:
        case 2:
        case 0x1A:
        case 0x29:
        case 7:
        case 0x1F:
        case 0x20:
        case 0x30:
        case 0x2F:
            break;
        default:
            return 0;
        }
    }
#ifdef VERSION_F2 /* File 2 also leaves a walking character (action 2, step 0x32) alone */
    if (b == 0) {
        switch (o->act[0]) {
        case 1:
            break;
        case 2:
            if (o->act[1] == 0x32) {
                break;
            }
        default:
            if (o->type != ACTOR_TYPE_PLAYER) {
                break;
            }
            if (is_locally_controlled_actor(o) == 1) {
                Char_SetStopStatus(o);
            } else if (is_session_offline() == 1) {
                Npc_TakePartnerThroughDoor(o);
                o->unkBD0 = 0;
            }
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
            return 1;
        }
    }
#else
    if (b == 0 && o->act[0] != 1 && o->type == ACTOR_TYPE_PLAYER) {
        if (is_locally_controlled_actor(o) == 1) {
            Char_SetStopStatus(o);
        } else if (is_session_offline() == 1) {
            Npc_TakePartnerThroughDoor(o);
            o->unkBD0 = 0;
        }
        announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        return 1;
    }
#endif
    Char_StartAction(o, 1, D_006DD9B0[o->doorAction][b]);
    switch (o->doorAction) {
    case 0: /* never taken: doorAction is not 0 here (see the check at the top) */
        break;
    case 1:
    case 2:
        if (b == 0) {
            Char_StartAction(o, 1, o->atDoor ? 0x17U : 0x18U);
        }
        break;
    }
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* What a character does where it stands: it touches the zones around it, starts a pending reaction or door, takes a
   zone action, or leans against a pushable object.
   When the game runs it: inside nearly every control check of action 1.
   In: o, the character. Out: 1 when an action started (or a reaction is pending), else 0.
   Steps:
     1. Touch the zones round it (Char_TouchZones, kinds 7 and 1).
     2. A reaction pending: drop any door request and answer 1.
     3. A door request in motion kind 0x16: start step 0xDD when it has an action.
     4. A zone action (Char_DoZoneAction): tell the other players (update kind 3).
     5. A count kept in the character (unkBBD; only Char_TouchZones raises it) grows each frame it walks into a
        pushable object; when it did not grow this frame it starts again from 0. After two-thirds of a second of
        pushing (20 frames at 30 a second) while walking or running (motion kinds 1 and 3), and with status bits 0x90
        clear, start step 0xAE (leaning on the object) for up to 30 seconds, and send message 3 naming the room object
        it pushes.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in action_checks_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckZonesAndIdle(DrawObjFull *o) {
    u8 old = o->unkBBD;

    /* step 1: touch the zones round it */
    Char_TouchZones(o, 3, 7);
    Char_TouchZones(o, 3, 1);
    /* step 2: a reaction waits: it goes first */
    if (o->reactionPending) {
        o->doorPending = 0;
        return 1;
    }
    /* step 3: a door asked for in motion kind 0x16 */
    if (o->doorPending) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        /* SLES_515.89 closes the player's status screen first, as File 2 does (type 0 is a player). */
        if (o->type == ACTOR_TYPE_PLAYER && !o->isNpc) {
            ItemMenu_CloseStatus();
        }
#endif
        switch (o->motionKind) {
        case 0x16:
            o->doorPending = 0;
            if (!o->doorAction) {
                return 0;
            }
            Char_StartAction(o, 1, 0xDD);
            return 1;
        }
    }
    /* step 4: a zone action */
    if (Char_DoZoneAction(o, 0)) {
        Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
        return 1;
    }
    /* step 5: no push against the object this frame: the count starts again */
    if (o->unkBBD == old) {
        o->unkBBD = 0;
    }
    /* 40 frames (20 at 30 a second) against it while walking or running: lean on it, for up to 30 seconds */
    if (!(o->status & 0x90) && o->unkBBD >= (gOptions.halfRate ? 20 : 40)) {
        switch (o->motionKind) {
        case 1:
        case 3:
            o->timer0 = gOptions.halfRate ? 900 : 1800;
            Char_StartAction(o, 1, 0xAE);
            clear_answer_and_send_item_message(o, 3, o->unkCB0);
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts a turn from the turn buttons (left 4, right 8) with the turning steps of the step list for the ground it is
   on (`set`). By what the character is doing (its motion kind, one number for each list): standing (0, 0x21, 0x2D)
   turns while a button is held. Walking (1, 0x22, 0x2E), backing away (2, 0x23, 0x2F), running (3, 0x24) and step
   0xC's move (4): a press starts the turn, and a held button keeps it going (the turn starts again past its opening
   piece). With status bit 0x2000 set (the player steers with the stick) only the held form runs. Backing away with
   status bit 0x80 set turns on the spot instead. You see the character turn left or right. Returns 1 when it started.
   Name: worked out from what it does.

   How the games differ: File 2 has this function too; its assembly is not rebuilt from this C yet.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckTurn(DrawObjFull *o, u8 set) {
    u32 c;
    u32 p;

    switch (o->motionKind) {
    case 0: /* standing: turn while a button is held */
    case 0x21:
    case 0x2D:
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
            return 1;
        } else if (c & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
            return 1;
        }
        break;
    case 1: /* walking: a press starts the turn, a held button keeps it going */
    case 0x22:
    case 0x2E:
        if (!(o->status & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[4]);
                return 1;
            }
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[5]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[4], 1);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[5], 1);
            return 1;
        }
        break;
    case 2: /* backing away (with status bit 0x80: turn on the spot) */
    case 0x23:
    case 0x2F:
        if (o->status & 0x80) {
            c = o->ctrl.cur;
            if (c & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[4]);
                return 1;
            }
            if (c & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[5]);
                return 1;
            }
            break;
        }
        if (!(o->status & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[11]);
                return 1;
            }
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[10]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[11], 1);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[10], 1);
            return 1;
        }
        break;
    case 3: /* running */
    case 0x24:
        if (!(o->status & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[7]);
                return 1;
            }
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[8]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[7], 1);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[8], 1);
            return 1;
        }
        break;
    case 4: /* step 0xC's motion */
        if (!(o->status & 0x2000)) {
            p = o->ctrl.pressed;
            if (p & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[13]);
                return 1;
            }
            if (p & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[set].s[14]);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[13], 1);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartActionSub(o, 1, gWalkStepSets[set].s[14], 1);
            return 1;
        }
        break;
    default: /* any other motion: as standing */
        c = o->ctrl.cur;
        if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
            return 1;
        }
        break;
    }
    return 0;
}

/* The control check of standing (steps 0 and 0x46): when you press a button while the character stands still, this
   picks what it starts. It runs once a frame. The first single check that starts something wins, in this order:
   confirm while busy, Mark's special, the stick flick, two empty checks, obstacles, the action button, zones and idle,
   two more empty checks (File 1 only), aiming, the quick turn, an empty check, run, walk, back away, turn, and the
   reload. With a menu page up for our own player (the map, for example; func_006AC490 asks) only zones and idle run.
   Players only. Steps 0 and 0x46 are the standing steps (0x46 plays one animation, then stands). What the player sees:
   from standing, whatever button you press starts the matching move. Returns 1 when one started. Name: worked out
   from what it does.

   How the games differ: File 2 has no two empty checks after zones and idle.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckStandActions(DrawObjFull *o) {
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && func_006AC490()) {
        if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
            return 1;
        }
        return 0;
    }
    o->unkBBD = 0;
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckMarkRunAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckStickFlick(o)) {
        return 1;
    }
    if (Char_CheckNothingAfterStickFlick(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
#ifndef VERSION_F2
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterZonesA(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterZonesB(o)) {
        return 1;
    }
#endif
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingBeforeRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckReload(o)) {
        return 1;
    }
    return 0;
}

/* Starts step 0x62 when the character's condition (fine, caution, danger, or 3 with no health left) is no longer the
   one its motion started with: the character changes to the walk and stance of its new condition. It works the
   condition out from health first (Player_SetHealthClass). Not while status bit 0x80 is set. Runs for everyone, not
   only players. Returns 1 when it started. Name: worked out from what it does.

   How the games differ: File 2's status bit is 0x20.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckConditionChange(DrawObjFull *o) {
    u8 cond;

    if (o->status & VER(0x80, 0x20)) {
        return 0;
    }
    Player_SetHealthClass(o); /* work out fine / caution / danger from its health */
    cond = o->condition;
    if (o->status & 8) {
        cond = 3;
    }
    if (cond != o->prevCondition) {
        o->moveFlags |= 0x10; /* for this frame: movement flag 0x10 (what it does is not known yet) */
        Char_StartAction(o, 1, 0x62);
        return 1;
    }
    return 0;
}

/* Takes a pending request to walk as a pair, one character holding up the other on its shoulder. The request is kept
   in the character: one number (unkC64) is 2 while a request waits, a second (unkC65) is the kind of request.
   What the player sees: a hurt character is helped up and walked along on a partner's shoulder, or the pair parts.
   When the game runs it: once a frame from Player_Step, except while a message plays.
   In: o, the character. Out: 1 when it handled a request, else 0 (File 1 also answers 1 for a refused kind 1). Kinds:
     1  be held up: allowed only for a character in danger or dying, not flagged 0x10000, not already busy (its field
        unkBD0 is 0), not while one game-wide bit (2 of gGame.unkB9, not known yet) is set, and only from a moving step
        (0 to 0xE, 0x31, 0x32). It starts step 0xAC and marks itself paired (STATUS_PAIRED); online, a player first
        sends the answer as an update of kind 8 that carries request kind 3. Otherwise the request is cleared
        (Char_ClearJointRequest).
     2  end the pair: back to standing (step 0) with the standing animation 0x2050 blended in. Step 0 is started
        twice, with the message to the other players between them; the second start begins past the opening piece.
        Kept as the original has it.
     3  in motion kind 0x16: start step 0xA1 (taking the partner on the shoulder) at piece 2.
     4  in motion kind 0x16: start step 0xA2.
   Our own player's status screen closes when kind 1, 3 or 4 is handled; kind 2 returns before that.
   Name: worked out from what it does.

   How the games differ: File 2 has this function too (its assembly is not rebuilt from this C yet); it answers 0 for a
   refused kind 1, does not allow steps 0xC to 0xE and 0x32, and a player only joins a partner in step 0xA1 at sub-step
   0 or 1.

   Games: Both games.
   Versions: Japanese. */
s32 Char_HandleJointRequest(DrawObjFull *o) {
    DrawObjFull *k;

    /* nothing while a message plays */
    if (gGame.msgPlaying != 0) {
        return 0;
    }
    if (o->unkC64 == 2) {
        o->unkC64 = 0;
        switch (o->unkC65) {
        case 1: /* be held up: only in danger or dying, and only from a moving step */
            k = Char_GetLinked(o);
            if ((gGame.unkB9 & 2) || (o->condition != CONDITION_DANGER && !(o->status & 8)) || (o->flags & 0x10000) ||
                o->unkBD0 != 0) {
                Char_ClearJointRequest(o, k);
                return VER(1, 0);
            }
#ifdef VERSION_F2
            /* File 2: a player only joins a partner who is in action 1/0xA1 at step 0 or 1. */
            if (o->type == ACTOR_TYPE_PLAYER && (k->act[0] != 1 || k->act[1] != 0xA1 || k->act[2] >= 2)) {
                Char_ClearJointRequest(o, k);
                return 0;
            }
#endif
            switch (o->act[0]) {
            case 1:
                switch (o->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 0xA:
                case 0xB:
#ifndef VERSION_F2
                case 0xC:
                case 0xD:
                case 0xE:
#endif
                case 0x31:
#ifndef VERSION_F2
                case 0x32:
#endif
                    if (is_session_submode_1_or_2() == 1) {
                        switch (o->type) {
                        case ACTOR_TYPE_PLAYER:
                            o->unkC64 = 2;
                            o->unkC65 = 3;
                            o->unkC66 = Char_GetNetId(k);
                            Char_SendUpdate(o, 8); /* (online) tell the other players' machines (update kind 8) */
                            break;
                        case ACTOR_TYPE_NPC:
                            break;
                        }
                    }
                    o->unkC64 = 0;
                    o->unkC65 = 0;
                    o->unkC66 = Char_GetNetId(k);
                    o->status |= VER(0x80000, 0x8000000);
                    Char_StartAction(o, 1, 0xAC);
                    break;
                default:
                    Char_ClearJointRequest(o, k);
                    return VER(1, 0);
                }
                break;
            default:
                Char_ClearJointRequest(o, k);
                return VER(1, 0);
            }
            break;
        case 2: /* end the pair: stand again */
            o->status &= ~VER(0x80000, 0x8000000);
            Char_StartAction(o, 1, 0);
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            Char_StartActionSub(o, 1, 0, 1);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return 1;
        case 3: /* take the partner on the shoulder */
            if (o->motionKind == 0x16) {
                Char_StartActionSub(o, 1, 0xA1, 2);
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            }
            break;
        case 4:
            if (o->motionKind == 0x16 && o->act[1] != 0xA2) {
                Char_StartAction(o, 1, 0xA2);
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            }
            break;
        default:
            return 0;
        }
        /* our own player's status screen closes */
        if (is_locally_controlled_actor(o) == 1) {
            ItemMenu_CloseStatus();
        }
        return 1;
    }
    return 0;
}

/* The control check of steps 1 and 2 (turning on the spot). For a player, in order: confirm while busy, the condition
   change (for everyone), an empty check, obstacles, the action button, zones and idle, aiming, an empty check, run,
   walk, back away, a turn button pressed, and both turn buttons let go (the turn ends). Returns 1 once one starts.
   What the player sees: while you turn on the spot, a button can start walking, running, aiming or using what is in
   front; letting go of the turn buttons makes the character stand. Runs once a frame in steps 1 and 2.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionTurningOnSpot(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o) != 0) {
        return 1;
    }
    if (Char_CheckConditionChange(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingBeforeRun(o, 0) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 0) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 0) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 0) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurnPressed(o, 0) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurnReleased(o) != 0) {
        return 1;
    }
    return 0;
}

/* The control check of step 3 (walking). For a player, in order: confirm while busy, the condition change (for
   everyone), an empty check, obstacles, the action button, zones and idle, aiming, the quick turn, run, an empty
   check, back away, turning, and letting go of forward (Char_CheckWalkTurn). Returns 1 once one starts.
   What the player sees: while you walk, a button can turn it into a run, a turn, aiming or a quick turn; letting go of
   forward makes the character turn or stand. Runs once a frame in step 3.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionWalking(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingBeforeRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalkTurn(o)) {
        return 1;
    }
    return 0;
}

/* The control check of steps 4 and 5 (turning while walking): walking's checks, with letting go of forward before the
   turn, and walking on (Char_CheckResumeWalk) last. Returns 1 once one starts.
   What the player sees: as for walking; when you let go of the turn button while still holding forward, the
   character walks straight on. Runs once a frame in steps 4 and 5. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionTurningWalking(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingBeforeRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalkTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckResumeWalk(o)) {
        return 1;
    }
    return 0;
}

/* The control check of step 6 (running). For a player, in order: confirm while busy, the condition change (for
   everyone), an empty check, obstacles, the action button, zones and idle, aiming, the quick turn, back away, turning,
   and letting go of forward or run (Char_CheckStopTurn). Returns 1 once one starts.
   What the player sees: while you run, a button can turn it into aiming, a quick turn, a step back or a turn; letting
   go of run makes the character walk, letting go of forward makes it turn or stop. Runs once a frame in step 6.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionRunning(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckStopTurn(o)) {
        return 1;
    }
    return 0;
}

/* The control check of steps 7 and 8 (turning while running): running's checks, with the stop before the turn, and
   running on (Char_CheckResumeRun) last. Returns 1 once one starts.
   What the player sees: as for running; when you let go of the turn button, the character runs straight on. Runs
   once a frame in steps 7 and 8. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ChooseActionTurningRunning(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckStopTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckResumeRun(o)) {
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* When you let go of forward while walking, the character turns on the spot if a turn button is held (right 8, left 4:
   entries 1 and 2 of the step list for what it is doing), or else stops (its step's piece is marked 0xFF, finished,
   and it stands). The step list comes from the motion kind: 0x22 to 0x24 list 1, 0x2E and 0x2F list 2, others list
   0. While steering with the stick (status bit
   0x2000) a player goes through Char_CheckTurn instead. Returns 1 when it turned or stopped.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in action_checks_f2.c (its stick bit is 0x800000).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckWalkTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & CTRL_FORWARD)) {
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
        case 4:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (!(o->status & 0x2000)) {
            if (c & CTRL_RIGHT) {
                Char_StartAction(o, 1, gWalkStepSets[k].s[1]);
                return 1;
            }
            if (c & CTRL_LEFT) {
                Char_StartAction(o, 1, gWalkStepSets[k].s[2]);
                return 1;
            }
        } else if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
            return 1;
        }
        if (!Char_StepAlwaysOne(o)) {
            return 0;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* With forward held, goes back to walking (the walking step, 3, started past its opening piece so the walk carries
   on). You see the character walk straight on after a turn. Returns 1 when it did. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckResumeWalk(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 3, 1);
        return 1;
    }
    return 0;
}

/* With forward held, goes back to running (the running step, 6, started past its opening piece so the run carries
   on). You see the character run straight on after a turn. Returns 1 when it did. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckResumeRun(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 6, 1);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* While running: when you let go of forward, the character turns on the spot if a turn button is held (right 8, left
   4; the step list comes from its motion kind, as in Char_CheckWalkTurn) or else stops (its step's piece is marked
   0xFF, finished, and it stands); when you let go only of run, it walks on (step 3). Returns 1 when it turned, stopped
   or slowed.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in action_checks_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckStopTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & CTRL_FORWARD)) {
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
        case 4:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (c & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[k].s[1]);
            return 1;
        }
        if (c & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[k].s[2]);
            return 1;
        } else {
            o->act[2] = 0xFF;
            return 1;
        }
    } else if (!(c & CTRL_RUN)) {
        Char_StartAction(o, 1, 3);
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* Starts a turn on the spot when a turn button is pressed: entry 1 of the step list for the ground it is on (`set`)
   for right (button 8), entry 2 for left (button 4). You see the character turn where it stands. Returns 1 when one
   was pressed. Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2's copy is in action_checks_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckTurnPressed(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & CTRL_RIGHT) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[1]);
        return 1;
    }
    if (o->ctrl.pressed & CTRL_LEFT) {
        Char_StartAction(o, 1, gWalkStepSets[set].s[2]);
        return 1;
    }
    return 0;
}

/* With both turn buttons (left 4, right 8) let go, ends the turn: its piece is marked 0xFF, finished, and the
   character stands. Returns 1 when it did.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckTurnReleased(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_TURN)) {
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/step_check_chains_f2.c. */
/* The control check of step 0x16, picking something up: for a player, runs Char_CheckZonesAndIdle, so a zone or a door
   can still take over while the character bends for the item. Runs once a frame in that step. Returns 1 when that
   started an action. Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2's copy is in step_check_chains_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_CheckZonesInStep16(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    return 0;
}

/* The control check of step 0x15 (the quick turn). The quick turn plays two animations (0x200A, then 0x200B, the
   second half of the spin); once that second one has reached frame 6, a button can cut it short. For a player, in
   order: obstacles, the action button, zones and idle, two empty checks, aiming, the quick turn, an empty check, run,
   walk, back away and turning. Returns 1 once one starts.
   What the player sees: near the end of the spin, a button breaks it off into the next move. Runs once a frame in
   step 0x15.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ChooseActionQuickTurning(DrawObjFull *o) {
    if (o->motion != 0x200B) {
        return 0;
    }
    if (o->motionTracks[0].frame < 6.0f) {
        return 0;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterZonesA(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterZonesB(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingBeforeRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* What the action button does where the character stands.

   What the player sees: you press confirm and the character opens a door, picks up an item, helps a partner, or acts
   on what it faces.
   When the game runs it: from check_action_button_for_local_player (when confirm is pressed) and from Char_SteerPair.
   In: o, the character. Out: 1 when one was taken, else 0.
   Steps: 1. Not while status bits 0x3E8 are set (8 dying, 0x20 dead; 0x40, 0x80, 0x100 and 0x200 not known yet), nor
     (File 1) with no health left.
     2. Touch the zones round it (kind 0 in motion kind 0x1A, else 1; also kind 2 while status bit 0x4000 is set).
     3. A reaction pending: drop every request and answer 1.
     4. Online, our own player next to a partner who needs help (Char_PickPlayerToHelp): start the joint action.
     5. A zone or door action (Char_DoZoneAction): tell the others (update kind 3).
     6. A player asking to pick up (pickUpAsked 1): start step 0x16, or in step 0x1A jump to its sub-step 0x1E; tell
        the others (update kind 4). pickUpAsked 3 shows message 0xD for 60 frames instead (a timed text, as the name
        TimedText_ShowMode2For60 says). Not while status bit 0x80 is set, and not for a person who is not a player.
     7. A thing to open or push (actionAsked 1; not while status bits 0x88 are set): kind 1 starts step 0x36 and kind 2
        step 0x37, each after a grid check offline; the server is told (message 5 or 6) and the others get the new step.
   Name: worked out from what it does.

   How the games differ: File 2 tests other status bits (0x5E0 in step 1; 0x1000000, 0x20 and 0x28 later), does not
   look at health, and uses
   its own grid checks (Grid_GetHalfValue, Grid_GetStandHeight).

   Games: Both games.
   Versions: Japanese. */
s32 Char_CheckActionButton(DrawObjFull *o) {
    s32 a;
    u8 k;

    /* step 1: not while busy, nor with no health left */
    if (o->status & VER(0x3E8, 0x5E0)) {
        return 0;
    }
#ifndef VERSION_F2
    if (o->hp == 0) { /* File 2 does not look at health here */
        return 0;
    }
#endif
    /* step 2: touch the zones round it (match: kept this way to rebuild the original exactly; a switch, not an if,
       gives the original's machine code) */
    switch (o->motionKind) {
    case 0x1A:
        k = 0;
        break;
    default:
        k = 1;
        break;
    }
    Char_TouchZones(o, k, 0);
    if (o->status & VER(0x4000, 0x1000000)) {
        Char_TouchZones(o, 2, 0);
    }
    /* step 3: a reaction waits: drop every request */
    if (o->reactionPending != 0) {
        o->doorPending = 0;
        o->pickUpAsked = 0;
        o->actionAsked = 0;
        return 1;
    }
    /* step 4: help a partner next to our own player */
    if (o->type == ACTOR_TYPE_PLAYER && is_locally_controlled_actor(o) == 1 &&
        (a = Char_PickPlayerToHelp(o)) != 0) {
        Char_StartJointAction(o, a);
        o->doorPending = 0;
        o->pickUpAsked = 0;
        o->actionAsked = 0;
        return 1;
    }
    /* step 5: a door or zone */
    if (Char_DoZoneAction(o, 0) != 0) {
        o->pickUpAsked = 0;
        o->actionAsked = 0;
        Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
        return 1;
    }
    /* step 6: pick up an item */
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (!(o->status & VER(0x80, 0x20)) && o->isNpc == 0) {
            switch (o->pickUpAsked) {
            case 1:
                o->pickUpAsked = 0;
                o->actionAsked = 0;
                if (o->act[1] == 0x1A) {
                    o->act[2] = 0x1E;
                } else {
                    Char_StartAction(o, 1, 0x16);
                }
                Char_SendUpdate(o, 4); /* (online) tell the other players' machines (update kind 4) */
                return 1;
            case 3:
                o->pickUpAsked = 0;
                o->actionAsked = 0;
                TimedText_ShowMode2For60(0xD);
                return 1;
            }
        } else {
            o->pickUpAsked = 0;
        }
    } else {
        o->pickUpAsked = 0;
    }
    /* step 7: open or push a thing (the server is told) */
    if (o->actionAsked == 1) {
        o->actionAsked = 0;
        if (o->status & VER(0x88, 0x28)) {
            return 0;
        }
        switch (o->actionAskedKind) {
        case 1:
            if (is_session_submode_1_or_2() == 0 &&
                (s8)VER(Grid_EntryHalfHeight, Grid_GetHalfValue)(o->unkCB0, &o->actor) == 0) {
                break;
            }
            Char_StartAction(o, 1, 0x36);
            o->act[3] = o->actionAskedArg;
            clear_answer_and_send_item_message(o, 5, o->unkCB0);
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            break;
        case 2:
            if (is_session_submode_1_or_2() == 0 &&
                (s8)VER(Grid_ExitHalfHeight, Grid_GetStandHeight)(&o->actor) == 0) {
                break;
            }
            Char_StartAction(o, 1, 0x37);
            o->act[3] = o->standHeading >> 8;
            clear_answer_and_send_item_message(o, 6, o->unkCB0);
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            break;
        }
        return 1;
    }
    return 0;
}
