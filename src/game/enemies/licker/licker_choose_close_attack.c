// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > licker > licker_choose_close_attack.c */
/* The licker (type 0): tilting it to the floor's slope (File 1) and choosing its close attack (both games).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "licker.h"
#include "enums/act_licker.h"

#ifdef VERSION_F1
/* Tilts the licker's body (its pitch, rot[0]) to the slope of the floor ahead while it walks on the floor, so it lies
   along a slope.
   It reads the floor height 45 game units ahead (from 50 above: D_006DBD50, turned to its heading). It tilts when that
   floor is more than 5 and less than 99 game units above or below it, measured from its own body height (unk170, a
   height of its own not named yet); otherwise it stays level. Off the floor (on a wall or ceiling) it stays level;
   while nothing holds it to the floor, or when the reading misses the floor, nothing changes.
   Called every frame by Licker_Update (still in assembly); you see it tip up and down slopes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (ground slope pitch)
void Licker_PitchToSlope(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = D_006DBD50;
    u8 kind;
    f32 diff;
    f32 horiz;
    f32 hyp;
    f32 angle;

    /* Not held to the floor: leave its tilt. On a wall or ceiling: level. */
    if (t->noFloor == 1) {
        return;
    }
    if (t->posture != 0) {
        t->rot[0] = 0;
        return;
    }
    /* The floor 45 game units ahead, read from 50 above. */
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    Vec3_Add(&ahead.x, &ofs.x, t->pos);
    ahead.y = Coll_GetFloorHeight(&ahead.x, &kind, 0xFF);
    if (kind == 0xFF) {
        return;
    }
    if (ahead.y > t->pos[1]) {
        diff = ahead.y - t->pos[1];
    } else {
        diff = t->pos[1] - ahead.y;
    }
    /* A step of 5 to 99 game units: tilt to it; else level. */
    if (diff > 5.0f && diff < 99.0f) {
        pt = ahead;
        base.x = t->pos[0];
        base.y = ((DrawObjFull *)t)->unk170;
        base.z = t->pos[2];
    } else {
        t->rot[0] = 0;
        return;
    }
    flat.x = pt.x;
    flat.y = base.y;
    flat.z = pt.z;
    /* The slope's angle from the two heights, turned into the game's angle units (0x10000 a full turn). */
    horiz = flvecCalcDistance(&base.x, &flat.x);
    hyp = flvecCalcDistance(&base.x, &pt.x);
    if (hyp == 0.0f) {
        hyp = kTinyX;
    }
    angle = flArcCos(horiz / hyp);
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    } else {
        t->rot[0] = (s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    }
}
#endif

/* Chooses the licker's attack when its target is close (answer 4 of the reaction test), by where it clings:
     It crouches and waits (action 1, step 13; File 2 step 10) when the target is in a state it leaves alone (File 1
       target flag 0x02000000, File 2 bits 0x8DC8; not known yet) or more than 310 game units above or below it.
     On the floor: within 130 game units and an eighth of a turn (0x2000) ahead: its close attack (action 2, step 0);
       else, half the time, a target that is not hidden within 600 game units and 0x1800 (about 34 degrees) ahead: its
       reach (step 1); else further than 130: chase (action 1, step 5 or 6); else crouch.
     On a wall: within 600 and 0x1000 (about 22 degrees) ahead: its reach; else further than 130: chase; else crouch.
     On the ceiling: within 50 game units, both on ordinary floor: pounce (step 2); within 600 and 0x1800 ahead: its
       reach; else crouch.
   Called by Licker_PickResponseAction; you see it lash, reach or pounce.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Licker_ChooseCloseAttack(Thing *t) {
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    /* A target it leaves alone, or more than 310 above or below: crouch and wait. */
    if ((((LickerTargetFlags *)target)->targetFlags & VER(0x02000000, 0x8DC8)) ||
        !(flAbs(target->pos[1] - t->pos[1]) <= 310.0f)) {
        t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
        t->act[1] = VER(13, 10);
        return;
    }
    switch (t->posture) {
    /* On the floor: close attack, reach, chase or crouch. */
    case 0:
        if (t->targetAngle < 0x2000 && t->targetAngle > -0x2000 && t->targetDist <= 130.0f) {
            t->act[0] = LICKER_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 0;
        } else if ((random_number(1) & 1) && !(Enemy_IsPlayerHidden(t, (s8)target->kind) & 0xFF) &&
                   t->targetAngle < 0x1800 && t->targetAngle > -0x1800 && t->targetDist <= 600.0f) {
            t->act[0] = LICKER_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 1;
        } else if (!(t->targetDist <= 130.0f)) {
            t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
            t->act[1] = (random_number(1) & 1) + 5;
        } else {
            t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
            t->act[1] = VER(13, 10);
        }
        break;
    /* On a wall: reach, chase or crouch. */
    case 1:
        if (t->targetAngle < 0x1000 && t->targetAngle > -0x1000 && t->targetDist <= 600.0f) {
            t->act[0] = LICKER_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 1;
        } else if (!(t->targetDist <= 130.0f)) {
            t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
            t->act[1] = (random_number(1) & 1) + 5;
        } else {
            t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
            t->act[1] = VER(13, 10);
        }
        break;
    /* On the ceiling: pounce, reach or crouch. */
    case 2:
        if (t->targetDist < 50.0f && Enemy_BothOnUnmarkedFloor(t) != 0) {
            t->act[0] = LICKER_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 2;
        } else if (t->targetAngle < 0x1800 && t->targetAngle > -0x1800 && t->targetDist <= 600.0f) {
            t->act[0] = LICKER_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 1;
        } else {
            t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
            t->act[1] = VER(13, 10);
        }
        break;
    }
}
