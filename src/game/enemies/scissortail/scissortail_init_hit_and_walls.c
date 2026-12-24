/* BOTH GAMES | game > enemies > scissortail > scissortail_init_hit_and_walls.c */
/* The scissortail starting up, taking a hit, turning from a wall and testing a sideways step. */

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
/* Action 0 of the scissortail: sets up its model matrix, collision spheres, wall or floor posture, and starting
   action (hidden in action 5, dead in action 4, or active in action 1).
   File 1 only. */
void Scissortail_Init(Thing *enemy) {
    ScissortailSurfaceView *t = (ScissortailSurfaceView *)enemy;
    u8 floorKind;

    Mtx_SetAngles(t->e.rot[0], t->e.rot[1], t->e.rot[2], (Mat44 *)t->e.mtx);
    t->e.visible = 1;
    t->shadowReady = 1;
    t->drawAlpha = 1.0f;
    t->routeDone = 0;
    t->e.motion = -1;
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
    t->e.enemyFlags |= 4;
    t->e.enemyFlags |= 0x201;
    t->e.collMask = 0x20FFFF;
    t->floorFlags = 0;
    t->shadowKind = 3;
    t->shadowAlpha = 0x19;
    t->recoilFlag = 0;
    t->extraFlag = 0;
    t->e.chaseRange = 180.0f;
    t->farRange = 700.0f;
    memset(t->e.prevAct, 0, 4);
    memset(t->timersClear, 0, 8);
    t->curItem = 0;
    t->e.timer3 = 600 / gFrameStep;
    if (gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 0x12) {
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[3];
        t->e.enemyFlags &= ~0xC0;
        t->e.hasGoal = 1;
    } else {
        t->e.enemyFlags |= 0xC0;
        t->e.hasGoal = 0;
    }
    t->e.turnSpeed = 0x16C;
    t->e.turnSpeed2 = 0x2D8;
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
/* Answers a hit on the scissortail: notes the attacker, plays the hit effect and sound and applies the damage (a kill
   or a knockdown marks its enemy set). By its action it then starts a hurt (action 3) or a knockback. Returns 0 when a
   grab hit does nothing, 1 when it starts a new action and 2 when it starts a knockback.
   File 1 only. */
s32 Scissortail_TakeHit(Thing *t) {
    Thing *src;
    s8 resp;

    src = Enemy_FindAttacker(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        src->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 0x24);
    request_spatial_actor_sound_bank12((DrawObjFull *)t, 6, 0);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)src);
    }
    resp = Enemy_ApplyHitDamage(t, src, 1000);
    if (resp == 1) {
        gEnemySetsDead[t->set * 0x60] = 1;
    } else if (resp == 2) {
        gEnemySetsDead[t->set * 0x60] = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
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
                Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
                return 2;
            }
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
    } else if (t->act[0] == SCISSORTAIL_ACT_RUN_HURT_ACTION) {
        if (resp != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->padBA3 + 2;
        } else {
            Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (t->act[0] == SCISSORTAIL_ACT_RUN_DOWN_ACTION) {
        if (resp == 1 && t->act[1] == 1) {
            t->act[0] = SCISSORTAIL_ACT_RUN_HURT_ACTION;
            t->act[1] = t->padBA3 + 2;
        } else {
            Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
            return 2;
        }
    } else {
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

#ifdef VERSION_F2
/* Picks act[3], the variant of the current action and step: at random for most, by which side its target is on for
   action 1 step 9, by the distance to its target for action 2 step 1, and by its motion when hurt.
   File 2 has no action 1 step 9.
   File 2 only. */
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
            /* match: motions 3 and 4 as one range; three plain tests, or 3 to 5, compile another way. */
            if ((u32)(t->motion - 3) <= 1 || t->motion == 5) {
                t->act[3] = random_number(1) % 3;
            }
            break;
#ifndef VERSION_F2
        case 9: /* File 2 has no action 1 step 9 */
            if (t->targetAngle > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
#endif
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

/* Probes a sideways segment on the scissortail's surface; when the probe drops below its floor height or misses a
   supporting surface, starts a turn or retreat step and returns 1.
   Both games. */
s32 Scissortail_CanStepSideways(Thing *t, s16 yaw, s8 side, f32 *normal) {
    s32 kind;
    Vec3 dir = D_006DE7C0;
    Vec3 end;
    Vec3 hit;
    Vec3 nrm;
    f32 m[16];
    s16 turn;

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
