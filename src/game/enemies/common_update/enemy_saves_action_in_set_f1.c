/* FILE 1 ONLY | game > enemies > common update > enemy_saves_action_in_set_f1.c */
/* Returns 1 when an enemy's current attack action and step should be written back to its enemy set. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_update.h"


/* Returns 1 when an enemy's current attack action and step should be written back to its enemy set.
   File 1 only. */
s32 Enemy_HasActionTwoFlag(EnemyActionSaveView *t) {
    if (t->e.act[0] != 2) {
        return 0;
    }
    switch (t->e.kind) {
    case 0:
        if (t->e.act[1] == 3 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 1:
        if (t->e.act[1] == 0) {
            return 1;
        }
        if (t->e.act[1] == 1) {
            return 1;
        }
        if (t->e.act[1] == 2) {
            return 1;
        }
        if (t->e.act[1] == 8) {
            return 1;
        }
        break;
    case 2:
        if (t->e.act[1] == 2 && t->e.act[2] < 4) {
            return 1;
        }
        break;
    case 0xC:
    case 0x1E:
    case 0x23:
        if (t->e.act[1] == 1 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 0x10:
        if (t->e.act[1] == 3 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 5 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 7 && t->e.act[2] < 4) {
            return 1;
        }
        break;
    case 0x12:
        if (t->e.act[1] == 3 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 5 && t->e.act[2] < 6) {
            return 1;
        }
        if (t->e.act[1] == 7 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x14:
        if (t->e.act[1] == 2 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 0x17:
        if (t->e.act[1] == 2 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 4 && t->e.act[2] < 5) {
            return 1;
        }
        if (t->e.act[1] == 6 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x1B:
        if (t->e.act[1] == 2 && t->e.act[2] < 6) {
            return 1;
        }
        if (t->e.act[1] == 3 && t->e.act[2] < 6) {
            return 1;
        }
        break;
    case 0x24:
        if (t->e.act[1] == 3 && t->e.act[2] < 10) {
            return 1;
        }
        break;
    case 5:
        if (t->e.act[1] == 2 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x3B:
        if (t->e.act[1] == 1) {
            return 1;
        }
        break;
    case 0x1A:
        return t->sharkSaveFlag;
    }
    return 0;
}
