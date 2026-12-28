/* FILE 1 ONLY | game > enemies > zombie > zombie_set_wait_f1.c */
/* frames per game frame. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "zombie_set_wait_f1_decls.h"


extern u8 gFrameStep;           /* frames per game frame */
u16 random_number(s32 n);
s16 Enemy_RandomWaitFrames(void);
s16 Enemy_RollWaitByDifficulty(WaitThing *t, u8 kind);
void Zombie_RandomiseChaseWait(WaitThing *t);
/* Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of
   frames (-1 when a downed fighter should not wait at all).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SetWait(Thing *enemy) {
    WaitThing *t = (WaitThing *)enemy;

    t->timer = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
        case 0x19:
            t->timer = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 0x1A:
            t->timer = (random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 2:
        case 3:
        case 7:
        case 8:
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xD:
            t->timer = (random_number(1) & 1) + 2;
            t->timer |= (s16)((random_number(1) & 7) << 8);
            break;
        case 6:
            t->unkC = 60 / gFrameStep;
            t->timer = random_number(1) % 4 * 30 + 60;
            break;
        case 0x1C:
            t->unkC = 180 / gFrameStep;
            t->timer = random_number(1) % 5 * 30 + 120;
            break;
        case 4:
            t->unkC = random_number(1) & 7;
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xA:
            t->unkC = random_number(1) & 7;
            t->timer = random_number(1) % 4 * 30 + 90;
            break;
        case 0x18:
            t->timer = 30;
            break;
        case 0x1D:
            t->unkC = t->unk9A;
            break;
        case 0x1F:
            t->unkC = 120 / gFrameStep;
            t->timer = ((random_number(1) & 3) * 60 + 60) / gFrameStep;
            break;
        case 0x24:
            t->timer = 120 / gFrameStep;
            break;
        }
        break;
    case 2:
        switch (t->act[1]) {
        case 0:
        case 1:
            t->unkC = (random_number(1) & 3) + 4;
            break;
        }
        break;
    case 3:
        break;
    case 4:
        if (t->unk4 == 6) {
            t->timer = Enemy_RollWaitByDifficulty(t, t->unkC2A);
            break;
        }
        if ((t->unkB9B & 1) && t->hp < 0 && (t->act[1] == 0 || t->act[1] == 2)) {
            t->act[2] = t->act[1] / 2;
            t->act[1] = 7;
        } else if ((t->act[1] < 4 && (t->act[1] & 1) == 0) || t->act[1] == 9) {
            if (t->hp > 0) {
                t->timer = Enemy_RollWaitByDifficulty(t, t->unkC2A);
            } else {
                t->timer = -1;
            }
        }
        break;
    case 5:
        break;
    }
    Zombie_RandomiseChaseWait(t);
}
