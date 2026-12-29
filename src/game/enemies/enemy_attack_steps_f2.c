// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_attack_steps_f2.c */
/* Steps of File 2's enemies that attack or follow a target: types 16, 18, 32, 41 and 45, the dog and the zombie. */

#include "common.h"
#include "enemy_attack_steps_f2.h"

/* The row of attack chances: 0 within 150 units, else 1.
   File 2 only. */
static inline u8 Enemy_PickRow(ActorF2 *o) {
    if (o->targetDist > 150.0f) {
        return 1;
    }
    return 0;
}

/* Holds its target while it is in motion kind 0xB0, with sound 9 at times; lets go 2.5 seconds after it got free.
   Runs as entry 2 of the table that Enemy16_RunAttackAction reads. */
void Enemy16_StepHoldTarget(ActorF2 *o) {
    ActorF2 *who = o->target;

    if (who == NULL) {
        return;
    }
    o->moveFlags |= 0x24;
    o->enemyFlags |= 0x2000;
    o->skipRootMotion = 1;
    switch (o->act[2]) {
    case 0:
        if (who->motionKind != 0xB0) {
            Enemy16_ChooseStep(o);
        } else {
            o->act[2]++;
            o->timer1 = 14 / gFrameStep;
            o->unkBBB = 1;
        }
        break;
    case 1:
        if (o->grabAnswer == 4 || who->motionKind != 0xB0) {
            o->act[2]++;
            o->timer1 = 150 / gFrameStep;
            if (who->hp < 2) {
                request_spatial_actor_sound_bank12(o, 2, 0);
            }
        } else if (who->motionId == 2) {
            if (--o->timer1 <= 0) {
                o->timer1 = 66 / gFrameStep;
                request_spatial_actor_sound_bank12(o, 9, 0);
            }
        }
        break;
    case 2:
        if (--o->timer1 < 0) {
            Enemy16_SetAction(o, 1, 6);
        }
        break;
    }
}

/* Chooses the next step of type 18: one of three attacks at random when it may reach its target, else by how far the
   target is, to the side and up or down.
   Runs as entry 1 of the table that hand_actor_over_to_target reads. */
void Enemy18_PickStepByDistance(ActorF2 *o, ActorF2 *who) {
    s16 r;

    if (Enemy_NoticesCharacter(o, who, 0x8000, 0x11, o->chaseRange) != 0) {
        r = random_number(1) % 8;
        if (r <= 0) {
            o->act[0] = 2;
            o->act[1] = 2;
        } else if (r <= 5) {
            o->act[0] = 2;
            o->act[1] = 3;
        } else {
            o->act[0] = 2;
            o->act[1] = 4;
        }
    } else if (o->targetAngle < -0x4000 || o->targetAngle > 0x4000) {
        o->act[0] = 1;
        o->act[1] = 4;
    } else if (o->targetDist < o->unkBD8) {
        if (flAbs(who->pos[1] - o->pos[1]) > 25.0f) {
            o->act[0] = 1;
            o->act[1] = 4;
        } else if (o->targetDist < o->chaseRange) {
            o->act[0] = 1;
            o->act[1] = 3;
        } else {
            o->act[0] = 1;
            o->act[1] = 5;
        }
    } else if (random_number(1) % 3 == 0) {
        o->act[0] = 1;
        o->act[1] = 6;
    } else {
        o->act[0] = 1;
        o->act[1] = 4;
    }
}

/* Plays motion 2 twice, then attacks with motion 0xD and its sounds.
   Runs as entry 0 of the table that Enemy32_RunAttackAction reads. */
void Enemy32_StepWindUpAttack(ActorF2 *o) {
    switch (o->act[2]) {
    case 2:
        o->motion = -1;
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 2, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        if (o->motion != 2) {
            request_spatial_actor_sound_bank12(o, 0x33, 0);
        }
        o->contactFlags &= 0xFE;
        Actor_ChangeMotionSlow((ActorD *)o, 0xD, 0.0f);
        Attack_StartFromList(o, 0x2C, 1);
        Attack_StartFromList(o, 0x2D, 1);
        Attack_StartFromList(o, 0x42, 1);
        Attack_StartFromList(o, 0x43, 1);
        Attack_StartFromList(o, 0x44, 1);
        Attack_StartFromList(o, 0x45, 1);
        break;
    case 5:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Enemy32_ChooseNextAction(o);
        }
        break;
    }
}

/* Turns towards a goal along the room's nav points and tells the others of each new point. Returns how far the goal is.
   Runs when Enemy32_StepGoToOpenSpot, Enemy32_StepWalkToPerch and Enemy32_StepWalkToSpot call it. */
f32 Enemy32_SteerAlongNav(ActorF2 *o, f32 *to, s32 going) {
    f32 dx = to[0] - o->pos[0];
    f32 dz = to[2] - o->pos[2];
    f32 far = Math_SafeSqrt(dx * dx + dz * dz);

    if (gNavNodeCount <= 0) {
        return far;
    }
    if (going == 0) {
        o->node = 0xFF;
        o->nextNode = Nav_NextPoint(o->goalPos, to, o->pos);
        if (o->nextNode != 0xFF) {
            Enemy_SendChangedMessage(o, 0x38);
        }
    } else {
        if (o->nextNode != 0xFF && o->node != o->nextNode) {
            dx = o->goalPos[0] - o->pos[0];
            dz = o->goalPos[2] - o->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
                o->node = o->nextNode;
                o->nextNode = Nav_NextPoint(o->goalPos, to, o->pos);
                if (o->nextNode != 0xFF) {
                    Enemy_SendChangedMessage(o, 0x38);
                }
            }
        } else {
            *(Vec3 *)o->goalPos = *(Vec3 *)to;
        }
        o->rot[1] += S16_ClampAbs(Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->turnSpeed);
    }
    return far;
}

/* Chooses an attack by chance for a target within 200 units, another row of chances within 150. Returns 0 when it is
   too far or may not attack.
   Runs when Enemy41_StepChase, Enemy41_StepStalk, Enemy41_StepWander and 2 more call it. */
s32 Enemy41_PickCloseAttack(ActorF2 *o) {
    u8 far;

    if (o->targetDist > 200.0f) {
        return 0;
    }
    if ((u8)Enemy41_IsRunHere(o) == 0) {
        return 0;
    }
    far = Enemy_PickRow(o);
    gEnemy41Roll = random_number(1) & 0xF;
    for (gEnemy41Loop = 0; gEnemy41Loop < 3; gEnemy41Loop++) {
        o->act[gEnemy41Loop] = D_00750090[far][gEnemy41Roll].v[gEnemy41Loop];
    }
    o->act[2] = 0xFF;
    if (o->act[1] == 1) {
        gEnemy41Roll = random_number(1) & 0xF;
        if (gEnemy41Roll < 4) {
            o->act[1] = 2;
        }
    }
    o->unkD6B = D_00750093[far][gEnemy41Roll][0];
    o->timer1 = D_24A598[random_number(1) & 3];
    o->timer1 = o->timer1 / gFrameStep;
    o->timer3 = Enemy_PickRandomWait(o->unkCA4);
    return 1;
}

/* Goes to the nav point nearest its target while the target cannot be hurt (status mark 0x800), turns to its old
   heading and plays motion 5.
   Runs as entry 6 of the table that Enemy45_Move reads. */
void Enemy45_StepGoToTargetNode(ActorF2 *o) {
    ActorF2 *who = o->target;

    o->visible = 1;
    o->moveFlags |= 5;
    switch (o->act[2]) {
    case 0:
        if (who == NULL) {
            Enemy45_ChooseNextStep(o);
        } else {
            o->act[2]++;
            o->unk9A = o->timer0;
            Nav_GetNodePos(o->goalPos, (u8)Nav_NearestNodeInGroup(who->pos, 8));
            Enemy45_GoOnWithMotion(o, 0, 0);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (who == NULL || !(who->status & 0x800)) {
            Enemy45_ChooseNextStep(o);
        } else {
            move_actor_by_rotated_offset((Actor *)o, 10.0f, o->goalPos, (f32 *)D_0071CD50);
            if (Enemy_TurnYawLimited((Actor *)o, (s16)(o->unk9A - o->rot[1]), 0x400) != 0) {
                o->act[2]++;
                Enemy45_GoOnWithMotion(o, 5, 0);
            }
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Enemy45_ChooseNextStep(o);
        }
        break;
    }
}

/* The dog leaps (motion 0x25) and turns to its target in the air; when it touches someone it falls with motion 0x26.
   Runs as entry 3 of the table that Dog_RunAttackActionF2 reads. */
void Dog_StepLeap(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->contactFlags &= 0xFE;
        Dog_ChangeMotion((Thing *)o, 0x25, 0.0f);
        Attack_StartFromList(o, 0xD1, 1);
        o->shadowDef = D_00249CB4[0];
        o->timer0 = 18 / gFrameStep;
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Dog_ChooseNextAction(o);
        } else if (Enemy_HasTouchedCharacter(o) != 0) {
            o->act[2]++;
        } else if (o->motionFrame > 18.0f) {
            if (--o->timer0 > 0) {
                o->rot[1] += S16_ClampAbs(o->targetAngle, 0x5B0);
            }
        }
        break;
    case 2:
        o->act[2]++;
        Dog_ChangeMotion((Thing *)o, 0x26, 0.0f);
        o->unkC5C = o->floorY;
        break;
    case 3:
        o->noFloor = 1;
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Dog_ChooseNextAction(o);
            o->noFloor = 0;
        }
        break;
    }
}

/* Chooses the zombie's next step: an attack on a target it notices, back to its spot when it is too far from it, else
   after a target it knows well or to wait.
   Runs as entry 7 of the table that Zombie_StartWander reads. */
void Zombie_ChooseHomeActionF2(ActorF2 *o) {
    ActorF2 *who = o->target;
    f32 dx;
    f32 dz;
    f32 far;

    o->prevAct[0] = o->act[0];
    o->prevAct[1] = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (Zombie_CanAttackTarget(o) != 0 && Enemy_Notices((Thing *)o, who, 0x10000, o->unkD6D, 150.0f) != 0) {
        Enemy_EnterAction(o, 2, 0xC);
        return;
    }
    dx = D_006E5380[o->unkBBF].x - o->pos[0];
    dz = D_006E5380[o->unkBBF].z - o->pos[2];
    far = D_006E5380[o->unkBBF].dist;
    if (!(far < Math_SafeSqrt(dx * dx + dz * dz))) {
        if (who != NULL && o->interest[o->targetIsNpc][o->targetIndex] >= 4000) {
            o->act[0] = 1;
            o->act[1] = 0x13;
        } else {
            o->act[0] = 1;
            o->act[1] = 0;
        }
    } else {
        o->act[0] = 1;
        o->act[1] = 0x14;
    }
    Zombie_SetWait(o);
    Enemy_SetEventCode(o, 0);
}
