/* BOTH GAMES | game > enemies > crow > perch_and_landing.c */
/* Perching, landing, take-off and recoil steps that both games' crows share.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "crow_actions.h"
#include "perch_and_landing_decls.h"
#include "crow.h"

#ifdef VERSION_F2
/* File 2's crow has its own routines for starting an action (which also handles action 10) and for taking off or
   choosing the next step. */
void Crow_StartActionF2(Thing *t, s32 act, s32 step);
void Crow_TakeOffOrChooseNextStepF2(Thing *t);
#define Crow_StartAction Crow_StartActionF2
#define Crow_TakeOffOrChooseNextStep Crow_TakeOffOrChooseNextStepF2
#endif

/* Plays motion 5 or 0x1B once at random before picking the next idle step, or waits out its reaction timer when it
   notices a target.
   Where it sits: row 1 of D_006D7F90, step 5 in File 1, and row 5 of D_0071A190 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_IdlePeckOrLook(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if ((random_number(1) & 1) != 0) {
            Crow_SetMotion(t, 5, 0.0f);
        } else {
            Crow_SetMotion(t, 0x1B, 0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(t);
            break;
        }
        if (Enemy_PickTarget(t, 0xFA)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else if (--t->timer0 < 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                Crow_TakeOffOrChooseNextStep(t);
            } else {
                t->act[2] = 1;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Levels the crow's roll and pitch while descending at 4.5 game units a frame, switches to landing motion 8 near the
   floor, and enters action 1, step 0 once landed.
   Where it sits: row 1 of D_006D7F90, step 9 in File 1, and row 9 of D_0071A190 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_DescendAndLand(Thing *t) {
    u8 kind;
    f32 floorY;

    if (t->rot[2] > 0) {
        if ((t->rot[2] -= 0x400) <= 0) {
            t->rot[2] = 0;
        }
    } else {
        if ((t->rot[2] += 0x400) >= 0) {
            t->rot[2] = 0;
        }
    }
    t->rot[0] = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        SetVector((Vec3 *)t->accel, 0.0f, -4.5f, 0.0f);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, t->accel);
        if (22.5f + Coll_GetFloorHeight(t->pos, &kind, 0xFF) >= t->pos[1]) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 8, 0.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
        }
        break;
    case 2:
        Vec3_Add(t->pos, t->pos, t->accel);
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (floorY >= t->pos[1]) {
            t->pos[1] = floorY;
            t->noFloor = 0;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            Crow_StartAction(t, 1, 0);
        }
        break;
    }
}

/* Drops to its recorded floor height during motion 0x1A while accelerating upward, then switches to motion 7 and climbs
   into action 1, step 8 once its upward speed reaches 1.
   Where it sits: row 1 of D_006D7F90, step 11 in File 1, and row 11 of D_0071A190 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_DropAndTakeOff(Thing *t) {
    CrowWork *crow = (CrowWork *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->accel[1] = kPointEight;
        t->accel[0] = 0.0f;
        t->accel[2] = 0.0f;
        Crow_SetMotion(t, 0x1A, 20.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->pos[1] += crow->speedY;
        crow->speedY += t->accel[1];
        if (t->pos[1] <= crow->groundY) {
            t->pos[1] = crow->groundY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        t->pos[1] += crow->speedY;
        crow->speedY += t->accel[1];
        if (t->pos[1] <= crow->groundY) {
            t->pos[1] = crow->groundY;
        }
        if (crow->speedY >= 1.0f) {
            Crow_StartAction(t, 1, 8);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

#ifdef VERSION_F1
/* Action 1, step 12: flies from route node to route node while banking around walls and holding cruising altitude,
   switching to chase flight at step 8 as soon as a target enters range.
   Where it sits: row 1 of D_006D7F90, step 12.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_RoamFlyStep(Thing *t) {
    CrowChaseFlyView *c = (CrowChaseFlyView *)t;
    Thing *target = t->target;
    s32 flag;
    Vec3 hit;
    Vec3 away;
    Vec3 nrm;
    s16 step;
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        c->noFloor = 1; /* it is not put on the floor */
        c->climbVec[0] = 0.0f;
        c->climbVec[2] = 0.0f;
        c->climbVec[1] = 3.5f;
        t->timer2 = 180;
        if (c->prevAct0 != 1 || c->prevAct1 != 12) {
            c->prevTurnStep = 0;
            c->avoidTimer = 0;
        }
        Crow_SetMotion(t, 7, 20.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->nextNode = flGetHierarchySI(t->pos, -1);
        t->node = t->nextNode;
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, (s8)t->node, 0, -1, t->rot[1]);
    case 1:
        c->pushActive = 1;
        Crow_MoveByMotionStep(t);
        c->turnStep = 0;
        flag = 0;
        if (c->avoidTimer > 0) {
            if (--c->avoidTimer <= 0) {
                c->avoidTimer = 0;
            }
            c->turnStep = c->prevTurnStep;
        } else if (probe_variant_e_forward((DrawObjFull *)t, &nrm.x, &hit.x, 0, 100.0f) != 0) {
            if ((step = c->prevTurnStep) != 0) {
                if (step >= 0) {
                    c->turnStep = gFrameStep * 0x555;
                } else {
                    c->turnStep = gFrameStep * -0x555;
                }
            } else {
                Vec3_Scale(&away.x, &nrm.x, 300.0f);
                Vec3_Add(&away.x, &away.x, &hit.x);
                if ((s16)(Geom_HeadingTo(t->pos, &away.x) - t->rot[1]) >= 0) {
                    c->turnStep = gFrameStep * 0x555;
                } else {
                    c->turnStep = gFrameStep * -0x555;
                }
            }
            c->avoidTimer = 4 / gFrameStep;
        } else {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) <= 125.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, (s8)t->node, 0, -1, t->rot[1]);
            }
            c->turnStep = S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos), t->turnSpeed2);
            c->avoidTimer = 0;
        }
        if (c->turnStep > 0) {
            flag = 2;
        } else if (c->turnStep < 0) {
            flag = 1;
        }
        t->rot[1] += c->turnStep;
        c->prevTurnStep = c->turnStep;
        if (flag != 0) {
            if ((s8)flag == 1) {
                if ((t->rot[2] += 0x400) >= 0x2000) {
                    t->rot[2] = 0x2000;
                }
            } else {
                if ((t->rot[2] -= 0x400) < -0x1FFF) {
                    t->rot[2] = -0x2000;
                }
            }
        } else if (t->rot[2] > 0) {
            if ((t->rot[2] -= 0x400) <= 0) {
                t->rot[2] = 0;
            }
        } else {
            if ((t->rot[2] += 0x400) >= 0) {
                t->rot[2] = 0;
            }
        }
        flag = 0;
        if (c->ceilingClamp != 0) {
            if (D_0047092C[0] - 100.0f > t->pos[1]) {
                Vec3_Add(t->pos, t->pos, c->climbVec);
                flag = 1;
            } else if (D_0047092C[0] - 20.0f < t->pos[1]) {
                Vec3_Sub(t->pos, t->pos, c->climbVec);
            }
        } else if (200.0f + c->groundY > t->pos[1] || 200.0f + target->pos[1] >= t->pos[1]) {
            Vec3_Add(t->pos, t->pos, c->climbVec);
            flag = 1;
        } else if (250.0f + c->groundY <= t->pos[1]) {
            Vec3_Sub(t->pos, t->pos, c->climbVec);
        }
        if (flag != 0) {
            if ((t->rot[0] -= 0x400) < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            if ((t->rot[0] += 0x400) >= 0) {
                t->rot[0] = 0;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer2 <= 0) {
            t->timer2 = 180;
            if ((random_number(1) & 0xF) != 0) {
                spawn_actor_effect_c6_with_random_mode_count_candidate(t, 2);
            }
        }
        if (Enemy_PickTarget(t, 0xFA)) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}
#endif

/* Slides along glideYaw during the first half of hurt motion 0x12 and reverses direction for the second half, then
   starts motion 7 from frame 20 and enters action 1, step 8.
   Where it sits: row 3 of D_006D7F90, step 3 in File 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_RecoilAndFlyOff(Thing *t) {
    CrowWork *crow = (CrowWork *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        crow->speedX = 1.5f * gFrameStep;
        Crow_SetMotion(t, 0x12, 0.0f);
        break;
    case 1:
        t->pos[0] += crow->speedX * Angle_Sin16(crow->glideYaw);
        t->pos[2] += crow->speedX * Angle_Cos16(crow->glideYaw);
        if (t->motionTracks[0].frame >= t->motionTracks[0].endFrame / 2.0f) {
            crow->speedX = -1.5f * gFrameStep;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* Dives from motion 0x19, lands on groundY in motions 0x14 and 0x16, and resumes step 8.
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 1 dive and land)
void Crow_DiveAndLand(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    f32 groundY;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Crow_SetMotion(t, 0x19, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++; /* on to the next piece */
            SetVector((Vec3 *)&cw->speedX, 0.0f, -8.0f, 0.0f);
            SetVector((Vec3 *)t->accel, 0.0f, kMinusOnePointEight, 0.0f);
            t->timer1 = 30 / gFrameStep;
        }
        break;
    case 2:
        Vec3_Add(t->pos, t->pos, &cw->speedX);
        Vec3_Add(&cw->speedX, &cw->speedX, t->accel);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(cw->groundY + 17.0f < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 0x14, 0.0f);
        } else if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 0xB);
        }
        break;
    case 3:
        Vec3_Add(t->pos, t->pos, &cw->speedX);
        Vec3_Add(&cw->speedX, &cw->speedX, t->accel);
        groundY = cw->groundY;
        if (groundY > t->pos[1]) {
            t->pos[1] = groundY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            t->pos[1] = groundY;
            Crow_SetMotion(t, 0x16, 0.0f);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: the AND through a helper
   keeps the original's operand order. Both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

/* Keeps the crow hidden until its enemy set is released and its start delay runs out, then sets its event flag, starts
   motion 7 from frame 20, picks a route node, and enters action 1, step 8. File 2 also keeps it hidden every frame
   it waits for the release.
   Where it sits: row 5 of D_006D7F90, step 2 in File 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_WaitReleaseTakeOff(Thing *t) {
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        Crow_SetMotion(t, 0, 0.0f);
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
#ifdef VERSION_F2
        t->visible = 0; /* not drawn */
#endif
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            t->visible = 1; /* drawn */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* move the animation on by one frame */
        break;
    case 2:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->timer1 = 10;
            flag = t->params[5];
            if (!CrowFlagBit(gWorldState.flagBanks[6][flag >> 5], 1 << (flag & 0x1F))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            t->unkC2B = 0;
            Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
            Enemy_SendChangedMessage(t, 0x1E);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}
