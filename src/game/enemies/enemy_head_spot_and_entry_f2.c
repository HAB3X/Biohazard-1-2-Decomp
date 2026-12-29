// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_head_spot_and_entry_f2.c */
/* Two steps of File 2's enemies: how the caterpillar turns its head to its target, and how enemy type 32 goes to a
   free spot. */

#include "common.h"
#include "enemy_head_spot_and_entry_f2.h"

/* Turns the head to the target, some way each frame; straight ahead when it goes for nobody, in some motions, and when
   the target is behind it.
   Runs when Caterpillar_UpdateF2 calls it. */
void Caterpillar_TurnHeadToTarget(LookingActor *o, u8 fixed) {
    s16 ang[3];
    s16 motion;
    f32 y;
    Mat44 *head;
    Mat44 *neck;

    gCaterpillarTarget = o->target;
    if (gCaterpillarTarget == NULL) {
        ang[0] = ang[1] = ang[2] = 0;
    } else if ((u8)Caterpillar_CanGoForPlayer() == 0) {
        ang[0] = ang[1] = ang[2] = 0;
    } else {
        for (gCaterpillarLoop = 0;; gCaterpillarLoop++) {
            if (fixed == 0) {
                if (D_0073C910[gCaterpillarLoop] == 0xFFFF) {
                    break;
                }
                motion = D_0073C520[D_0073C910[gCaterpillarLoop]].motion;
            }
            if (motion == o->motion) {
                ang[0] = ang[1] = ang[2] = 0;
                goto done;
            }
        }
        head = o->model->head;
        neck = gCaterpillarTarget->model->neck;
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
   Runs as entry 14 of the table that Enemy32_RunMoveAction reads. */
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
