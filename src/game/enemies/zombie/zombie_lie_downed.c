/* BOTH GAMES | game > enemies > zombie > zombie_lie_downed.c */
/* Action 4, lying down: starts the motion, counts its timers down (starting action 4 again once the room's owner
   allows it) and, at step 3, refills its health and goes back to its saved state. */

#include "zombie_lie_downed_decls.h"

/* Action 4, lying down: starts the motion, counts its timers down (starting action 4 again once the room's owner
   allows it) and, at step 3, refills its health and goes back to its saved state.
   Runs every frame it is in action 4 (Zombie_Downed), step 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieDowned(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 2;
        Enemy_ForgetTargets(t);
        if (t->act[3] != 0) {
            Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        } else {
            Zombie_SetMotion(t, VER(0x32, 0x12), 0);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t) && t->timer1 < 0) {
            gEnemySets[t->set].dead = 0;
            Enemy_EnterAction(t, 4, 1); /* to Zombie_GetUpPoseA */
        } else {
            if (--t->timer0 < 0) {
                t->act[2] = 2;
            }
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        return;
    case 2:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
#ifdef VERSION_F2
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySets[t->set].dead = 0;
                Enemy_EnterAction(t, 4, 1);
            }
        }
#else
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySets[t->set].dead = 0;
                Enemy_EnterAction(t, 4, 1); /* to Zombie_GetUpPoseA */
                break;
            }
        }
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
#endif
        break;
    case 3:
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySets[t->set].dead = 0;
                t->hp = D_0071A04E[t->set].v;
                t->prevAct[0] = t->act[0];
                t->prevAct[1] = t->act[1];
                t->act[0] = ZOMBIE_ACT_DOWNED;
                t->act[1] = 1;
                t->act[2] = 0;
                Zombie_SetWait(t);
                Enemy_SetEventCode(t, 3);
            }
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5:
        t->act[2] = 3;
        Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        t->posture = 2;
#ifdef VERSION_F2
        func_00687210(t, 0, 1);
        t->unkD45 = 2;
#endif
        break;
    case 6:
        t->act[2] = 1;
        t->timer1 = Enemy_RollWaitByDifficulty(t, t->unkC2A);
        t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        t->posture = 2;
#ifdef VERSION_F2
        func_00687210(t, 0, 1);
        t->unkD45 = 2;
#endif
        break;
    }
}
