/* BOTH GAMES | game > enemies > gamma hunter > actions.c */
/* Route-walk and water-edge transition helpers for the gamma hunter (type 23); File 2 has only the water-edge check.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "gamma_hunter.h"
#include "gamma_hunter_actions.h"
#include "enums/act_gamma_hunter.h"
#include "enums/floor_kind.h"
#include "enums/scenario.h"
#include "options.h"
#include "game_enemies_gamma_hunter_decls.h"
#include "actor_motion_step.h"
#ifdef VERSION_F2
#include "actions_f2_names.h"
#endif

/* When the gamma hunter touches a wall while following a route, probes the floor ahead and at its route goal and
   switches to step 6 (in File 1, step 7 at node 0xC in scenario 0x29, room 0xA) to cross into or out of water.
   Called by GammaHunter_ChaseTarget and GammaHunter_WalkRoute.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_CheckWaterEdge(Thing *t) {
    Vec3 probe;
    Vec3 off = D_006D63B0;
    u8 kindGoal;
    u8 kindAhead;
    s16 diff;

    if (t->wallFlags == 0) {
        return;
    }
    probe = t->goalPosVec;
    probe.y += 500.0f;
    Coll_GetFloorHeight(&probe.x, &kindGoal, 0x81);
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    Vec3_Add(&probe.x, &off.x, t->pos);
    Coll_GetFloorHeight(&probe.x, &kindAhead, 0x81);
    diff = Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1];
#ifndef VERSION_F2
    if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0xA && t->inWater != 0 && t->nextNode == 0xC) {
        GammaHunter_StartAction(t, 1, 7);
        return;
    }
#endif
    if (t->inWater == 0 && kindGoal == 0x81 && kindAhead == 0x81) {
        if (!(diff >= 0x2000 || diff <= -0x2000)) {
            GammaHunter_StartAction(t, 1, 6);
        }
    } else if (t->inWater != 0 && kindGoal != 0x81 && kindAhead != 0x81) {
        if (!(diff >= 0x2000 || diff <= -0x2000)) {
            GammaHunter_StartAction(t, 1, 6);
        }
    }
}

/* Probes floor and water surfaces below the hunter and updates its water posture and collision sphere.


   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (water/floor probe)
/* Probes floor and water surfaces below the hunter and updates its water posture and collision sphere.
   Name: from a community label, not checked against the game.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_UpdateWaterFloor(Thing *t) {
    GammaHunterView *gh = (GammaHunterView *)t;
    Vec3 probe;
    u8 waterKind;

    if (t->act[0] != GAMMA_HUNTER_ACT_INIT && (t->act[0] != GAMMA_HUNTER_ACT_ATTACK || t->act[2] == 0)) {
        t->floorY = Coll_GetFloorHeight(t->pos, &t->floorKind, 0xFF);
        probe = *(Vec3 *)t->pos;
        probe.y += 500.0f;
        t->waterY = Coll_GetFloorHeight(&probe.x, &waterKind, 0x81);
        if (waterKind == 0x81 && t->floorKind == 3) {
            t->noFloor = 1; /* it is not put on the floor */
            t->inWater = 1;
            if (VER(t->act[0] == GAMMA_HUNTER_ACT_MOVE && (t->act[1] == 6 || t->act[1] == 7),
                    t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->act[1] == 6)) {
                return;
            }
            if (t->act[0] == GAMMA_HUNTER_ACT_HURT && t->act[1] == 3) {
                return;
            }
            t->pos[1] = t->waterY - 135.0f;
            t->castsShadow = 0;
            t->pickup = 0x81;
        } else if ((waterKind != 0x81 && t->floorKind == 3) || t->floorKind == FLOOR_KIND_NONE) {
            t->noFloor = 1; /* it is not put on the floor */
            t->pos[1] = gh->savedFloorY;
        } else {
            t->inWater = 0;
            t->castsShadow = 1;
            t->pickup = 0;
        }
        t->postureQuat = *(ThingVec4 *)D_0023AB70[t->inWater];
        *(ThingVec4 *)t->sphere = t->postureQuat;
        *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    }
}

/* Pitches the gamma hunter to the floor under it while it is hurt or down (actions 3 and 4) out of the water: the
   floor height behind and in front gives the slope. Mode 0 sets the pitch at once; mode 1 turns it 200 a frame
   towards the slope and mode 2 turns it 200 a frame back to level. Level when either probe misses the floor, or the
   heights differ by under 10 or over 99 without a slope (kind 1) under it.


   Called by GammaHunter_CollapseStep, GammaHunter_DieStep, GammaHunter_FinishFall and 6 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_AlignToFloor(Thing *t, s32 mode) {
    u8 kindA;
    u8 kindB;
    Vec3 probeA;
    Vec3 probeB;
    Vec3 flat;
    Vec3 offA = D_006D6390;
    Vec3 offB = D_006D63A0;
    s16 pitch;

#ifdef VERSION_F2
    if (gOptions.scenario != SCENARIO_ELIMINATION_3) {
        return;
    }
#endif
    if (t->inWater != 0 || (t->act[0] != GAMMA_HUNTER_ACT_HURT && t->act[0] != GAMMA_HUNTER_ACT_DOWN)) {
        t->rot[0] = 0;
        return;
    }
        flvecRotY(&offA.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        flvecRotY(&offB.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        if (kindA > 1 || kindB > 1) {
            t->rot[0] = 0;
            return;
        }
        {
            f32 diff = flAbs(probeA.y - probeB.y);

            if (kindA != 1 && kindB != 1 && (diff < 10.0f || !(diff <= 99.0f))) {
                t->rot[0] = 0;
                return;
            }
        }
        flat.x = probeB.x;
        flat.y = probeA.y;
        flat.z = probeB.z;
        {
            f32 horiz = flvecCalcDistance(&probeA.x, &flat.x);
            f32 hyp = flvecCalcDistance(&probeA.x, &probeB.x);
            f32 angle;

            if (hyp == 0.0f) {
                hyp = kTinyX;
            }
            angle = flArcCos(horiz / hyp);
            if (probeA.y <= probeB.y) {
                pitch = -(s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
            } else {
                pitch = (s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
            }
            if ((s8)mode == 1) {
                if (probeA.y < probeB.y) {
                    t->rot[0] -= 200;
                    if (t->rot[0] < pitch) {
                        t->rot[0] = pitch;
                    }
                } else if (!(probeA.y <= probeB.y)) {
                    t->rot[0] += 200;
                    if (t->rot[0] > pitch) {
                        t->rot[0] = pitch;
                    }
                } else {
                    t->rot[0] = 0;
                }
            } else if ((s8)mode == 2) {
                if (probeA.y < probeB.y) {
                    t->rot[0] += 200;
                    if (t->rot[0] > 0) {
                        t->rot[0] = 0;
                    }
                } else if (!(probeA.y <= probeB.y)) {
                    t->rot[0] -= 200;
                    if (t->rot[0] < 0) {
                        t->rot[0] = 0;
                    }
                } else {
                    t->rot[0] = 0;
                }
            } else {
                t->rot[0] = pitch;
            }
        }
}

/* NOT USED BY FILE 2: its own is in game/enemies/gamma_hunter/gamma_hunter_start_and_grab_f2.c. */
/* Runs the 5-step standing grab-and-swallow sequence in motions 0x14..0x17.

   How the games differ: File 2 has its own, not turned into C yet.

   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 4 standing swallow)
void GammaHunter_GrabSwallowFront(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x14, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        ofs = D_006D6330;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        t->timer1 = 4;
        break;
    case 1:
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x17, 10.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x16, 0.0f);
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x15, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 1);
        }
        break;
    }
    if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
        t->timer0 = 360 / gFrameStep;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/gamma_hunter/gamma_hunter_start_and_grab_f2.c. */
/* Runs the 5-step leaping grab-and-swallow sequence in motions 0x19..0x1C.

   How the games differ: File 2 has its own, not turned into C yet.

   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 6 leaping swallow)
void GammaHunter_GrabSwallowJump(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x19, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        ofs = D_006D6340;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        t->timer1 = 4;
        break;
    case 1:
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x1C, 10.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x1B, 0.0f);
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2] = 2;
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x1A, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 7);
        }
        break;
    }
    if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
        t->timer0 = 180 / gFrameStep;
    }
}

#ifdef VERSION_F1
/* Action 2, step 2. Traces wall clearance behind its target, pulls into alignment over 5 ticks in motion 0x11, then
   retreats into the water in motion 0x12 before resuming action 1 or 3 by health.

   How the games differ: File 2 has its own, not turned into C yet.

   Where it sits: action 2 (GammaHunter_Attack), step 2 in File 1, and row 2 of D_00718440, step 2 in File 2.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_StepSwallowPull(Thing *t) {
    GammaPullView *gh = (GammaPullView *)t;
    Thing *target = t->target;
    f32 hitPos[3];
    f32 normal1[4];
    f32 probe[4];
    f32 normal2[4];
    union {
        Vec3 v;
        f32 q[4];
    } ofs;
    s32 hitFlags;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x11, 18.0f);
        if (Grid_ShortenSegment(
                t->pos, target->pos, hitPos, normal1, -1, 0, &hitFlags) == 0) {
            return;
        }
        Vec3_Scale(probe, normal1, 200.0f);
        Vec3_Add(probe, probe, target->pos);
        if (Grid_ShortenSegment(
                target->pos, probe, hitPos, normal2, -1, 0, &hitFlags) == 0) {
            return;
        }
        Vec3_Scale(probe, normal1, 50.0f);
        gh->pullVel[0] = (hitPos[0] + probe[0] - t->pos[0]) / 5.0f;
        gh->pullVel[2] = (hitPos[2] + probe[2] - t->pos[2]) / 5.0f;
        t->timer1 = 5;
        break;
    case 1:
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        if (--t->timer1 >= 0) {
            t->pos[0] += gh->pullVel[0];
            t->pos[2] += gh->pullVel[2];
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 16 / gFrameStep;
        ofs.v = D_006D6320;
        flvecRotY(&ofs.v.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        gh->pullVel[0] = ofs.v.x / (f32)t->timer1;
        gh->pullVel[2] = ofs.v.z / (f32)t->timer1;
        gh->pullVel[1] = (t->waterY - 135.0f - t->pos[1]) / (f32)t->timer1;
        GammaHunter_PlayMotion(t, 0x12, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GammaHunter_StartAction(t, 1, 3);
            } else {
                GammaHunter_StartAction(t, 3, 2);
            }
        }
        if (--t->timer1 >= 0) {
            Vec3_Add(t->pos, t->pos, gh->pullVel);
        }
        break;
    }
}
#endif

/* Applies incoming hit damage, hit-quadrant flag, sound, target rebind, and recoil or knockback slot state to the
   gamma hunter.
   Called by GammaHunter_Update.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 GammaHunter_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    t->hitWhere = ((u32)(u16)(Enemy_GetPlayerAngleFromFacing(t, (s8)hit->kind) + 0x4000)) >> 15;
    gHitEffects[t->hitKind](t, 0x17);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)hit);
    }
    res = Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    if (res != 0) {
        t->hitStrength = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->hp > 0) {
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
    }
    act0 = t->act[0];
    if (act0 == GAMMA_HUNTER_ACT_ATTACK) {
        t->contactFlags |= 1;
        if (t->act[1] == 2 || t->act[1] == 4 || t->act[1] == 6) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                t->grabAnswer = 6;
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->act[1] == 0) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 3;
        } else {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = t->hitStrength;
        }
    } else if (act0 == GAMMA_HUNTER_ACT_HURT) {
        if (res != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (act0 == GAMMA_HUNTER_ACT_DOWN) {
        if (res == 1 && (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6)) {
            t->act[0] = GAMMA_HUNTER_ACT_DOWN;
            t->act[1] += 2;
        } else if (res == 1 && (t->act[1] == 1 || t->act[1] == 4 || t->act[1] == 7)) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (t->act[1] == 6 || t->act[1] == 7) {
        t->act[0] = GAMMA_HUNTER_ACT_HURT;
        t->act[1] = 3;
    } else {
        t->act[0] = GAMMA_HUNTER_ACT_HURT;
        t->act[1] = t->hitStrength;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

#ifdef VERSION_F2
/* File 2's gamma hunter takes a hit: as in File 1, with one way out for a knock and a reaction timer by where it was
   hit and how it lies.
   File 2 only. */
u8 GammaHunter_TakeHitF2(Thing *t) {
    s32 res;
    s32 knocked = 0;
    u8 step;
    s8 back;
    Thing *hit;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    t->hitWhere = ((u32)(u16)(Enemy_GetPlayerAngleFromFacing(t, (s8)hit->kind) + 0x4000)) >> 15;
    gHitEffects[t->hitKind](t, 0x17);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)hit);
    }
    res = (s8)Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    if (res != 0) {
        t->hitStrength = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->hp > 0) {
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
    }
    if (t->act[0] == GAMMA_HUNTER_ACT_ATTACK) {
        t->contactFlags |= 1;
        if (t->act[1] == 2 || t->act[1] == 4 || t->act[1] == 6) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                t->grabAnswer = 6;
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_249778, (Knock *)t->unkCD8);
            knocked = 1;
        } else if (t->act[1] == 0) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 3;
        } else {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = t->hitStrength;
        }
    } else if (t->act[0] == GAMMA_HUNTER_ACT_HURT) {
        if (res != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_249778, (Knock *)t->unkCD8);
            knocked = 1;
        }
    } else if (t->act[0] == GAMMA_HUNTER_ACT_DOWN) {
        if (res == 1) {
            if (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6) {
                t->act[0] = GAMMA_HUNTER_ACT_DOWN;
                t->act[1] += 2;
            } else if (t->act[1] == 1 || t->act[1] == 4 || t->act[1] == 7) {
                t->act[0] = GAMMA_HUNTER_ACT_HURT;
                t->act[1] = 2;
            } else {
                Knockback_StartRandomPair(D_249778, (Knock *)t->unkCD8);
                knocked = 1;
            }
        } else {
            Knockback_StartRandomPair(D_249778, (Knock *)t->unkCD8);
            knocked = 1;
        }
    } else if (t->act[1] == 6) {
        t->act[0] = GAMMA_HUNTER_ACT_HURT;
        t->act[1] = 3;
    } else {
        t->act[0] = GAMMA_HUNTER_ACT_HURT;
        t->act[1] = t->hitStrength;
    }
    back = knocked;
    if (back == 0) {
        t->act[2] = 0;
        t->act[3] = 0;
    }
    if (res == 1 || (res == 2 && gEnemySetTimer[t->set] != 0xFF)) {
        if (t->inWater != 0) {
            if (res == 1) {
                step = 8;
            } else {
                step = 6;
            }
        } else if (t->act[0] == GAMMA_HUNTER_ACT_HURT) {
            if (t->act[1] == 3) {
                if (res == 1) {
                    step = 2;
                } else {
                    step = 0;
                }
            } else if (t->hitWhere == 0) {
                if (res == 1) {
                    step = 2;
                } else {
                    step = 0;
                }
            } else {
                if (res == 1) {
                    step = 5;
                } else {
                    step = 3;
                }
            }
        } else if (t->act[0] == GAMMA_HUNTER_ACT_DOWN) {
            if (t->act[1] < 3) {
                if (res == 1) {
                    step = 2;
                } else {
                    step = 0;
                }
            } else {
                if (res == 1) {
                    step = 5;
                } else {
                    step = 3;
                }
            }
        }
        Enemy_StartReactionTimerAtStep(t, step);
    }
    return (u8)(back + 1);
}
#endif
