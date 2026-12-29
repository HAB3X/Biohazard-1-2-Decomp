// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_death_and_door_steps_f2.c */
/* Steps of File 2's enemies that die, come back, are hurt or go through a door: the gamma hunter, the scissortail
   and types 41 and 43. */

#include "common.h"
#include "enemy_death_and_door_steps_f2.h"

/* Dies with motion 0x30, lies there with 0x2F, and starts step 4 once its set's time is up.
   Runs as entry 5 of the table that GammaHunter_Down reads. */
void GammaHunter_StepDieForward(ActorF2 *o) {
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->hp = 0;
        GammaHunter_PlayMotion((Thing *)o, 0x30, 0.0f);
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
            GammaHunter_PlayMotion((Thing *)o, 0x2F, 0.0f);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    case 2:
        if (gEnemySets[o->set].respawn != 2) {
            if (gGame.playerNo == get_first_room_owner(o->room) && gEnemySetTimer[o->set] == 0xFF) {
                GammaHunter_StartAction(o, 4, 4);
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        GammaHunter_PlayMotion((Thing *)o, 0x2F, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
    GammaHunter_AlignToFloor(o, 0);
}

/* Dies with motion 0x33, turned round after motion 0x28, lies there with 0x32, and starts step 7 once its set's time is
   up.
   Runs as entry 8 of the table that GammaHunter_Down reads. */
void GammaHunter_StepDieBackward(ActorF2 *o) {
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->hp = 0;
        if (o->motion == 0x28) {
            o->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion((Thing *)o, 0x33, 0.0f);
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
            GammaHunter_PlayMotion((Thing *)o, 0x32, 0.0f);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    case 2:
        if (gEnemySets[o->set].respawn != 2) {
            if (gGame.playerNo == get_first_room_owner(o->room) && gEnemySetTimer[o->set] == 0xFF) {
                GammaHunter_StartAction(o, 4, 7);
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        GammaHunter_PlayMotion((Thing *)o, 0x32, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* Dies with motion 0x26, then lies there with 0x27 and starts step 1 once its set's time is up; or fades out at once
   when its set brings it back elsewhere (respawn 1).
   Runs as entry 2 of the table that Scissortail_RunDyingAction reads. */
void Scissortail_StepDie(ActorF2 *o) {
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->hp = 0;
        Scissortail_StartMotion(o, 0x26);
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            if (gEnemySets[o->set].respawn == 1) {
                Scissortail_SetAction(o, 4, 4);
            } else {
                o->act[2]++;
                Scissortail_StartMotion(o, 0x27);
                Actor_SetTrackRestartMarks(o);
            }
        }
        break;
    case 2:
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (gEnemySetTimer[o->set] == 0xFF) {
                Scissortail_SetAction(o, 4, 1);
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 5:
        o->act[2] = 2;
        Scissortail_StartMotion(o, 0x27);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* Hidden until its set's time is up; then it stands at the room's respawn point and comes in as the point's kind says.
   Runs as entry 0 of the table that Actor_UpdateInvulnerable reads. */
void Scissortail_StepComeBack(ActorF2 *o) {
    RespawnSpot *at;

    o->noFloor = 1;
    o->skipRootMotion = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(o->room) && gEnemySetTimer[o->set] == 0xFF) {
            at = (RespawnSpot *)Epp_LookUpRespawnPoint(gOptionsRoom[0], gOptionsRoom[1], o->params[9]);
            if (at != NULL) {
                o->pos[0] = at->pos[0];
                o->pos[1] = at->pos[1];
                o->pos[2] = at->pos[2];
                o->rot[1] = at->yaw;
                switch (at->kind) {
                case 2:
                    o->hiddenStep = 2;
                    gEnemySets[o->set].hiddenStep = 2;
                    Enemy_SendChangedMessage(o, 0x32);
                    Scissortail_SetAction(o, 5, 1);
                    break;
                case 4:
                    o->hiddenStep = 3;
                    gEnemySets[o->set].hiddenStep = 3;
                    Enemy_SendChangedMessage(o, 0x32);
                    Scissortail_SetAction(o, 5, 2);
                    break;
                default:
                    o->act[2] = 0xFF;
                    break;
                }
            } else {
                o->act[2] = 0xFF;
            }
        }
        break;
    }
}

/* Sets how long the scissortail goes on with its step, by chance, and by difficulty for its waits when it is down.
   Runs when Scissortail_ReactToTarget, Scissortail_SetAction, Scissortail_Update and 2 more call it. */
void Scissortail_SetStepTimersF2(ActorF2 *o) {
    o->timer1 = 0;
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0:
            o->timer1 = Enemy_RandomWaitFrames(1);
            break;
        case 2:
        case 4:
        case 6:
            o->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 3:
        case 5:
        case 7:
        case 8:
            o->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            break;
        }
        break;
    case 2:
        if (o->act[1] == 1 || o->act[1] == 2) {
            o->timer1 = random_number(1) % 90 / gFrameStep;
        }
        break;
    case 4:
        if (o->act[1] == 0 || o->act[1] == 3) {
            o->timer1 = Enemy_RollWaitByDifficulty(o, o->unkC47);
        }
        break;
    }
    Scissortail_PickStepVariantF2(o);
}

/* Plays the motion of a hit; when its time is up and the motion ended, the enemy goes on.
   Runs as entries 0, 1 and 2 of the table that func_006DB4C0 reads. */
void Enemy_StepHurtMotion(ActorF2 *o) {
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 1;
        Enemy_StartMotionForSet((Thing *)o, o->act[1], 0, 0.0f, 20.0f);
        o->unkD81 = 1;
        o->unkD70 = 30 / gFrameStep;
        o->tellOthers = 0x3D;
        break;
    case 0:
        o->act[2] = 1;
        o->unkD81 = 1;
        o->unkD70 = 30 / gFrameStep;
        Enemy_StartMotionForSet((Thing *)o, o->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_0024B2A0 = Actor_AdvanceMotionTracks(o, 1.0f);
        if (--o->timer1 <= 0) {
            if (D_0024B2A0 != 0) {
                Enemy_RecoverFromHit(o);
            } else {
                o->act[2]++;
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0) {
            if (Thanatos_ScriptedTryRetarget(o) != 0) {
                return;
            }
            Enemy_RecoverFromHit(o);
        }
        break;
    }
    if (--o->unkD70 <= 0) {
        o->unkD81 = 0;
    } else {
        o->unkD81 = 1;
    }
}

/* Opens a door with motions 0x13 and 0x11, then goes through it into the next room, or on when nothing is behind it.
   Runs as entry 3 of the table that Enemy41_RunDoorAction reads. */
void Enemy_StepGoThroughDoor(ActorF2 *o) {
    u8 kind;
    u8 room;
    u8 bit;

    o->moveFlags = 0xB;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 1;
    switch (o->act[2]) {
    case 0xFF:
        o->tellOthers = 0x3C;
    case 0:
        o->act[2] = 1;
        Enemy41_StartMotion((Thing *)o, 0x13, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0) {
            o->act[2]++;
            Enemy41_StartMotion((Thing *)o, 0x11, 0, 290.0f, 10.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0 && read_zone_link_endpoint(o->doorId, &kind, &room, &bit) != 0) {
            if (kind == 0) {
                Enemy41_ChooseNext(o);
            } else {
                o->act[0] = 9;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                o->visible = 0;
                Enemy_MoveGroupThroughDoor(o, room, o->doorId);
                o->tellOthers = 0x48;
            }
        }
        break;
    case 3:
        break;
    }
    Enemy41_GlideToDoor(o, o->savedPoint, *(s16 *)&o->standHeading);
}

/* Walks to the door it saved along the room's nav points; once nothing blocks the straight way to the door it goes on
   to its next step.
   Runs as entries 1 and 4 of the table that Enemy_StepAction reads. */
void Enemy_StepWalkNavToDoor(ActorF2 *o) {
    if (Enemy41_IsWayToPointBlockedB(o, o->savedPoint) == 0) {
        o->act[1]++;
        o->act[2] = 0;
        o->act[3] = 0;
    } else {
        D_0024B2E4 = o->goalPos[0] - o->pos[0];
        D_0024B2E0 = o->goalPos[2] - o->pos[2];
        o->targetDist = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                o->targetDist = 0.0f;
            }
        } else {
            o->targetDist = 0.0f;
        }
        if (o->targetDist <= 40.0f) {
            o->node = o->nextNode;
            o->nextNode = Nav_NextPoint(o->goalPos, o->savedPoint, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    }
    Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].speed);
    if (o->targetHidden != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed2, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed, 0x6AA4, o->unkCA0);
    }
}
