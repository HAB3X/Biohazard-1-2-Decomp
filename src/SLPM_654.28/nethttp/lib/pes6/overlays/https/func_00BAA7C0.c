// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA7C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA7C0 BUF_strdup
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#include "pes6/m2c.h"

u32 func_001C80F0__as_strlen(s8 *) __asm__("strlen");
void * func_001C4730__as_memcpy(void *, void *, u32) __asm__("memcpy");
extern void *func_001C4730__as_memcpy(void *, void *, u32);
extern u32 func_001C80F0__as_strlen(s8 *);
extern void func_00BB3380(s32, s32, s32, s32, s32);

void *func_00BC0A38(u32);


// src: PES6 src/overlays/https/func_00BAA7C0.c func_00BAA7C0
s32 func_00BAA7C0(s32 arg0) {
    u32 temp_s2;
    void *temp_v0;

    if (arg0 == 0) {
        return 0;
    }
    temp_s2 = func_001C80F0__as_strlen((s8 *)arg0) + 1;
    temp_v0 = func_00BC0A38(temp_s2);
    if (temp_v0 == NULL) {
        func_00BB3380(7, 0x66, 0x21, 0, 0);
        return 0;
    }
    func_001C4730__as_memcpy(temp_v0, (void *)arg0, temp_s2);
    return (s32)temp_v0;
}
