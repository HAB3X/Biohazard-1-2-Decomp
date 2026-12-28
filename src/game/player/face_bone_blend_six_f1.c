// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > face_bone_blend_six_f1.c */
/* How File 1 blends six bones of a face. */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "door_walk_on.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "actor_step.h"
#include "face_bone_blend_six_f1_decls.h"


/* Blends face node n across six 8-matrix banks (0x200 bytes apart) by weights w[0..5]: blends row 0 as the look
   direction and row 1 as the up vector, initializes a fresh matrix with row 3 blended for translation, rebuilds its
   basis with plmatMakeLookDir and copies the result into node.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void FaceBone_BlendSix(void *node, f32 *w, u8 *mats, s32 n) {
    f32 up[4];
    f32 dir[4];
    f32 m[4][4];
    f32 (*b)[8][4][4] = (f32 (*)[8][4][4])mats;

    dir[0] = w[0] * b[0][n][0][0] + w[1] * b[1][n][0][0] + w[2] * b[2][n][0][0] +
             w[3] * b[3][n][0][0] + w[4] * b[4][n][0][0] + w[5] * b[5][n][0][0];
    dir[1] = w[0] * b[0][n][0][1] + w[1] * b[1][n][0][1] + w[2] * b[2][n][0][1] +
             w[3] * b[3][n][0][1] + w[4] * b[4][n][0][1] + w[5] * b[5][n][0][1];
    dir[2] = w[0] * b[0][n][0][2] + w[1] * b[1][n][0][2] + w[2] * b[2][n][0][2] +
             w[3] * b[3][n][0][2] + w[4] * b[4][n][0][2] + w[5] * b[5][n][0][2];
    up[0] = w[0] * b[0][n][1][0] + w[1] * b[1][n][1][0] + w[2] * b[2][n][1][0] +
            w[3] * b[3][n][1][0] + w[4] * b[4][n][1][0] + w[5] * b[5][n][1][0];
    up[1] = w[0] * b[0][n][1][1] + w[1] * b[1][n][1][1] + w[2] * b[2][n][1][1] +
            w[3] * b[3][n][1][1] + w[4] * b[4][n][1][1] + w[5] * b[5][n][1][1];
    up[2] = w[0] * b[0][n][1][2] + w[1] * b[1][n][1][2] + w[2] * b[2][n][1][2] +
            w[3] * b[3][n][1][2] + w[4] * b[4][n][1][2] + w[5] * b[5][n][1][2];
    flmatInit(m);
    m[3][0] = w[0] * b[0][n][3][0] + w[1] * b[1][n][3][0] + w[2] * b[2][n][3][0] +
              w[3] * b[3][n][3][0] + w[4] * b[4][n][3][0] + w[5] * b[5][n][3][0];
    m[3][1] = w[0] * b[0][n][3][1] + w[1] * b[1][n][3][1] + w[2] * b[2][n][3][1] +
              w[3] * b[3][n][3][1] + w[4] * b[4][n][3][1] + w[5] * b[5][n][3][1];
    m[3][2] = w[0] * b[0][n][3][2] + w[1] * b[1][n][3][2] + w[2] * b[2][n][3][2] +
              w[3] * b[3][n][3][2] + w[4] * b[4][n][3][2] + w[5] * b[5][n][3][2];
    plmatMakeLookDir((f32 *)m, dir, up);
    flmatCopy(node, m);
}
