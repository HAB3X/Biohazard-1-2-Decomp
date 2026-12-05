// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BB4AD0 func_006E4F98
#define func_00BB8220 func_006E8210
#include "pes6/https/algorithm_lookup.h"

// src: PES6 src/overlays/https/func_00BB4BE8.c func_00BB4BE8
const EVP_CIPHER *func_006E50B0(int nid) {
    return func_00BB4AD0(func_00BB8220(nid));
}
