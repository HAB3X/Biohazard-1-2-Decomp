/* BOTH GAMES | game > enemies > tentacle tip > shared_actions.c */
/* Shared leap, cling-and-bite, fatal-recoil and drop-into-the-room actions for the Tentacle Tip (type 55). */
// cc: mwcps2-3.0b52-030722 -O4,s -str readonly

#include "tentacle_tip.h"
#include "caterpillar_init_f1.h"
#include "enums/act_tentacle_tip.h"
#include "enums/actor_type.h"

/* Plays windup motion 5, launches in motion 6, claims an attachment node on contact, and lands.
   Both games. */
// src: BEHAVIOUR (action 2, step 0 leap attack)
void TentacleTip_LeapAtTarget(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        TentacleTip_SelectMotion(t, 5, 0.0f);
        t->unkC40 = (f32)t->timer1 / 120.0f;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->timer3 = 0;
        TentacleTip_SelectMotion(t, 6, 0.0f);
        t->collMask2 = VER(0x848, 0x48);
        break;
    case 3:
        t->noFloor = 1; /* it is not put on the floor */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            TentacleTip_StartActionSavingOld(t, 1, 3);
            t->collMask2 = 0;
        } else {
            if (t->timer3 == 0 && t->motionTracks[0].frame >= 20.0f) {
                t->timer3 = 1;
                t->contactFlags &= ~1;
                Sound_StartFromBank((SndOwner *)t, 0x40, 1);
            } else if (t->motionTracks[0].frame >= 20.0f &&
                       (s8)Enemy_HasTouchedCharacter(t) != 0) {
                if (TentacleTip_PickAttachNode(t) != 0) {
                    t->contactFlags |= 1;
                    TentacleTip_StartActionSavingOld(t, 2, 1);
                    t->collMask2 = 0;
                }
            } else if (t->motionTracks[0].frame == 50.0f) {
                tt->fallVel[1] = t->rootMove[1];
                t->accel[1] = (u32)gFrameStep;
            } else if (t->motionTracks[0].frame > 50.0f && t->pos[1] - t->floorY > 5.0f) {
                tt->fallVel[1] -= t->accel[1];
                t->pos[1] += tt->fallVel[1];
            }
        }
        if (t->inWater == 0 && t->pos[1] + t->rootMove[1] < t->floorY) {
            t->contactFlags |= 1;
            t->noFloor = 0;
        }
        break;
    }
}

/* Clings to the target node across 6 sub-steps, dealing periodic bite hits until released.
   Both games. */
// src: BEHAVIOUR (action 2, step 1 cling and bite)
void TentacleTip_ClingAndBite(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Thing *target = t->target;
    f32 h;

    if (target == NULL) {
        return;
    }
    if (t->act[2] < 2) {
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        t->noHitTimer = 0xFF; /* nothing can hit it */
    }
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        TentacleTip_SelectMotion(t, 7, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->timer1 = 10;
        t->timer0 = 60;
        tt->attachPlayer = (t->act[3] >> 4) & 0xF;
        tt->attachNode = t->act[3] & 0xF;
        if (TentacleTip_FollowAttachNode(t) == 0) {
            t->act[2] = 2;
        }
        break;
    case 1:
        if ((u8)Char_CannotBeDisturbed(
                (DrawObjFull *)target) != 0 ||
            test_actor_target_floor_bit_clear(t) == 0) {
            t->act[2]++; /* on to the next piece */
        } else if (target->motionKind == 0xA0 || target->motionKind == 0xB0) {
            t->act[2]++; /* on to the next piece */
        } else if (t->timer0 < 0) {
            t->act[2]++; /* on to the next piece */
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                t->act[2]++; /* on to the next piece */
            } else if (t->timer1 % 5 == 0) {
                t->contactFlags &= ~1;
                Sound_StartFromBank((SndOwner *)t, 0x41, 1);
            }
        }
        t->timer0 -=
            Player_MashReductionThisFrame((DrawObjFull *)target);
        TentacleTip_FollowAttachNode(t);
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->rot[0] = 0;
        TentacleTip_SelectMotion(t, 8, 0.0f);
        t->contactFlags |= 1;
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - t->floorY;
        if (h <= 0.001f) {
            h = 0.001f;
        }
        TentacleTip_StartJumpOrFall(t, h, 0.0f);
        if (t->timer1 > 0) {
            f32 r = 20.0f;

            r /= (u32)gFrameStep;
            t->unkC40 = r / t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        tt->attachPlayer = 0;
        tt->attachNode = 0;
        break;
    case 3:
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->pos[1] = t->floorY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40) > 0) {
            if (t->hp > 0) {
                t->act[2]++; /* on to the next piece */
            } else {
                TentacleTip_StartActionSavingOld(t, 4, 3);
            }
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        t->rot[1] += -0x8000;
        TentacleTip_SelectMotion(t, 9, 0.0f);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(t, 1, 3);
        }
        break;
    }
}

/* Launches away from t->partner in motion 0xC, falls to the floor, and finishes dying in motion 0xD.
   Both games. */
// src: BEHAVIOUR (action 3 recoil and death)
void TentacleTip_RecoilAndDie(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Vec3 dir = {0.0f, 0.0f, 0.0f};
    Thing *src = t->partner;
    f32 len;
    f32 h;

    if (src == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)src->kind);
        TentacleTip_SelectMotion(t, 0xC, 0.0f);
        PointToPoint(&dir.x, t->pos, src->pos);
        len = flvecCalcLength(&dir.x);
        if (len > 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, 10.0f / len);
        }
        *(Vec3 *)tt->fallVel = dir;
        h = t->pos[1] - t->floorY;
        if (h <= 0.001f) {
            h = 0.001f;
        }
        TentacleTip_StartJumpOrFall(t, h, 0.0f);
        if (t->timer1 > 0) {
            t->unkC40 = t->motionTracks[0].endFrame / (f32)t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        Enemy_ForgetTargets(t);
        t->hp = 0; /* no health left */
        break;
    case 1:
        t->noFloor = 1; /* it is not put on the floor */
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
        } else if (t->pos[1] < t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40); /* move the animation on by one frame */
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        TentacleTip_SelectMotion(t, 0xD, 0.0f);
        spawn_linked_effects_72_73_74((DrawObjFull *)t);
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xC, 0);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(t, 4, 3);
        }
        break;
    }
}

extern s8 gCharacterCount;                   /* how many players */

/* Makes the nearest visible player in its room with status 2 its target and returns 1, or 0 when there is
   none.
   Both games. */
u8 TentacleTip_PickNearestPlayer(Thing *t) {
    u8 found = 0;
    s8 i;
    s8 best = -1;
    f32 bestDist = 10000;
    DrawObjFull *p = gPlayers;

    for (i = 0; i < gCharacterCount; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->room == t->room &&
            (p->status & 2)) {
            f32 d = flvecCalcDistance(t->pos, p->pos);

            if (d < bestDist) {
                bestDist = d;
                best = i;
            }
        }
    }
    if (best >= 0) {
        t->target = &gPlayers[best];
        t->targetIsNpc = 0;
        t->targetIndex = best;
        t->interest[0][best] = 0x1FFF;
        found = 1;
    }
    return found;
}

/* Restores full health, drops into the room in motion 0xF, lands in motion 0x10, clears its set's respawn byte, and
   enters a random idle step of action 1.
   Both games. */
void TentacleTip_DropAndEnterRoom(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    f32 h;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->hp = t->maxHp;
#ifdef VERSION_F2
        Enemy_SendChangedMessage(t, 8);
        t->knockDown = 0;
#endif
        gEnemySets[t->set].unk45 = 0;
        TentacleTip_SelectMotion(t, 0xF, 0.0f);
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - (14.8f + t->floorY);
        if (h <= 0.001f) {
            h = 0.001f;
        }
        TentacleTip_StartJumpOrFall(t, h, 1.0f);
        if (t->timer1 > 0) {
            f32 r = 16.0f;

            r /= (u32)gFrameStep;
            t->unkC40 = r / t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        break;
    case 1:
        tt->fallVel[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            TentacleTip_SelectMotion(t, 0x10, 0.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40); /* move the animation on by one frame */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Enemy_StartRandomAction1Step(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Picks the nearest unoccupied gTentacleAttachNodes attachment node on t->target and claims it.
   File 1 only. */
// src: BEHAVIOUR (attachment node selection)
s8 TentacleTip_PickAttachNode(Thing *t) {
    s8 found = 0;
    s8 i;
    s8 best = -1;
    u8 taken = 0;
    Thing *target = t->target;
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Thing *other;
    f32 bestDist = (f32)10000;
    s16 relYaw;
    s8 first;
    s8 last;
    Vec3 worldPos;
    f32 dist;

    if (target == NULL) {
        return 0;
    }
#ifdef VERSION_F2
    /* File 2: only a player that may be disturbed. */
    if (target->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
#endif
    if (test_actor_target_floor_bit_clear(t) == 0) {
        return 0;
    }
#ifdef VERSION_F2
    if ((u8)Char_CannotBeDisturbed((Character *)target)) {
        return 0;
    }
#endif
    for (other = gEnemyList; other != NULL; other = other->next) {
        /* @bug: checks t->act[1] == 1 instead of other->act[1] == 1 when scanning other tentacle tips. */
        if (other != t && other->active != 0 && other->visible != 0 && other->kind == 0x37 &&
            other->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION && t->act[1] == 1 &&
            ((TentacleTipActor *)other)->attachPlayer - 1 == target->kind) {
            taken |= (u8)(1 << ((TentacleTipActor *)other)->attachNode);
        }
    }
    relYaw = target->rot[1] - t->rot[1];
    if (relYaw >= -0x4000 && relYaw <= 0x4000) {
        first = 3;
        if (target->inWater != 0) {
            last = 5;
        } else {
            last = 9;
        }
    } else {
        first = 0;
        last = 2;
    }
    for (i = first; i <= last; i++) {
        if (!(taken & (1 << i))) {
            TentacleAttachNode *node = &gTentacleAttachNodes[i];

            worldPos = node->offset;
            flvecRotY(&worldPos.x, kTwoPi * (s32)(u16)target->rot[1] / 65536.0f);
            Vec3_Add(&worldPos.x, &worldPos.x, ((TentacleModelView *)target->model)->bones[node->bone]->world[3]);
            dist = flvecCalcDistance(t->pos, &worldPos.x);
            if (bestDist > dist) {
                best = i;
                bestDist = dist;
            }
        }
    }
    if (best >= 0) {
        found = 1;
        tt->attachPlayer = target->kind + 1;
        tt->attachNode = best;
    }
    return found;
}
