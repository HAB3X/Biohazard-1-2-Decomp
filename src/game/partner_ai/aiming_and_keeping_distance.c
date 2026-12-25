// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > aiming_and_keeping_distance.c */
/* SINGLE.BIN, the computer-controlled partners offline: the smallest steps of a fight, which press the partner's
   buttons as a player's pad would. You see the partner raise its weapon, shoot, walk up to an enemy until it is in
   reach, back off to a spot, or run away.

   Moving step 3 (Partner_RunMoveReason) runs one row every frame, from the table for the task's moving reason:
     reasons 1, 4, 5, 6 (jtbl_00839CA0): 0 nothing, 1 raise the weapon, 2 fire (weapons.c), 3 stand,
       4 raise, fire, stand, 5 walk up until in reach, 6 walk up, then as 4, 7 aim and wait for reach, then fire, stand;
     reason 2 (jtbl_00839CC0): 1 wait until near the next place on the way; the others nothing;
     reason 3 (jtbl_00839CF0): 1 run away from the enemy; 2 to 4 done at once; the others nothing.
   The fight actions in fighting_steps.c pick the row. Distances are in game units.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "vu0.h"
#include "shared_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

s32 dispatch_reason2_behavior(DrawObjFull *obj, s32 k);
s32 dispatch_reason3_behavior(DrawObjFull *obj, s32 k);
s32 wait_within_waypoint_radius(DrawObjFull *obj);

/* Runs one of the fight's moving rows for one frame: row k of the list jtbl_00839CA0 (the rows are listed at the top of
   this file: 1 raise the weapon, 2 fire, 3 stand, 4 aim, fire and stand, and so on). Answers what the row answers (1
   when it has finished, 0 while it goes on). Partner_RunMoveReason and the rows that use other rows call it every
   frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_RunMoveStep(DrawObjFull *obj, s32 k) {
    return jtbl_00839CA0[k](obj, k);
}

/* One frame of the partner's walk along its way to a place (advance_single_actor_navigation). Answers 3 when there is
   no way on; 4 when the next place is a doorway into another room and the partner's goal before the fight was one of
   three set goals (numbers 3, 4 or 5 of its goal list; what each is is not named yet), unless quick is set (then it
   does not stop at doorways); 1 when it has arrived and its moving step has ended, after a look at its items (item
   check 15, Partner_ServiceInventoryEvents, which may set its AI mark 8); else 0, still walking. The fight actions that
   walk (fighting_steps.c) call it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepWalk(DrawObjFull *obj, s32 quick) {
    /* one frame along the way; below 0: no way on */
    obj->navResult = advance_single_actor_navigation(obj);
    if (obj->navResult < 0) {
        return 3;
    }
    if (quick == 0) {
        switch (obj->prevGoal) {
        case 3:
        case 4:
        case 5:
            if (find_single_cross_room_link_by_triplet(obj->room, gWorldState.roomVariant[obj->room],
                obj->nextPlace) != NULL) {
                return 4;
            }
        }
    }
    if (obj->navResult == 1) {
        if (obj->aiStep == 0) {
            obj->inventoryEvents = 15;
            if (Partner_ServiceInventoryEvents(obj)) {
                obj->aiFlags |= 8;
            }
            return 1;
        }
    }
    return 0;
}

/* Turns a game angle (0x10000 is a full turn) into radians (the unit the maths code works in, where a full turn is two
   pi, about 6.28), for send_partner_near_enemy.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline f32 AngleRad(s16 a) {
    return kTwoPi * (s32)(u16)a / 65536.0f;
}

/* Sets the partner walking to a spot near the enemy it is watching, for the fight actions that walk (fighting_steps.c).
   Kinds 0 to 2: a spot the enemy type's near, middle or far danger distance away from the enemy (D_00838D60, in
   hundreds of game units), on the partner's side; kinds 4 to 6 the same on the far side of the enemy; kind 3 the first
   player's place (only when the partner is in that player's room). It takes the nearest clear place of the room beyond
   that spot and starts moving step 2 (walk there). Answers 0 when it set off, 1 when there is no such place, when it is
   the place the partner already waits at, or when no way leads there.
   Name: worked out from what it does.

   How the games differ: File 2 adds kind 7, which walks straight to the first player's place.
   match: (kept this way to rebuild the original exactly) the spot is set to 0 through its list and the enemy's place
   added through a second view of it, which gives the original's order of instructions.

   Games: Both games.
   Versions: Japanese. */
s32 send_partner_near_enemy(DrawObjFull *obj, s32 kind) {
    DrawObjFull *t = obj->watched;
    f32 at[3];
    f32 to[3];
    s32 which;
    s32 away;
    s32 ang;
    s32 place;

    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        switch (kind) {
        case 0:
        default:
            away = 0;
            which = 0;
            break;
        case 4:
            away = 1;
            which = 0;
            break;
        case 1:
            away = 0;
            which = 1;
            break;
        case 5:
            away = 1;
            which = 1;
            break;
        case 2:
            away = 0;
            which = 2;
            break;
        case 6:
            away = 1;
            which = 2;
            break;
        }
        /* a point the danger distance away from the enemy, toward the partner (half a turn round for 4 to 6) */
        at[0] = 0;
        at[1] = 0;
        at[2] = 100.0f * (&D_00838D60[0][which])[D_00839AB0[t->kind] * 4];
        ang = Geom_HeadingTo(t->pos, obj->pos);
        if (away) {
            ang = (s16)(ang - 0x8000);
        }
        flvecRotY(at, AngleRad(ang));
        ((F3 *)at)->v[0] += t->pos[0];
        ((F3 *)at)->v[1] += t->pos[1];
        ((F3 *)at)->v[2] += t->pos[2];
        break;
    case 3:
        if (obj->room != gOptionsRoom[0]) {
            return 1;
        }
        *(F3 *)at = *(F3 *)gPlayers[0].pos;
        break;
#ifdef VERSION_F2
        /* File 2 only: kind 7 walks straight to the first player's place. */
    case 7:
        if (obj->room != gOptionsRoom[0]) {
            return 1;
        }
        *(F3 *)at = *(F3 *)gPlayers[0].pos;
        if (set_single_actor_navigation_destination(obj, at, obj->room) == -1) {
            return 1;
        }
        Partner_SetAction(obj, 2);
        return 0;
#endif
        /* Any other kind: no place to go. */
    default:
        return 1;
    }
    /* the room place to walk to; not the one it waits at */
    place = find_clear_room_node_beyond_range(obj, at, which);
    if (place == -1) {
        return 1;
    }
    if (obj->waitPlace == place) {
        return 1;
    }
    copy_single_room_node_xyz(to, obj->room, place);
    if (set_single_actor_navigation_destination(obj, to, obj->room) == -1) {
        return 1;
    }
    Partner_SetAction(obj, 2);
    return 0;
}

/* Moving step 3, the fight's moving step: runs one moving row every frame, from the list for the moving reason the
   fight chose (reasons 1, 4, 5 and 6, fighting: jtbl_00839CA0; reason 2, walking to a place: jtbl_00839CC0; reason 3,
   running away: jtbl_00839CF0), the row the fight picked (moveEntry). When the row finishes it sets the partner's AI
   mark 4 (the fight action reads it), clears the reason and goes back to moving step 0. Runs every frame while the
   partner's moving step is 3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Partner_RunMoveReason(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->moveSubStep[1] = 0;
        obj->moveSubStep[2] = 0;
        obj->moveSubStep[3] = 0;
        /* no break: runs on into the next case in the same frame */
    case 1:
        /* the table for the task's moving reason, row moveEntry */
        switch (obj->moveReason) {
        case 1:
        case 4:
        case 5:
        case 6:
            if (Partner_RunMoveStep(obj, obj->moveEntry)) {
                obj->moveSubStep[0] = 0xFF;
            }
            break;
        case 2:
            if (dispatch_reason2_behavior(obj, obj->moveEntry)) {
                obj->moveSubStep[0] = 0xFF;
            }
            break;
        case 3:
            if (dispatch_reason3_behavior(obj, obj->moveEntry)) {
                obj->moveSubStep[0] = 0xFF;
            }
            break;
        default:
            obj->moveSubStep[0] = 0xFF;
            break;
        }
        break;
    default:
        obj->moveSubStep[0] = 0xFF;
        break;
    }
    /* The row finished: tell the fight action (aiFlags bit 4) and go back to moving step 0. */
    if (obj->moveSubStep[0] == 0xFF) {
        obj->aiFlags |= 4;
        obj->moveReason = 0;
        Partner_SetAction(obj, 0);
        obj->moveSubStep[0] = 0;
    }
}

/* Moving row 0: does nothing and never finishes (answers 0). Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 control_primitive0_stub(void) {
    return 0;
}

/* Moving row 1, raise the weapon: holds the aim control (CTRL_AIM, 0x400: the "Button400" of the name) until the
   partner stands aiming (its motion kind 0x80, the aiming stance), then until it reaches step 1 of its action (the aim
   is up), or at once with a weapon that does not have weapon flag 2. Answers 1 when done.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_HoldButton400UntilAction(DrawObjFull *obj) {
    switch (obj->moveSubStep[2]) {
    case 0:
        obj->moveSubStep[2]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        obj->ctrl.cur |= CTRL_AIM;
        if (obj->motionKind == 0x80) {
            obj->moveSubStep[2]++;
        }
        break;
    case 2:
        obj->ctrl.cur |= CTRL_AIM;
        if (obj->act[1] == 1) {
            obj->moveSubStep[2] = 0xFF;
        }
        if (!(gWeapons[(u16)obj->weaponKind].flags & 2)) {
            obj->moveSubStep[2] = 0xFF;
        }
        break;
    default:
        obj->moveSubStep[2] = 0xFF;
        break;
    }
    if (obj->moveSubStep[2] == 0xFF) {
        obj->ctrl.cur |= CTRL_AIM;
        obj->moveSubStep[2] = 0;
        return 1;
    }
    return 0;
}

/* Moving row 3, stand: holds no controls and waits until the partner's motion kind is 0 (standing still); then answers
   1. The name says "action 0"; the code waits on the motion kind.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_WaitForAction0(DrawObjFull *obj) {
    switch (obj->moveSubStep[2]) {
    case 0:
        obj->moveSubStep[2]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        if (obj->motionKind != 0) {
            break;
        }
        /* no break: runs on into the next case in the same frame */
    default:
        obj->moveSubStep[2] = 0xFF;
        break;
    }
    if (obj->moveSubStep[2] == 0xFF) {
        obj->moveSubStep[2] = 0;
        return 1;
    }
    return 0;
}

/* Moving row 4, aim and fire: row 1 (raise the weapon), row 2 (fire) once for each shot still to fire (the countdown
   the fight set), then row 3 (stand). There is no walking in it, whatever its name says. Answers 1 when done.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepWalkWaitFinish(DrawObjFull *obj) {
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        if (Partner_RunMoveStep(obj, 1)) { /* row 1: raise the weapon */
            obj->moveSubStep[1]++;
        }
        break;
    case 2:
        /* row 2: one shot for each left in countdown */
        if (obj->countdown == 0) {
            obj->moveSubStep[1]++;
            break;
        }
        if (Partner_RunMoveStep(obj, 2)) {
            if (obj->countdown == 0) {
                obj->moveSubStep[1]++;
                break;
            }
            obj->countdown--;
        }
        break;
    case 3:
        if (Partner_RunMoveStep(obj, 3)) { /* row 3: stand */
            obj->moveSubStep[1]++;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Moving row 5, walk up: runs the partner toward the watched enemy (stepping backward when the enemy is behind it)
   until the enemy is in the weapon's reach, answering 1. Answers 2 when there is no enemy, or when it is within 10
   game units. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 approach_target_until_near(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;
    f32 dx;
    f32 dz;
    s16 a;

    if (t == NULL) {
        return 2;
    }
    switch (obj->moveSubStep[2]) {
    case 0:
        obj->moveSubStep[2]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        if (single_target_within_descriptor_reach(obj)) {
            obj->moveSubStep[2] = 0xFF;
            break;
        }
        dx = t->pos[0] - obj->pos[0];
        dz = t->pos[2] - obj->pos[2];
        if (dx * dx + dz * dz < 100.0f) { /* within 10 game units */
            return 2;
        }
        if (obj->motionKind != 5) {
            a = Geom_HeadingTo(obj->pos, t->pos);
            /* the enemy more than a quarter turn off its heading: step backward; else face it and run */
            if ((u16)(a - obj->rot[1] + 0x4000) >= 0x8000) {
                obj->ctrl.prev[0] = 0;
                obj->ctrl.cur = (CTRL_BACK | CTRL_RUN);
                obj->ctrl.pressed = (CTRL_BACK | CTRL_RUN);
            } else {
                obj->ctrl.cur |= (CTRL_FORWARD | CTRL_RUN);
                obj->rot[1] = a;
            }
        }
        break;
    default:
        obj->moveSubStep[2] = 0xFF;
        break;
    }
    if (obj->moveSubStep[2] == 0xFF) {
        obj->moveSubStep[2] = 0;
        return 1;
    }
    return 0;
}

/* Moving row 6, walk up and fire: row 5 (walk up to the enemy until it is in reach; its answer 2, no enemy or too
   close, ends the whole moving step), then as row 4: raise the weapon, fire once for each shot still to fire, stand.
   Answers 1 when done. Its name says "wait"; the code fires.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepWalkFirstThenWait(DrawObjFull *obj) {
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        switch (Partner_RunMoveStep(obj, 5)) { /* row 5: walk up; 2 ends the whole moving step */
        case 0:
            break;
        case 1:
            obj->moveSubStep[1]++;
            break;
        case 2:
        default:
            obj->moveSubStep[0] = 0xFF;
            obj->moveSubStep[1] = 0xFF;
            break;
        }
        break;
    case 2:
        if (Partner_RunMoveStep(obj, 1)) { /* row 1: raise the weapon */
            obj->moveSubStep[1]++;
        }
        break;
    case 3:
        /* row 2: one shot for each left in countdown */
        if (obj->countdown == 0) {
            obj->moveSubStep[1]++;
            break;
        }
        if (Partner_RunMoveStep(obj, 2)) {
            if (obj->countdown == 0) {
                obj->moveSubStep[1]++;
                break;
            }
            obj->countdown--;
        }
        break;
    case 4:
        if (Partner_RunMoveStep(obj, 3)) { /* row 3: stand */
            obj->moveSubStep[1] = 0xFF;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Moving row 7, aim and wait for reach: row 1 (raise the weapon), then holds the aim control and presses the use-item
   control (CTRL_USE_ITEM, 0x800) until the enemy is in reach, or until its wait runs out (byte 0x1046: 3 seconds, set
   by fight action 22, whose part in the fight is not named yet; then it skips the shots); then fires once for each shot
   still to fire and stands (row 3). Answers 1 when done.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepAimAndUse(DrawObjFull *obj) {
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        if (Partner_RunMoveStep(obj, 1)) { /* row 1: raise the weapon */
            obj->moveSubStep[1]++;
        }
        break;
    case 2:
        /* aim and press button 0x800 until in reach; when the wait (unk1046) runs out, skip to standing */
        obj->ctrl.cur |= CTRL_AIM;
        obj->ctrl.pressed |= CTRL_USE_ITEM;
        if (single_target_within_descriptor_reach(obj)) {
            obj->moveSubStep[1]++;
            break;
        }
        if (*(u16 *)obj->unk1046 == 0) {
            obj->moveSubStep[1] = 4;
            break;
        }
        (*(u16 *)obj->unk1046)--;
        break;
    case 3:
        /* row 2: one shot for each left in countdown */
        if (obj->countdown == 0) {
            obj->moveSubStep[1]++;
            break;
        }
        if (Partner_RunMoveStep(obj, 2)) {
            if (obj->countdown == 0) {
                obj->moveSubStep[1]++;
                break;
            }
            obj->countdown--;
        }
        break;
    case 4:
        if (Partner_RunMoveStep(obj, 3)) { /* row 3: stand */
            obj->moveSubStep[1]++;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Rows 0 and 5 to 9 of the moving-reason-3 table: do nothing and never finish (answer 0). Name: worked out from what it
   does.
   Games: Both games.
   Versions: Japanese. */
s32 reason3_behavior_stub(void) {
    return 0;
}

/* Moving-reason-3 row 1, run away: the partner turns its back on the watched enemy and runs until it is more
   than 1000 game units away; then answers 1. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 move_single_actor_away_from_target(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;

    if (t == NULL) {
        obj->moveSubStep[1] = 0xFF;
    }
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
        obj->rot[1] = Geom_HeadingTo(obj->pos, t->pos) + 0x8000;
        /* no break: runs on into the next case in the same frame */
    case 1:
        if (gPlayerRelations[obj->kind][t->index].dist > 1000.0f) { /* far enough: done */
            obj->moveSubStep[1] = 0xFF;
        } else {
            obj->ctrl.cur |= (CTRL_FORWARD | CTRL_RUN);
            obj->rot[1] = Geom_HeadingTo(obj->pos, t->pos) + 0x8000;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Moving-reason-3 row 2: nothing to do; answers 1 (finished) at once. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepDone2(void) {
    return 1;
}

/* Moving-reason-3 row 3: nothing to do; answers 1 (finished) at once. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepDone3(void) {
    return 1;
}

/* Moving-reason-3 row 4: nothing to do; answers 1 (finished) at once. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepDone4(void) {
    return 1;
}

/* Rows 0 and 3 to 9 of the moving-reason-2 table: do nothing and never finish (answer 0). Name: worked out from what it
   does.
   Games: Both games.
   Versions: Japanese. */
s32 single_reason_two_behavior_pending_stub(void) {
    return 0;
}

/* Row 1 of the moving-reason-2 list (walking to a place): waits until the partner reaches the next place on its way
   (wait_within_waypoint_radius). ("Thunk" in the name is a programmers' word for a step that only passes the work on.)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 reason2_behavior1_arrival_thunk(DrawObjFull *obj) {
    return wait_within_waypoint_radius(obj);
}

/* Waits until the partner is within 50 game units of the next place on its way (nextPos); then answers 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 wait_within_waypoint_radius(DrawObjFull *obj) {
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
        /* no break: runs on into the next case in the same frame */
    case 1:
        if (!Dist_AtLeast(50.0f, obj->pos, obj->nextPos)) {
            obj->moveSubStep[1] = 0xFF;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Runs row k of the moving-reason-2 list (reason 2: walking to a place; jtbl_00839CC0, listed at the top of this file:
   row 1 waits until the partner reaches the next place, the others do nothing) for one frame. Partner_RunMoveReason
   calls it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 dispatch_reason2_behavior(DrawObjFull *obj, s32 k) {
    return jtbl_00839CC0[k](obj, k);
}

/* Runs row k of the moving-reason-3 list (reason 3: running away; jtbl_00839CF0, listed at the top of this file: row 1
   runs from the enemy, rows 2 to 4 finish at once, the others do nothing) for one frame. Partner_RunMoveReason calls it
   every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 dispatch_reason3_behavior(DrawObjFull *obj, s32 k) {
    return jtbl_00839CF0[k](obj, k);
}

/* Answers whether a computer-run character keeps its gun level when it aims (the aiming code then sets its tilt to 0):
   1 for anything that is not a player character, and for a partner with nothing in hand on moving reason 6 (one of the
   fight's reasons); else 0. Called offline by the aiming code (Player_UpdateGunElevation,
   weapon_load_and_gun_elevation.c). Its name does not say so; the code shows the gun-level choice.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *obj) {
    if (obj->type != ACTOR_TYPE_PLAYER) {
        return 1;
    }
    if (obj->handItem == 0 && obj->moveReason == 6) {
        return 1;
    }
    return 0;
}

/* The moving rows by reason (file top): reasons 1, 4, 5 and 6, then reason 2, then reason 3. */
PartnerStep jtbl_00839CA0[] = {
    (PartnerStep)control_primitive0_stub,
    (PartnerStep)Partner_HoldButton400UntilAction,
    (PartnerStep)Partner_StepFireWeapon,
    (PartnerStep)Partner_WaitForAction0,
    (PartnerStep)Partner_StepWalkWaitFinish,
    (PartnerStep)approach_target_until_near,
    (PartnerStep)Partner_StepWalkFirstThenWait,
    (PartnerStep)Partner_StepAimAndUse,
};

PartnerStep jtbl_00839CC0[] = {
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)reason2_behavior1_arrival_thunk,
    (PartnerStep)wait_within_waypoint_radius,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
};

PartnerStep jtbl_00839CF0[] = {
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)move_single_actor_away_from_target,
    (PartnerStep)Partner_StepDone2,
    (PartnerStep)Partner_StepDone3,
    (PartnerStep)Partner_StepDone4,
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)reason3_behavior_stub,
};
