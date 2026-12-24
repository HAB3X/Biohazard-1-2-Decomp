/* FILE 2 ONLY | game > enemies > dog > dog_recoil_and_twitch_f2.c */
/* The dog thrown back by a hit, and lying down twitching. File 2's copies. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "model.h"
#include "actord.h"
#include "dog_recoil_and_twitch_f2_decls.h"

/* File 2's copy of Dog_LieDownAndTwitch: lies down (motion 0x24, turned by the motion it fell with), twitching now
   and then (0x20) until its timer runs out, when it gets up (action 4, step 2). Dead (no time left) it stays down
   until its set's timer ends, and only the room's owner ends it, unless the set is of kind 2.
   File 2 only. */
void Dog_LieDownAndTwitchF2(ActorD *actor) {
    Thing *t = (Thing *)actor;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x1A) {
            t->rot[1] -= 0x4000;
        } else if (t->motion == 0x1E) {
            t->rot[1] += 0x16C1;
        } else if (t->motion == 0x15 || t->motion == 0x16) {
            t->rot[0] = -t->rot[0];
            t->rot[1] += -0x8000;
        }
        Dog_ChangeMotion(t, 0x24, 102.0f);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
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
            Dog_ChangeMotion(t, 0x20, 0.0f);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        if (--t->timer3 < 0) {
            t->act[2] = 4;
            Dog_ChangeMotion(t, 0x20, 0.0f);
        }
        if (D_0071A074[t->set * 0x60] != 2) {
            if (*(u8 *)0x4912BD == get_first_room_owner(t->room)
                && gEnemySetTimer[t->set] == 0xFF) {
                Dog_StartAction(t, 4, 2);
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f);
        break;
    case 3:
    case 4:
        t->timer1--;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] -= 2;
            t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
            Dog_ChangeMotion(t, 0x24, 102.0f);
        }
        break;
    case 5:
        t->act[2] = 2;
        Dog_ChangeMotion(t, 0x24, 102.0f);
        t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
        break;
    }
}
