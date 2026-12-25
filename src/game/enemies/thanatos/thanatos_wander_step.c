/* BOTH GAMES | game > enemies > thanatos > thanatos_wander_step.c */
/* Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within
   100. */

#include "thanatos_wander_step_decls.h"

/* Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within 100.
   Goes for a target as soon as it has one; now and then stops to wait (action 5), and starts step 4 when
   Thanatos_ShouldLeaveForTarget
   says so. Pieces 2 and 3 turn it half round when the first node is behind it.
   Runs every frame it is in action 1 (Thanatos_Roam), step 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_WanderStep(Thing *t) {
    GoalView *g = (GoalView *)t;
    f32 speed;
#ifdef VERSION_F2
    ThanatosCalm *calm = (ThanatosCalm *)t;
#endif
    s8 from;

    t->parts[33] |= 1;
    if (
#ifdef VERSION_F2
        Enemy_IsRunHere(&t->actor) && t->act[2] != 0xFF && t->act[2] != 0 &&
#endif
        t->unkD65 == 0 && Enemy_PickTarget(t, 0xFA)) {
        Thanatos_PickSpottedAction(t);
        if (t->act[0] == THANATOS_ACT_ROAM) {
            if (t->act[1] == 0) {
                speed = VER((f32)func_006C21E0(t), (f32)(u32)func_006C21E0(t));
                if (speed) {
                    t->act[1] = 1;
#ifdef VERSION_F2
                    t->act[2] = 0xFF;
#endif
                    t->parts[33] = 0;
                    /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                    or_primary_motion_track_flags_82(t);
                    Thanatos_SetMotion(t, 4, 0, speed, 10.0f);
                    return;
                }
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
#ifdef VERSION_F2
        t->unkD65 = 1;
        calm->frames = 30 / gFrameStep;
#endif
        t->nextNode = flGetHierarchySI(t->pos, Thanatos_GetRoomFloorBand(t->room, t->pos));
        Nav_GetNodePos(&g->goal.x, t->nextNode);
        if (t->nextNode == 0xFF) {
            Thanatos_ChooseNext(t);
            return;
        }
        if ((u16)t->layers[0].motion != 0xC8) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
#ifdef VERSION_F2
        t->tellOthers = 0x3B;
#endif
        if (Enemy_IsInView(&t->actor, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(t);
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
#ifndef VERSION_F2
        t->tellOthers = 0x3B;
#endif
        return;
    case 0:
#ifdef VERSION_F2
        t->unkD65 = 1;
        calm->frames = 30 / gFrameStep;
        t->timer1 += 120 / gFrameStep;
#endif
        t->act[2]++; /* on to the next piece */
        if ((u16)t->layers[0].motion != 0x6E) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 1:
        gThanatosDx = g->goal.x - t->pos[0];
        gThanatosDz = g->goal.z - t->pos[2];
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (gThanatosDistance <= 100.0f) {
#ifdef VERSION_F2
            if (Enemy_IsRunHere(&t->actor) & 0xFF)
#endif
            {
                gThanatosRandom = random_number(1) & 0xF;
                if (gThanatosRandom > 0xD) {
                    t->act[0] = THANATOS_ACT_WAIT;
                    t->act[1] = gThanatosRandom & 1;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
                    return;
                }
            }
            from = t->node;
            t->node = t->nextNode;
            t->nextNode = Nav_RandomNeighbour(&g->goal.x, t->pos, from, 0);
            if (t->nextNode == 0xFF) {
                Thanatos_ChooseNext(t);
                return;
            }
            t->tellOthers = 0x44;
            t->act[2] = 1;
            t->timer1 = D_0023B2F8[random_number(1) & 3];
            t->timer1 = t->timer1 / gFrameStep;
        }
        if (VER(t->targetHidden, (s8)t->targetHidden) != 0) {
            t->rot[1] += VER(Enemy_TurnTowardPos, Enemy_TurnTowardPosF2)(t, &g->goal,
                t->turnSpeed2, 0xE38, 0);
        } else {
            t->rot[1] += VER(Enemy_TurnTowardPos, Enemy_TurnTowardPosF2)(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (VER(Thanatos_ShouldLeaveForTarget, Thanatos_PickRoomNode)(t) != 0) {
            t->act[0] = THANATOS_ACT_ROAM;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 4 / gFrameStep;
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
#ifdef VERSION_F2
    if (Enemy_IsRunHere(&t->actor) && --t->timer1 <= 0) {
        Thanatos_ChooseNext(t);
    }
    if (--calm->frames <= 0) {
        t->unkD65 = 0;
    } else {
        t->unkD65 = 1;
    }
#else
    if (--t->timer1 <= 0) {
        Thanatos_ChooseNext(t);
    }
#endif
}
