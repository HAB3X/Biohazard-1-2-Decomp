// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_32_wait_and_appear_f2.c */
/* File 2's enemy type 32: how it lies in wait, appears and leaves. */

#include "common.h"
#include "enums/actor_type.h"
#include "enemy_type_32_wait_and_appear_f2.h"

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(s32 n) {
    u32 word = gEventFlags[n >> 5];

    return word & (1 << (n & 0x1F));
}

/* Turns to face the way of the nearest spot, goes through its motion there, fades out within two seconds and goes on
   with action 5, step 6.
   Runs as entry 10 of the table that Enemy32_RunMoveAction reads. */
void Enemy32_StepLeaveAtSpot(ActorF2 *o) {
    o->noFloor = 1;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->moveFlags |= 1;
    if (o->act[2] > 1 && o->params[3] != 0 && Room_ActorIsOurs(2, o->set) != 0 && o->room == gEnemySets[o->set].room) {
        func_005DA620(o);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->params[1] = Enemy32_GetNextDoorSpot(o, o->pos);
        o->rot[1] = D_007530B2[o->params[1]].turn;
        Actor_ChangeMotionSlow((ActorD *)o, 9, 0.0f);
        Enemy_ForgetTargets(o);
        o->params[3] = 0;
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
            func_005DA620(o);
            break;
        }
        if (o->motionFrame < 180.0f) {
            o->rot[1] += S16_ClampAbs(D_007530B2[o->params[1]].turn - o->rot[1], o->turnSpeed);
        }
        break;
    case 2:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        Actor_SetTrackRestartMarks(o);
        o->timer1 = o->timer0 = 120 / gFrameStep;
        break;
    case 3:
        if (--o->timer1 <= 0) {
            o->prevAct[0] = o->act[0];
            o->prevAct[1] = o->act[1];
            o->act[0] = 5;
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
        } else {
            o->color[3] = o->timer1 * 255 / o->timer0;
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].speed);
        break;
    }
}

/* Charges for up to eight seconds, with a sound; its touch hurts meanwhile. It stops when it has hit something or a
   wall is within 450 units ahead.
   Runs as entry 3 of the table that Enemy32_RunAttackAction reads. */
void Enemy32_StepCharge(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 10, 0.0f);
        Actor_SetTrackRestartMarks(o);
        o->contactFlags &= ~1;
        Attack_StartFromList(o, 0x33, 1);
        Attack_StartFromList(o, 0x34, 1);
        o->unk11B = 0;
        request_spatial_actor_sound_bank12(o, 0x33, 0);
        o->timer1 = 480 / gFrameStep;
        if (o->always != 0 && o->unk4 == 0) {
            o->timer0 = 40;
            o->unk9A = 182;
            o->unkBBB = 1;
            Enemy32_GetNextDoorSpot(o, o->spot);
            Nav_NextPoint(o->goalPos, o->spot, o->pos);
        }
        break;
    case 1:
        if (--o->timer1 < 0) {
            o->act[2]++;
        } else if (o->unk11B & 1) {
            o->contactFlags |= 1;
            Actor_SetAction(o, 1, 8);
        } else if ((s8)Enemy32_CheckWallAhead(o, 1, 450.0f) != 0) {
            o->contactFlags |= 1;
            Actor_SetAction(o, 1, 8);
        }
        if (--o->timer0 >= 0) {
            Nav_NextPoint(o->goalPos, o->spot, o->pos);
            o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->unk9A);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn1[o->speedRow].speed);
        break;
    case 2:
        o->act[2]++;
        o->contactFlags |= 1;
        Actor_ChangeMotionSlow((ActorD *)o, 11, 0.0f);
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn1[o->speedRow].speed) > 0) {
            Enemy32_ChooseNextAction(o);
        }
        break;
    }
}

/* As Enemy32_StepCharge for up to 15 seconds, but it steers at one of two spots: it stops when that spot's event
   flag is set or a wall is within 350 units ahead.
   Runs as entry 5 of the table that Enemy32_RunAttackAction reads. */
void Enemy32_StepChargeAtSpot(ActorF2 *o) {
    PlayerFlag_Put(0x3D, 1, 0);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 10, 0.0f);
        Actor_SetTrackRestartMarks(o);
        o->contactFlags &= ~1;
        Attack_StartFromList(o, 0x33, 1);
        Attack_StartFromList(o, 0x34, 1);
        o->timer1 = 900 / gFrameStep;
        o->unkC55 = o->act[3] & 1;
        o->unk9A = 36;
        request_spatial_actor_sound_bank12(o, 0x33, 0);
        break;
    case 1:
        if (--o->timer1 < 0) {
            o->act[2]++;
        } else if (EvFlag_IsSet(o->unkC55 + 0x7B)) {
            o->contactFlags |= 1;
            Actor_SetAction(o, 1, 8);
        } else if ((s8)Enemy32_CheckWallAhead(o, 1, 350.0f) != 0) {
            o->contactFlags |= 1;
            Actor_SetAction(o, 1, 8);
        } else {
            o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, &D_0071C4B0[o->unkC55].x) - o->rot[1], o->turnSpeed);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn1[o->speedRow].speed);
        break;
    case 2:
        o->act[2]++;
        o->contactFlags |= 1;
        Actor_ChangeMotionSlow((ActorD *)o, 11, 0.0f);
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn1[o->speedRow].speed) > 0) {
            Enemy32_ChooseNextAction(o);
        }
        break;
    }
}

/* Shows itself at one of four spots: fully drawn at once the first time, fading in after that. It goes through its
   motion, and fades out again.
   Runs as entry 3 of the table that Enemy32_RunAction5 reads. */
void Enemy32_StepShowItself(ActorF2 *o) {
    s32 n;

    o->moveFlags |= 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motion = -1;
        o->visible = 1;
        n = o->act[3] & 3;
        /* match: a test that always holds; without it two instructions are missing. */
        if (n >= 0) {
            Enemy_SetSpawnSpot(o, n);
            Enemy_SendChangedMessage(o, 0x35);
            if (!EvFlag_IsSet(n + 0x41)) {
                EvFlag_PutAsOurs(n + 0x41, 1);
                o->color[3] = 255;
                o->timer0 = 0;
            } else {
                o->color[3] = 0;
                o->timer1 = o->timer0 = 30 / gFrameStep;
            }
        }
        request_spatial_actor_sound_bank12(o, 0x34, 0);
        Actor_ChangeMotionSlow((ActorD *)o, 24, 0.0f);
        o->contactFlags &= ~1;
        Attack_StartFromList(o, 0x35, 1);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
            o->contactFlags |= 1;
        }
        if (o->timer0 > 0 && --o->timer1 >= 0) {
            o->color[3] = (o->timer0 - o->timer1) * 255 / o->timer0;
        }
        break;
    case 2:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 0, 0.0f);
        Actor_SetTrackRestartMarks(o);
        o->timer1 = o->timer0 = 60 / gFrameStep;
        break;
    case 3:
        if (--o->timer1 <= 0) {
            o->hiddenStep = 3;
            gEnemySets[o->set].hiddenStep = 3;
            Enemy_SendChangedMessage(o, 0x32);
            Actor_SetAction(o, 5, 2);
        } else {
            o->color[3] = o->timer1 * 255 / o->timer0;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}

/* Appears at one of its spots, at once the first time and fading in after that, and fades out again, to appear
   elsewhere; when our player was the one who touched it, it goes to its last place instead.
   Runs as entry 4 of the table that Enemy32_RunAction5 reads. */
void Enemy32_StepAppearAtSpot(ActorF2 *o) {
    s32 n;
    ActorF2 *by;

    o->moveFlags |= 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motion = -1;
        o->visible = 1;
        n = o->act[3] & 3;
        /* match: a test that always holds; without it two instructions are missing. */
        if (n >= 0) {
            Enemy_SetSpawnSpot(o, n);
            Enemy_SendChangedMessage(o, 0x35);
            if (!EvFlag_IsSet(n + 0x41)) {
                EvFlag_PutAsOurs(n + 0x41, 1);
                o->color[3] = 255;
                o->timer0 = 0;
            } else {
                o->color[3] = 0;
                o->timer1 = o->timer0 = 30 / gFrameStep;
            }
        }
        request_spatial_actor_sound_bank12(o, 0x34, 0);
        Actor_ChangeMotionSlow((ActorD *)o, 0x19, 0.0f);
        o->contactFlags &= ~1;
        Attack_StartFromList(o, 0x36, 1);
        o->unkC56 = 0;
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            if (o->unkC56 != 0) {
                o->act[2] = 5;
            } else {
                o->act[2] = 2;
            }
            o->contactFlags |= 1;
        }
        if (o->unkC56 == 0 && o->touched != 0) {
            if (o->touch2Index != 0xFF) {
                by = Char_Get(o->touch2Type, o->touch2Index);
            } else {
                by = Char_Get(o->touch1Type, o->touch1Index);
            }
            if (by != NULL && by->type == ACTOR_TYPE_PLAYER && by->kind == gGame.playerNo) {
                o->unkC56 = 1;
            }
        }
        if (o->timer0 > 0 && --o->timer1 >= 0) {
            o->color[3] = (o->timer0 - o->timer1) * 255 / o->timer0;
        }
        break;
    case 2:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 0, 0.0f);
        Actor_SetTrackRestartMarks(o);
        o->timer1 = o->timer0 = 60 / gFrameStep;
        break;
    case 3:
        if (--o->timer1 <= 0) {
            o->hiddenStep = 3;
            gEnemySets[o->set].hiddenStep = 3;
            Enemy_SendChangedMessage(o, 0x32);
            Actor_SetAction(o, 5, 2);
        } else {
            o->color[3] = o->timer1 * 255 / o->timer0;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 5:
        o->act[2]++;
        o->pos[0] = 8607;
        o->pos[1] = -82.0f;
        o->pos[2] = 5764;
        o->rot[1] = 0;
        Actor_ChangeMotionSlow((ActorD *)o, 0x12, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 6:
        o->skipRootMotion = 1;
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
