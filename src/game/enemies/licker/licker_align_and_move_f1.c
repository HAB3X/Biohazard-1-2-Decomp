/* FILE 1 ONLY | game > enemies > licker > licker_align_and_move_f1.c */
/* GAME.BIN: per-enemy-type update wrappers: refresh the previous position while in one particular state, run the
   shared step (Quat_AlignToAxis), then the type's own update.

   Games: File 1 only.
   Versions: Japanese. */

#include "actor.h"

void Quat_AlignToAxis(void *a, void *b, s32 c);
void Licker_BuildMatrixAndMove();

/* The licker's update wrapper: in action 1, step 15 it remembers its position, then rebuilds its up-direction
   alignment and builds its matrix and moves it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_AlignAndMove(ActorSketch *a) {
    if (a->state == 1 && a->substate == 15) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    Quat_AlignToAxis(a->unkD18, a->unkD00, a->unkBA3);
    Licker_BuildMatrixAndMove(a);
}

#include "object.h"
