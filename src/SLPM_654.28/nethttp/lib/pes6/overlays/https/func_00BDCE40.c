// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCE40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDCE40 X509_get_pubkey
#define func_00BE2708 X509_PUBKEY_get
#include "pes6/m2c.h"

s32 func_00BE2708(s32);


// src: PES6 src/overlays/https/func_00BDCE40.c func_00BDCE40
s32 func_00BDCE40(void *arg0) {
    void *temp_a0;

    if ((arg0 == NULL) || (temp_a0 = M2C_FIELD(arg0, void **, 4), (temp_a0 == NULL))) {
        return 0;
    }
    return func_00BE2708(M2C_FIELD(temp_a0, s32 *, 0x18));
}
