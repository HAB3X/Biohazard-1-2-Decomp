/* FILE 2 ONLY | engine > models and animation > anim_f2.c */
/* Remembering how part of a body is posed. A character's 3D model is moved by a skeleton of "bones" (hip, arm,
   head...). Each bone carries a layer number, so a group of bones (say, the upper body) can play its own animation.
   These two functions keep a copy of one layer's pose, bone by bone, so the pose can be used again later. File 1
   has no such functions. In the program they sit between anim.c's and skeleton.c's.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "model.h"
#include "engine_not_sorted_yet_decls.h"

FlBone *flFindGroupRoot(FlBone *n, u16 id);     /* the first bone of layer id under n, or NULL */

/* save_motion_layer_pose: remembers the pose of one layer of a skeleton.

   In: root, the skeleton's first bone; id, the layer's number.
   Out: always 1. If no bone has that layer number, nothing is saved.
   Called only by func_005A7050 in File 2's game program (not turned into C yet), so what the saved pose is used for
   is not known yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 save_motion_layer_pose(FlBone *root, u16 id) {
    /* Find the first bone of the layer; the saving starts there. */
    FlBone *n = flFindGroupRoot(root, id);

    if (n != NULL) {
        save_layer_pose(n, id);
    }
    return 1;
}

/* save_layer_pose: remembers the pose of the bones of layer id (a layer: a group of bones one animation moves).

   A bone's pose is its size, where it sits, and which way it is turned. The turn is kept as two of the bone's three
   direction arrows (its "X axis" and "Y axis"); the third can be worked out from those two.
   The bones hang from each other like a family tree: each bone has its first "child" (the first bone hanging from
   it) and its next "sibling" (the next bone hanging from the same parent). From bone n, the function visits the
   bones beside n and goes down into the bones hanging from each bone of layer id; the bones under a bone of
   another layer are skipped.
   In: n, the bone to start at; id, the layer's number. Out: always 1.
   Called by save_motion_layer_pose, and by itself for the bones further down.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 save_layer_pose(FlBone *n, u16 id) {
    /* Only bones of this layer are saved: size, place, then the two direction arrows. */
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
        /* Then the bones hanging from this one. Bones under a bone of another layer are not visited. */
        if (n->child != NULL) {
            save_layer_pose(n->child, id);
        }
    }
    /* Then the next bone beside this one, whatever this one's layer. */
    if (n->next != NULL) {
        save_layer_pose(n->next, id);
    }
    return 1;
}
