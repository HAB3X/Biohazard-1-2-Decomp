// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhook.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define mpvhook_Create func_00150000
#define mpvhook_DecodeFrm func_0014FFB0
#define mpvhook_Destroy func_00150058
#define mpvhook_Init func_0014FFD8
#define mpvhook_fn_Create m2vapi_Create
#define mpvhook_fn_DecodeFrm m2vapi_Init
#include "dw4/cri/mpv.h"
#include "dw4/cri/mpvhook.h"

// src: DW4 src/cri/mpvhook.c mpvhook_IsInstalled
int mpvhook_IsInstalled(void)  {
    return mpvhook_installed;
}

// src: DW4 src/cri/mpvhook.c mpvhook_GetVersionStr
char *mpvhook_GetVersionStr(void)  {
    if (mpvhook_fn_GetVersionStr != 0) {
        return mpvhook_fn_GetVersionStr();
    }
    return 0;
}

// src: DW4 src/cri/mpvhook.c mpvhook_Init
void mpvhook_Init(int nobj, char *work, unsigned int size)  {
    if (mpvhook_fn_Init != 0) {
        mpvhook_fn_Init(nobj, work, size);
    }
}

// src: DW4 src/cri/mpvhook.c mpvhook_Create
M2vObj *mpvhook_Create(void)  {
    if (mpvhook_fn_Create != 0) {
        return mpvhook_fn_Create();
    }
    return 0;
}

// src: DW4 src/cri/mpvhook.c mpvhook_Destroy
void mpvhook_Destroy(M2vObj *lower)  {
    if (mpvhook_fn_Destroy != 0) {
        mpvhook_fn_Destroy(lower);
    }
}

// src: DW4 src/cri/mpvhook.c mpvhook_DecodeFrm
void mpvhook_DecodeFrm(void)  {
    if (mpvhook_fn_DecodeFrm != 0) {
        mpvhook_fn_DecodeFrm();
    }
}
