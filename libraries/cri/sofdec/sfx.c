// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx.c */
/* CRI SFX (conversion of decoded frames for display): the library's work, a handle's start values and its tag block.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sud.h"
#include "cri/string_2.h"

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
void SFXSET_SetTblPtn(SfxHn *hn, int value);

/* Clears the picture converter's shared record, with room for 8 converters, and sets up the colour conversion.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c sfx_InitLibWork
void sfx_InitLibWork(void) {
    memset(&sfx_libwork, 0, sizeof(SfxLib));
    sfx_libwork.maxhn = 8;
    SFX_SetCcirFx(1);
    CFT_Init();
    CFT_InitYcc420plnToArgb8888();
}

/* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the in-use word is `volatile int used` in the handle (cri/sfx_ob.h): the same library declares the
   identical flag volatile in its player handles (MwsfdPly, cri/mwply_ob.h), where the server thread reads it. God
   Hand's and DW4's decomps needed a volatile read at the same places; no other function changes with it. */
/* Finds a free picture converter record. Out: the record, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c sfx_SearchFreeHn
SfxHn *sfx_SearchFreeHn(void) {
    int maxhn = sfx_libwork.maxhn;
    SfxHn *tbl = sfx_libwork.hn;
    SfxHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxHn *)hn;
        }
    }
    return 0;
}

/* Clears a picture converter record and gives it its four conversion tables, 1,024 bytes each, from its work memory.
   Games: Both games.
   Versions: Japanese. */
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
    hn->tbl[0] = (void *)base;
    hn->tbl[1] = (void *)(base + 0x400);
    hn->tbl[2] = (void *)(base + 0x800);
    hn->tbl[3] = (void *)(base + 0xC00);
    hn->work = work;
    hn->wksize = wksize;
    hn->f100 = -1;
    hn->compo = 0;
}

/* Gives a converter one conversion table supplied by the game, and notes that its tables are the game's own.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetCnvTable
void SFX_SetCnvTable(SfxHn *hn, int index, int value) {
    SFXSET_SetTblPtn(hn, 100);
    hn->tbl[index] = (void *)value;
}

// src: DW4 src/cri/sfx.c SFX_SetTagInf
/* SFX_SetTagInf stands in godhand/cod/0035fc88.c. */

/* Gives the tagged information set with SFX_SetTagInf: where it is and how long; nothing and 0 when none is valid.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetTagInf
void SFX_GetTagInf(SfxHn *hn, char **data, int *size) {
    SfxChunk *zinf = &hn->zinf;

    if (zinf->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    *data = zinf->data;
    *size = zinf->size;
}

/* Says whether the present picture's extra data marks it as stored in two separate half-images.
   Games: Both games; File 2 also has its own copy in sfx_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetExtFlag (the same bytes as this function, under the donor's name)
int SFX_GetTypeDivField(SfxHn *hn) {
    int *sud = hn->sud; /* match: both words are read through a pointer to the pair. */

    return SUD_AnalyTypeDivField((char *)sud[0], sud[1]);
}
