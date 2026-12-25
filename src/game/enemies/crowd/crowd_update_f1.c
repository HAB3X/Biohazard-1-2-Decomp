/* FILE 1 ONLY | game > enemies > crowd > crowd_update_f1.c */
/* The crowds of far-off zombies (enemy type 17), File 1: the function that runs a crowd each frame.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
#include "game_enemies_crowd_decls.h"

/* A draft (NON_MATCHING): it does what the original does, but it does not yet build the same 77 machine words (the
   original keeps the loop's counter in two of the processor's registers, its working slots); the build uses the
   original's own code. */
#ifdef NON_MATCHING
extern s8 D_0023AD20[];
extern s8 D_0023AD18;


/* Runs one crowd for one frame.

   What the player sees: a group of flat zombie figures stands in the distance and sways.
   When the game runs it: once a frame for each crowd enemy.
   In: t, the crowd enemy. Out: nothing.

   The first call places the crowd: it takes a free figure for each place in its row of the crowd table (one row for
   each kind of crowd), puts the figure there, and starts it at a random point of its sway so the figures do not move
   in step. Every later call only sways them (Crowd_SwayFigures).

   Code note: this C is a draft. It does what the game does, but it does not yet rebuild the original byte for byte,
   so the build still uses the original's machine code for it (the note above says why).
   Name: worked out from what it does (first given by a fan's label list, under another name).

   Games: File 1 only.
   Versions: Japanese. */
void Crowd_Update(Thing *t) {
    CrowdPart *c; /* a figure */
    CrowdPlace *place; /* its place in the table */
    s32 n; /* how many figures have been placed */
    s32 k; /* the same number, for use as a table index */

    switch (t->act[0]) {
    case 0:
        /* First call: set the crowd enemy up. It is drawn, walls do not stop it, it keeps its floor and nothing
           can hit it (it has no hit shape). */
        n = 0;
        t->act[0]++;
        t->visible = 1; /* drawn */
        t->moveFlags = 7;
        t->hitShape = NULL;
        t->enemyFlags |= 1; /* players' aim skips it */
        /* Note which figure is this crowd's first. Then, for each place in its row of the table: take a free
           figure (stop if none is left), put it at the place, and start it at a random point of its sway. */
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
        ((s8 *)t->unkCD8)[1] = n; /* how many figures this crowd got */
        break;
    case 1:
        Crowd_SwayFigures((u8 *)t); /* every later call: sway them */
        break;
    }
}
#endif
