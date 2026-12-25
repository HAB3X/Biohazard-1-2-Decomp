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
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the game starts the movie library (SFX_Init).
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

/* Finds a free picture converter record (the memory that holds one converter). Out: the record, or 0.
   Code note: the record's in-use word is read as `volatile` (read from memory every time), as the movie player's own
   records are; only that rebuilds the original program, and God Hand's and Digimon World 4's decomps needed the same.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and the movie player makes its picture
   converter (SFX_Create).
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
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and the movie player makes its picture
   converter; only machine code not yet turned into C calls it.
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
   Name: CRI's, from Monster Hunter's symbol list. The movie player calls it (MWSFD_SetSfxCnvTbl) when the game hands in
   its own tables.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetCnvTable
void SFX_SetCnvTable(SfxHn *hn, int index, int value) {
    SFXSET_SetTblPtn(hn, 100);
    hn->tbl[index] = (void *)value;
}

// src: DW4 src/cri/sfx.c SFX_SetTagInf
/* SFX_SetTagInf, which stores the tagged information (see SFX_GetTagInf), is in this folder's 0035fc88.c; its code
   came from God Hand's decomp. */

/* Gives the tagged information (a piece of extra data the movie carries with its pictures, found by its name tag) set
   with SFX_SetTagInf: where it is and how long; nothing and 0 when none is valid.
   Name: CRI's, from Monster Hunter's symbol list. The movie player asks it while a movie plays (mwsfsfx_SetSfxInfTag,
   MWSFD_GetAinfFx).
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
   Name: CRI's, from Monster Hunter's symbol list. The movie player asks it for each picture while a movie plays
   (MWSFD_IsFrmDivField).
   Games: Both games; File 2 also has its own copy in sfx_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetExtFlag (the same bytes as this function, under the donor's name)
int SFX_GetTypeDivField(SfxHn *hn) {
    int *sud = hn->sud; /* Code note: both words are read from one place, as the original program does. */

    return SUD_AnalyTypeDivField((char *)sud[0], sud[1]);
}
