/* FILE 2 ONLY | game > enemies > zombie > zombie_obstacle_reappear_f2.c */
/* Zombie (type 1).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "enums/act_zombie.h"

/* Tells whether event flag id is set.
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

/* Probes ahead of the actor; on a hit it records the target point and turns toward it, otherwise it routes to the
   category's default state.
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ApproachObstacleStart(Thing *t) {
    Vec3 c;
    Vec3 b;
    Vec3 a;

    t->act[2]++; /* on to the next piece */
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
    t->unkC37 = 0;
}

/* Reappearance tick (act[2] 0, 1, 5): parks the actor at its row's stored position, then, when the room owner
   allows and the slot is free, refills hp, shows it and enters state 1 with the saved action 0x18.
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

/* Fade-out tick (act[2] 0 to 3 and 5): starts motion 0x13, counts 20 frames, then lowers the colour bytes by 8 per
   frame until zero and hides the actor.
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

/* The zombie waits out of play for a new place in its first waiting step, running the part of the wait it is in.
   Runs every frame it is in action 4 (Zombie_Downed), step 10.
   Pieces (jtbl_00726C20): 0 Zombie_LieDownA, 1 Zombie_FadeWait, 2 Zombie_FadeOut, 3 Zombie_RespawnAtRoomPoint, 4
   Zombie_LieDownA, 5 Zombie_HideAndPlayWaitMotion.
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

/* The zombie forgets everyone and lies down for 20 frames in its first lying motion.
   Runs every frame it is in action 4 (Zombie_Downed), step 10 (Zombie_RunWaitStepA), pieces 0 and 4.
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

/* The zombie waits out of play for a new place in its second waiting step, the same as the first with its second
   lying motion.
   Runs every frame it is in action 4 (Zombie_Downed), step 11.
   Pieces (jtbl_00726C40): 0 Zombie_LieDownB, 1 Zombie_FadeWait, 2 Zombie_FadeOut, 3 Zombie_RespawnAtRoomPoint, 4
   Zombie_LieDownB, 5 Zombie_HideAndPlayWaitMotion.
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

/* The zombie forgets everyone and lies down for 20 frames in its second lying motion.
   Runs every frame it is in action 4 (Zombie_Downed), step 11 (Zombie_RunWaitStepB), pieces 0 and 4.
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

/* Hidden-actor wait (act[2] 0 to 2): copies the record's row values, keeps the actor hidden until its row is set,
   waits the row's seconds, then saves the state and enters state 7/6.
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

/* The zombie waits hidden at its set's place until the set releases it, then plays the motion of the door it stands
   at, or starts its first action.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 3.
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


/* The zombie plays its two leaving motions, waits for its set to release it, sets the event flag its parameters name
   and goes on to its next action.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 11.
   Name: worked out from what it does.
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


/* Hides the actor until its record row is set and the row's seconds pass, then plays motion 0x14 and motion 0x37
   and enters state 4/0xC.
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

/* The zombie waits hidden for its set's delay, plays four motions in turn, sets the event flag its parameters name
   and goes on to its next action.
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


/* The zombie waits hidden until its set releases it, then walks to the route point its parameters name with one of
   four motions and hides again; a flag already set skips the walk.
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


/* The zombie waits hidden until its set releases it, then appears and waits for an event flag, which starts its
   fall; a flag already set skips all of it.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 28.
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
    case 2:
        Actor_AdvanceMotionTracks(t, 2.5f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 54.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[7] * 60 / gFrameStep;
            t->accel[1] = -8.0f;
        }
        break;
    case 3:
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
            Actor_AdvanceMotionTracks(t, D_00239E74); /* move the animation on by one frame */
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


/* The zombie waits hidden for a scene flag, plays three motions with a visual effect, then fades out and hides.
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
    case 0:
        t->visible = 0; /* not drawn */
        if (D_0048FE74[0] & 0x400) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->unkC2B = 0x11;
            gEnemySets[t->set].hiddenStep = t->unkC2B;
            Zombie_SetMotionBlend(t, 0x1E, 0);
        }
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 15;
        t->timer0 = 0;
        /* falls through */
    case 2:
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
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x12, 0);
        } else if (t->timer1 != 0 && !(t->motionTracks[0].frame < t->timer1)) {
            t->timer1 = 0;
            Zombie_ShowBiteEffect(t);
        }
        break;
    case 4:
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

/* The zombie waits hidden for an event flag and a delay, then drops to the floor and plays its landing motions; a
   flag already set skips all of it.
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
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x35, 0);
        }
        break;
    case 3:
        t->noFloor = 1; /* it is not put on the floor */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 40.0f)) {
            t->act[2]++; /* on to the next piece */
            t->accel[1] = -12.0f;
        }
        break;
    case 4:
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


/* Wait step (act[2] 0 to 2): keeps the actor hidden until its record row is set, waits the row's number of seconds,
   then enters state 2/0xB.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 35.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenAttackIn(Thing *t) {
    s16 secs;

    t->moveFlags = 0xD;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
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
