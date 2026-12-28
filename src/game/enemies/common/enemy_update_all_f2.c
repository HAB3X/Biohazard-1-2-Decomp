// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common > enemy_update_all_f2.c */
/* File 2's update of all enemies. */

#include "common.h"
#include "enemy_update_all_f2.h"

/* Runs every enemy that is there for a frame, keeps what is marked of its set, and turns it back when its time is over.
   File 2 only. */
void Enemy_UpdateAll(void) {
    s16 i;
    RunningEnemy *e;
    u8 tick;
    u8 *t;

    tick = 0;
    if (D_3137AC[0] != 0) {
        gFrameStep = 2;
    } else {
        gFrameStep = 1;
    }
    for (i = 0; i < 4; i++) {
        D_0023BF84[i] = 0;
    }
    e = gEnemyPool;
    if (D_4912D2[0] != D_0024AF38) {
        D_0024AF38 = D_4912D2[0];
        if (--D_00249640 <= 0) {
            D_00249640 = 5;
            tick = 1;
        }
    }
    if (e != NULL) {
        for (i = 0; i < 256; i++, e++) {
            t = &gEnemySetTimer[i];
            if (*t != 0xFF && gEnemySets[i].state != 2 && tick) {
                if (--*t <= 0) {
                    *t = 0xFF;
                    EnemySet_SendEvent49(&gEnemySets[i]);
                }
            }
        }
    }
    for (e = D_0024AFAC; e != NULL; e = e->next) {
        if (e->active != 0) {
            gEnemySets[e->set].marks &= 0xEF;
            e->flags &= ~0x4000;
            e->update(e);
            if (!(e->flags & 4)) {
                Char_UpdateMatrix(e);
            }
            if (e->turned == 0) {
                e->turned = 1;
                Character_TurnSphereCentre(e);
            }
        }
        e->unkCB4 = 0;
    }
    Enemy_MarkBeatenSets();
}
