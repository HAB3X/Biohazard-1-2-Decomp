/* FILE 1 ONLY | game > enemies > crowd > crowd_update_f1.c */
/* Flat zombies that fill out crowds (enemy type 17), File 1 only: Crowd_Update places the crowd's figures on its first
   frame and then sways them. */

#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
#include "game_enemies_crowd_decls.h"

#ifdef NON_MATCHING   /* 77 words: the original keeps the loop's counter in two registers */
extern s8 D_0023AD20[];
extern s8 D_0023AD18;


/* Runs the crowd enemy for a frame: the first time it takes a figure for each place in its row of the table and starts
   each at a random point of its sway; after that it only sways them.
   File 1 only. */
void Crowd_Update(Thing *t) {
    CrowdPart *c;
    CrowdPlace *place;
    s32 n;
    s32 k;

    switch (t->act[0]) {
    case 0:
        n = 0;
        t->act[0]++;
        t->visible = 1; /* drawn */
        t->moveFlags = 7;
        t->hitShape = NULL;
        t->enemyFlags |= 1;
        ((s8 *)t->unkCD8)[0] = D_0023AD18;
        while ((s8)n < D_0023AD20[t->unkBA7]) {
            k = (s8)n;
            c = Crowd_TakeFigure(t->unkBA7);
            if (c == NULL) {
                break;
            }
            place = &D_006E3F30[c->type][k];
            *(Vec3 *)c->pos = *(Vec3 *)place->pos;
            if (place->period != 0) {
                c->phase = (random_number(1) & 0xFFFF) % D_006E3F30[c->type][k].period;
            }
            n = (s8)(n + 1);
            gCrowdFigurePositions[((s8 *)t->unkCD8)[0] + k] = *(Vec3 *)c->pos;
        }
        ((s8 *)t->unkCD8)[1] = n;
        break;
    case 1:
        Crowd_SwayFigures((u8 *)t);
        break;
    }
}
#endif
