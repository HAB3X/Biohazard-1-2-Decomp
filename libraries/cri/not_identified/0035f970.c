// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 0035f970.c */
/* CRI SFX, a movie's picture converter: making one. From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035f970.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

extern int sfx_libwork[];
extern char D_00223048[];
extern char D_00223078[];
extern char D_00223098[];

SfxHn *sfx_SearchFreeHn(void);
int sfx_IsEnoughHnWorkSize(int size, int maxWidth, int maxHeight);
void sfx_InitHn(SfxHn *hn, int work, int size);

/* sfx_libwork: [0] how many conversion workers are in use, [1] how many records there are */

/* Makes a movie picture-conversion worker (CRI calls it SFX): the part that turns decoded movie pictures into what the
   screen shows. Runs when the game makes its movie player, before a movie plays (create_movie_player, through
   MWSFSFX_Create). In: `work`, `size`, its work memory; `maxWidth`, `maxHeight`, the largest picture's size in points,
   which sfx_IsEnoughHnWorkSize checks the memory against. Out: the worker, or 0 when none is free, the memory is too
   small, or one of its two helpers could not be made (each failure is reported with an error text; D_00223048,
   D_00223078 and D_00223098 are those texts, named by their places in memory).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: GODHAND src/cod/0035f970.c func_0035F970 (the same bytes as this function, under the donor's name)
SfxHn *SFX_Create(int work, int size, int maxWidth, int maxHeight) {
    SfxHn *hn;
    SfxZHn *zhn;
    SfxaHn *ahn;

    /* Step 1. Take a free worker record and check the work memory is big enough. */
    hn = sfx_SearchFreeHn();
    if (hn == 0)
        return 0;
    if (sfx_IsEnoughHnWorkSize(size, maxWidth, maxHeight) != 1) {
        SFXLIB_Error(0, 0, D_00223048);
        return 0;
    }
    /* Step 2. Set the record up over the work memory. */
    sfx_InitHn(hn, work, size);
    /* Step 3. Make its two helpers, SFXZ (the depth-picture part) and SFXA (the see-through part); a failure reports
       an error and undoes the worker. */
    zhn = SFXZ_Create();
    if (zhn == 0) {
        SFXLIB_Error(0, 0, D_00223078);
        SFX_Destroy(hn);
        return 0;
    }
    hn->zhn = zhn;
    ahn = SFXA_Create();
    if (ahn == 0) {
        SFXLIB_Error(0, 0, D_00223098);
        SFX_Destroy(hn);
        return 0;
    }
    /* Step 4. Count the worker. */
    sfx_libwork[0]++;
    hn->ahn = ahn;
    return hn;
}
