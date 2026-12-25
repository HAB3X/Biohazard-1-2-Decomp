// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_head_spot_and_entry_f2.c */
/* Single steps of three of File 2's enemies. */

#include "common.h"
#include "enemy_head_spot_and_entry_f2.h"

/* Turns the head to the target, some way each frame; straight ahead when it goes for nobody, in some motions, and when
   the target is behind it.
   File 2 only. */
void Caterpillar_TurnHeadToTarget(LookingActor *o, u8 fixed) {
    s16 ang[3];
    s16 motion;
    f32 y;
    Mat44 *head;
    Mat44 *neck;

    D_0024B1F4 = o->target;
    if (D_0024B1F4 == NULL) {
        ang[0] = ang[1] = ang[2] = 0;
    } else if ((u8)Caterpillar_CanGoForPlayer() == 0) {
        ang[0] = ang[1] = ang[2] = 0;
    } else {
        for (D_0024B200 = 0;; D_0024B200++) {
            if (fixed == 0) {
                if (D_0073C910[D_0024B200] == 0xFFFF) {
                    break;
                }
                motion = D_0073C520[D_0073C910[D_0024B200]].motion;
            }
            if (motion == o->motion) {
                ang[0] = ang[1] = ang[2] = 0;
                goto done;
            }
        }
        head = o->model->head;
        neck = D_0024B1F4->model->neck;
        y = head->m[3][1];
        head->m[3][1] = neck->m[3][1];
        neck->m[3][1] = y;
        Geom_PitchAndHeadingTo(ang, head->m[3], neck->m[3]);
        ang[1] -= o->rot[1];
        if ((u16)ang[1] < 0x8000) {
            if ((u16)ang[1] > 0x4000) {
                ang[0] = ang[1] = 0;
            } else if ((u16)ang[1] > 0x2800) {
                ang[1] = 0x2800;
            }
        } else if ((u16)ang[1] < 0xC000) {
            ang[0] = ang[1] = 0;
        } else if ((u16)ang[1] < 0xD800) {
            ang[1] = -0x2800;
        }
        if ((u16)ang[0] < 0x8000) {
            if ((u16)ang[0] > 0x1800) {
                ang[0] = 0x1800;
            }
        } else if ((u16)ang[0] < 0xEC00) {
            ang[0] = -0x1400;
        }
    }
done:
    if (o->look[1] < ang[1]) {
        o->look[1] += 0x380;
        if (o->look[1] >= ang[1]) {
            o->look[1] = ang[1];
        }
    }
    if (o->look[1] > ang[1]) {
        o->look[1] -= 0x380;
        if (o->look[1] <= ang[1]) {
            o->look[1] = ang[1];
        }
    }
    if (o->look[0] < ang[0]) {
        o->look[0] += 0x380;
        if (o->look[0] >= ang[0]) {
            o->look[0] = ang[0];
        }
    }
    if (o->look[0] > ang[0]) {
        o->look[0] -= 0x380;
        if (o->look[0] <= ang[0]) {
            o->look[0] = ang[0];
        }
    }
    o->look[2] = 0;
    Model_SetBoneAngles((Actor *)o, 0x13, o->look);
}

/* Goes to the one of two spots whose event flag is set, the nearer one when both are, and starts the next step there.
   File 2 only. */
void Enemy32_StepGoToOpenSpot(Walker32 *o) {
    s32 hit;
    s32 open;
    f32 dist;
    s16 turn;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        Actor_SetTrackRestartMarks(o);
        open = 0;
        if ((gEventFlags[1] & 0x40000000) && !(gEventFlags[3] & 0x08000000)) {
            open |= 1;
        }
        if ((gEventFlags[1] & 0x80000000) && !(gEventFlags[3] & 0x10000000)) {
            open |= 2;
        }
        switch (open) {
        case 1:
            o->side = 0;
            break;
        case 2:
            o->side = 1;
            break;
        case 3:
            if (flvecCalcDistance(o->pos, &D_0071C4B0[0]) <= flvecCalcDistance(o->pos, &D_0071C4B0[1])) {
                o->side = 0;
            } else {
                o->side = 1;
            }
            break;
        default:
            Enemy32_ChooseNextAction(o);
            return;
        }
        o->goal = D_0071C4B0[o->side];
        o->timer1 = 600 / gFrameStep;
        Enemy32_SteerAlongNav(o, &o->goal, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks((ActorF2 *)o, gEnemySpeeds[o->speed].speed);
        if (--o->timer1 < 0) {
            Enemy32_ChooseNextAction(o);
            break;
        }
        if (!(gEventFlags[1] & 0x40000000) && !(gEventFlags[1] & 0x80000000)) {
            Enemy32_ChooseNextAction(o);
            break;
        }
        dist = Enemy32_SteerAlongNav(o, &o->goal, 1);
        turn = (s16)Geom_HeadingTo(o->pos, &o->goal.x) - o->rot[1];
        if (dist < o->near && turn < 0x2000 && turn > -0x2000) {
            /* match: Coll_IsBlockedOnGrid0 has no prototype here: the original takes its result as a full int. */
            if (Coll_IsBlockedOnGrid0(o->pos, &o->goal.x, 0x20FFFF, 0, &hit) == 0) {
                Actor_SetAction(o, 2, 5);
                o->act[3] = o->side & 1;
            }
        }
        break;
    }
}

/* Comes into the room: through its door, or at the place the room has for him, and then chooses what to do.
   File 2 only. */
void Thanatos_StepDoorBreakthroughF2(ActorF2 *o) {
    s32 id;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        o->doorPending = 0;
        o->doorAction = 0;
        id = D_0071A054[o->set].v;
        if (gOptionsScenario[0] < 0x15 || gOptionsScenario[0] > 0x17) {
            PlayerFlag_Put(0x50, 1, 0);
        }
        if ((u8)id < 0x10) {
            Char_StartDoorOrPose(1, id, (DrawObjFull *)o);
            switch (Switch_GetStatus((u8)id)) {
            case 0:
                break;
            case 2:
            case 3:
            case 4:
                o->timer0 = 90 / gFrameStep;
                Thanatos_SetMotion((Thing *)o, 0, 0, 0.0f, 0.0f);
                break;
            case 5:
            case 6:
                o->timer0 = 1;
                Switch_SetUpFromZone(o, id);
                break;
            case 1:
                o->timer0 = 1;
                break;
            }
        } else {
            o->timer1 = 120 / gFrameStep;
            switch ((u8)Thanatos_PlaceAtRoomEntry(o, id)) {
            case 0:
                o->act[1] = 2;
                o->act[2] = 0;
                o->act[3] = 0;
                Thanatos_SetMotion((Thing *)o, 3, 0, 0.0f, 0.0f);
                return;
            case 1:
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Thanatos_SetMotion((Thing *)o, 6, 0, 0.0f, 0.0f);
                return;
            default:
                o->act[1] = 2;
                o->act[2] = 0;
                o->act[3] = 0;
                Thanatos_SetMotion((Thing *)o, 3, 0, 0.0f, 0.0f);
                break;
            }
        }
        o->rot[1] = o->standHeading;
        *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2]++;
            Thanatos_SetMotion((Thing *)o, 0x12, 0, 0.0f, 10.0f);
        }
        o->unkC9E = 1;
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            Thanatos_ChooseNext(o);
            Enemy_ForgetTargets(o);
        }
        break;
    }
}
