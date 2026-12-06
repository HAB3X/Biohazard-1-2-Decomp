/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/anim.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "model.h"
FlBone *flFindGroupRoot(FlBone *n, u16 id);
/* The first node in layer id under root (depth first), or NULL. */
s32 clear_animation_links_in_selected_subtree(FlBone *n, u16 id);
s32 func_00193000(FlBone *n, u16 id);

s32 func_00192FC0(FlBone *root, u16 id) {
    FlBone *n = flFindGroupRoot(root, id);

    if (n != NULL) {
        func_00193000(n, id);
    }
    return 1;
}
