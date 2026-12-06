// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SUD_AnalyExtFlag SUD_AnalyTypeDivField
#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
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

void sfx_InitLibWork(void);

SfxHn *sfx_SearchFreeHn(void);

void SFXSET_SetTblPtn(SfxHn *hn, int value);

// src: DW4 src/cri/sfx.c sfx_InitLibWork
void sfx_InitLibWork(void)  {
    memset(&sfx_libwork, 0, sizeof(SfxLib));
    sfx_libwork.maxhn = 8;
    SFX_SetCcirFx(1);
    CFT_Init();
    CFT_Ycc420rgbToArgb8888();
}

/* matching construct: manual — the in-use word is read through a volatile pointer; retail leaves the loop branch's delay slot empty */
// src: DW4 src/cri/sfx.c sfx_SearchFreeHn
SfxHn *sfx_SearchFreeHn(void)  {
    int maxhn = sfx_libwork.maxhn;
    SfxHn *tbl = sfx_libwork.hn;
    volatile SfxHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxHn *)hn;
        }
    }
    return 0;
}

void SFX_SetCcirFx(int value);

// src: DW4 src/cri/sfx.c SFX_SetCnvTable
/* Clears an SFX handle and carves its four conversion tables from the work. */
void sfx_InitHn(SfxHn *hn, int work, int wksize) {
    int base;

    memset(hn, 0, 0x90);
    base = (work + 31) & ~31;
    hn->width = 0;
    hn->height = 0;
    hn->zscale = 1;
    hn->used = 1;
    hn->zoffset = 0;
    hn->tblPtn = 0;
    hn->tbl[0] = base;
    hn->tbl[1] = base + 0x400;
    hn->tbl[2] = base + 0x800;
    hn->tbl[3] = base + 0xC00;
    hn->work = work;
    hn->wksize = wksize;
    hn->f100 = -1;
    hn->compo = 0;
}

void SFX_SetCnvTable(SfxHn *hn, int index, int value)  {
    SFXSET_SetTblPtn(hn, 100);
    hn->tbl[index] = value;
}

void SFXSET_SetTblPtn(SfxHn *hn, int value);

// src: DW4 src/cri/sfx.c SFX_SetTagInf
/* SFX_SetTagInf: built from another file */


// src: DW4 src/cri/sfx.c SFX_GetTagInf
void SFX_GetTagInf(SfxHn *hn, char **data, int *size)  {
    SfxChunk *zinf = &hn->zinf;
    char *value4;
    int value8;
    if (zinf->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    /* Both reads precede the stores: the outputs could alias the record. */
    value4 = zinf->data;
    value8 = zinf->size;
    *size = value8;
    *data = value4;
}

int SFX_GetTypeDivField(SfxHn *hn);

// src: DW4 src/cri/sfx.c SFX_GetExtFlag
int SFX_GetTypeDivField(SfxHn *hn)  {
    /* matching construct: manual — the pair pointer is kept, so retail addresses both words from obj+96 */
    int *sud = hn->sud;
    return SUD_AnalyExtFlag((char *)sud[0], sud[1]);
}
