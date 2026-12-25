/* FILE 2 ONLY | game > enemies > zombie > zombie_obstacle_reappear_f2.c */
/* Zombie (type 1), File 2: walking up to a door, coming back after it went down (reappearing, fading out, waiting
   for a new place), and the waits of action 5, where a zombie waits (hidden or in view) until its enemy set is
   released (a room script lets the set in: gEnemySets[set].released), then the set's seconds (startDelay), then
   comes into play. Most are File 2's copies of File 1's steps in zombie_hidden_waits_f1.c, with File 2's motion
   numbers. Nothing can hit the zombie while it waits.

   When the game runs them: each piece runs every frame the zombie is in it. Times: a count set as N x 0x3C (60) /
   gFrameStep is N seconds (gFrameStep is 2 in normal play, which runs 30 frames a second); a plain count lowered by
   1 a frame counts 30 a second. Distances are game units; angles 0x10000 a full turn. Event flags are switches the
   game keeps for the story (bank 6 of the world's flags, by number).

   The "Runs every frame it is in" lines give each function's place in the enemy's tables: act[0] is the action,
   act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"; docs/enemies/zombie.md
   lists them in words). Steps and pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "enums/act_zombie.h"

/* Whether story event flag `id` is on: always looked up in bank 6 of the world's flags, with the number cut to one
   byte (0 to 255), word id / 32, switch id % 32. The waits below use it to wait for a story moment.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 EvFlag_IsSet(s32 id) {
    u8 flag = id;
    u32 word = gWorldState.flagBanks[6][flag >> 5];

    return (word & (1U << (flag & 0x1F))) != 0;
}
#include "vu0.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "avatar_scene_f1_decls.h"

s32 Coll_DoorLockAhead(Thing *t, Vec3 *a, s16 ang, Vec3 *c, Vec3 *b);
void Enemy_EndAction(Thing *t);

/* The members of a File 2 thing that thing.h places elsewhere. */
typedef struct {
    u8 pad0[0xC60];
    f32 route[3]; /* 0xC60 */
} ObstacleEnemyF2Route;
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
extern Row60W D_0071A040[];
extern Row60W D_0071A044[];
extern Row60W D_0071A048[];
void reset_four_target_bytes_to_ff(Thing *t);
extern Row60 D_0071A054[];
extern Row60 D_0071A073[];
extern Row60S D_0071A06E[];

/* Starts a File 2 zombie walking up to a door ahead: it looks 150 units ahead, at 110 up; when a door in lock state
   1 (one it can open) is there, the spot 20 units back from it becomes its goal and it keeps the heading to the door
   (the turn piece after this one turns it) and starts motion 2; otherwise it ends the action. You see it go up to
   the door.
   Runs once, as piece 0 of action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ApproachObstacleStart(Thing *t) {
    Vec3 c;
    Vec3 b;
    Vec3 a;

    t->act[2]++; /* on to the next piece */
    /* look 150 units ahead, 110 up: a door in lock state 1 there (Coll_DoorLockAhead answers a door's lock state)
       becomes its goal, 20 units back from the door's face, and the heading to it is kept in turnStep */
    a.y = 110.0f;
    a.z = 150.0f;
    a.x = 0.0f;
    if (Coll_DoorLockAhead(t, &a, t->rot[1], &c, &b) == 1) {
        Vec3_Scale(&b.x, &b.x, 20.0f);
        Vec3_Add(((ObstacleEnemyF2Route *)t)->route, &c.x, &b.x);
        t->turnStep = Geom_HeadingTo(t->pos, &c.x);
    } else {
        Enemy_EndAction(t);
        return;
    }
    Zombie_SetMotionBlend(t, 2, 0);
    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
    t->unkC37 = 0; /* not walking */
}

/* A File 2 kind 6 zombie that went down comes back: hidden and standing at its enemy set's place (D_0071A040 to
   D_0071A048, the set's x, y and z), it waits until, on the machine that runs it, its set's timer slot is free
   (gEnemySetTimer 0xFF); then it is shown at full health and stands at its set's place again (action 1, step 24).
   Piece 5 (set by other code) sends it back to waiting hidden. Nothing can hit it while it waits.
   Runs every frame it is in action 4 (Zombie_Downed), step 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Reappear(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0, 0);
        t->pos[0] = D_0071A040[t->set].v;
        t->pos[1] = D_0071A044[t->set].v;
        t->pos[2] = D_0071A048[t->set].v;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySets[t->set].dead = 0;
                t->hp = t->maxHp;
                t->visible = 1; /* drawn */
                t->knockDown = 0;
                Enemy_EnterAction(t, 1, 0x18);
            }
        }
        break;
    case 5:
        t->act[2] = 1;
        t->visible = 0; /* not drawn */
        break;
    }
}

/* A File 2 kind 9 zombie that went down fades away: it lies (motion 0x13) for 20 frames (two thirds of a second),
   forgetting its targets; then its colour drops by 8 a frame (out of 255, about a second) until it is gone, it is
   hidden, its colour is reset for later, and it stays hidden. Piece 5 (set by other code) skips straight to hidden.
   Nothing can hit it. You see the body fade out.
   Runs every frame it is in action 4 (Zombie_Downed), step 9.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FadeOutBody(Thing *t) {
    u8 c;

    t->moveFlags = 4;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0x13, 0);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            reset_four_target_bytes_to_ff(t);
        } else {
            t->color[0] -= 8;
        }
        c = t->color[0];
        t->color[2] = c;
        t->color[1] = c;
        t->color[3] = c;
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
        t->visible = 0; /* not drawn */
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0; /* not drawn */
        Zombie_SetMotionBlend(t, 0x13, 0);
        break;
    }
}

/* Action 4, step 10: a dead File 2 zombie that will come back elsewhere lies, fades out and comes back at one of the
   room's respawn points. Players and partners skip it, nothing can hit it, and its set's tint mark (dead bit 8) is
   cleared. It runs its current piece (jtbl_00726C20): 0 and 4 Zombie_LieDownA (lie down), 1 Zombie_FadeWait (lie
   still), 2 Zombie_FadeOut (fade away), 3 Zombie_RespawnAtRoomPoint (come back), 5 Zombie_HideAndPlayWaitMotion.
   You see the body fade out, and later a zombie walk in.
   Runs every frame it is in action 4 (Zombie_Downed), step 10.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RunWaitStepA(Thing *t) {
    t->moveFlags = 4;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    jtbl_00726C20[t->act[2]](t);
}

/* A dead File 2 zombie forgets every target and lies in motion 0x12 for 20 frames (two thirds of a second), blending
   into it when act[3] is set (it went down while getting up), else cutting straight to it; then the next piece.
   Runs once, as piece 0 or 4 of action 4, step 10 (Zombie_RunWaitStepA).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieDownA(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer1 = 20;
    Enemy_ForgetTargets(t);
    if (t->act[3] != 0) {
        Zombie_SetMotionBlend(t, 0x12, 0);
    } else {
        Zombie_SetMotion(t, 0x12, 0);
    }
}

/* Action 4, step 11: the same as step 10 (Zombie_RunWaitStepA) for a zombie that fell the other way (it lies in
   motion 0x13): its pieces are jtbl_00726C40, with Zombie_LieDownB in place of Zombie_LieDownA.
   Runs every frame it is in action 4 (Zombie_Downed), step 11.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RunWaitStepB(Thing *t) {
    t->moveFlags = 4;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    jtbl_00726C40[t->act[2]](t);
}

/* The same as Zombie_LieDownA in the other lying motion, 0x13 (it fell the other way): 20 frames, two thirds of a
   second.
   Runs once, as piece 0 or 4 of action 4, step 11 (Zombie_RunWaitStepB).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieDownB(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer1 = 20;
    Enemy_ForgetTargets(t);
    if (t->act[3] != 0) {
        Zombie_SetMotionBlend(t, 0x13, 0);
    } else {
        Zombie_SetMotion(t, 0x13, 0);
    }
}

/* A hidden File 2 zombie that will come in by a door: it takes its enemy set's door to come in by and a walk-in time
   (from bytes of its set), stays hidden until the set is released, waits the set's seconds (the other players are
   told), then comes in by the door (action 7, step 4, Zombie_ComeInByDoor). It keeps nothing of its old state. You
   see it come through the door.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenEnterByDoor(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = gEnemySets[t->set].startDelay % 8;
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 7, 4); /* to Zombie_ComeInByDoor */
        }
        break;
    }
}

/* A File 2 zombie waits at a door: it stands at the spot of its set's door (door number in set byte 0x43), facing
   in, in motion 0x32, until its set is released; then it waits the set's seconds (the other players are told), is put
   at the door's spot again and, when it gets a door request there (any of door actions 1 to 6), the door's model
   starts moving (it opens) and it stands (motion 0). When its motion ends it can be hit again and picks its next
   move. You see a zombie at the door, then it comes in.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 3.
   How the games differ: File 1's copy plays one of two come-in motions instead of starting the door's model.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitForRelease(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        Char_StartDoorOrPose(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        Zombie_SetMotionBlend(t, 0x32, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 > 0) {
            return;
        }
        t->act[2]++; /* on to the next piece */
        t->doorPending = 0;
        t->doorAction = 0;
        Char_StartDoorOrPose(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) {
            return;
        }
        switch (t->doorAction) {
        case 1:
        case 3:
        case 5:
            Actor_StartDoorModelProgram(t, t->doorModel);
            Zombie_SetMotionBlend(t, 0, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            return;
        case 2:
        case 4:
        case 6:
            Actor_StartDoorModelProgram(t, t->doorModel);
            Zombie_SetMotionBlend(t, 0, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            return;
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->noHitTimer = 0;
            Enemy_SaveOldActionAndEnd(t);
        }
        return;
    }
}


/* A File 2 zombie shown in view plays motion 0x32, then 0x33 at params[7] / 10 times normal speed, until its enemy
   set is released; after the set's seconds (the other players are told) it sets its story event flag (params[5]; 0
   for none) and plays motion 0x37, then gets up and goes on (action 4, step 12, Zombie_GetUpBlendF2). It does not
   leave, despite the name. Nothing can hit it until then.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 11.
   Name: worked out from what it does (an older reading; the code shows it sets the flag and gets up).
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SetFlagAndLeave(Thing *t) {
    s32 id;
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotionBlend(t, 0x32, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x33, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, (u32)t->params[7] / 10.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 3:
        t->enemyFlags &= ~8;
        Actor_AdvanceMotionTracks(t, (u32)t->params[7] / 10.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            id = t->params[5];
            if (id != 0) {
                flag = id;
                if (!EvFlag_IsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            Zombie_SetMotionBlend(t, 0x37, 0);
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        /* fall through */
    case 5:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    }
}


/* A hidden File 2 zombie: after its enemy set is released and the set's seconds pass (the other players are told), it
   is shown getting up (motion 0x14, then 0x37) and goes to action 4, step 12 (Zombie_GetUpBlendF2). You see a body
   on the floor rise.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 20.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_HideThenGetUp(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x14, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x37, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* A hidden File 2 zombie: after its enemy set is released and the set's seconds pass, it is shown and plays, in turn,
   motion 0x14 (getting up), 3 (its walk), 0x32 and 0x33 (held for params[6] seconds); then it sets its story event
   flag (params[5]), plays 0x37, tells the other players and gets up (action 4, step 12). Code note: the flag test in
   piece 5 is written out, as in the original, instead of EvFlag_IsSet.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 21.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RunMotionChain(Thing *t) {
    u8 flag;
    u32 word;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        t->unkC37 = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x14, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 3, 0);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x32, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 0x33, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            flag = t->params[5];
            word = gWorldState.flagBanks[6][flag >> 5];
            if (!(word & (1U << (flag & 0x1F)))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Zombie_SetMotionBlend(t, 0x37, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            Enemy_ClearAndSendEvent(t, 0);
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    }
}


/* A hidden File 2 zombie: when its enemy set is released it is shown walking (one of four motions, D_0023AE18, by
   params[7]) to route node params[6], turning toward it; within 50 units of it it is hidden again for good. When its
   story event flag (params[5]) is already on, it skips all of it and stays hidden. You see a zombie cross the room
   and vanish.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 27.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkToRoutePoint(Thing *t) {
    RouteMotions motions = D_0023AE18;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2] = 2;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Nav_GetNodePos((f32 *)t->goalPos, t->params[6]);
            Zombie_SetMotionBlend(t, motions.id[t->params[7] & 3], 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Enemy_TurnTowardPoint(t, (f32 *)t->goalPos, t->turnSpeed);
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (Enemy_IsPointWithinRange((f32 *)t->goalPos, t->pos, 50.0f) != 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->visible = 0; /* not drawn */
        break;
    }
}


/* A File 2 zombie that drops from above: when its enemy set is released it is shown (motion 0x33) and waits for its
   story event flag (params[5]); then it starts its fall (motion 0x37 at 2.5 times speed) and from frame 54 falls for
   params[7] seconds, drifting 20 units forward a frame, its fall speed growing by 1.8 a frame up to 300, and is then
   hidden for good. When the flag is already on, it skips all of it and stays hidden. You see it drop out of sight.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 28.
   How the games differ: File 1's copy takes the fall time from params[6].
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DropOnFlag(Thing *t) {
    Vec3 step = D_006E5680;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 4;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x33, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x37, 0);
        }
        break;
    case 2: /* piece 2: motion 0x37 at 2.5 times speed; at frame 54 it falls for params[7] seconds, starting at 8
               units a frame down */
        Actor_AdvanceMotionTracks(t, 2.5f);
        if (!(t->motionTracks[0].frame < 54.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[7] * 60 / gFrameStep;
            t->accel[1] = -8.0f;
        }
        break;
    case 3: /* piece 3: the fall: down by its fall speed (no lower than -10000), the speed growing by 1.8 a frame
               (gPushLimitShare, used here as its gravity) up to 300 a frame, and 20 units forward a frame
               (D_006E5680); the motion plays at 1.6 times speed (D_00239E74) up to frame 90; when the time is up it
               is hidden */
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= (f32)-10000) {
            t->pos[1] = (f32)-10000;
        }
        t->accel[1] -= gPushLimitShare;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        flvecRotY(&step.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += step.x;
        t->pos[2] += step.z;
        if (t->motionTracks[0].frame < 90.0f) {
            Actor_AdvanceMotionTracks(t, D_00239E74);
        }
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
        }
        break;
    case 4:
        t->visible = 0; /* not drawn */
        break;
    }
}


/* A hidden File 2 zombie that appears for a scene: it waits hidden until a scene flag of the game is on (bit 0x400 of
   D_0048FE74); then it is shown, its hidden step noted as 17, and it plays motions 0x1E and 0x1F in turn for half a
   second, then motion 0x21, during which the blood of a bite shows at frame 138 (Zombie_ShowBiteEffect); then it lies
   (motion 0x12), fades out (8 a frame, about a second) and stays hidden. You see a zombie bite someone, then vanish.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 30.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FadeOutAfterMotions(Thing *t) {
    u8 shade;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0: /* piece 0: hidden until the scene flag (bit 0x400 of D_0048FE74, a word of the game's flags) is on;
               then shown, its hidden step noted as 17 (and in its set), in motion 0x1E */
        t->visible = 0; /* not drawn */
        if (D_0048FE74[0] & 0x400) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->unkC2B = 0x11;
            gEnemySets[t->set].hiddenStep = t->unkC2B;
            Zombie_SetMotionBlend(t, 0x1E, 0);
        }
        break;
    case 1: /* piece 1: a 15-frame count (half a second) */
        t->act[2]++; /* on to the next piece */
        t->timer1 = 15;
        t->timer0 = 0;
        /* falls through */
    case 2: /* piece 2: motions 0x1E and 0x1F take turns until the count is up; then motion 0x21, with timer1 now
               the frame (138) at which the bite's blood shows */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 138;
            Zombie_SetMotionBlend(t, 0x21, 0);
        } else if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->timer0++;
            if (t->timer0 & 1) {
                Zombie_SetMotionBlend(t, 0x1F, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x1E, 0);
            }
        }
        break;
    case 3: /* piece 3: at frame 138 of 0x21 the bite's blood shows (once); when it ends, it lies (motion 0x12) */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x12, 0);
        } else if (t->timer1 != 0 && !(t->motionTracks[0].frame < t->timer1)) {
            t->timer1 = 0;
            Zombie_ShowBiteEffect(t);
        }
        break;
    case 4: /* piece 4: its colour drops 8 a frame (out of 255, about a second); at nothing it is hidden */
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            reset_four_target_bytes_to_ff(t);
        } else {
            t->color[0] -= 8;
        }
        shade = t->color[0];
        t->color[2] = shade;
        t->color[1] = shade;
        t->color[3] = shade;
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5:
        t->visible = 0; /* not drawn */
        break;
    }
}

/* A File 2 zombie that drops to the floor: once its enemy set is released it is shown at once, standing (motion 0),
   and waits in view for its story event flag (params[5]); then it walks (motion 3) for params[6] seconds, starts its
   drop (motion 0x35), leaves the edge at frame 40, falls (its speed growing by 4.5 a frame, up to 300) to the floor
   below, and lies there (motion 0x13). When the flag is already on, it skips all of it and stays hidden. You see it
   walk off a ledge and land.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 32.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DropToFloor(Thing *t) {
    f32 floor;
    u8 kind;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 7;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 3, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2: /* piece 2: walk until the time is up, then motion 0x35 (its drop) */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x35, 0);
        }
        break;
    case 3: /* piece 3: at frame 40 of the drop it leaves the edge, starting at 12 units a frame down */
        t->noFloor = 1; /* it is not put on the floor */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 40.0f)) {
            t->act[2]++; /* on to the next piece */
            t->accel[1] = -12.0f;
        }
        break;
    case 4: /* piece 4: falls (the speed growing by 4.5 a frame, up to 300) to the floor below; motion held at 50 */
        t->noFloor = 1; /* it is not put on the floor */
        if (t->motionTracks[0].frame < 50.0f) {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= floor) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = floor;
        }
        t->accel[1] -= 4.5f;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        break;
    case 5:
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x13, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 6:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 7:
        t->visible = 0; /* not drawn */
        break;
    }
}


/* A hidden File 2 zombie: after its enemy set is released and the set's seconds pass (the other players are told), it
   is shown and swipes at once (action 2, step 11, its swipe). Until then nothing hits it and walls do not stop it.
   You see it lunge out of hiding.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 35.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenAttackIn(Thing *t) {
    s16 secs;

    t->moveFlags = 0xD; /* walls do not stop it, nothing hits it, its motion moves it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        /* fall through: piece 1 runs at once */
    case 1:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->visible = 1; /* drawn */
            t->act[0] = ZOMBIE_ACT_RUN_GRAB;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
