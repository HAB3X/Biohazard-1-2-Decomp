/* BOTH GAMES | game > enemies > dog > dog_lie_down_and_twitch.c */
/* Action 4, step 1. */

#include "dog_lie_down_and_twitch_decls.h"

/* Action 4, step 1. Lies downed in motion 0x2B with periodic motion-0x27 twitches until timer1 expires (living) or the
   enemy-set respawn timer clears (dead), then enters action 4, step 2.
   Both games. */
void Dog_LieDownAndTwitchF2(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == VER(0x1F, 0x1A)) {
            t->rot[1] -= 0x4000;
        } else if (t->motion == VER(0x23, 0x1E)) {
            t->rot[1] += 0x16C1;
        } else if (VER(t->motion == 0x25, 0)) {
            t->rot[1] -= 0x24F9;
        } else if (t->motion == VER(0x19, 0x15) || t->motion == VER(0x1B, 0x16)) {
            t->rot[0] = -t->rot[0];
            t->rot[1] += -0x8000;
        }
        Dog_ChangeMotion(t, VER(0x2B, 0x24), 102.0f);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
#ifndef VERSION_F2
            Enemy_StartReactionTimer(t);
#endif
            t->act[2] = 2;
            t->hp = 0;
        }
        t->timer3 = ((random_number(1) % 30) + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Dog_StartAction(t, 4, 2);
        } else if (--t->timer3 < 0) {
            t->act[2] = 3;
            Dog_ChangeMotion(t, VER(0x27, 0x20), 0.0f);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        if (--t->timer3 < 0) {
            t->act[2] = 4;
            Dog_ChangeMotion(t, VER(0x27, 0x20), 0.0f);
        }
        if (VER(gEnemySetTimer[t->set] == 0xFF,
                gEnemySets[t->set].staysDead != 2 && gGamePlayerNo[0] == get_first_room_owner(t->room) &&
                gEnemySetTimer[t->set] == 0xFF)) {
            Dog_StartAction(t, 4, 2);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f);
        break;
    case 3:
    case 4:
        t->timer1--;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] -= 2;
            t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
            Dog_ChangeMotion(t, VER(0x2B, 0x24), 102.0f);
        }
        break;
    case 5:
        t->act[2] = 2;
        Dog_ChangeMotion(t, VER(0x2B, 0x24), 102.0f);
        t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
        break;
    }
}
