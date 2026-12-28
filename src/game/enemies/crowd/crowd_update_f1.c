/* FILE 1 ONLY | game > enemies > crowd > crowd_update_f1.c */
/* The crowds of far-off zombies (enemy type 17), File 1: the function that runs a crowd each frame.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
#include "game_enemies_crowd_decls.h"

extern s8 D_0023AD20[8];       /* how many figures each crowd row has */
extern s8 gCrowdFigureCount;    /* figures used so far, all crowds together */

#pragma push
#pragma optimization_level 4 /* match: see the code note below */
#pragma optimize_for_size on

/* Runs one crowd for one frame.

   What the player sees: a group of flat zombie figures stands in the distance and sways.
   When the game runs it: once a frame for each crowd enemy.
   In: t, the crowd enemy. Out: nothing.

   The first call places the crowd: it takes a free figure for each place in its row of the table D_006E3F30 (up to
   the row's count in D_0023AD20), puts the figure there, and starts it at a random point of its sway so the figures
   do not move in step. Every later call only sways them (Crowd_SwayFigures).

   Code note (match): built at optimisation level 4 for size, and the table place is written out at each use (no
   pointer kept); together these give the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crowd_Update(Thing *t) {
    s8 n; /* how many figures have been placed */
    CrowdPart *c; /* a figure */

    switch (t->act[0]) {
    case 0:
        /* First call: set the crowd enemy up. It is drawn, walls do not stop it, it keeps its floor and nothing
           can hit it (it has no hit shape). */
        t->act[0]++;
        t->visible = 1; /* drawn */
        t->moveFlags = 7;
        t->hitShape = NULL;
        t->enemyFlags |= 1; /* players' aim skips it */
        /* Note which figure is this crowd's first. Then, for each place in its row of the table: take a free
           figure (stop if none is left), put it at the place, and start it at a random point of its sway. */
        ((s8 *)t->unkCD8)[0] = gCrowdFigureCount;
        for (n = 0; n < D_0023AD20[t->unkBA7]; n++) {
            if ((c = Crowd_TakeFigure(t->unkBA7)) == NULL) {
                break;
            }
            *(Vec3 *)c->pos = *(Vec3 *)D_006E3F30[c->type][n].pos;
            if (D_006E3F30[c->type][n].period != 0) {
                c->phase = (random_number(1) & 0xFFFF) % D_006E3F30[c->type][n].period;
            }
            /* Keep where it stands in the shared list of figure positions. */
            gCrowdFigurePositions[((s8 *)t->unkCD8)[0] + n] = *(Vec3 *)c->pos;
        }
        ((s8 *)t->unkCD8)[1] = n; /* how many figures this crowd got */
        break;
    case 1:
        Crowd_SwayFigures((u8 *)t); /* every later call: sway them */
        break;
    }
}
#pragma pop
