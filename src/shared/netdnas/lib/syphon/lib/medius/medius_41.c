// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define GetPlayerCountInSet func_006E4AF0
#define GetResourceLimit func_006E4AF8

#include "syphon/types.h"

// src: SYPHON src/lib/medius/medius_41.c GetPlayerCountInSet
int GetPlayerCountInSet(int a0) {
    int tmp0;

    tmp0 = *(int*)(char*)a0;
    return tmp0;
}

typedef struct L2F33E0 { struct L2F33E0 *prev; struct L2F33E0 *next; } L2F33E0;
typedef struct List2F33E0 { int count; L2F33E0 *head; } List2F33E0;
void RemoveRefFromSet(List2F33E0 *l, int key);

#define RemoveRefFromSet(a0, a1) (RemoveRefFromSet((List2F33E0 *)(a0), (a1)))
#undef RemoveRefFromSet

/* merge_units: end medius_2F39B8 */

/* merge_units: begin medius_2F3BE8 */
// src: SYPHON src/lib/medius/medius_41.c GetResourceLimit
int GetResourceLimit(int a0) {
    int tmp0;

    tmp0 = *(int*)((char*)a0 + 4);
    return tmp0;
}
