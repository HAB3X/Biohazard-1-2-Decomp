// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfx.h"
#include "dw4/cri/sud.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"

typedef struct SfxCbSlot {
    SfxErrFn fn;
    void *obj;
    int count;
} SfxCbSlot;

typedef struct SfxLib {
    int nhn;
    int maxhn;
    SfxCbSlot err;
    int ccirFx;
    SfxHn hn[8];
    int pad984[4];
} SfxLib;

extern SfxLib sfx_libwork;

// src: DW4 src/cri/sfx.c SFXLIB_Error
void SFXLIB_Error(void *obj, void *info, char *msg)  {
    /* Both callback words are read before the counter is bumped, as in retail. */
    SfxCbSlot *slot = &sfx_libwork.err;
    SfxErrFn fn = slot->fn;
    void *cbobj = slot->obj;
    slot->count++;
    if (fn != 0) {
        fn(cbobj, msg);
    }
}
