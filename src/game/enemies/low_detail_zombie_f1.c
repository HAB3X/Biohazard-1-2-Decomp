// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > low_detail_zombie_f1.c */
/* Low-detail zombie (type 37). */

#include "low_detail_zombie.h"

/* Takes the next of the crowd's 32 records, clears it and puts an id in it. Returns NULL when all are in use.
   File 1 only. */
s8 *Crowd_TakeRecord(s8 id) {
    s8 *e;

    if (gLowZombieCount >= 32) {
        return NULL;
    }
    memset(&gLowZombies[gLowZombieCount], 0, 0x40);
    e = (s8 *)&gLowZombies[gLowZombieCount];
    *e = id;
    gLowZombieCount++;
    return e;
}

/* Sets out to a random distance, 0.3 to 0.99 of radius, in the direction heading.
   File 1 only. */
void Crowd_PickRandomPointAhead(s32 heading, f32 *out, f32 radius) {
    f32 v[3]; /* @bug: v[1] is never set, so out gets whatever was on the stack. */
    f32 m[16];

    v[2] = 0.0f;
    v[0] = 0.0f;
    v[2] = (radius * (f32)(random_number(1) % 70 + 30)) / 100.0f;
    Mtx_SetAngles(0, heading, 0, (Mat44 *)m);
    flvecApplyMat33(out, v, m);
}

/* Allocates and places the group's low-detail zombies on its first frame, then steps their curves and wandering.
   File 1 only. */
void LowZombie_UpdateCrowd(Enemy *t) {
    s8 i;
    s8 n;
    LowZombieRec *e;
    s32 part;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1; /* drawn */
        t->moveFlags = 7;
        t->hitShape = NULL;
        t->enemyFlags |= 1;
        t->crowdFirst = gLowZombieCount;
        for (i = 0; (part = i) < D_0023AD24[t->unkBA7]; i++) {
            if ((e = (LowZombieRec *)Crowd_TakeRecord(t->unkBA7)) == NULL) {
                break;
            }
            e->pos = D_006E3FF0[e->type][part].pos;
            e->homePos = e->pos;
            e->heading = D_006E3FF0[e->type][part].heading;
            e->behavior = (random_number(1) & 0xFFFF) % 5;
            for (n = 0; n < 6; n++) {
                if (D_006E4930[n].rx != NULL) {
                    e->key[n] = (random_number(1) & 0xFFFF) % 15;
                    e->frame[n] = 0;
                    e->frame[n] = D_006E4930[n].rx[e->key[n]].t;
                }
            }
            gLowZombiePositions[t->crowdFirst + part] = e->pos;
            gLowZombieHeadings[t->crowdFirst + part] = e->heading;
            e->timer = ((random_number(1) & 0xFFFF) % 10) * 20 + 300;
            Crowd_PickRandomPointAhead(e->heading, &e->goalPos.x, 250.0f);
            Vec3_Add(&e->goalPos.x, &e->goalPos.x, &e->homePos.x);
        }
        t->crowdCount = i;
        break;
    case 1:
        tick_six_node_curve_phases_and_random_heading_wander(t);
        break;
    }
}
