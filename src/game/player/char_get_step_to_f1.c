// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > char_get_step_to_f1.c */
/* Works out the step a frame that brings a character to a place over a number of frames. */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "face_bones.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "char_get_step_to_f1_decls.h"


/* match: (his file gives no note for these settings) */
#pragma push
#pragma optimization_level 4
/* Works out the step a frame that brings a character to a place over a number of frames. A place more than 500 game
   units away is jumped to at once (the step is then 0).
   When the game runs it: when a push starts (Char_SetUpPush).
   In: o; to, the place; step, filled with the step; frames. Out: the step.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_GetStepTo(DrawObjFull *o, f32 *to, f32 *step, u32 frames) {
    f32 d[3];

    if (frames == 0) {
        step[0] = 0.0f;
        step[1] = 0.0f;
        step[2] = 0.0f;
        return;
    }
    d[0] = to[0] - o->pos[0];
    d[1] = to[1] - o->pos[1];
    d[2] = to[2] - o->pos[2];
    if (!(Math_SafeSqrt((*(Vec3 *)d).x * (*(Vec3 *)d).x + (*(Vec3 *)d).y * (*(Vec3 *)d).y
        + (*(Vec3 *)d).z * (*(Vec3 *)d).z) <= 500.0f)) {
        o->pos[0] = to[0];
        o->pos[1] = to[1];
        o->pos[2] = to[2];
        d[0] = 0.0f;
        d[1] = 0.0f;
        d[2] = 0.0f;
    }
    d[0] /= (f32)frames;
    d[1] /= (f32)frames;
    d[2] /= (f32)frames;
    *(Vec3 *)step = *(Vec3 *)d;
}
#pragma pop
