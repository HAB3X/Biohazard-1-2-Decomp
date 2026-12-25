/* FILE 2 ONLY | game > effects > pool > pool_place_part_f2.c */
/* The effect pool (File 2): working out where an effect's part is drawn.
   Games: File 2 only.
   Versions: Japanese. */

#include "effect.h"
#include "vu0.h"
#include "gamedecl.h"
#include "engine_maths_decls.h"
#include "game_effects_shared_types.h"

extern f32 gViewMatrix[];


void add_matrix_translation_xyz(f32 *m, f32 x, f32 y, f32 z);
void Mtx_RotAnglesZYX(s32 x, s32 y, s32 z, f32 *m);

/* Works out how one part of an effect is drawn this frame: its size, then its turn, then its place, all kept together
   in one matrix (a grid of numbers that holds a size, a turn and a place). The part is turned by its own three angles,
   then the way the effect is turned; with the switch 0x800 on it is instead turned to face the camera, so the player
   always sees it head-on. Then it is moved to its own place and the effect's. An effect of kind 18 (0x12) applies the
   part's angles in the other order (around the depth axis first). The effect drawing code (engine/drawing/ingame.c)
   calls it for every part it draws, once a frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_BuildPartMatrix(Obj250L *e, ChildPlace *part, s32 flags,
                                                                      f32 *out) {
    f32 m[16];
    f32 t[3];

    t[2] = 0.0f;
    t[1] = 0.0f;
    t[0] = 0.0f;
    if (flags & 0x800) {
        flmatInvert(m, gViewMatrix);
        if (e->mtx != NULL) {
            flmatGetTrans(t, (f32 *)e->mtx);
        }
    } else if (e->mtx == NULL) {
        flmatInit(m);
    } else {
        flmatCopy(m, (f32 *)e->mtx);
        flmatGetTrans(t, m);
    }
    flmatInit(out);
    flmatScaleVector33(out, part->scale);
    if (e->kind == 0x12) {
        Mtx_RotAnglesZYX(part->rot[0], part->rot[1], part->rot[2], out);
    } else {
        Mtx_RotAngles(part->rot[0], part->rot[1], part->rot[2], out);
    }
    flmatMul33_2(out, m);
    add_matrix_translation_xyz(out, part->pos[0], part->pos[1], part->pos[2]);
    add_matrix_translation_xyz(out, t[0], t[1], t[2]);
}
