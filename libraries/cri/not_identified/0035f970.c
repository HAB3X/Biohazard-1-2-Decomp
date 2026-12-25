// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 0035f970.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035f970.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define StageBuf_init sfx_InitHn
#include "cri/sfxlib.h"
#include "other/StageBuf.h"
#include "cri/globals_2.h"

extern int sfx_libwork[];


/* sfx_libwork: [0] how many conversion workers are in use, [1] how many records there are */

/* Makes a movie picture-conversion worker (CRI calls it SFX): the part that turns decoded movie pictures into what the
   screen shows. Runs when the game makes its movie player, before a movie plays (create_movie_player, through
   MWSFSFX_Create). In: `work`, `size`, its work memory; `a2`, `a3`, two more sizes that sfx_IsEnoughHnWorkSize checks
   against it (what each measures is not known yet). Out: the worker, or 0 when none is free, the memory is too small,
   or one of its two helpers could not be made (each failure is reported with an error text; D_00223048, D_00223078
   and D_00223098 are those texts, named by their places in memory).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/0035f970.c func_0035F970 (the same bytes as this function, under the donor's name)
StageBuf *SFX_Create(int work, int size, int a2, int a3) {
    StageBuf *hn;
    void *zhn;
    void *ahn;

    /* Step 1. Take a free worker record and check the work memory is big enough. */
    hn = sfx_SearchFreeHn();
    if (hn == 0)
        return 0;
    if (sfx_IsEnoughHnWorkSize(size, a2, a3) != 1) {
        SFXLIB_Error(0, 0, D_00223048);
        return 0;
    }
    /* Step 2. Set the record up over the work memory. */
    StageBuf_init(hn, work, size);
    /* Step 3. Make its two helpers, SFXZ (the depth-picture part) and SFXA (the see-through part); a failure reports
       an error and undoes the worker. */
    zhn = SFXZ_Create();
    if (zhn == 0) {
        SFXLIB_Error(0, 0, D_00223078);
        SFX_Destroy((int)hn);
        return 0;
    }
    hn->zhn = zhn;
    ahn = SFXA_Create();
    if (ahn == 0) {
        SFXLIB_Error(0, 0, D_00223098);
        SFX_Destroy((int)hn);
        return 0;
    }
    /* Step 4. Count the worker. */
    sfx_libwork[0]++;
    hn->ahn = ahn;
    return hn;
}
