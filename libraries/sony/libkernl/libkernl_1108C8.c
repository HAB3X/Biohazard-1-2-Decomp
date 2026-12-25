// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_1108C8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_1108C8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#if 0 /* merge_units */
#endif /* merge_units */
#undef D_004E4780 /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef sceSifGetNextRequest /* merge_units */
#undef sceSifExecRequest /* merge_units */

typedef struct { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; } SemaParam0C50;

extern int CreateSema(SemaParam0C50 *);

extern int _fs_iob_semid;

extern int _fs_fsq_semid;

/* Makes the two locks that guard the file library's table of open files and its list of no-wait requests, the first
   time they are needed.
   The file library (sceFsInit, and the open-file table's get_iob and new_iob) calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_1108C8.c _sceFsIobSemaMK
void _sceFsIobSemaMK(void)  {
    SemaParam0C50 p;
    if (_fs_iob_semid == -1) {
        p.option = 0;
        p.initCount = 1;
        p.maxCount = 1;
        _fs_iob_semid = CreateSema(&p);
        _fs_fsq_semid = CreateSema(&p);
    }
}

extern int _fs_iob_semid;

extern void _sceFsIobSemaMK(void);

#if 0 /* merge_units */
#endif /* merge_units */
#undef D_004E5D00 /* merge_units */
