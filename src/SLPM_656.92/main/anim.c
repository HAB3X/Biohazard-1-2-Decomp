/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/anim.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "model.h"
FlBone *flFindGroupRoot(FlBone *n, u16 id);
/* The first node in layer id under root (depth first), or NULL. */
FlBone *flFindGroupRoot(FlBone *n, u16 id);
s32 func_00192920(FlBone *n, u16 id);
s32 func_00193000(FlBone *n, u16 id);

s32 func_001928E0(FlBone *root, u16 id);
s32 func_00192920(FlBone *n, u16 id);
s32 func_00192FC0(FlBone *root, u16 id);

s32 func_001928E0(FlBone *root, u16 id) {
    FlBone *n = flFindGroupRoot(root, id);

    if (n != NULL) {
        func_00192920(n, id);
    }
    return 1;
}

/* Takes the motion off the nodes of layer id from root on (descending only into those). */
s32 func_00192920(FlBone *n, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        n->motion = 0;
        n->track = 0;
        if (n->child != NULL) {
            n = n->child;
            goto top;
        }
    }
    if (n->next != NULL && n != root) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            if (n->layer == id) {
                goto top;
            }
        }
        n = n->parent;
    }
    return 1;
}

s32 func_00192FC0(FlBone *root, u16 id) {
    FlBone *n = flFindGroupRoot(root, id);

    if (n != NULL) {
        func_00193000(n, id);
    }
    return 1;
}
