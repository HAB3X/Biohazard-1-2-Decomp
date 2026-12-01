// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8E58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0748 R_lock_ctrl
#define func_00BD8E58 SSL_CTX_remove_session
#define func_00BD8EE8 ssl_ctx_remove_session_nolock
#include "pes6/m2c.h"

M2C_UNK func_00BC0748(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
s32 func_00BD8EE8(s32, void *);
extern char D_0071F558[];


// src: PES6 src/overlays/https/func_00BD8E58.c func_00BD8E58
s32 func_00BD8E58(s32 arg0, void *arg1) {
    s32 var_s1;

    if ((arg1 != NULL) && (M2C_FIELD(arg1, s32 *, 0x44) != 0)) {
        func_00BC0748(9, 0xC, ((void *)D_0071F558), 0x14B);
        var_s1 = func_00BD8EE8(arg0, arg1);
        func_00BC0748(0xA, 0xC, ((void *)D_0071F558), 0x14D);
    } else {
        var_s1 = 0;
    }
    return var_s1;
}
