/* FILE 1 ONLY | game > enemies > licker > licker_align_and_move_f1.c */
/* The licker's step that lines its body up with its surface and moves it, after another player's machine moved it
   (online).

   Games: File 1 only.
   Versions: Japanese. */

#include "actor.h"

void Quat_AlignToAxis(void *a, void *b, s32 c);
void Licker_BuildMatrixAndMove();

/* Lines the licker's body up with the surface it clings to and moves it there, after a message from another player's
   machine moved it (online). While it climbs onto another surface (action 1, step 15) it first makes its current place
   its last place too. Then it turns its body to match the surface (Quat_AlignToAxis, from the surface's facing
   direction, unkD00, and where it holds on, unkBA3, into its body turn, unkD18) and builds its drawing matrix and moves
   it (Licker_BuildMatrixAndMove).
   Called through Enemy_AlignToFloorByType when a message moves the licker; you see it jump to where the other machine
   has it, the right way up for its surface.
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
