/* FILE 1 ONLY | game > enemies > thanatos > thanatos_turn_and_wait_f1.c */
/* Thanatos Tyrant (enemy type 43), File 1: turning round and waiting, going for its target from a saved spot, its
   jump to another level of a room, and the checks these steps make. Its actions are listed at the top of
   thanatos_f1.c and thanatos.c.

   Rooms 80 and 86 (0x50 and 0x56) have more than one level (floor heights); Thanatos_GetRoomFloorBand numbers them.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"
#include "enemy_update.h"
#include "game_enemies_thanatos_types.h"
#include "actor_step.h"
#include "enemy_splash.h"
#include "game_setup.h"
#include "regis_licker.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"

extern Thing *gThanatosTarget;

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);
void Vec3_Sub();

/* Action 1, step 1: Thanatos turns round. It plays its turning motion (7) to its end, stands one frame more, then
   faces the opposite way (it is turned half round, 0x8000, as the motion ends) and waits (action 5, step 0).
   Runs every frame it is in action 1, step 1 (from Thanatos_Roam); you see it turn on the spot.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_TurnAndWaitStep(Thing *t) {
    t->parts[33] |= 1; /* its attack is off: mark 1 of parts[33] on (motion_events.c switches attacks the same way) */
    switch (t->act[2]) {
    /* Piece 0xFF: a step its pickers chose: start the turn and tell the other machines (event 0x3C). */
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
        t->tellOthers = 0x3C;
        break;
    /* Piece 0: start the turn without telling anyone. */
    case 0:
        t->act[2] = 1;
        Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
        break;
    /* Piece 1: when the turn ends, wait 2 sixtieths of a second (one frame). */
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 2 / gFrameStep;
        }
        break;
    /* Piece 2: then wait (action 5, step 0), facing the opposite way. */
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[0] = THANATOS_ACT_WAIT;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}

/* Starts Thanatos going for its target (action 7, at piece 0xFF so it tells the others) from the place and heading it
   saved (the place in the three numbers at 0xD14, the heading at 0xD4C). In rooms 80 and 86 (0x50 and 0x56) a table
   (D_0023B2EE in room 80, D_0023B310 in room 86), read at the route point number kept at 0xD6C, picks step 0 (walk at
   it) when the entry is 1, else step 1 (Thanatos_JumpInRoomStep, a jump to another level); elsewhere it is step 0.
   Called by func_006C0220 (action 1, step 4, still in machine code) when it reaches its jump spot.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void func_006C0840(Thing *t) {
    t->act[0] = THANATOS_ACT_RUN_TARGET_ACTION;
    t->act[1] = 0;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    switch (t->room) {
    case 0x50:
        if (D_0023B2EE[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 0x56:
        if (D_0023B310[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xD14);
    t->rot[1] = FIELD(t, s16, 0xD4C);
}

/* Whether its route point (goalPos) is the place it saved (the three numbers at 0xD14, which func_006C0840 starts
   it from). Out: 1 when the two are the same place, else 0.
   Called by func_006C0220 (action 1, step 4, still in machine code).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 Thanatos_IsRouteSetToSavedPlace(Thing *t) {
    if (FIELD(t, f32, 0xD14) != (t->goalPos)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xD18) != (t->goalPos)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xD1C) == (t->goalPos)[2];
}

/* Whether its route point (goalPos) is where to stand for the door it is heading for (standPos, the three numbers
   at 0xABC; this function reads the second and third as 0xAC0 and 0xAC4). Out: 1 when they are the same place, else 0.
   Called by Thanatos_WalkToDoorStep, to know whether it is walking to the door yet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 Thanatos_IsRouteSetToDoor(Thing *t) {
    if (t->standPos[0] != (t->goalPos)[0]) {
        return 0;
    }
    if (FIELD(t, f32, 0xAC0) != (t->goalPos)[1]) {
        return 0;
    }
    return FIELD(t, f32, 0xAC4) == (t->goalPos)[2];
}

/* Action 5, waiting: Thanatos stands still. As soon as it notices a player it is keen on (interest 250, 0xFA, or
   more; interest builds up to 8191 as it sees and hears someone) it picks what to do about them. Else it runs its wait
   step (all three steps are Thanatos_WaitStep, from the table D_00707AF8) and sets player flag 0x50 (what that flag
   marks is not known yet; Thanatos's chase and attack actions set it too).
   Runs every frame it is in action 5, from its action table; you see it stand and look about.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Wait(Thing *t) {
    if (Enemy_PickTarget(t, 0xFA) != 0) {
        Thanatos_PickSpottedAction(t);
        return;
    }
    t->parts[33] |= 1; /* its attack is off: mark 1 of parts[33] on (motion_events.c switches attacks the same way) */
    D_00707AF8[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

#ifdef NON_MATCHING   /* 5 of 89 instructions differ: the original leaves the delay slot of the second room test empty
                         and fills that of the "behind" test */
/* Where to stand for a door, and the rest of the block. */
typedef struct {
    u8 pad0[0xABC];
    f32 unkABC[3]; /* 0xABC */
    f32 unkAC8[2]; /* 0xAC8 */
    f32 unkAD0[2]; /* 0xAD0 */
} V6C0BE0;

s32 Enemy_IsRunByThisMachine(Thing *t);
s32 Enemy_FindNextRouteDoorPose(DrawObjFull *t, s8 *a, s16 *b, Vec3 *c);

s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos);

/* After a wait, should Thanatos head for a door? It finds the next door on its route (Enemy_FindNextRouteDoorPose
   fills in where to stand, standPos at 0xABC, and two more numbers at 0xAC8 and 0xAD0) and compares the level it
   stands on with the door's level (Thanatos_GetRoomFloorBand).
   Out, and what Thanatos_WaitStep then does:
     0  nothing: this machine does not run it, it is in room 86 (0x56), it is keen on a player (interest over 250),
        no door was found, or a level is not known. It chooses again.
     1  the door is on its level (in any room but 80 and 86 always 1): it heads for the next room (action 8).
     2  the door is higher; 3  the door is lower: it should jump across to the other level first.
   Called by Thanatos_WaitStep.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_CompareFloorWithDoor(Thing *t) {
    V6C0BE0 *v = (V6C0BE0 *)t;
    s16 i;
    s8 mine;
    s8 theirs;
    s32 result;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0;
    }
    if (t->room == 0x56) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->interest[0][i] > 0xFA) {
            return 0;
        }
    }
    if (Enemy_FindNextRouteDoorPose((Character *)t, (s8 *)v->unkAD0, (s16 *)v->unkAC8, (Vec3 *)v->unkABC) == 0) {
        return 0;
    }
    if (t->room == 0x56 || t->room == 0x50) {
    } else {
        return 1;
    }
    mine = Thanatos_GetRoomFloorBand(t->room, t->pos);
    theirs = Thanatos_GetRoomFloorBand(t->room, v->unkABC);
    if (mine == -1 || theirs == -1) {
        return 0;
    }
    if (mine == theirs) {
        return 1;
    }
    if (mine < theirs) {
        return 2;
    }
    result = 0;
    if (theirs < mine) {
        result = 3;
    }
    return result;
}
#endif

/* Action 7, going for its target: runs its step (the table D_0023B290: step 0 func_006C2410, still in machine code;
   step 1 Thanatos_JumpInRoomStep) and sets player flag 0x50 (not known yet). With no target it chooses again.
   Runs every frame it is in action 7, from its action table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_RunTargetAction(Thing *t) {
    Thing *target = t->target;

    gThanatosTarget = target;
    if (target == NULL) {
        Thanatos_ChooseNext(t);
        return;
    }
    D_0023B290[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Its jump: how far it moves each frame (the three numbers at 0xD58). */
#define JUMP(t) (((ThanatosJumpView *)(t))->jump)
/* Code note: the moves read the same numbers counted from 0xD54, four bytes earlier (so [1] is the first), as the
   original does; the game plays the same. */
#define JUMP_RAW(t) ((f32 *)((u8 *)(t) + 0xD54))


/* Action 7, step 1: Thanatos jumps to another level of the room to reach its target.

   What the player sees: it crouches (motion 0xE), leaps off at frame 36 of that motion (just over a second in),
   flies across and lands (motion 0xF) with a burst of dust or debris (effect 0x81, at its feet), then picks what to
   do next. In room 80 (0x50) it leaps 15 game units a frame forward and 24 up, gravity taking 4 a frame; in room 86
   (0x56) 8 forward and 20 up, gravity 3.
   Runs every frame it is in action 7, step 1: entry 1 of the table D_0023B290 (Thanatos_RunTargetAction) points at
   it; func_006C0840 starts it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_JumpInRoomStep(Thing *t) {
    Mat44 m;
    Vec3 out;
    Vec3 in;

    switch (t->act[2]) {
    /* Piece 0xFF: started by its pickers: tell the other machines (event 0x40), then run on into piece 0. */
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    /* Piece 0: crouch (motion 0xE, unless it already plays the motion in D_00707EE8) and work out the leap: its
       forward speed turned to the way it faces, its upward speed, and gravity in accel. */
    case 0:
        t->act[2] = 1;
        if (D_00707EE8[0] != (u16)t->layers[0].motion) {
            Thanatos_SetMotion(t, 0xE, 0, 0.0f, 20.0f);
        }
        in.x = 0.0f;
        in.y = 0.0f;
        switch (t->room) {
        case 0x50:
            in.z = 15.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 24.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -4.0f;
            t->accel[2] = -0.0f;
            break;
        case 0x56:
            in.z = 8.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 20.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -3.0f;
            t->accel[2] = -0.0f;
            break;
        }
        break;
    /* Piece 1: wait for frame 36 of the crouch, when it leaves the ground. */
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 2: rising: move by the leap each frame (walls do not stop it) while gravity slows the climb; once it
       starts to come down, go on. */
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[0] += JUMP_RAW(t)[1];
        JUMP(t)[0] += t->accel[0];
        t->pos[2] += JUMP_RAW(t)[3];
        JUMP(t)[2] += t->accel[2];
        if (JUMP(t)[1] < 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 3: falling (now only up-and-down and forward); below its floor, stand on it and start landing
       (motion 0xF). */
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[2] += JUMP_RAW(t)[3];
        if (t->pos[1] < t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            Thanatos_SetMotion(t, 0xF, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(t);
        }
        break;
    /* Piece 4: the landing's effect (number 0x81), placed where it stands; then on into piece 5. */
    case 4:
        t->act[2]++; /* on to the next piece */
        Effect_SpawnWithCounter(0x81, t->mtx, NULL, 0);
        /* fall through */
    /* Piece 5: at the landing's 0x40 event mark (where the motion may end), choose what to do next. */
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
}

/* Which of the four players Thanatos would notice behind it, within 500 game units, or -1 for none. It turns itself
   half round for the test and back after it. The view it tests is 0x5550 wide (about 120 degrees; 0x10000 is all
   round); the 0x14 is passed on to Enemy_Notices, which does not read it.
   Called by Thanatos_PickCalmAction, before it picks a calm action.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Thanatos_FindPlayerBehind(Thing *t) {
    DrawObjFull *p = gPlayers;

    t->rot[1] ^= 0x8000;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
        if (Enemy_NoticesIfRunHere(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= 0x8000;
            return gSharedLoopCounter;
        }
        p++;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}

/* Online: can Thanatos slide to the place another machine sent? Only when the action sent (slideAct[0]) is 1 (roam),
   5 (wait) or 6 (chase): then it works out the way to the sent place (savedPos) and how far it must turn, and notes
   whether the place is more than 200 game units away (farBand). Out: 1 when the place is less than 500 game units
   away, else 0. The name says "target range"; what it measures is the way to the sent place.
   Runs from row 43 of the table of saved-pose checks (enemy_handlers_f1.c) when a place arrives from another machine.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 test_actor_6f18a0_cached_target_range(Thing *t) {
    SavedTargetThing *v = (SavedTargetThing *)t;
    f32 d;

    if (test_actor_6f18a0_target_class_is_one(t) != 0) {
        Vec3_Sub((Vec3 *)v->toTarget, (Vec3 *)v->savedPos, (Vec3 *)t->pos);
        d = flvecCalcLength((Vec3 *)v->toTarget);
        v->turnError = v->savedYaw - v->yaw;
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}
