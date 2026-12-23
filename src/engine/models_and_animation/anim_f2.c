/* FILE 2 ONLY | engine > models and animation > anim_f2.c */
/* File 2's own layer-pose functions (no File 1 twin), between anim.c's and skeleton.c's in the program: saving the
   pose of one layer of a skeleton's bones. */
#include "common.h"
#include "model.h"
#include "engine_not_sorted_yet_decls.h"

FlBone *flFindGroupRoot(FlBone *n, u16 id);     /* the first bone of layer id under n, or NULL */

/* Applies save_layer_pose to the first bone of a layer, if the layer exists.
   File 2 only. */
s32 save_motion_layer_pose(FlBone *root, u16 id) {
    FlBone *n = flFindGroupRoot(root, id);

    if (n != NULL) {
        save_layer_pose(n, id);
    }
    return 1;
}

/* Keeps the pose of every bone of layer id from n on: its scale and its local matrix's first two rows and translation
   are copied to its saved members (0x12C to 0x158). Always 1.
   File 2 only. */
s32 save_layer_pose(FlBone *n, u16 id) {
    if (n->layer == id) {
        n->savedScale[0] = n->cur[0][0];
        n->savedScale[1] = n->cur[0][1];
        n->savedScale[2] = n->cur[0][2];
        n->savedPos[0] = n->local[3][0];
        n->savedPos[1] = n->local[3][1];
        n->savedPos[2] = n->local[3][2];
        n->savedAxisX[0] = n->local[0][0];
        n->savedAxisX[1] = n->local[0][1];
        n->savedAxisX[2] = n->local[0][2];
        n->savedAxisY[0] = n->local[1][0];
        n->savedAxisY[1] = n->local[1][1];
        n->savedAxisY[2] = n->local[1][2];
        if (n->child != NULL) {
            save_layer_pose(n->child, id);
        }
    }
    if (n->next != NULL) {
        save_layer_pose(n->next, id);
    }
    return 1;
}
