// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > low_detail_zombie_f1.c */
/* Far-off crowds, File 1: setting up and running the simple walking zombies (enemy type 37).

   Games: File 1 only.
   Versions: Japanese. */

#include "low_detail_zombie.h"

/* Takes the next free record of the 32 that the simple zombies share, clears it (64 bytes, 0x40) and writes its type
   in. LowZombie_UpdateCrowd calls it once for each zombie when a crowd is set up.

   In: id, the type. Out: the record; NULL when all 32 are in use.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Picks a random point ahead: 0.3 to 0.99 of "radius" (in game units) away, in the direction "heading".
   LowZombie_UpdateCrowd calls it to give each far-off zombie a spot to wander to.

   In: heading; radius. Out: out, the point, measured from the starting place. @bug (the original's): the height of the
   point is never set, so it is whatever was in memory.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Crowd_PickRandomPointAhead(s32 heading, f32 *out, f32 radius) {
    f32 v[3]; /* @bug: v[1] is never set, so out gets whatever was left in that memory (the function's scratch
                 space). */
    f32 m[16];

    v[2] = 0.0f;
    v[0] = 0.0f;
    v[2] = (radius * (f32)(random_number(1) % 70 + 30)) / 100.0f;
    Mtx_SetAngles(0, heading, 0, (Mat44 *)m);
    flvecApplyMat33(out, v, m);
}

/* Runs one crowd of simple zombies for one frame.

   What the player sees: far-off zombies standing and wandering a little way from their places.
   When the game runs it: once a frame for each such crowd (its row of the enemy update table, update_slots_f1.c).
   In: t, the crowd enemy. Out: nothing.
        first frame: take one record per zombie (the count, 12, is by crowd type: D_0023AD24); give each its place
        and heading from the crowd's place table (D_006E3FF0), a random way of behaving (0 to 4, read by the wander
        code), a random starting key on each animation curve, a wait of 300 to 480 frames (10 to 16 seconds at 30 a
        second), and a point up to 250 game units from home to wander to
        after that: LowZombie_SwayAndWander (the per-frame wander code) moves their animation and
        their wandering on
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void LowZombie_UpdateCrowd(Enemy *t) {
    s8 i;
    s8 n;
    LowZombieRec *e;
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    NodeCurves *c;      /* match: the PAL and US discs keep the curve record in a register of its own */
#endif
    s32 part;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1; /* drawn */
        t->moveFlags = 7; /* walls do not stop it, it keeps its floor, nothing can hit it */
        t->hitShape = NULL; /* no hit shape: nothing touches it */
        t->enemyFlags |= 1; /* players' aim skips it */
        t->crowdFirst = gLowZombieCount;
        for (i = 0; (part = i) < D_0023AD24[t->unkBA7]; i++) {
            if ((e = (LowZombieRec *)Crowd_TakeRecord(t->unkBA7)) == NULL) {
                break;
            }
            e->pos = D_006E3FF0[e->type][part].pos;
            e->homePos = e->pos;
            e->heading = D_006E3FF0[e->type][part].heading;
            e->behavior = (random_number(1) & 0xFFFF) % 5;
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
            for (n = 0; n < 6; n++) {
                c = &D_006E4930[n];
                if (c->rx != NULL) {
                    e->key[n] = (random_number(1) & 0xFFFF) % 15;
                    e->frame[n] = 0;
                    e->frame[n] = c->rx[e->key[n]].t;
                }
            }
#else
            for (n = 0; n < 6; n++) {
                if (D_006E4930[n].rx != NULL) {
                    e->key[n] = (random_number(1) & 0xFFFF) % 15;
                    e->frame[n] = 0;
                    e->frame[n] = D_006E4930[n].rx[e->key[n]].t;
                }
            }
#endif
            gLowZombiePositions[t->crowdFirst + part] = e->pos;
            gLowZombieHeadings[t->crowdFirst + part] = e->heading;
            e->timer = ((random_number(1) & 0xFFFF) % 10) * 20 + 300;
            Crowd_PickRandomPointAhead(e->heading, &e->goalPos.x, 250.0f);
            Vec3_Add(&e->goalPos.x, &e->goalPos.x, &e->homePos.x);
        }
        t->crowdCount = i;
        break;
    case 1:
        LowZombie_SwayAndWander(t);
        break;
    }
}
