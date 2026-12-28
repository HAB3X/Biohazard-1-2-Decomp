/* BOTH GAMES | game > enemies > scissortail > scissortail_init_hit_and_walls.c */
/* The scissortail: setting it up, what a hit does to it, picking a variant of its step, and testing a step sideways
   along a wall.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "enemy_knock.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "scissortail_surface.h"
#include "scissortail_init_hit_and_walls_decls.h"
#include "enums/act_scissortail.h"
#include "enums/scenario.h"

#ifdef VERSION_F1
/* Action 0: sets a scissortail up.

   When the game runs it: on its first frame in the room.
   In: enemy, the scissortail. Out: nothing; it starts in one of three ways:
        the room's script asks for a hidden start: put away (action 5), not drawn
        the room's record says it is dead: lying dead (action 4, step 3)
        otherwise: active (action 1), with full health if it had none
   A scissortail that starts on a wall (posture 1) is put against the nearest wall; with no wall near, it starts on the
   floor. In the Outbreak scenario's room 0x12 it may not turn onto another surface (hasGoal 1, read by
   Scissortail_FollowSurfaceEdge).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_Init(Thing *enemy) {
    ScissortailSurfaceView *t = (ScissortailSurfaceView *)enemy;
    u8 floorKind;

    Mtx_SetAngles(t->e.rot[0], t->e.rot[1], t->e.rot[2], (Mat44 *)t->e.mtx);
    t->e.visible = 1;
    t->shadowReady = 1;
    t->drawAlpha = 1.0f;
    t->routeDone = 0;
    t->e.motion = -1;
    /* Its shadow (D_006DE8A8), hit shapes (D_006DE960) and body sphere (D_006DE9A0: the ball round its body that hits
       and walls test), by which of the three kinds it is (def 0, 1, anything else). */
    if (t->e.def == 0) {
        t->e.shadowDef = D_006DE8A8[0];
        t->e.hitShape = D_006DE960[0];
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[0];
    } else if (t->e.def == 1) {
        t->e.shadowDef = D_006DE8A8[1];
        t->e.hitShape = D_006DE960[1];
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[1];
    } else {
        t->e.shadowDef = D_006DE8A8[2];
        t->e.hitShape = D_006DE960[2];
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[2];
    }
    t->e.enemyFlags |= 4; /* enemy flag 4 (not known yet) */
    t->e.enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->e.collMask = 0x20FFFF; /* what it bumps into: the usual collision mask */
    t->floorFlags = 0;
    t->shadowKind = 3; /* its kind of shadow (3) and how dark it is (0x19, 25; the scale is not known yet) */
    t->shadowAlpha = 0x19;
    t->recoilFlag = 0;
    t->extraFlag = 0;
    t->e.chaseRange = 180.0f;
    t->farRange = 700.0f;
    memset(t->e.prevAct, 0, 4);
    memset(t->timersClear, 0, 8);
    t->curItem = 0;
    t->e.timer3 = 600 / gFrameStep; /* 10 seconds before it may come out of hiding (Scissortail_KeepHidden) */
    /* In the "Outbreak" scenario's room 0x12 it gets a fourth body sphere and loses enemy flags 0xC0. */
    if (gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 0x12) {
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[3];
        t->e.enemyFlags &= ~0xC0;
        t->e.hasGoal = 1;
    } else {
        t->e.enemyFlags |= 0xC0;
        t->e.hasGoal = 0;
    }
    t->e.turnSpeed = 0x16C; /* how fast it turns */
    t->e.turnSpeed2 = 0x2D8;
    /* On a wall: lean its body to the wall's slope and stand on the wall. Otherwise "up" is straight up. */
    if (t->e.posture == 1) {
        if (Scissortail_ProbeNearestWall((Thing *)t, (Vec3 *)t->normal, (Vec3 *)t->point) != 0) {
            Quat_AlignToAxis(t->tilt, t->normal, (s8)t->e.posture);
            Vec3_Add(t->e.pos, t->point, t->normal);
        } else {
            t->e.posture = 0;
        }
    } else {
        t->normal[0] = 0.0f;
        t->normal[1] = 1.0f;
        t->normal[2] = 0.0f;
    }
    t->floorY2 = Coll_GetFloorHeight(t->e.pos, &floorKind, 0xFF);
    if (t->startHidden != 0) {
        t->e.act[0] = 5;
        t->e.act[1] = t->startHidden - 1;
        t->e.act[2] = 0;
        t->e.act[3] = 0;
        t->e.visible = 0;
    } else if (gEnemySetsDead[t->e.set * 0x60] & 3) {
        /* Its set's row (read by place, rows of 0x60 bytes) says dead or knocked down: a byte of the row
           (D_0071A050) goes to 0, and it lies there. */
        D_0071A050[t->e.set * 0x60] = 0;
        t->e.posture = 0;
        t->e.act[0] = 4;
        t->e.act[1] = 3;
        t->e.act[2] = 5;
        t->e.act[3] = 0;
    } else {
        t->e.act[0] = 1;
        t->e.act[1] = 0;
        t->e.act[2] = 0;
        t->e.act[3] = 0;
        if (t->e.hp <= 0) {
            t->e.hp = t->e.maxHp;
        }
        Scissortail_SetStepTimers((Thing *)t);
        t->e.tellOthers = 7;
    }
    Scissortail_StartMotionForAction((Thing *)t);
}
#endif

#ifdef VERSION_F1
/* Answers a hit on a scissortail.

   What the player sees: the hit's effect and the scissortail's cry; it lets go of a character it holds; it flinches,
   falls off its wall, or just shakes from the blow.
   When the game runs it: from the scissortail's update, on a frame in which it was hit.
   In: t, the scissortail. Out: 0 when a weak hit during a grab did nothing more than free the victim; 2 when it only
   shakes; 1 when it starts a hurt step.

   Which hurt step (action 3): 0 or 1 for a light or middling hit; 4 when hit in the air during a leap; 5 when hit while
   it holds someone; "posture + 2" (its posture, the byte at 0xBA3, here read as padBA3: 2 on the floor, 3 off a wall)
   for a hard hit or one that kills or knocks it down.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Scissortail_TakeHit(Thing *t) {
    Thing *src;
    s8 resp;

    /* Who hit it. If it had just touched someone, that touch is off and the attacker is told (answer 6). */
    src = Enemy_FindAttacker(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        src->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 0x24);
    request_spatial_actor_sound_bank12((DrawObjFull *)t, 6, 0);
    /* A hit that hurts sets a frame counter of the attacker back to 0 (what it counts is not known yet). */
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)src);
    }
    /* Take the damage off. The answer: 1 dead; 2 its knock-down count (it builds with each hit) reached 1000, the
       limit passed here. Its enemy set's row keeps 1 or 2. */
    resp = Enemy_ApplyHitDamage(t, src, 1000);
    if (resp == 1) {
        gEnemySetsDead[t->set * 0x60] = 1;
    } else if (resp == 2) {
        gEnemySetsDead[t->set * 0x60] = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    /* While attacking: it stops hurting what it touches. */
    if (t->act[0] == SCISSORTAIL_ACT_RUN_ATTACK_ACTION) {
        t->contactFlags |= 1;
        if (t->act[1] == 3) {
            if (t->act[2] < 5) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                if (t->hitStrength == 0) {
                    return 0;
                }
                t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
                t->act[1] = 5;
            } else {
                /* It only shakes: two short pushes from its four pairs (D_0023ACB0), in its knockback slots
                   (unkCD8). */
                Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
                return 2;
            }
        /* In its lunge or leap (attack steps 1 and 2) above its floor height (unkD28): hit in the air (step 4). */
        } else if ((t->act[1] == 1 || t->act[1] == 2) && !(t->pos[1] <= t->unkD28)) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = 4;
        } else if (resp != 0) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->padBA3 + 2;
        } else {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = 0;
        }
    /* Already hurt: from the flinch steps a telling hit starts the fall; otherwise it only shakes. */
    } else if (t->act[0] == SCISSORTAIL_ACT_RUN_HURT_ACTION) {
        if (resp != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->padBA3 + 2;
        } else {
            Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
            return 2;
        }
    /* Down on the ground: only a killing hit in step 1 starts a new hurt step; otherwise it only shakes. */
    } else if (t->act[0] == SCISSORTAIL_ACT_RUN_DOWN_ACTION) {
        if (resp == 1 && t->act[1] == 1) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->padBA3 + 2;
        } else {
            Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
            return 2;
        }
    } else {
        /* Any other action. (A hit in step 5 also makes it forget its interest in the players.) */
        if (t->act[1] == 5) {
            memset(t->interest, 0, 0x28);
        }
        if (t->act[0] == SCISSORTAIL_ACT_RUN_MOVE_ACTION && t->act[1] == 0xF) {
            Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
            return 2;
        }
        if (resp != 0) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->padBA3 + 2;
        } else {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            switch (t->hitStrength) {
            case 0:
                t->act[1] = 0;
                break;
            case 1:
                t->act[1] = 1;
                break;
            case 2:
                t->act[1] = t->padBA3 + 2;
                break;
            }
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif

#ifdef VERSION_F1
/* Lets a moving scissortail climb onto a wall it is about to run into.
   When it runs: every frame from Scissortail_Update; the player sees the scissortail go from the floor straight up
   a wall without stopping.
   In: t, the scissortail. Nothing happens while it has a goal to reach (hasGoal 1), while unkC37 is set, or while it
   is not moving.
   How: it looks along its movement, 101 game units times its speed ahead, for something solid. Only a surface whose
   kind has bits 1 and 0x100000 counts (a wall it may climb). The wall's facing gives a heading; by how far that is
   from the scissortail's own heading (0x10000 is a full turn):
     - within 0x1000 (a sixteenth of a turn): it takes the wall's heading and goes straight on (piece 2);
     - 0x1000 to 0x3000 to one side: unless Scissortail_CheckSideWall says that side is blocked, it turns an eighth
       of a turn (0x2000) off the wall's heading, to that side (pieces 12 and 22).
     - anything else: nothing.
   It is then put at the hit point, pushed out along the chosen direction by the same distance, and starts move step
   0xF at that piece, remembering the step and motion it was in, the hit point and the wall's facing. It skips wall
   collision for this frame (move flag 1) and sends event 7 to the other players.
   Name: worked out from what it does (zm2283145's reading).
   How the games differ: File 2 has its own copy.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_StepOntoWall(Thing *t) {
    MoveView *m = (MoveView *)t;
    s32 kind;
    Vec3 hit;
    Vec3 nrm;
    Vec3 end;
    Vec3 step;
    Vec3 zero = {0};
    Vec3 dir;
    f32 len;
    f32 d;
    s16 yaw;
    s16 ang;
    s8 n;

    if (t->hasGoal == 1) {
        return;
    }
    if (t->unkC37 != 0) {
        return;
    }
    /* The line to test: ahead along its movement. */
    len = flvecCalcLength(m->vel);
    if (len <= 0.0f) {
        return;
    }
    d = 101.0f * m->speed;
    Vec3_Scale(&step.x, m->vel, d / len);
    Vec3_Add(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, &hit.x, &nrm.x, -1, 0, &kind) == 0) {
        return;
    }
    /* Only a wall of the right kind. */
    if (!(kind & 1)) {
        return;
    }
    if (!(kind & 0x100000)) {
        return;
    }
    /* The heading the wall faces, against the scissortail's own. */
    yaw = Geom_HeadingTo(&nrm.x, &zero.x);
    ang = yaw - t->rot[1];
    dir = nrm;
    if (ang >= -0x1000 && ang <= 0x1000) {
        t->rot[1] = yaw;
        n = 0;
        t->pos[0] = hit.x + dir.x * d;
        t->pos[1] = hit.y + dir.y * d;
        t->pos[2] = hit.z + dir.z * d;
    } else if (ang > -0x3000 && ang < -0x1000) {
        if (Scissortail_CheckSideWall(t, yaw, 0)) {
            return;
        }
        t->rot[1] = yaw + 0x2000;
        flvecRotY(&dir.x, D_00239E24);
        n = 10;
        t->pos[0] = hit.x + dir.x * d;
        t->pos[1] = hit.y + dir.y * d;
        t->pos[2] = hit.z + dir.z * d;
    } else if (ang > 0x1000 && ang < 0x3000) {
        if (Scissortail_CheckSideWall(t, yaw, 1)) {
            return;
        }
        t->rot[1] = yaw - 0x2000;
        flvecRotY(&dir.x, D_00239E28);
        n = 20;
        t->pos[0] = hit.x + dir.x * d;
        t->pos[1] = hit.y + dir.y * d;
        t->pos[2] = hit.z + dir.z * d;
    } else {
        return;
    }
    /* Start the climb: remember what it was doing and where it met the wall. */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    ((ScissortailEdgeView *)t)->savedMotion = ((ScissortailEdgeView *)t)->motion;
    t->act[3] = t->act[1];
    t->act[1] = 0xF;
    t->act[2] = n + 2;
    t->moveFlags |= 1;
    Scissortail_BuildMatrixAndMove(t);
    t->tellOthers = 7;
    *(Vec3 *)&((ScissortailEdgeView *)t)->contact = hit;
    *(Vec3 *)&((ScissortailEdgeView *)t)->refVec = nrm;
}
#endif

#ifdef VERSION_F2
/* Picks the variant (act[3]) of the action and step the scissortail is starting.

   In: t, the scissortail. Out: nothing; act[3] is set:
        action 1, steps 0 and 4: 0 to 2 at random; step 3: 0 or 1 at random; step 5: 0 to 2 at random, but only when
        it plays animation 3, 4 or 5
        action 2, step 1: 1 when the target is over 300 game units away, else 0
        action 3, step 0: 2 or 3 at random when it plays animation 3, 4 or 5; else 0 or 1
        action 4, step 3: 0 to 7 at random
   Name: worked out from what it does.

   The variant is which of the step's animations it plays (a different idle, turn, attack or flinch).
   When the game runs it: as each step starts (File 2's step-timer code; no decompiled caller found yet).

   How the games differ: File 1's copy also has a case for action 1, step 9.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_PickStepVariantF2(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) % 3;
            break;
        case 3:
            t->act[3] = random_number(1) & 1;
            break;
        case 4:
            t->act[3] = random_number(1) % 3;
            break;
        case 5:
            /* Code note: motions 3 and 4 are tested as one range, as the original does (match: motions 3 and 4 as
               one range; three plain tests, or 3 to 5, compile another way). */
            if ((u32)(t->motion - 3) <= 1 || t->motion == 5) {
                t->act[3] = random_number(1) % 3;
            }
            break;
        }
    } else if (t->act[0] == SCISSORTAIL_ACT_RUN_ATTACK_ACTION) {
        if (t->act[1] == 1) {
            if (t->targetDist > 300.0f) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
        }
    } else if (t->act[0] == 3 && t->act[1] == 0) {
        if (t->motion >= 3 && t->motion < 6) {
            t->act[3] = (random_number(1) & 1) + 2;
        } else {
            t->act[3] = random_number(1) & 1;
        }
    } else if (t->act[0] == 4 && t->act[1] == 3) {
        t->act[3] = random_number(1) & 7;
    }
}
#endif

/* Tests whether the scissortail cannot step sideways along the surface it clings to, and if so turns it away.

   In: t, the scissortail; yaw, the way it faces; side, which way (0 and 2 one way, 1 and 3 the other; the two pairs put
   the test line on opposite sides of the surface); normal, the surface's facing. Out: 0 when the step is fine; 1 when
   it is not, in which case a new step has been started here.  The step is not fine
   when the place beside it is below the floor's height, or when no surface is found there. Then, from steps 4 to 7 it
   goes to step 8 of action 1; from any other step to step 3, with act[3] saying which way to turn.
   When the game runs it: from Scissortail_FollowSurfaceEdge, when it meets a wall at a slant. It looks as far as
   D_006DE7C0 reaches to the side, then tests a line 150 game units (times its size) each way across the wall there.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Scissortail_CannotStepSideways(Thing *t, s16 yaw, s8 side, f32 *normal) {
    s32 kind;
    Vec3 dir = D_006DE7C0;
    Vec3 end;
    Vec3 hit;
    Vec3 nrm;
    f32 m[16];
    s16 turn;

    /* The point one body-width to the side, on the surface it clings to. */
    Vec3_Scale(&dir.x, &dir.x, ((ScissortailSurfaceView *)t)->scaleZ);
    switch (side) {
    case 0:
        turn = yaw + 0x4000;
        break;
    case 1:
        turn = yaw - 0x4000;
        break;
    case 2:
        turn = yaw + 0x4000;
        break;
    case 3:
        turn = yaw - 0x4000;
        break;
    }
    /* Two pi (kTwoPi in File 1; File 2 reads its own stored copy, D_00239D30) turns the angle into the measure the
       turn needs. */
    flvecRotY(&dir.x, VER_LABEL(kTwoPi, D_00239D30) * (f32)(turn & 0xFFFF) / 65536.0f);
    flQuatCnv(((ScissortailSurfaceView *)t)->tilt, m);
    flvecApplyMat33_2(&dir.x, m);
    Vec3_Add(&dir.x, &dir.x, t->pos);
    if (dir.y < ((ScissortailSurfaceView *)t)->floorY2) {
        if (t->act[1] >= 4 && t->act[1] < 8) {
            Scissortail_SetAction(t, 1, 8);
        } else {
            Scissortail_SetAction(t, 1, 3);
            t->act[3] = (side & 1) ^ 1;
        }
        return 1;
    }
    /* Look for a surface there: a short line across where the wall should be. */
    if (side < 2) {
        dir.x += ((ScissortailSurfaceView *)t)->normal[0] * (150.0f * ((ScissortailSurfaceView *)t)->scaleX);
        dir.z += ((ScissortailSurfaceView *)t)->normal[2] * (150.0f * ((ScissortailSurfaceView *)t)->scaleZ);
        end = dir;
        end.x -= normal[0] * (150.0f * ((ScissortailSurfaceView *)t)->scaleX);
        end.z -= normal[2] * (150.0f * ((ScissortailSurfaceView *)t)->scaleZ);
    } else {
        dir.x -= ((ScissortailSurfaceView *)t)->normal[0] * (150.0f * ((ScissortailSurfaceView *)t)->scaleX);
        dir.z -= ((ScissortailSurfaceView *)t)->normal[2] * (150.0f * ((ScissortailSurfaceView *)t)->scaleZ);
        end = dir;
        dir.x += normal[0] * (150.0f * ((ScissortailSurfaceView *)t)->scaleX);
        dir.z += normal[2] * (150.0f * ((ScissortailSurfaceView *)t)->scaleZ);
    }
    if (Grid_ShortenSegment(&dir.x, &end.x, &hit.x, &nrm.x, -1, 0, &kind) != 1) {
        if (t->act[1] >= 4 && t->act[1] < 8) {
            Scissortail_SetAction(t, 1, 8);
        } else {
            Scissortail_SetAction(t, 1, 3);
            t->act[3] = (side & 1) ^ 1;
        }
        return 1;
    }
    return 0;
}

#ifndef VERSION_F2
/* Two lists Scissortail_Init picks from as it makes one. What the records they point at hold is not known yet.
   Games: File 1 only.
   Versions: Japanese. */
void *D_006DE8A8[3] = { D_006DE7F0, D_006DE830, D_006DE870 };
/* Games: File 1 only.
   Versions: Japanese. */
void *D_006DE960[3] = { D_006DE8C0, D_006DE8C0, D_006DE910 };
#endif
