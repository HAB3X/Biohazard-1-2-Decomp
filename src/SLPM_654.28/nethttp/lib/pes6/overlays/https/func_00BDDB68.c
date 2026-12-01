// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDB68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A88 R_free
#define func_00BDDB68 X509_STORE_CTX_free
#define func_00BDDBA0 X509_STORE_CTX_cleanup
#include "pes6/types.h"
typedef struct {
    u8 reserved00[0x1c];
    s32 needsCleanup;
} StoreContext;
extern void func_00BDDBA0(StoreContext *);
extern void func_00BC0A88(void *);

// src: PES6 src/overlays/https/func_00BDDB68.c func_00BDDB68
void func_00BDDB68(StoreContext *record) {
    if (record->needsCleanup != 0) {
        func_00BDDBA0(record);
    }
    func_00BC0A88((void *)record);
}
