// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9C70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD9C70 sk_delete

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BD9C70.c func_00BD9C70
char *func_00BD9C70(STACK *stack, int index) {
    char *item;
    int i, last;
    if (stack->num == 0 || index < 0 || index >= stack->num)
        return 0;
    item = stack->data[index];
    if (index != stack->num - 1) {
        last = stack->num - 1;
        for (i = index; i < last; i++)
            stack->data[i] = stack->data[i + 1];
    }
    stack->num--;
    return item;
}
