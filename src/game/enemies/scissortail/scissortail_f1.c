/* FILE 1 ONLY | game > enemies > scissortail > scissortail_f1.c */
/* Scissortail (type 36).

   t->unkBA3 says how it is aligned: 0 upright on the floor, 1 or 2 to the normal of the surface it clings to.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "enemy_knock.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_steps_f2.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "actor_motion_step.h"
#include "partner_ai_talking.h"
#include "shared_decls.h"
#include "enemy_splash.h"
#include "gamma_hunter.h"
#include "neptune_shark.h"
#include "regis_licker.h"
#include "game_enemies_scissortail_decls.h"
#include "game_enemies_scissortail_file_types.h"
#include "enums/act_scissortail.h"

/* Four angles copied as one value. */
typedef struct {
    s16 v[4];
} Angles;

/* A kind of weapon (0x44 bytes): its flags. */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;


/* The scissortail's own two bytes: the probe point it has reached, and whether it has one. */
typedef struct {
    u8 pad0[0xD2E];
    u8 unkD2E;
    u8 unkD2F;
} ProbeView;

extern ActionWeaponRow gWeapons[];
extern f32 D_00239D7C;
extern f32 D_006DE6C0[];

void accumulate_aligned_root_translation(Thing *t);
void Enemy_RunKnockbacks();
void Scissortail_BuildMatrixAndMove(Thing *t);
void Scissortail_PitchToSlope(Thing *t);
s16 heading_to_target_aligned(void *v, f32 *target);
s8 Item_UseOne(s32 item, DrawObjFull *o);
void Char_TidyItems(DrawObjFull *o);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
s32 get_first_room_owner(s32 room);
RelocDescriptor *Epp_LookUpRespawnPoint(u16 a, u16 b, u16 slot);
void Scissortail_ReactToTarget(Thing *t);
void Scissortail_ChooseTargetAction(Thing *t);
s32 Grid_ShortenSegment(const f32 *from,
                                                                                           const f32 *to,
                                                                                           f32 *hit, f32 *normal,
                                                                                                   s32 mask,
                                                                                           s32 b, s32 *kind);

/* The scissortail's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of
   its current action, moves it and keeps it above the floor. Outside scenario 6 a live one of variant 0 also has bones
   41 and 42 scaled.
   Where it sits: row 19 of D_006D7110.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_Update(Thing *t) {
    DrawObjFull *target;
    s32 r;
    s32 step;
    f32 lowest;

    *(f32 *)&t->unkD1C[0xC] = t->floorY;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Angles *)t->prevRot = *(Angles *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = heading_to_target_aligned(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        r = Scissortail_TakeHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                Scissortail_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0 || t->unkC37 != 0) {
        t->enemyFlags |= 0x301;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006DE5C0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        accumulate_aligned_root_translation(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    if (t->unkC37 != 0) {
        t->shadow = 0;
    } else {
        t->shadow = 1;
    }
    Scissortail_PitchToSlope(t);
    Scissortail_KeepHidden(t);
    if (t->posture == 1) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, D_006DE6A8, t->unkCD8);
    if (t->posture != 0) {
        t->noFloor = 1; /* it is not put on the floor */
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: steps 6 and 7, and 10
       and 11, as ranges; plain tests compile another way. */
    if (t->act[0] == SCISSORTAIL_ACT_RUN_MOVE_ACTION &&
        (t->act[1] == 2 || (u32)(t->act[1] - 6) <= 1 || (u32)(t->act[1] - 0xA) <= 1 || t->act[1] == 0x10) &&
        t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            Scissortail_StepOntoWall(t);
            break;
        case 1:
            Scissortail_FollowSurfaceEdge(t);
            break;
        }
    }
    if (t->act[1] != 0xF) {
        step = t->posture;
        if (step != 2) {
            if (step == 1) {
                lowest = *(f32 *)&t->unkD1C[0xC] + 50.0f * t->scale[2];
                if (t->pos[1] < lowest) {
                    t->pos[1] = lowest;
                }
            }
            Scissortail_BuildMatrixAndMove(t);
        }
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
    if (gOptionsScenario[0] != 6 && t->hp > 0 && t->def == 0) {
        flmatScale33(((FlBone **)t->model->blockTable)[41]->local[0], D_00239E34);
        flmatScale33(((FlBone **)t->model->blockTable)[42]->local[0], D_00239E34);
    }
}

/* Fades it out over a second, with sound 0x11; then starts action 5 step 6 (Scissortail_Respawn), notes 7 in its enemy
   set and tells the others.
   Runs every frame it is in action 4 (Scissortail_RunDownAction), step 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_FadeOut(Thing *t) {
    s32 fade;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = *(s16 *)t->unkC = 0x3C / gFrameStep;
        request_spatial_actor_sound_bank12(t, 0x11, 0);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            Scissortail_SetAction(t, 5, 6);
            t->unkC2B = 7;
            gEnemySets[t->set].hiddenStep = 7;
            Enemy_SendChangedMessage(t, 0x32);
        } else {
            fade = t->timer1 * 0xFF / *(s16 *)t->unkC;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = fade;
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 0.0f); /* move the animation on by one frame */
}

/* Hides it with full health, then, once gEnemySetTimer has no entry for its set, puts it at its respawn point (number
   0xBB5) and starts the step of action 5 that point's kind asks for.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 6.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_Respawn(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    RelocDescriptor *desc;
    s8 state;

    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->hp = t->maxHp;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        Enemy_StartReactionTimer(t);
        v->unkD2F = 0;
        v->unkD2E = 0;
        break;
    case 1:
        if (gEnemySetTimer[t->set] == 0xFF) {
            desc = Epp_LookUpRespawnPoint(gOptions.room,
                                                                                      gOptions.roomVariant,
                                                                                              t->params[9]);
            if (desc != NULL) {
                t->pos[0] = desc->pos[0];
                t->pos[1] = desc->pos[1];
                t->pos[2] = desc->pos[2];
                t->rot[1] = desc->yaw;
                switch (desc->kind) {
                case 2:
                    Scissortail_SetAction(t, 5, 7);
                    break;
                case 4:
                    Scissortail_SetAction(t, 5, 8);
                    break;
                default:
                    t->act[2]++; /* on to the next piece */
                    break;
                }
                if (t->act[0] == SCISSORTAIL_ACT_RUN_RETURN_ACTION) {
                    state = t->act[1] + 1;
                    t->unkC2B = state;
                    gEnemySets[t->set].hiddenStep = state;
                    Enemy_SendChangedMessage(t, 0x32);
                }
            } else {
                t->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        break;
    }
}

/* Picks the next action from what it can do to its target: come closer, wait near it or attack, at random for some of
   the answers. Returns the answer, 0 with no target.
   Called by Scissortail_ReactToTarget.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scissortail_ChooseActionFromResponse(Thing *t) {
    DrawObjFull *target = t->target;
    s32 code;

    if (target == NULL) {
        return 0;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x2AA8, 0x19,
                                                                                        ((DrawObjFull *)t)->walkScale);
    switch (code) {
    case 1:
        t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
        if ((random_number(1) & 0xF) < 0xA) {
            t->act[1] = 6;
        } else {
            t->act[1] = 7;
        }
        break;
    case 2:
        t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
        t->act[1] = 9;
        break;
    case 3:
        if ((random_number(1) & 0xF) < 0xA && !(target->status & 0x02000000) && t->prevAct[0] != 2) {
            Scissortail_ChooseTargetAction(t);
        } else if (t->targetDist <= t->chaseRange) {
            t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
            t->act[1] = 5;
        } else {
            t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
            t->act[1] = 4;
        }
        break;
    case 4:
        Scissortail_ChooseTargetAction(t);
        break;
    default:
        t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
        t->act[1] = 4;
        break;
    }
    return code;
}

/* On the floor with byte 0xC38 set, one that is ours to run sometimes goes into hiding (action 1, step 13,
   Scissortail_GoIntoHiding): 4, 8, 20 or 80 times in 100, more often the less health it has left. Otherwise it picks
   what to do about its target.
   Called by Scissortail_ChooseAfterReaction and Scissortail_GetUp.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_MaybeHide(Thing *t) {
    f32 ratio;
    u16 chance;

    if (gGame.playerNo == get_first_room_owner(t->room) && t->pickup != 0 && t->posture == 0) {
        ratio = (f32)t->hp / (f32)t->maxHp;
        if (ratio >= D_00239D80) {
            chance = 4;
        } else if (ratio >= D_00239D14) {
            chance = 8;
        } else if (ratio >= D_00239D7C) {
            chance = 0x14;
        } else {
            chance = 0x50;
        }
        if ((random_number(1) % 100) < chance) {
            Scissortail_SetAction(t, 1, 0xD);
            if (t->motion == 0x1E || t->motion == 0x1F) {
                t->act[2] = 2;
            }
            return;
        }
    }
    Scissortail_ReactToTarget(t);
}

/* Picks act[3], the variant of the current action and step: at random for most, by which side its target is on for
   action 1 step 9, by the distance to its target for action 2 step 1, and by its motion when hurt.
   Called by Scissortail_SetStepTimers.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_PickVariant(Thing *t) {
    if (t->act[0] == SCISSORTAIL_ACT_RUN_MOVE_ACTION) {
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
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: motions 3 and 4
               as one range; three plain tests, or 3 to 5, compile another way. */
            if ((u32)(t->motion - 3) <= 1 || t->motion == 5) {
                t->act[3] = random_number(1) % 3;
            }
            break;
        case 9:
            if (t->targetAngle > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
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
    } else if (t->act[0] == SCISSORTAIL_ACT_RUN_HURT_ACTION && t->act[1] == 0) {
        if (t->motion >= 3 && t->motion < 6) {
            t->act[3] = (random_number(1) & 1) + 2;
        } else {
            t->act[3] = random_number(1) & 1;
        }
    } else if (t->act[0] == SCISSORTAIL_ACT_RUN_DOWN_ACTION && t->act[1] == 3) {
        t->act[3] = random_number(1) & 7;
    }
}

/* Looks for a wall a quarter turn to one side of yaw. When there is one it starts step 8 of action 1 (from steps 4 to
   8) or step 3, turning to the other side, and returns 1.
   Called by Scissortail_FollowSurfaceEdge.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scissortail_CheckSideWall(Thing *t, s16 yaw, s8 side) {
    s32 kind;
    Vec3 dir = D_006DE7B0;
    f32 hit[3];
    f32 normal[3];
    s32 angle;

    Vec3_Scale(&dir.x, &dir.x, t->scale[2]);
    if (side == 0) {
        angle = (s16)(yaw + 0x4000);
    } else {
        angle = (s16)(yaw - 0x4000);
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the angle is narrowed to
       16 bits here as well, both signed and unsigned. */
    flvecRotY(&dir.x, kTwoPi * (f32)(s32)(u16)(s16)angle / 65536.0f);
    Vec3_Add(&dir.x, &dir.x, t->pos);
    if (Grid_ShortenSegment(t->pos, &dir.x, hit,
                                                                                               normal, 0x20FFFF, 0,
                                                                                          &kind) != 0) {
        if (t->act[1] >= 4 && t->act[1] < 9) {
            Scissortail_SetAction(t, 1, 8);
        } else {
            Scissortail_SetAction(t, 1, 3);
            t->act[3] = side ^ 1;
        }
        return 1;
    }
    return 0;
}

/* When it has reached a probe point, starts action 1 at step 18 (within 100 of the point) or 17 and returns 1.
   Called by Scissortail_StartIdle.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scissortail_StartProbeStep(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    f32 dx;
    f32 dz;
    u8 idx;

    /* Written this way so it rebuilds the original exactly; the game plays the same. match: idx * 4 + idx * 2 (a
       probe point is six floats); idx * 6 and an array of structs multiply another way. */
    if (v->unkD2F != 0) {
        idx = v->unkD2E;
        dx = D_006DE6C0[idx * 4 + idx * 2] - t->pos[0];
        dz = D_006DE6C8[idx * 4 + idx * 2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
            Scissortail_SetAction(t, 1, 0x12);
        } else {
            Scissortail_SetAction(t, 1, 0x11);
        }
        return 1;
    }
    return 0;
}

/* Character o uses an item. Counts the use for our own player's results; a use with result 0 only sounds, and result 2
   uses the held item up, which empties the hand. Returns the result.
   Called by Char_UpdateHeldItem.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 apply_item_use_result(DrawObjFull *o, s32 item) {
    s32 result;
    u8 *held = &o->handItem;

    if ((u8)item == 0) {
        return 0;
    }
    result = Item_UseOne(item, o);
    if (is_locally_controlled_actor(o) == 1 && result != 0) {
        D_00389695[0] = 1;
        if (gWeapons[(u16)o->weaponKind].flags & 0x10) {
            D_0038965C[0]++;
        }
    }
    switch ((s8)result) {
    case 0:
        request_actor_sound_or_class1_remap(o, 1);
        break;
    case 1:
        break;
    case 2:
        Char_TakeOutItem(o, *held);
        *held = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        break;
    case 3:
        break;
    }
    return result;
}

void Quat_AlignToAxis(void *quat, void *normal, s32 mode);
void Scissortail_BuildMatrixAndMove(Thing *t);

/* Turns it to the surface it clings to (its normal at 0xD00, the quaternion at 0xD18) and rebuilds its matrix. In
   action 1 step 15 the matrix's place is set from its position first.
   Called by Enemy_AlignToFloorByType.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_AlignToSurfaceAndMove(Thing *t) {
    if (t->act[0] == SCISSORTAIL_ACT_RUN_MOVE_ACTION && t->act[1] == 15) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    Quat_AlignToAxis((u8 *)t + 0xD18, (u8 *)t + 0xD00, (s8)t->posture);
    Scissortail_BuildMatrixAndMove(t);
}
